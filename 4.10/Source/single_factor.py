"""Host-only perturbation diagnostic. Vary the outer derivative gains of two branches without changing bench runs."""
from pathlib import Path
import ctypes as ct,numpy as np,os,subprocess,shutil,tempfile,csv,math
from scipy.io import loadmat
root=Path(__file__).resolve().parents[1]
p=root/"Validation"
cc=Path(os.environ.get("CC","D:/Study/skills/tools/octave/octave-11.3.0-w64/mingw64/bin/gcc.exe"))
env=dict(os.environ,PATH=str(cc.parent)+os.pathsep+os.environ["PATH"])
ref=loadmat(p/"source_circle_0_5.mat")
src=root/"Source/paper410"
obs=math.sqrt(float(ref["U_PID"][0,0])**2-9.8**2)
d=(obs-3)/100
print("Inferred equivalentD",d)
assert abs(d-2)<1e-9
with tempfile.TemporaryDirectory() as td:
    work=Path(td)/'bench';shutil.copytree(src,work)
    path=work/'model/R44circlenoise.c'
    s=path.read_text(encoding='latin1')
    token=' = (0.3 * rtb_'
    assert s.count(token)==9
    s=s.replace(token,' = (diagnostic_D * rtb_',6)
    path.write_text('double diagnostic_D=0.3;\n'+s,encoding='latin1')
    dllpath=p/'diagnostic.dll'
    subprocess.run([str(cc),'-shared','-std=c11','-O2','-ffp-contract=off','-fno-fast-math','-fno-strict-aliasing','-static-libgcc','engine.c',*map(str,(work/'model').glob('*.c')),'-o',str(dllpath)],env=env,cwd=work,check=True)
    dll=ct.CDLL(str(dllpath));result=[]
    for mode,D in [(1,.3),(1,2),(0,2)]:
        dll.reset410(mode)
        ct.c_double.in_dll(dll,"diagnostic_D").value=D
        x=(ct.c_double*12)();buf=(ct.c_double*72)()
        records=[]
        for n in range(121):
            assert dll.step410(n,x,buf)==0
            y=np.array(buf).reshape(4,18);records.append(y)
            x[:]=(np.array(x)+.1*y[:,:3].ravel()).tolist()
        r=np.stack(records)
        for k,name in enumerate(['','_PID','_ADRC','_SMC']):
            q=r[:120,k];orig=ref['Omega'+name][1000::1000]
            mx=np.max(np.linalg.norm(q[:,3:6]-orig,axis=1))
            rmse=math.sqrt((sum(q[:,10])+r[120,k,13]**2)/120001)
            result.append([.5*mode,D,name or 'FSMC-SCFO',rmse,mx])
            print(*result[-1])
with (p/'Single_factor.csv').open('w',encoding='utf-8-sig',newline='') as fp:
    w=csv.writer(fp);w.writerow(['project_perturbation','PIDandSMCOuterLoopD','branch','Host12sRMSE_m','versus perturbed archive120max_endpoint_distance_m']);w.writerows(result)