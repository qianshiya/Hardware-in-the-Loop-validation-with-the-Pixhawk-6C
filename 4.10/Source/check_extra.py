"""Check Tables 5-7, 12 and 13 and the ablation. Compute scores at full resolution before downsampling plots."""
import sys,math
from pathlib import Path
import numpy as np
from scipy.io import loadmat
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'Runtime'))
from metrics import write,read,CTRL,CASES,KEYS,NAMES
from plots import plt,BLUE,ORANGE,INK,save
from reference import reference
d=root/'Supplement'
def mat(p,*items):return loadmat(p,variable_names=list(items) if items else None)
def rms(x):return float(np.sqrt(np.mean(x*x)))
def chart(title,subtitle,shape=(2,2),size=(12,6.5)):
    f,ax=plt.subplots(*shape,figsize=size,squeeze=False)
    f.subplots_adjust(left=.076,right=.97,bottom=.09,top=.795,hspace=.55,wspace=.21)
    f.text(.04,.925,title,fontsize=18,weight='bold');f.text(.04,.855,subtitle,fontsize=11)
    for a in ax.flat:a.grid(alpha=.22)
    return f,ax
def two(a,t,v,q,one='author_record',two='Simulink'):
    a.plot(t,v,c=BLUE,lw=2,label=one)
    a.plot(t,q,c=ORANGE,lw=1.3,ls='--',marker='o',ms=3,mfc='white',markevery=max(1,len(t)//16),label=two)
    a.legend(frameon=False,ncol=2,fontsize=8)
def methods():
    result=[]
    a=mat(d/'DPD.mat');b=mat(d/'levant_pro_test_8.mat')['e']
    table=np.array([[2.9656e-4,2.1172e-5,7.3599e-6,4.0728e-6],[1.,3.7034e-2,1.7082e-3,4.1175e-6],[3.0297e-5,4.4783e-6,4.2980e-6,4.0856e-6]])
    def dpd(v):
        v=abs(v)
        return [max(v),rms(v),np.mean(v),np.mean(v[-int(len(v)*.1+.5):])]
    for i in range(3):
        for j,(o,v) in enumerate(zip(dpd(a['e'][:,i]),dpd(b[:,i+1]))):
            result.append(dict(test='DPD_'+('XYZ'[i]),metric=['MaxAbs','RMSE','MAE','SteadyMAE'][j],paper=table[i,j],archive=o,current=v,delta=v-table[i,j]))
    f,axs=chart('DPD reconstruction   /   0 to 3 s','Both runs use variable steps. Compute each on its original time grid.')
    for ax,(j,u,v) in zip(axs.flat,[(0,0,3),(2,0,3),(1,0,1),(1,1,3)]):
        ax.plot(a['t'][:,0],a['e'][:,j],color=BLUE,lw=2,label='author')
        ax.plot(b[:,0],b[:,j+1],color=ORANGE,ls='--',lw=1.1,label='rerun')
        ax.set_xlim(u,v)
        if u:
            zv=np.r_[b[b[:,0]>=u,j+1],a['e'][a['t'][:,0]>=u,j]]
            margin=max(1e-10,.1*np.ptp(zv))
            ax.set_ylim(zv.min()-margin,zv.max()+margin)
        ax.set(xlabel='s',ylabel='XYZ'[j]+' error (m)');ax.legend(frameon=False,ncol=2,fontsize=9)
    save(f,d/'DPD.png')
    a=mat(d/'Ablation_Study_8.mat')
    f,axs=chart('Fractional sliding surface / 10 s','Compare both error outputs directly. Last plot shows the 3D error norm. ')
    abl=[]
    for j,tag in enumerate(['Omega_error','Omega_error_noF']):
        v=a[tag];t=v[:,0];e=v[:,1:4];q=np.linalg.norm(e,axis=1)
        arc=np.column_stack([mat(d/f'noF_{ax}.mat')['line'+str(2-j)][:,1] for ax in 'xyz'])
        label=['Fractional','Without_fractional'][j]
        for i,(name,truth,row) in enumerate([('RMSE',[.0143,.3575],lambda x:rms(np.linalg.norm(x,axis=1))),('IAEscript',[.1633,5.4066],lambda x:abs(x).sum()*np.diff(t).mean())]):
            result.append(dict(test=label,metric=name,paper=truth[j],archive=row(arc),current=row(e),delta=row(e)-truth[j]))
        abl.append(dict(branch=label,points=len(t),min_step_s=np.diff(t).min(),max_step_s=np.diff(t).max(),scriptIAE=abs(e).sum()*np.diff(t).mean(),axis_absolute_integral=np.trapz(abs(e).sum(axis=1),t),norm_integral=np.trapz(q,t),norm_integralRMSE=np.sqrt(np.trapz(q*q,t)/10),archive_shape_match=len(arc)==len(e),max_sample_delta=np.max(abs(arc-e))))
        for ix,ax in enumerate(axs.flat):
            ax.plot(t,e[:,ix] if ix<3 else q,c=[BLUE,ORANGE][j],ls=['-','--'][j],lw=1.4,label=label)
            ax.set(xlabel='s',ylabel=['X','Y','Z','3D'][ix]+' error (m)')
            if j:ax.legend(frameon=False,fontsize=9)
    save(f,d/'ablation.png');write(d/'Variable_step_ablation.csv',abl)
    archive=mat(d/'mu.mat')
    vals=[[.010805,.17207,.0031117,.677525],[.012918,.20959,.004096,.977604],[.017275,.28126,.0060218,1.829594],[.030557,.54592,.012977,5.187840]]
    f,axes=chart('Order sensitivity / 0 to 10 s','Each plot uses one common order. Blue, orange dashes and black dots show the x, y and z errors.')
    murows=[]
    for i,mu in enumerate([8,6,4,2]):
        a=archive[f'Omega_error_0_{mu}'];b=mat(d/f'author_circle_{mu}.mat','Omega_error')['Omega_error']
        def calc(v):
            e=v[:,1:4];return [*[rms(x) for x in e.T],np.trapz(np.sum(abs(e),axis=1),v[:,0])]
        assert np.allclose(a[:,0],b[:len(a),0])
        for j,(x,y) in enumerate(zip(calc(a),calc(b[:len(a)]))):
            result.append(dict(test='μ='+str(mu/10),metric=['X_RMSE','Y_RMSE','Z_RMSE','totalIAE'][j],paper=vals[i][j],archive=x,current=y,delta=y-vals[i][j]))
        for v in (b[:len(a)],b):
            murows.append(dict(common_order=mu/10,s=v[-1,0],samples=len(v),**dict(zip(['X_RMSE','Y_RMSE','Z_RMSE','totalIAE'],calc(v)))))
        ax=axes.flat[i]
        for j in range(3):ax.plot(b[:len(a):10,0],b[:len(a):10,j+1],lw=1.3,ls=['-','--',':'][j],color=[BLUE,ORANGE,INK][j],label='XYZ'[j])
        ax.set(xlabel='s',ylabel='error (m)',title=f'μ = {mu/10}');ax.legend(frameon=False,ncol=3)
    write(d/'Order_windows.csv',murows);save(f,d/'order.png')
    write(d/'Test_vs_paper.csv',result)
def bode():
    f,axes=chart('Fractional operator and finite bandwidth approximation','From the model mask and FOMCON oustafod. Band 0.001 to 1000 rad/s, N = 5.')
    w=np.logspace(-4,4,801);s=1j*w;data=[]
    for i,r in enumerate([.8,-.2]):
        k=np.arange(-5,6);b=.001;h=1000
        z=b*(h/b)**((k+5+.5*(1-r))/11)
        p=b*(h/b)**((k+5+.5*(1+r))/11)
        fit=h**r*np.prod((s[:,None]+z)/(s[:,None]+p),axis=1);ideal=s**r
        db=lambda a:20*np.log10(abs(a));phase=lambda a:np.angle(a,deg=True)
        for j,fn in enumerate([db,phase]):
            ax=axes[j,i];two(ax,w,fn(ideal),fn(fit),'ideal','approximation')
            ax.set_xscale('log');ax.set(ylabel=['magnitude (dB)','phase (°)'][j],xlabel='angular_frequency (rad/s)',title=f'operator_order {r}')
        for j in range(len(w)):data.append(dict(order=r,angular_frequency=w[j],ideal_magnitude_dB=db(ideal[j]),approx_magnitude_dB=db(fit[j]),ideal_phase_deg=phase(ideal[j]),approx_phase_deg=phase(fit[j])))
    save(f,d/'Frequency_response.png');write(d/'Frequency_response.csv',data)
    a=mat(root/'Validation/source_circle_with_noise.mat')['noise']
    b=mat(root/'Validation/source_circle_0_5_with_noise.mat')['noise']
    assert np.array_equal(a,b)
    f,axes=chart('Shared noise in the two noisy circular tests','Author data sampled every 0.05 s for display. No observations were fed to the board.',(1,1),(12,4))
    ax=axes[0,0];q=a[a[:,0]<=10];ax.plot(q[:,0],q[:,1],c=BLUE,lw=1.1);ax.set(xlabel='s',ylabel='noise_value')
    save(f,d/'Shared_noise.png')
    write(d/'Shared_noise.csv',[dict(time_s=t,author_nominal=x,author_perturbed=y) for (t,x),(_,y) in zip(a,b)])
if __name__=='__main__':bode();methods()