from pathlib import Path
import urllib.request,hashlib,json,shutil
d=Path('D:/Study/skills/RflySim-final/cp312-windows-x64');d.mkdir(exist_ok=True,parents=True)
kit=Path(__file__).resolve().parents[1]/'Portable/Offline_Packages'
kit.mkdir(exist_ok=True)
ls=[]
for n,v in [('pyserial','3.5'),('future','1.0.0'),('lxml','5.4.0'),('pymavlink','2.4.47')]:
 with urllib.request.urlopen('https://pypi.org/pypi/'+n+'/'+v+'/json',timeout=20) as resp:j=json.load(resp)
 matches=[x for x in j['urls'] if x['filename'].lower().endswith(('cp312-cp312-win_amd64.whl','py3-none-any.whl')) and not x['yanked']]
 if len(matches)!=1:
  print(n,'no unique wheel',len(matches));continue
 entry=matches[0];url=entry['url']
 assert url.startswith('https://files.pythonhosted.org/') and '/' not in entry['filename']
 wd=d/entry['filename']
 if not wd.exists():
  with urllib.request.urlopen(url,timeout=40) as req:raw=req.read()
  assert hashlib.sha256(raw).hexdigest()==entry['digests']['sha256']
  wd.write_bytes(raw)
 assert hashlib.sha256(wd.read_bytes()).hexdigest()==entry['digests']['sha256']
 shutil.copy2(wd,kit/wd.name)
 ls.append(n+'=='+v+' --hash=sha256:'+entry['digests']['sha256'])
 print(wd.name,entry['size'])
if len(ls)==4:(kit/'requirements.txt').write_text('\n'.join(ls)+'\n',encoding='ascii')