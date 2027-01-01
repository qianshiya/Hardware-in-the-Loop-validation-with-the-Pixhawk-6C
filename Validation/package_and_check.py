from pathlib import Path
import hashlib,shutil,subprocess,zipfile,os,sys,json
f=Path(__file__).resolve().parents[1]
kit=f/'Portable'
out=f/'Portable.zip'
def sha(file):return hashlib.sha256(file.read_bytes()).hexdigest()
for file in f.glob('Pixhawk6C_HIL_User_Guide.*'):shutil.copy2(file,kit/file.name)
files=sorted(x for x in kit.rglob('*') if x.is_file() and x.name!='SHA256SUMS.txt' and not set(('__pycache__','Local_Packages','Logs','New_Runs')).intersection(x.relative_to(kit).parts))
for a in files:
 assert a.suffix.lower() not in ('.px4','.bin','.pyc')
 if a.suffix=='.py':compile(a.read_text(encoding='utf8'),str(a),'exec')
manifest=kit/'SHA256SUMS.txt'
manifest.write_text(''.join(sha(a)+'  '+a.relative_to(kit).as_posix()+'\n' for a in files),encoding='utf8')
with zipfile.ZipFile(out,'w',zipfile.ZIP_DEFLATED,compresslevel=6) as z:
 for a in files+[manifest]:z.write(a,a.relative_to(kit).as_posix())
tmp=Path('D:/Study/skills/RflySim-final')/('Portability path with spaces '+sha(out)[:8])
tmp.mkdir(exist_ok=True,parents=True)
with zipfile.ZipFile(out) as z:
 assert not z.testzip()
 assert len(set(z.namelist()))==len(files)+1
 z.extractall(tmp)
env=dict(os.environ,RFROOT=os.environ['PSP_PATH'],PAPER_AUTOCHECK='1',PYTHONIOENCODING='utf-8')
python=Path(env['RFROOT'])/'Python38/python.exe'
with (f/'Run_Logs/Portability.log').open('w',encoding='utf8') as logfile:
 for cmd in [[str(python),'-B','-X','utf8','Core/verify_env.py'],[str(python),'-B','-X','utf8','Core/preview.py','test','Bundled_Runs']]:
  subprocess.run(cmd,cwd=tmp,env=env,check=True,stdout=logfile,stderr=subprocess.STDOUT)
 assert max(len(str(x)) for x in tmp.rglob('*'))<250
 print('Archive extraction and verification passed.',len(files),file=logfile)
(f/'Portable.zip.sha256').write_text(sha(out)+'  '+out.name+'\n',encoding='utf8')
print(sha(out),len(files),out.stat().st_size,tmp)
