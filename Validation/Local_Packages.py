"""Repack the locally installed pure Python RflySim package after verifying RECORD. Retain licenses."""
from pathlib import Path
import os,base64,csv,hashlib,zipfile,io,shutil
p=Path(os.environ['PSP_PATH'])/'Python38/Lib/site-packages'
d=Path('D:/Study/skills/RflySim-final/cp312-windows-x64')
t=Path(__file__).resolve().parents[1]/'Portable/Offline_Packages'
wheel=d/'pymavlink-2.4.47-py3-none-any.whl'
record='pymavlink-2.4.47.dist-info/RECORD'
s=io.StringIO();writer=csv.writer(s)
with zipfile.ZipFile(wheel,'w',zipfile.ZIP_DEFLATED) as z:
 for file,h,n in csv.reader((p/record).open(encoding='utf8')):
  if not file.startswith(('pymavlink/','pymavlink-2.4.47.dist-info/')) or file.endswith(('.pyc','/RECORD','/INSTALLER','/REQUESTED')):continue
  data=(p/file).read_bytes()
  assert 'sha256='+base64.urlsafe_b64encode(hashlib.sha256(data).digest()).rstrip(b'=').decode()==h and int(n)==len(data),file
  z.writestr(file,data);writer.writerow([file,h,n])
 writer.writerow([record,'','']);z.writestr(record,s.getvalue())
 print('repacked file count',len(z.namelist()))
shutil.copy2(wheel,t/wheel.name)
with (t/'requirements.txt').open('w',encoding='ascii') as f:
 for wh in sorted(t.glob('*.whl')):
  n,v=wh.name.split('-')[:2];print(n+'=='+v+' --hash=sha256:'+hashlib.sha256(wh.read_bytes()).hexdigest(),file=f)
(t/'Source.txt').write_text('Offline packages for Windows x64 and CPython 3.12 only. The PyPI packages have SHA-256 checks. The local pymavlink 2.4.47 repack was checked against RECORD and includes licenses. It is unofficial.',encoding='utf8')