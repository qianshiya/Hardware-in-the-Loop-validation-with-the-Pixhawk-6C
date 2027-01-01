"""Eight original-gain bench tests. The host integrates position. The board runs the original model at its original step."""
import argparse
import csv
import ctypes as ct
import datetime
import hashlib
import json
import math
import mmap
import os
from pathlib import Path
import re
import struct
import subprocess
import time
import uuid
from board import Board, toolchain

HERE=Path(__file__).resolve().parent
CASES=["sin","sin_noise","circle","circle50","circleNoise","circleNoise50","mission","missionNoise"]
TITLES=["Sine_Clean","Sine_Noisy","Circle_Nominal","Circle_50pct","Circle_Noisy","Circle_Noisy_50pct","Inspection_Clean","Inspection_Noisy"]
FIELDS="vx_mean vy_mean vz_mean roll pitch yaw thrust_mean tx_mean ty_mean tz_mean board_x board_y board_z noise_last interval_ise measured_without_noise_ise peak_error interval_torque_sq count case_id".split()

def running(name):
    return name.lower().encode() in subprocess.check_output(["tasklist","/fi","IMAGENAME eq "+name,"/nh"]).lower()

def board_step(board,n,point):
    payload=struct.pack("<3d",*point).hex()
    cmd=f"paper49 s {n} {payload}"
    for attempt in range(3):
        try:
            reply=board.command(cmd,fr"P49DONE {n} [0-9]+\r?\n".encode(),4)
        except TimeoutError:
            if attempt==2:
                raise
            continue
        frames=re.findall(fr"P49R {n} (\d+) ([0-9a-f]{{64}})",reply)
        if [int(j) for j,_ in frames]==list(range(5)):
            data=bytes.fromhex("".join(part for _,part in frames))
            values=struct.unpack("<20d",data)
            elapsed=int(re.search(fr"P49DONE {n} (\d+)",reply)[1])
            if not all(math.isfinite(v) for v in values):
                raise RuntimeError("Nonfinite flight controller output.")
            return values,elapsed,attempt
    raise RuntimeError(f"Frame {n} is incomplete. Check the serial port and USB connection.")

def run_one(idx,root,out,board,viewer,hold):
    code=CASES[idx]
    folder=out/code
    folder.mkdir()
    duration=60 if idx>=6 else 12
    blocks=duration*20
    lift=2.0 if idx<2 else 0.0
    dll=HERE/"Paper49BenchPlant.dll"
    target=root/"CopterSim/external/model"/dll.name
    data=dll.read_bytes()
    if not target.exists():
        with target.open("xb") as f:
            f.write(data)
    if target.read_bytes()!=data:
        raise RuntimeError("CopterSim contains a different version of this DLL. Check the library.")
    result=dict(case=code,title=TITLES[idx],duration_s=duration,complete=False,
                port=board.port,step_s=.0001,exchange_s=.05,display_lift_m=lift,
                plant_sha256=hashlib.sha256(data).hexdigest(),firmware_module="paper49 bench-v1",
                noise=idx in (1,4,5,7),perturbation=.5 if idx in (3,5) else 0,
                external_sine=idx<2,power_mu=6 if idx<2 else 5,outer=3,inner=300)
    token="Local\\Paper49_"+uuid.uuid4().hex
    bus=mmap.mmap(-1,104,tagname=token)
    request=ct.c_long.from_buffer(bus)
    publish=ct.CDLL(str(dll)).paper49_request
    publish.argtypes=[ct.POINTER(ct.c_long),ct.c_long]
    publish.restype=None
    position=(0.,0.,0.)
    elapsed_total=0
    app=None
    ise=truth=moments=gap=peak=0.
    retry_count=0
    start=time.monotonic()
    print(f"\n{idx+1}/8 {TITLES[idx]}, duration {duration} s. Waiting for the flight controller over USB.",flush=True)
    try:
        board.command(f"paper49 init {idx}",fr"P49READY {idx} bench-v1".encode())
        platform=root/"CopterSim"
        args=[str(platform/"CopterSim.exe"),"1","1","3",dll.stem,"Simulink&DLL_SIL","Grasslands","0","0","0","0","1","UDP_Simple"]
        app=subprocess.Popen(args,cwd=platform,env=dict(os.environ,PAPER49_BUS=token))
        # CopterSim Before startup DLL probe once and reset. 
        time.sleep(3)
        with (folder/"trace.csv").open("w",newline="") as f:
            writer=csv.writer(f)
            writer.writerow(["sequence","time_s","x","y","z",*FIELDS,"compute_us","retries","wall_s"])
            for n in range(blocks):
                if viewer is not None and viewer.poll() is not None:
                    raise RuntimeError("RflySim3D closed unexpectedly.")
                values,elapsed,retries=board_step(board,n,position)
                if values[19]!=idx or values[18]!=(n+1)*500+int(n+1==blocks):
                    raise RuntimeError(f"Case or step count mismatch: {values[18:]}")
                struct.pack_into("<8d",bus,8,*values[:7],lift)
                publish(ct.byref(request),n+1)
                deadline=time.monotonic()+(30 if not n else 4)
                while struct.unpack_from("<i",bus,4)[0]!=n+1:
                    if app.poll() is not None or time.monotonic()>deadline:
                        raise RuntimeError("CopterSim did not confirm position integration. Check the simulator and model library.")
                    time.sleep(.001)
                x,y,z,t=struct.unpack_from("<4d",bus,72)
                position=(x,y,z)
                if abs(t-(n+1)*.05)>1e-9 or not all(math.isfinite(q) and abs(q)<200 for q in position):
                    raise RuntimeError("The simulator returned an invalid time or position.")
                gap=max(gap,math.dist(position,values[10:13]))
                if gap>1e-7:
                    raise RuntimeError(f"Integrated position differs from the onboard prediction by {gap} m")
                ise+=values[14]
                truth+=values[15]
                moments+=values[17]
                peak=max(peak,values[16])
                retry_count+=retries
                elapsed_total+=elapsed
                writer.writerow([n,t,*position,*values,elapsed,retries,time.monotonic()-start])
                if (n+1)%20==0:
                    f.flush()
                    print(f"Simulation {t:4.0f}/{duration} s   x={x:8.3f}   y={y:8.3f}   z={z:7.3f} m",flush=True)
        result.update(complete=True,blocks=blocks,observations=int(values[18]),
                      rmse_m=math.sqrt(ise/duration),true_position_rmse_m=math.sqrt(truth/duration),
                      peak_m=peak,torque_rms_Nm=math.sqrt(moments/duration),max_position_handshake_gap_m=gap,
                      retries=retry_count,board_compute_s=elapsed_total*1e-6,
                      trace_sha256=hashlib.sha256((folder/"trace.csv").read_bytes()).hexdigest())
        print("Completed",code,"3D RMSE over all steps:",result["rmse_m"],"m",flush=True)
        for _ in range(2*hold):
            board.heartbeat()
            time.sleep(.5)
    except BaseException as exc:
        result["error"]=str(exc)
        raise
    finally:
        result["wall_s"]=time.monotonic()-start
        (folder/"result.json").write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding="utf8")
        if app is not None and app.poll() is None:
            app.terminate()
            app.wait(timeout=12)
        del request
        bus.close()

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("cases",nargs="*",default=["all"])
    p.add_argument("--rfly")
    p.add_argument("--no-3d",action="store_true")
    p.add_argument("--hold",type=int,default=12)
    a=p.parse_args()
    codes=CASES if a.cases==["all"] else a.cases
    if not codes or any(c not in CASES for c in codes) or len(set(codes))!=len(codes):
        p.error("use all or "+" ".join(CASES))
    root=toolchain(a.rfly)
    if running("CopterSim.exe"):
        raise RuntimeError("Close the existing CopterSim instance. The script starts its own instance.")
    out=HERE.parent/"measured"/datetime.datetime.now().strftime("%Y%m%d_%H%M%S_%f")
    out.mkdir(parents=True,exist_ok=False)
    print(out,flush=True)
    viewer=None
    board=Board()
    try:
        board.command("",rb"nsh> ",5)
        board.command("paper49 status",rb"P49STATUS bench-v1",5)
        if not a.no_3d and not running("RflySim3D.exe"):
            exe=root/"RflySim3D/RflySim3D/Binaries/Win64/RflySim3D.exe"
            viewer=subprocess.Popen([str(exe),"-windowed","-ResX=1000","-ResY=640","-nosound"],cwd=exe.parent)
            for _ in range(20):
                board.heartbeat()
                time.sleep(.5)
        for name in codes:
            run_one(CASES.index(name),root,out,board,viewer,a.hold if name==codes[-1] else 2)
    finally:
        board.close()
    print("Complete. Data folder:",out,flush=True)
    if viewer is not None:
        print("The 3D viewer may now be closed.",flush=True)

if __name__=="__main__":
    main()
