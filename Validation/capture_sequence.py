from pathlib import Path
import time,sys,subprocess
q=Path(__file__).resolve().parent
run=Path(sys.argv[1])
jobs={'49/circleNoise50':[9],'49/mission':[13,23,43],'49/missionNoise':[22],'410/circle':[7,45,96],'410/circleNoise50':[44,94]}
start=time.monotonic()
while jobs and time.monotonic()-start<6600:
 for code in list(jobs):
  a=run/code/'trace.csv'
  if not a.is_file():continue
  try:
   z=float(a.read_text().splitlines()[-1].split(',')[1])
  except (IndexError,ValueError,PermissionError):continue
  if z>=jobs[code][0]:
   fn=code.replace('/','_')+'_'+str(round(z,1))+'s'
   if z<jobs[code][0]+2.5:
    print(fn,flush=True)
    subprocess.run([sys.executable,'-B',str(q/'capture.py'),fn])
   jobs[code].pop(0)
   if not jobs[code]:del jobs[code]
 time.sleep(2)