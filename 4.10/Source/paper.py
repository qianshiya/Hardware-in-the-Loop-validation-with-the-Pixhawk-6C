"""Read the values and precision directly from the original Chinese TeX tables."""
import re,sys,hashlib
from pathlib import Path
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'Runtime'))
from metrics import write,CTRL,sha
parent=root.parent
d=parent/"3and4/Paper3_Revision/els-cas-templates"
src=d/"cas-dc-chinese.tex"
pdf=d/"cas-dc-chinese.pdf"
bank=parent/"4.6/04_Model_and_Source"
assert sha(pdf)==sha(bank/pdf.name)
text=src.read_text(encoding='utf8')
out=[]
for i,label in enumerate(['circle_performance','circle_performance_50unc','circle_performance_noise','circle_performance_noise_50unc','sin_performance','sin_performance_withnoise','inspection_main']):
    s=text.split(r'\label{'+('tab:' if i==6 else 'table:')+label+'}')[1].split(r'\bottomrule')[0]
    for j,name in enumerate(CTRL):
        line=next(v for v in s.splitlines() if v.startswith(name.replace('FSMC-SCFO','FSMC--SCFO')+' '))
        values=[x.strip().strip('$') for x in line.split('\\\\')[0].split('&')[1:]]
        if i<2:values.insert(0,'')
        if i==6:values=['',*values,'','','','']
        assert len(values)==6
        out.append(dict(mode=i,controller=j,table_number=[8,9,10,11,6,7,13][i],controller_name=name,**dict(zip(['peak','RMSE','MAE','SteadyMAE','ISE','IAE'],values))))
write(root/'Author_Data/paper.csv',out)
files=[pdf,src,bank/'init.m',bank/'author_circle.slx',bank/'author_circle_noise.slx',bank/'generated/R44circlenoise/R44circlenoise.c',*sorted((parent/'3and4/Paper3/PaperSimulationModel').glob('*.mat')),root/'Firmware/px4_6c_paper410.px4',root/'Runtime/Paper410BenchPlant.dll']
rows=[]
for f in files:
    h=hashlib.sha256()
    with f.open('rb') as fp:
        while chunk:=fp.read(1024**2):h.update(chunk)
    rows.append(dict(relative_path=str(f.relative_to(parent)),SHA256=h.hexdigest(),bytes=f.stat().st_size))
write(root/'Validation/mainSourcehash.csv',rows)