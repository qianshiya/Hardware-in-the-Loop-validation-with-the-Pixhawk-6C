from pathlib import Path
import sys,shutil,json
f=Path(__file__).resolve().parents[1]; p=f/'Portable'
sys.path.insert(0,str(p/'Core'))
import check49,check410,preview
from process_results import main
for i in range(1,13):
 for batch in (f/'Bench_Batches').glob('20*'):
  d=preview.folder(batch,i)
  if not (d/'result.json').exists():continue
  r=json.loads((d/'result.json').read_text(encoding='utf8'))
  if not r['complete']:continue
  if i<=8:
   z=check49.check(d);print(i,z['condition'],z['board_RMSE_m'],z['max_axis_integration_error_m'])
  else:
   z,gap=check410.check(d);print(i,d.name,len(z),gap)
  old=preview.folder(p/'Previous_Runs',i)
  assert len(check410.read(old/'trace.csv'))==len(check410.read(d/'trace.csv'))
  for k in (range(1) if i<=8 else range(4)):
   assert preview.prepare(batch,i,k)==preview.prepare(p/'Previous_Runs',i,k),(i,k)
print('Verified replay input is byte-identical to the previous recording.')