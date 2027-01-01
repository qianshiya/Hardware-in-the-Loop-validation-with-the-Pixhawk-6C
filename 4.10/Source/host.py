"""Verify the board port offline. Write only to Validation."""
from pathlib import Path
import ctypes as c,os,subprocess,csv,math
root=Path(__file__).resolve().parents[1]
d=root/"Source/paper410"
cc=Path(os.environ.get("CC","D:/Study/skills/tools/octave/octave-11.3.0-w64/mingw64/bin/gcc.exe"))
env=dict(os.environ,PATH=str(cc.parent)+os.pathsep+os.environ["PATH"])
target=root/"Validation"
lib=target/"host410.dll"
subprocess.run([str(cc),"-shared","-O2","-std=c11","-ffp-contract=off","-fno-strict-aliasing","-fno-fast-math","-static-libgcc","engine.c",*map(str,(d/"model").glob("*.c")),"-o",str(lib)],cwd=d,env=env,check=True)
dll=c.CDLL(str(lib))
for mode in range(4):
    dll.reset410(mode)
    point=(c.c_double*12)()
    p=(c.c_double*72)()
    sums=[0.]*4
    with (target/f"host{mode}.csv").open('w',newline='') as f:
        w=csv.writer(f)
        for n in range(1000):
            assert dll.step410(n,point,p)==0
            w.writerow([n,*p])
            if n==120:print(mode,12,[math.sqrt((sums[k]+p[18*k+13]**2)/120001) for k in range(4)],flush=True)
            for k in range(4):
                sums[k]+=p[18*k+10]
                for j in range(3):
                    point[k*3+j]+=.1*p[k*18+j]
                    assert abs(point[k*3+j]-p[k*18+j+3])<1e-7
        print(mode,100,[math.sqrt((sums[k]+p[18*k+16]**2)/1000001) for k in range(4)],flush=True)