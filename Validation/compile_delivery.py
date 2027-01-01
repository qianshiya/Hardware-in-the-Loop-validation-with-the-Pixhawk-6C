"""Select completed batches without splicing. The first attempt at case 06 produced no valid frames."""
from pathlib import Path
import sys,hashlib,json,csv,shutil,subprocess,os,math
f=Path(__file__).resolve().parents[1]; pack=f/'Portable';core=pack/'Core';sys.path.insert(0,str(core))
from preview import folder,CTRL,LABELS,prepare
import check49,check410
from process_results import main
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def read(p):
 with p.open(encoding='utf-8-sig',newline='') as fp:return list(csv.DictReader(fp))
def write(p,a):
 p.parent.mkdir(exist_ok=True,parents=True)
 with p.open('w',encoding='utf-8-sig',newline='') as fp:
  w=csv.DictWriter(fp,fieldnames=a[0].keys());w.writeheader();w.writerows(a)
def process():
 sources=[];differences=[];tests=[]
 for i in range(1,13):
  candidates=[]
  for root in sorted((f/'Bench_Batches').glob('20*')):
   d=folder(root,i)
   if (d/'result.json').exists() and json.loads((d/'result.json').read_text(encoding='utf8'))['complete']:candidates.append(d)
  if len(candidates)!=1:raise RuntimeError(str(i)+' complete records found: '+str(len(candidates)))
  d=candidates[0]
  if i<=8:check49.check(d)
  else:check410.check(d)
  new=folder(pack/'Bundled_Runs',i)
  new.mkdir(exist_ok=True,parents=True)
  for file in ['trace.csv','result.json']:
   if (new/file).exists() and digest(d/file)!=digest(new/file):raise RuntimeError('Refuse to overwrite unrelated data')
   shutil.copyfile(d/file,new/file)
   assert digest(d/file)==digest(new/file)
  a=read(new/'trace.csv');orig=folder(pack/'Previous_Runs',i)
  prev=read(orig/'trace.csv')
  assert len(a)==len(prev) and len(a)>0
  err=0
  for row,old in zip(a,prev):
   for name in row.keys():
    if name in ['compute_us','retries','board_us','wall_s']:continue
    if name=='control':assert row[name]==old[name];continue
    err=max(err,abs(float(row[name])-float(old[name])))
  pos=max(abs(float(row[k])-float(old[k])) for row,old in zip(a,prev) for k in 'xyz')
  sources.append(dict(case_id=i,name=LABELS[i-1],new_batch=d.parents[1].name,previous_version='4.9' if i<=8 else '4.10',old_batch='20261213_161103_366329' if i<=8 else '20261214_182259_Combined',new_trace_sha256=digest(d/'trace.csv'),previous_trace_sha256=digest(orig/'trace.csv')))
  differences.append(dict(case_id=i,name=LABELS[i-1],rows=len(a),max_position_delta_vs_previous_m=pos,identical_except_timing_and_retries=err==0))
  for k in range(1 if i<=8 else 4):
   for cut in [False,True] if i>8 else [False]:
    b=prepare(pack/'Bundled_Runs',i,k,cut=cut)
    chk=subprocess.run([str(core/'Replay.exe'),'--check'],input=b,capture_output=True,check=True)
    tests.append(dict(case_id=i,scene=LABELS[i-1],controller=CTRL[k],range='First12s' if cut else 'Full duration',checkpoint=chk.stdout.decode().strip()))
 assert len(tests)==40
 main(pack/'Bundled_Runs')
 out=pack/'Bundled_Runs/By_Duration'
 write(out/'Provenance.csv',sources);write(out/'Consistency.csv',differences);write(out/'Replay_Check.csv',tests)
 assert [len(read(out/(str(t)+'s')/'Summary.csv')) for t in [12,60,100]]==[22,2,16]
 assert len(read(out/'Integrity.csv'))==12
 print('12 complete cases. Compared with previous runs:',sum(x['identical_except_timing_and_retries'] for x in differences),'identical. Maximum per-axis difference:',max(x['max_position_delta_vs_previous_m'] for x in differences))
if __name__=='__main__':process()