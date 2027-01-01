from pathlib import Path
import hashlib,shutil,json
f=Path(__file__).resolve().parents[1]; b=f.parent
a=b/'4.9_Paper_HIL';c=b/'4.10';p=f/'Portable'
def copy(s,d):
 d.parent.mkdir(parents=True,exist_ok=True)
 shutil.copy2(s,d)
 assert hashlib.sha256(s.read_bytes()).digest()==hashlib.sha256(d.read_bytes()).digest()
for r,tag,old in [(a,'49','20261213_161103_366329'),(c,'410','20261214_182259_Combined')]:
 for path in ['Runtime','Source','Firmware']:
  dest=f/'Version_Archive'/r.name/path
  shutil.copytree(r/path,dest,ignore=shutil.ignore_patterns('__pycache__','*.pyc'))
 for item in (r/'measured'/old).iterdir():
  if item.is_dir() and (item/'result.json').exists():
   info=json.loads((item/'result.json').read_text(encoding='utf8'))
   assert info['complete'] and info['trace_sha256']==hashlib.sha256((item/'trace.csv').read_bytes()).hexdigest()
   for file in ['result.json','trace.csv']:copy(item/file,p/'Previous_Runs'/tag/item.name/file)
 copy(r/'ReadMe.txt',f/'Version_Archive'/r.name/'ReadMe.txt')
 for fname in ['plant'+tag+'.c']:copy(r/'Source'/fname,f/'Build_Source'/fname)
for file in ['paper.csv','archive.csv']:copy(c/'Author_Data'/file,p/'Author_Data'/file)
for file in ['Flash.log','Readback.txt']:copy(c/'Validation'/file,f/'Version_Archive'/'4.10'/'History'/file)
copy(c/'Runtime/board.py',p/'Core/board.py')
for r,file,name in [(a,'run.py','b49.py'),(c,'bench.py','b410.py'),(a,'verify_bench.py','check49.py'),(c,'metrics.py','check410.py')]:
 s=(r/'Runtime'/file).read_text(encoding='utf8')
 s=s.replace('Paper49BenchPlant.dll','StudyView49.dll').replace('Paper410BenchPlant.dll','StudyView410.dll').replace('Runtime/StudyView','Core/StudyView')
 if name=='b410.py':
  j=s.index("                    if n==0 and status is not None")
  k=s.index("                    if status is not None or time.",j)
  s=s[:j]+s[k:]
  s=s.replace('for retry in range(4):','for retry in range(1):').replace('if retry==3:raise','raise')
  s=s[:s.index("            print('Read the same frame again")]+'''            raise
'''+s[s.index('def run(b,root'):]
 if name=='b49.py':s=s.replace('for attempt in range(3):','for attempt in range(1):').replace('if attempt==2:','if attempt==0:')
 if name.startswith('b'):
  s=s.split('def main():')[0]
 if name.startswith('check'):
  s=s.split('def main(')[0]
  s=s.replace('if not partial:', 'if not partial:')
 (p/'Core'/name).write_text(s,encoding='utf8')
for name in ['Bench_Batches','Screenshots','Run_Logs']: (f/name).mkdir(exist_ok=True)
print('Original retained. Historical records verified.',len(list((p/'Previous_Runs').rglob('result.json'))))