"""Test the numerical core locally. Run all eight cases from rest by default."""
from pathlib import Path
import os,subprocess,ctypes as ct,math,csv,sys
src=Path(__file__).resolve().parent
target=src.parent/"Validation/host"
gcc=Path(os.environ.get("CC","D:/Study/skills/tools/octave/octave-11.3.0-w64/mingw64/bin/gcc.exe"))
env=dict(os.environ,PATH=str(gcc.parent)+os.pathsep+os.environ["PATH"])
files=["engine.c"]+[str(f) for f in (src/"paper49/model").glob("*.c")]
lib=target/"engine.dll"
subprocess.run([str(gcc),"-shared","-O2","-std=c11","-ffp-contract=off","-fno-fast-math","-static-libgcc",*files,"-o",str(lib)],cwd=src/"paper49",env=env,check=True)
dll=ct.CDLL(str(lib))
xyz=(ct.c_double*3)()
r=(ct.c_double*20)()
with (target/"eight cases.csv").open("w",encoding="utf-8-sig",newline="") as stream:
    writer=csv.writer(stream)
    writer.writerow(["id","rmse","true_rmse","max_gap","count"])
    for idx in range(8):
        dll.reset49(idx)
        xyz[:]=[0]*3
        ise=truth=gap=0
        seconds=12 if idx<6 else 60
        for block in range(seconds*20):
            ret=dll.advance49(block,xyz,r)
            if ret:raise RuntimeError((idx,block,ret))
            for axis in range(3):
                xyz[axis]+=.05*r[axis]
                gap=max(gap,abs(xyz[axis]-r[10+axis]))
            ise+=r[14]
            truth+=r[15]
        values=[idx,math.sqrt(ise/seconds),math.sqrt(truth/seconds),gap,int(r[18])]
        print(values,flush=True)
        writer.writerow(values)
        stream.flush()
