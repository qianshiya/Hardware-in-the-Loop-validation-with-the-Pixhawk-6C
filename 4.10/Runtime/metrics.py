"""Independent bench verification using the original scoring method. Python standard library only."""
from pathlib import Path
import math,csv,json,hashlib,sys
ROOT=Path(__file__).resolve().parents[1]
CASES=['circle','circle50','circleNoise','circleNoise50']
NAMES=['Nominal clean','50% perturbation, clean','Nominal noisy','50% perturbation, noisy']
CTRL=['FSMC-SCFO','PID','ADRC','SMC']
KEYS=['peak','RMSE','MAE','SteadyMAE','ISE','IAE','RMSE_integral']
def read(file):
    with file.open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
def write(file,rows):
    if not rows:raise ValueError('Empty recording.')
    with file.open('w',encoding='utf-8-sig',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]))
        w.writeheader();w.writerows(rows)
def sha(file):
    return hashlib.sha256(file.read_bytes()).hexdigest()
def require(test,text):
    if not test:raise ValueError(text)
def check(folder,partial=False):
    mode=CASES.index(folder.name)
    trace=folder/'trace.csv'
    rows=read(trace)
    if not partial:
        info=json.loads((folder/'result.json').read_text(encoding='utf8'))
        require(info['complete'] and info['mode']==mode and info['case']==folder.name and info['firmware']=='paper410 v1' and info['board'].startswith('COM'),'Incorrect case or board identifier.')
        require(len(rows)==4000 and info['frames']==1000 and info['observations_per_controller']==1000001,'Incomplete recording.')
        require(info['trace_sha256']==sha(trace) and info['plant_sha256']==sha(ROOT/'Runtime/Paper410BenchPlant.dll'),'File hash mismatch.')
    states=[[0.,0.,0.] for k in CTRL]; gap=0.; local=[[] for _ in CTRL]
    for i,row in enumerate(rows):
        k=i%4;n=i//4
        require(row['control']==CTRL[k],'Invalid controller order.')
        a={key:float(v) for key,v in row.items() if key!='control'}
        require(all(map(math.isfinite,a.values())),'Nonfinite value.')
        require(a['mode']==mode and a['seq']==n and abs(a['time_s']-(n+1)*.1)<1e-9 and a['board_us']>0,'Invalid timestamp or sequence number.')
        ref=(math.sin(.04*n),math.cos(.04*n),.01*n)
        require(abs(math.dist(states[k],ref)**2-a['first_true2'])<1e-8,'Initial position does not match the reference.')
        if mode<2:
            require(abs(a['sum_true2']-a['sum2'])<1e-7,'The two noise-free error columns differ.')
        require(a['sum1']>=0 and a['maximum']>=a['first']>=0 and a['sum2']+1e-7>=a['sum1']**2/1000,'Invalid segment statistics.')
        for j,s in enumerate('xyz'):
            states[k][j]+=.1*a['v'+s]
            gap=max(gap,abs(a['p'+s]-a[s]))
            require(abs(states[k][j]-a[s])<1e-8 and gap<1e-7,'Invalid position integration.')
        if n==999:
            require(abs(math.dist(states[k],(math.sin(40),math.cos(40),10))**2-a['final_true2'])<1e-8,'Endpoint mismatch at 100 s.')
        local[k].append(a)
    return local,gap
def metrics(series,T):
    # Left endpoint included, excludingEndpoint. 12 sEndpointtakeFrame 121 first sample of segment, 100 sEndpointsave separately. 
    m=T*10
    a=series[:m]
    end=series[m]['first'] if T==12 else a[-1]['final']
    truth_end=series[m]['first_true2'] if T==12 else a[-1]['final_true2']
    def total(key):return math.fsum(row[key] for row in a)
    count=T*10000+1
    s1=total('sum1')+end;s2=total('sum2')+end**2
    # Author script uses round(N*0.1) points, omit last10%first left endpoint, append final sample. 
    last=a[-m//10:]
    steady=(math.fsum(x['sum1'] for x in last)-last[0]['first']+end)/(T*1000)
    ise=.0001*(s2-.5*(a[0]['first']**2+end**2))
    iae=.0001*(s1-.5*(a[0]['first']+end))
    return dict(peak=max(end,max(x['maximum'] for x in a)),RMSE=math.sqrt(s2/count),MAE=s1/count,SteadyMAE=steady,
                ISE=ise,IAE=iae,RMSE_integral=math.sqrt(ise/T),MAE_integral=iae/T,
                model_RMSE=math.sqrt((total('sum_true2')+truth_end)/count))
def main(record):
    paper={(int(r['mode']),int(r['controller'])):r for r in read(ROOT/'Author_Data/paper.csv')}
    archive={(int(r['mode']),int(r['controller']),int(r['seconds'])):r for r in read(ROOT/'Author_Data/archive.csv')}
    out=[];details=[];log=[]
    for mode,c in enumerate(CASES):
        folder=record/c
        if not folder.is_dir():continue
        series,gap=check(folder)
        info=json.loads((folder/'result.json').read_text(encoding='utf8'))
        log.append(dict(condition=c,board=info['board'],frames=info['frames'],points_per_controller=info['observations_per_controller'],retries=info['retries'],boardcomputes=info['board_seconds'],totalelapseds=info['wall_s'],max_axis_integration_error_m=gap,OriginalSHA256=info['trace_sha256']))
        for k,ctrl in enumerate(CTRL):
            for T in (12,100):
                v=metrics(series[k],T)
                p=paper[mode,k] if T==12 else {}
                ar=archive[mode,k,T]
                ident=dict(condition=NAMES[mode],case_id=c,controller=ctrl,s=T,points=T*10000+1)
                out.append(dict(**ident,paper_table=p.get('table_number',''),paper_RMSE_m=p.get('RMSE',''),author_archive_RMSE_m=ar['RMSE'],measuredRMSE_m=v['RMSE'],
                                bench_minus_table_mm=(v['RMSE']-float(p['RMSE']))*1000 if p else '',bench_minus_archive_mm=(v['RMSE']-float(ar['RMSE']))*1000,**v))
                for key in KEYS:
                    printed=p.get(key,'')
                    details.append(dict(**ident,metric=key,paper_value=printed,author_archive=ar[key],bench_measured=v[key],bench_minus_paper=v[key]-float(printed) if printed else '',bench_minus_archive=v[key]-float(ar[key])))
        print(c,'Validation passed')
    write(record/'Two_windows.csv',out)
    write(record/'Metric_comparison.csv',details)
    write(record/'Integrity.csv',log)
    print('passed',len(log),'group',len(out)//2,'trajectories',len(out),'Group_statistics')
if __name__=='__main__':
    main(Path(sys.argv[1]) if len(sys.argv)>1 else sorted((ROOT/'measured').glob('20*'))[-1])