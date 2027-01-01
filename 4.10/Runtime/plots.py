"""Blue curves, dashed orange lines and open markers represent the current bench trace. No author data copied."""
from pathlib import Path
import math,sys
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.lines import Line2D
from metrics import ROOT,CTRL,CASES,NAMES,check,read,write,metrics,main as verify
plt.rcParams.update({'font.sans-serif':['Microsoft YaHei','SimHei','DejaVu Sans'],'axes.unicode_minus':False,'font.size':11,'axes.spines.top':False,'axes.spines.right':False,'axes.labelcolor':'#132F46','text.color':'#132F46'})
BLUE='#005589'; ORANGE='#AD4500'; INK='#172F42'
def ref(t):
    return np.column_stack((np.sin(.4*t),np.cos(.4*t),.1*t))
def legend(fig):
    fig.legend(handles=[Line2D([],[],c=BLUE,lw=2.0,label='reference_path'),Line2D([],[],ls='--',c=ORANGE,marker='o',mfc='white',ms=5,label='position_feedback')],loc='upper right',frameon=False,ncol=2,bbox_to_anchor=(.988,.99))
def save(fig,f):
    fig.savefig(f,dpi=165)
    plt.close(fig)
def case_plots(folder):
    series,_=check(folder)
    m=CASES.index(folder.name)
    d=folder/'Plots';d.mkdir(exist_ok=True)
    t=np.arange(1,1001)*.1;r=ref(t)
    fig=plt.figure(figsize=(12.5,7.3))
    fig.text(.035,.935,NAMES[m]+' / First 12 s and full run',fontsize=18,weight='bold')
    legend(fig)
    xyzs=[]; details=[]
    for k,rows in enumerate(series):
        xyz=np.array([[x[s] for s in 'xyz'] for x in rows])
        xyzs.append(xyz)
        for j,a in enumerate(rows):
            details.append(dict(controller=CTRL[k],instant_s=t[j],referenceX=r[j,0],referenceY=r[j,1],referenceZ=r[j,2],feedbackX=xyz[j,0],feedbackY=xyz[j,1],feedbackZ=xyz[j,2],endpoint_distance_3D_m=np.linalg.norm(xyz[j]-r[j]),segment_measuredRMSE_m=math.sqrt(a['sum2']/1000),segment_positionRMSE_m=math.sqrt(a['sum_true2']/1000),mean_thrust_command_N=a['thrust']))
        for j,T in enumerate([12,100]):
            ax=fig.add_axes([.006+k*.248,.48-.405*j,.234,.365],projection='3d')
            ax.set_proj_type('ortho');ax.view_init(23,-48)
            n=T*10;tt=np.linspace(0,T,2001)
            ax.plot(*ref(tt).T,c=BLUE,lw=1.9)
            ax.plot(*np.vstack(([0,0,0],xyz[:n])).T,c=ORANGE,lw=1.35,ls='--',marker='o',ms=3,mfc='white',markevery=n//12)
            ax.set(xticks=[-1,0,1],yticks=[-1,0,1],zticks=[0,.6,1.2] if T==12 else [0,5,10])
            ax.set_zlabel('Z (m)',fontsize=9,labelpad=-5);ax.tick_params(labelsize=8,pad=-1)
            ax.set_title(CTRL[k]+f'   |   {T} s',fontsize=12,y=.97,weight='bold')
    fig.text(.035,.025,'X and Y are in meters. Feedback sampled every 0.1 s from the model initial position. See individual panels for noise.',fontsize=11)
    save(fig,d/'01_Trajectory_3D.png')
    write(folder/'Per_frame.csv',details)
    fig2,ax2=plt.subplots(2,2,figsize=(12,6.4))
    fig2.subplots_adjust(top=.81,bottom=.105,hspace=.45,wspace=.22)
    fig2.text(.055,.92,NAMES[m]+'   /   Collective_thrust',fontsize=18,weight='bold')
    fig2.text(.055,.86,'Each point is a 0.1 s mean. The dashed line marks 12 s. Motor thrust was not measured.')
    for k,rows in enumerate(series):
        ax=ax2.flat[k]
        ax.plot(t,[x['thrust'] for x in rows],c=BLUE,lw=1.0);ax.axvline(12,c=ORANGE,ls='--')
        ax.set(xlim=(0,100),xlabel='Simulation time (s)',ylabel='Thrust command (N)',title=CTRL[k]);ax.grid(alpha=.24)
        f,axes=plt.subplots(2,2,figsize=(12,6.4))
        f.subplots_adjust(left=.075,right=.98,top=.79,bottom=.10,hspace=.45,wspace=.23)
        f.text(.045,.93,NAMES[m]+'   /   '+CTRL[k],fontsize=18,weight='bold')
        f.text(.045,.852,'observation RMSE     '+'      '.join(f"{T} s  {metrics(rows,T)['RMSE']:.6f} m" for T in [12,100]),fontsize=13)
        legend(f)
        for j,axis in enumerate(axes.flat):
            if j<3:
                axis.plot(t,r[:,j],c=BLUE,lw=2.4)
                axis.plot(t,xyzs[k][:,j],c=ORANGE,ls='--',lw=1.3,marker='o',mfc='white',ms=4,markevery=57)
                axis.set_ylabel('XYZ'[j]+' position (m)')
            else:
                axis.plot(t,[math.sqrt(q['sum2']/1000) for q in rows],lw=1.1,c=INK,label='observation' if m>=2 else 'position equals measurement')
                if m>=2:axis.plot(t,[math.sqrt(q['sum_true2']/1000) for q in rows],lw=1.2,c=ORANGE,ls='--',label='model_position')
                axis.legend(fontsize=9,frameon=False,ncol=2);axis.set_ylabel('Segment RMSE (m)')
            axis.axvline(12,color='#686868',ls=':',lw=1)
            axis.set(xlabel='Simulation time (s)',xlim=(0,100));axis.grid(alpha=.25)
        save(f,d/(f'0{k+2}_'+CTRL[k]+'.png'))
    save(fig2,d/'06_thrust_command.png')
def comparison(record):
    stats=read(record/'Two_windows.csv')
    for T in [12,100]:
        fig,axes=plt.subplots(2,2,figsize=(12.4,7.3))
        fig.subplots_adjust(top=.807,left=.105,right=.97,bottom=.09,wspace=.32,hspace=.5)
        fig.text(.035,.925,f'four controllersin {T} s3D measurement in RMSE',fontsize=18,weight='bold')
        fig.text(.035,.861,'Blue circles show the 6C. Orange squares show '+('Tables 8 to 11' if T==12 else 'recalculated author data. No 100 s values were reported in the tables')+'. Lower is better.')
        for m,c in enumerate(CASES):
            ax=axes.flat[m]
            q=[v for v in stats if v['case_id']==c and int(v['s'])==T]
            if not q:ax.set_visible(False);continue
            a=np.array([float(v['measuredRMSE_m']) for v in q])
            b=np.array([float(v['paper_RMSE_m'] if T==12 else v['author_archive_RMSE_m']) for v in q])
            hi=max(a.max(),b.max())
            for k in range(4):
                ax.plot([a[k],b[k]],[k,k],c=INK,lw=1.3)
                ax.scatter([b[k]],[k],c='white',edgecolors=ORANGE,marker='s',s=85,linewidths=1.9,zorder=3)
                ax.scatter([a[k]],[k],c=BLUE,s=20,zorder=4)
                ax.text(hi*1.08,k,f'{a[k]:.5f}  /  {b[k]:.5f}',va='center',fontsize=10)
            ax.set(xlim=(0,hi*1.67),ylim=(3.5,-.5),yticks=range(4),yticklabels=CTRL,xlabel='error (m)',title=NAMES[m]+'   ·   bench / comparison')
            ax.grid(axis='x',alpha=.22);ax.tick_params(axis='y',labelsize=10)
        save(fig,record/f'{T}sComparison.png')
def main(record):
    verify(record)
    for name in CASES:
        if (record/name).is_dir():case_plots(record/name)
    comparison(record)
    print('Plots and tables generated',record)
if __name__=='__main__':
    main(Path(sys.argv[1]) if len(sys.argv)>1 else sorted((ROOT/'measured').glob('20*'))[-1])