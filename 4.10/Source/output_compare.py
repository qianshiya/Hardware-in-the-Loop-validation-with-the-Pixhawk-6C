"""Compare bench, Simulink, host C and author records without shifting time."""
from pathlib import Path
import sys,html
import numpy as np
from scipy.io import loadmat
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'Runtime'))
from metrics import *
from plots import *
from check_extra import chart
def figures(folder):
    archive=['circle','circle_0_5','circle_with_noise','circle_0_5_with_noise']
    summary=[]
    for i,code in enumerate(CASES):
        path=folder/code
        if not (path/'result.json').is_file():continue
        rec,_=check(path)
        orig=loadmat(root/'Author_Data'/(archive[i]+'.mat'))
        sim=loadmat(root/'Supplement'/(code+'.mat')) if (root/'Supplement'/(code+'.mat')).exists() else None
        f,axes=chart(NAMES[i]+'   /   Observation error over time','Blue shows archived measurements and dashed orange shows 6C feedback. Compare errors at matching 0.1 s times.')
        h,axes2=chart(NAMES[i]+'   /   Paper_vs_model','Blue shows author data. Orange dashes show model positions before measurement noise.')
        if i>=2:
            g,aa=chart(NAMES[i]+'   /   Axis_residuals','Figure 9 comparison. Each row shows a different controller. Each panel shows three axes.')
        for k,s in enumerate(['','_PID','_ADRC','_SMC']):
            a=orig['Omega'+s][::2]
            t=a[:,0]
            assert len(t)==1001 and max(abs(t-.1*np.arange(1001)))<1e-8
            origerr=np.linalg.norm(a[:,1:4]-ref(t),axis=1)
            obs=np.r_[[r['first'] for r in rec[k]],rec[k][-1]['final']]
            model=np.array([[0,0,0]]+[[r[c] for c in 'xyz'] for r in rec[k]])
            ax=axes.flat[k]
            for j,(val,color,ls) in enumerate([(origerr,BLUE,'-'),(obs,ORANGE,'--')]):
                ax.plot(t,val,color=color,lw=1.4 if not j else 1,ls=ls)
            ax.axvline(12,c=INK,ls=':',lw=.8);ax.set(title=CTRL[k],ylabel='error_3D (m)',xlabel='s')
            ax=axes2.flat[k]
            ax.plot(t,a[:,3],color=BLUE,lw=1.3);ax.plot(t,model[:,2],color=ORANGE,ls='--',lw=1.3)
            ax.set(title=CTRL[k],ylabel='Z coordinate (m)',xlabel='s')
            if i>=2 and sim is not None:
                ts=sim['t'].ravel()[::100];e=sim['Omega'+s][::100,:3]-ref(ts)
                ax=aa.flat[k]
                for j in range(3):
                    ax.plot(ts,e[:,j],c=[BLUE,ORANGE,INK][j],ls=['-','--',':'][j],lw=.65,label='XYZ'[j])
                ax.set(title=CTRL[k],xlabel='s',ylabel='Measurement minus reference (m)');ax.legend(frameon=False,ncol=3)
            for T in [12,100]:
                n=T*10+1
                dist=abs(obs[:n]-origerr[:n])
                summary.append(dict(condition=code,controller=CTRL[k],s=T,time_points=n,distance_delta_RMS_m=np.sqrt(np.mean(dist**2)),distance_delta_max_m=dist.max(),time_of_max_delta_s=t[dist.argmax()]))
            write(path/('author_vs_board_'+CTRL[k]+'.csv'),[dict(s=tt,referenceX=rv[0],referenceY=rv[1],referenceZ=rv[2],author_measurementX=a[j,1],author_measurementY=a[j,2],author_measurementZ=a[j,3],boardModelX=model[j,0],boardModelY=model[j,1],boardModelZ=model[j,2],author_3D_error_m=origerr[j],boardmeasured_3D_error_m=obs[j]) for j,(tt,rv) in enumerate(zip(t,ref(t)))])
        save(f,path/'Plots/07_author_vs_boardmeasurement_error.png');save(h,path/'Plots/08_altitude.png')
        if i>=2 and sim is not None:save(g,path/'Plots/09_native_axes.png')
    write(root/'Validation/matched_endpoint_delta.csv',summary)
def index(folder):
    stats=read(folder/'Two_windows.csv');htmls=['''<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>4.10 four controllerscomparison</title>
<style>body{font:16px/1.65 "Arial",sans-serif;max-width:1100px;margin:32px auto;color:#142c43;padding:0 22px}a{color:#025086}nav a{display:inline-block;padding:8px 12px;border:1px solid #7895af;margin:4px}img{max-width:100%}th,td{padding:8px 10px;border-bottom:1px solid #c8d4df;text-align:right;white-space:nowrap}th{background:#173957;color:white}tr:nth-child(even){background:#f0f5f9}table{width:100%;border-collapse:collapse}section{overflow:auto}summary{font-weight:bold;cursor:pointer;padding:12px}details{border-bottom:1px solid #aac}h2{border-top:2px solid #254b70;padding-top:15px}</style><h1>4.10 Four circular climb bench tests</h1><p>All four controllers run together. Compare the first 12 s with the paper and the full 100 s with the author archive. Distances are in metres. </p>''']
    base=folder.relative_to(root).as_posix()
    htmls.append('<nav>'+''.join(f'<a href="#{c}">{n}</a>' for c,n in zip(CASES,NAMES))+f'<a href="{base}/Two_windows.csv">All results</a><a href="Pixhawk6C_4.10_SimulationPlots_and_checks.pdf">PDF Plots</a></nav>')
    htmls.append(f'<img src="{base}/12sComparison.png" alt="First 12 s vs paper"><img src="{base}/100sComparison.png" alt="Full 100 s vs archive">')
    for i,c in enumerate(CASES):
        if not (folder/c/'result.json').exists():continue
        htmls.append(f'<h2 id="{c}">{NAMES[i]} · '+['Figure 8a','Figure 8b','Figure 9 Top row','Figure 9 Bottom row'][i]+'</h2><section><table><tr><th>controller</th><th>s</th><th>Paper</th><th>archive</th><th>6C observation</th><th>model_position</th><th>6C minus_archive</th></tr>')
        for r in stats:
            if r['case_id']==c:
                htmls.append('<tr>'+''.join(f'<td>{x}</td>' for x in [r['controller'],r['s'],r['paper_RMSE_m'] or 'unreported',*[f"{float(r[k]):.6f}" for k in ['author_archive_RMSE_m','measuredRMSE_m','model_RMSE']],f"{float(r['bench_minus_archive_mm'])/1000:+.7f}"])+'</tr>')
        htmls.append(f'</table></section><p><a href="{base}/{c}/trace.csv">Raw_segments</a> <a href="{base}/{c}/Per_frame.csv">Coordinates_and_reference</a> <a href="{base}/{c}/result.json">Equipment andelapsed</a></p>')
        for pic in sorted((folder/c/'Plots').glob('*.png')):
            label=pic.stem[3:]
            htmls.append(f'<details {"open" if pic.name[:2] in ["01","07"] else ""}><summary>{label}</summary><img loading="lazy" src="{pic.relative_to(root).as_posix()}" alt="{label}"></details>')
        htmls.append('<a href="#">Back to top</a>')
    htmls.append('<h2>Supplementary host calculations</h2><p>Native Simulink and archive checks are separate from the board results above.</p>')
    for pic in sorted((root/'Supplement').glob('*.png')):
        htmls.append(f'<details><summary>{pic.stem}</summary><img loading="lazy" src="Supplement/{pic.name}" alt="{pic.stem}"></details>')
    (root/'00_Overview.html').write_text('\n'.join(htmls)+'</html>',encoding='utf8')
if __name__=='__main__':
    folder=root/'measured'/'20261214_182259_Combined'
    figures(folder);index(folder)
