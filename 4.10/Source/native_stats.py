"""Independent check of the latest native Simulink outputs."""
from pathlib import Path
import sys,math,csv
import numpy as np
from scipy.io import loadmat
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'Runtime'))
from metrics import *
from plots import plt,BLUE,ORANGE,INK,save
from reference import reference
from check_extra import chart
d=root/'Supplement'
tags=CASES+['sin','sin_noise','mission','missionNoise']
titles=NAMES+['Sine_Clean','Sine_Noisy','Inspection_Clean','Inspection_Noisy']
def calc(e):
    n=len(e)
    t=(n-1)*.0001
    s=int(.1*n+.5)
    ise=np.trapz(e**2,dx=.0001)
    return dict(peak=e.max(),RMSE=np.sqrt(np.mean(e**2)),MAE=e.mean(),SteadyMAE=e[-s:].mean(),
        ISE=ise,IAE=np.trapz(e,dx=.0001),RMSE_integral=math.sqrt(ise/t))
def process(data,folder):
    paper={(int(q['mode']),int(q['controller'])):q for q in read(root/'Author_Data/paper.csv')}
    arch={(int(q['mode']),int(q['controller']),int(q['seconds'])):q for q in read(root/'Author_Data/archive.csv')}
    for mode in data:
        tag=tags[mode];title=titles[mode]
        values=loadmat(d/(tag+'.mat'))
        t=values['t'].ravel();typ='circle' if mode<4 else 'sin' if mode<6 else 'inspection'
        assert np.max(abs(t-np.arange(len(t))*.0001))<1e-8
        ref=reference(t,typ)
        if mode>=6:
            raw=loadmat(root.parent/'4.6/04_Model_and_Source/archive_extract'/('inspection_profile'+('_with_noisy' if mode==7 else '')+'.mat'))
        if mode>=4:
            f,axes=chart(title+' / 3D measurement error for four controllers','Simulink rerun. RMSE per 0.05 s interval, excluding the standalone endpoint from this plot.')
            thrust,at=chart(title+' / Collective thrust commands for four controllers','Native output sampled at 0.01 s. Units in N.')
            paths=plt.figure(figsize=(12,7));paths.text(.04,.92,title+' / Reference and native Simulink trajectory',weight='bold',fontsize=17)
            paths.text(.04,.86,'Solid blue reference and dashed orange observations. Inspection shows the first 60 s.')
            pts=[]
        for k,s in enumerate(['','_PID','_ADRC','_SMC']):
            pos=values['Omega'+s][:,:3];u=values['U'+s][:,0]
            e=np.linalg.norm(pos-ref,axis=1)
            if mode>=6:
                ix=([4,3,2,1] if mode==6 else [2,None,1,None])[k]
                if ix:
                    key='curve'+str(ix);assert len(raw[key])==len(t)
                    ae=np.linalg.norm(raw[key]-ref,axis=1)
            for T in ([12,100] if mode<4 else [12] if mode<6 else [60,70]):
                n=10000*T+1
                v=calc(e[:n]);ar=arch[mode,k,T] if mode<6 else (calc(ae[:n]) if ix else {})
                p=paper.get((mode,k),{}) if T in [12,60] else {}
                folder.append(dict(condition=title,case=tag,controller=CTRL[k],s=T,samples=n,paper_RMSE=p.get('RMSE',''),author_archive_RMSE=ar.get('RMSE',''),native_minus_archive_m=v['RMSE']-float(ar['RMSE']) if ar else '',native_minus_table_m=v['RMSE']-float(p['RMSE']) if p else '',**v))
            if mode>=4:
                z=np.sqrt(np.mean(e[:-1].reshape(-1,500)**2,axis=1));ax=axes.flat[k]
                ax.plot(t[500::500],z,c=BLUE,lw=1.1,label='current')
                if mode>=6:
                    if ix:ax.plot(t[500::500],np.sqrt(np.mean(ae[:-1].reshape(-1,500)**2,axis=1)),c=ORANGE,lw=1,ls='--',label='author')
                    ax.axvline(60,c=INK,ls=':')
                else:
                    arr=loadmat(root.parent/'4.6/04_Model_and_Source/archive_extract'/('sin'+('_with_noise' if mode==5 else '')+'.mat'),variable_names=['Omega'+s])['Omega'+s][:,1:4]
                    q=np.linalg.norm(arr-ref,axis=1)
                    ax.plot(t[500::500],np.sqrt(np.mean(q[:-1].reshape(-1,500)**2,axis=1)),c=ORANGE,lw=1,ls='--',label='author')
                ax.set(title=CTRL[k],xlabel='s',ylabel='Segment RMSE (m)')
                if mode==7 and k in (1,3):ax.set_yscale("log");ax.legend(frameon=False,fontsize=8)
                ax=at.flat[k];ax.plot(t[::100],u[::100],c=BLUE,lw=1);ax.set(title=CTRL[k],xlabel='s',ylabel='Thrust command (N)')
                sub=paths.add_axes([.03+.48*(k%2),.427-.395*(k//2),.43,.37],projection='3d')
                end=600001 if mode>=6 else 120001;take=slice(0,end,500)
                sub.plot(*ref[take].T,lw=2,c=BLUE);sub.plot(*pos[take].T,ls='--',lw=1,c=ORANGE,marker='o',mfc='white',ms=3,markevery=24)
                sub.set_title(CTRL[k]+("  ·  divergence" if mode==7 and k in (1,3) else ""),y=.94,fontsize=11)
                sub.set_box_aspect([2.0,1,1]);sub.tick_params(labelsize=8,pad=-2)
                for n in range(0,len(t),500):
                    pts.append(dict(controller=CTRL[k],s=t[n],referenceX=ref[n,0],referenceY=ref[n,1],referenceZ=ref[n,2],observationX=pos[n,0],observationY=pos[n,1],observationZ=pos[n,2],distance=e[n],thrust=u[n]))
        if mode>=4:
            save(f,d/(tag+'_error.png'));save(thrust,d/(tag+'_thrust.png'));save(paths,d/(tag+'_trajectory.png'))
            write(d/(tag+'_endpoint.csv'),pts)
        print('CheckCompleted',tag,flush=True)
if __name__=='__main__':
    allrows=[]
    process([i for i,tag in enumerate(tags) if (d/(tag+'.mat')).exists()],allrows)
    write(d/'native_fullcondition.csv',allrows)
