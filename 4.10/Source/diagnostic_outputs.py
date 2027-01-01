"""Archive and half-step diagnostics. Preserve parameters, Do not truncate divergent runs. """
import sys
from pathlib import Path
import numpy as np
from scipy.io import loadmat
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'Runtime'))
from metrics import write,CTRL,CASES,NAMES,read
from reference import reference
from plots import plt,BLUE,ORANGE,INK,save
from check_extra import chart
d=root/'Supplement'
def check_inputs():
    rows=[]
    for i,tag in enumerate(['circle','circle_0_5','circle_with_noise','circle_0_5_with_noise','sin','sin_with_noise']):
        raw=loadmat(root/'Validation'/f'source_{tag}.mat')
        cur=loadmat(d/((CASES+['sin','sin_noise'])[i]+'.mat'),variable_names=['U','U_PID','U_ADRC','U_SMC'])
        for k,s in enumerate(['','_PID','_ADRC','_SMC']):
            u=raw['u'+s][0,1]
            new=cur['U'+s][0,0]
            rows.append(dict(condition=tag,controller=CTRL[k],original_initial_N=u,native_initial_N=new,delta_N=new-u))
    write(root/'Validation/Initial_commands.csv',rows)
def half():
    rows=[]
    f,axes=chart('Noisy inspection / half-step test','Log-scale 3D error. Blue shows the original step and dashed orange the half step. All samples used.')
    for file,h in [('missionNoise',.0001),('missionHalf',.00005)]:
        a=loadmat(d/(file+'.mat'),variable_names=['t','Omega','Omega_PID','Omega_ADRC','Omega_SMC'])
        n=round(60/h)+1;t=a['t'][:n].ravel();assert len(t)==n and abs(t[-1]-60)<1e-9
        ref=reference(t,'inspection')
        for k,s in enumerate(['','_PID','_ADRC','_SMC']):
            x=a['Omega'+s][:n,:3];e=np.linalg.norm(x-ref,axis=1)
            def exceed(v):
                loc=np.flatnonzero(e>v)
                return float(t[loc[0]]) if loc.size else ''
            rows.append(dict(controller=CTRL[k],step=h,points=n,RMSE_m=np.sqrt(np.mean(e**2)),peak_m=e.max(),first_above10m_s=exceed(10),first_above100m_s=exceed(100),first_above1000m_s=exceed(1000)))
            ax=axes.flat[k];step=round(.005/h)
            ax.semilogy(t[::step],e[::step],c=BLUE if h==.0001 else ORANGE,ls='-' if h==.0001 else '--',lw=1.05,label=str(round(h*1e6))+' μs')
            ax.set(title=CTRL[k],xlabel='s',ylabel='error (m)')
            ax.legend(frameon=False,ncol=2)
    write(d/'Inspection_NoisyStep_check.csv',rows)
    save(f,d/'Inspection_NoisyStep_check.png')
if __name__=='__main__':half();check_inputs()