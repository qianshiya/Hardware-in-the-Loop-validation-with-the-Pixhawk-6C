"""Four-channel non-real-time bench. Remove propellers, disconnect motor power and keep the board disarmed."""
from pathlib import Path
import argparse,struct,csv,os,json,mmap,subprocess,hashlib,uuid,time,math,datetime,re,ctypes as ct
from board import Board,toolchain
HERE=Path(__file__).resolve().parent
CASES=['circle','circle50','circleNoise','circleNoise50']
NAMES=['Nominal clean','50% perturbation clean','Nominal noisy','50% perturbation noisy']
CTRL=['FSMC-SCFO','PID','ADRC','SMC']
FIELDS='vx vy vz px py pz roll pitch yaw thrust sum2 sum1 maximum first first_true2 sum_true2 final final_true2'.split()
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def running(name):
    return name.lower().encode() in subprocess.check_output(['tasklist','/fi','IMAGENAME eq '+name,'/nh']).lower()
def start(b,mode):
    b.command('paper410 init '+str(mode),f'P410READY {mode} v1'.encode(),6)
def exchange(b,mode,n,point):
    # Each branch transmits 3 doubles. boardRun once after the last message. 
    lines=[f'paper410 {k} {n} '+struct.pack('<3d',*point[k*3:k*3+3]).hex() for k in range(4)]
    for retry in range(4):
        try:
            for line in lines[:3]:
                b.command(line,rb'nsh> ',4)
            txt=b.command(lines[3],fr'D410 {n} {mode} [0-9]+\r?\n'.encode(),10)
            sections=re.findall(fr'V410 {n} (\d+) ([0-9a-f]{{64}})',txt)
            if [int(i) for i,s in sections]!=list(range(18)):
                raise TimeoutError('Incomplete packet, fragments received: '+str(len(sections)))
            values=struct.unpack('<72d',bytes.fromhex(''.join(s for i,s in sections)))
            duration=int(re.search(fr'D410 {n} {mode} (\d+)',txt)[1])
            if not all(map(math.isfinite,values)) or duration<=0:raise ValueError('Invalid flight controller output.')
            return [values[i:i+18] for i in range(0,72,18)],duration,retry
        except TimeoutError as e:
            print('Read the same frame again',n,str(e)[-140:],flush=True)
            if retry==3:raise
            time.sleep(.2)
            b.command('',rb'nsh> ',5)
def run(b,root,out,mode,show,hold):
    dst=out/CASES[mode]
    dst.mkdir()
    dll=HERE/'Paper410BenchPlant.dll'
    target=root/'CopterSim/external/model'/dll.name
    if not target.exists():
        with target.open('xb') as fp:fp.write(dll.read_bytes())
    if digest(dll)!=digest(target):raise RuntimeError('Conflicting model DLL versions.')
    token='Local\\Paper410_'+uuid.uuid4().hex
    bus=mmap.mmap(-1,248,tagname=token)
    req=ct.c_long.from_buffer(bus)
    publish=ct.CDLL(str(dll)).paper410_request
    publish.argtypes=[ct.POINTER(ct.c_long),ct.c_long]
    publish.restype=None
    point=[0.]*12
    info=dict(mode=mode,case=CASES[mode],display=CTRL[show],board=b.port,firmware='paper410 v1',
              simulated_seconds=100,dt=.0001,exchange_s=.1,plant_sha256=digest(dll),complete=False)
    begin=time.monotonic()
    gap=0;app=None;elapsed=0;retries=0
    print('Starting',NAMES[mode],CTRL,'Displayed controller:',CTRL[show],flush=True)
    try:
        start(b,mode)
        platform=root/'CopterSim'
        def open_plant():
            child=subprocess.Popen([str(platform/'CopterSim.exe'),'1','1','3',dll.stem,'Simulink&DLL_SIL','Grasslands','0','0','0','0','1','UDP_Simple'],cwd=platform,env=dict(os.environ,PAPER410_BUS=token))
            for _ in range(8):
                b.heartbeat()
                time.sleep(.5)
            return child
        app=open_plant()
        info['startup_restarts']=0
        with (dst/'trace.csv').open('w',newline='') as fp:
            w=csv.writer(fp)
            w.writerow(['seq','time_s','mode','control','x','y','z',*FIELDS,'board_us','retries','wall_s'])
            for n in range(1000):
                rows,us,rt=exchange(b,mode,n,point)
                elapsed+=us;retries+=rt
                speed=[v for a in rows for v in a[:3]]
                struct.pack_into('<17d',bus,8,*speed,*rows[show][6:10],show)
                publish(ct.byref(req),n+1)
                limit=time.monotonic()+(30 if n==0 else 5)
                while struct.unpack_from('<i',bus,4)[0]!=n+1:
                    status=app.poll()
                    if n==0 and status is not None and not info['startup_restarts']:
                        # Reopen only after the first frame fails and the application exits, Reuse the same response boardresults. 
                        info['startup_restarts']=1
                        info['first_exit_code']=status
                        print('First frame unconfirmed and CopterSim closed. Reopen once using the same frame. Exit code:',status,flush=True)
                        if running('CopterSim.exe'):raise RuntimeError('Detected another CopterSim instance')
                        publish(ct.byref(req),0)
                        for _ in range(6):
                            b.heartbeat()
                            time.sleep(.5)
                        app=open_plant()
                        publish(ct.byref(req),1)
                        limit=time.monotonic()+30
                        continue
                    if status is not None or time.monotonic()>limit:
                        raise TimeoutError(f'CopterSim did not confirm position integration for frame {n}; exit code {status}. Run the affected case separately.')
                    time.sleep(.001)
                ret=struct.unpack_from('<13d',bus,144)
                point=ret[:12];t=ret[12]
                if not all(map(math.isfinite,ret)) or abs(t-.1*(n+1))>1e-8:raise ValueError('Invalid time or position.')
                for k,a in enumerate(rows):
                    xyz=point[k*3:k*3+3]
                    gap=max(gap,math.dist(a[3:6],xyz))
                    if gap>1e-7:raise ValueError(f'Position integration mismatch: {gap}')
                    w.writerow([n,t,mode,CTRL[k],*xyz,*a,us,rt,time.monotonic()-begin])
                if n%10==9 or n==0:
                    fp.flush()
                    print(f'{CASES[mode]}   {t:.1f}/100 s   Z={point[3*show+2]:.4f} m   elapsed {time.monotonic()-begin:.1f} s   retries {retries}',flush=True)
        info.update(complete=True,frames=1000,observations_per_controller=1000001,max_gap_m=gap,retries=retries,
                    board_seconds=elapsed/1e6,trace_sha256=digest(dst/'trace.csv'))
        for _ in range(2*hold):
            b.heartbeat();time.sleep(.5)
    except BaseException as e:
        info['error']=repr(e)
        raise
    finally:
        info['wall_s']=time.monotonic()-begin
        (dst/'result.json').write_text(json.dumps(info,indent=2),encoding='utf8')
        if app is not None and app.poll() is None:
            app.terminate()
            app.wait(timeout=12)
        del req
        bus.close()
def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('modes',nargs='*',default=['all'])
    parser.add_argument('--show',type=int,choices=range(4),default=0)
    parser.add_argument('--hold',type=int,default=6)
    args=parser.parse_args()
    root=toolchain(os.environ.get('RFROOT'))
    modes=list(range(4)) if args.modes==['all'] else [int(k) for k in args.modes]
    if any(i not in range(4) for i in modes) or len(set(modes))!=len(modes):raise ValueError('Select all or 0 1 2 3')
    if running('CopterSim.exe'):raise RuntimeError('Close the previous CopterSim')
    b=Board()
    try:
        b.command('',rb'nsh> ',5)
        print(b.command('paper410 status',rb'P410STATUS v1',5))
        if not running('RflySim3D.exe'):
            app=root/'RflySim3D/RflySim3D/Binaries/Win64/RflySim3D.exe'
            subprocess.Popen([str(app),'-windowed','-ResX=1000','-ResY=640','-nosound'],cwd=app.parent)
            for _ in range(20):
                b.heartbeat();time.sleep(.5)
        out=HERE.parent/'measured'/datetime.datetime.now().strftime('%Y%m%d_%H%M%S_%f')
        out.mkdir(parents=True)
        print(out,flush=True)
        for mode in modes:run(b,root,out,mode,args.show,args.hold)
        print('allCompleted',out,flush=True)
    finally:b.close()
if __name__=='__main__':main()