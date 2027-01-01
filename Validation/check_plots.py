from pathlib import Path
import pymupdf as pdf
from PIL import Image
f=Path(__file__).resolve().parents[1];d=pdf.open(f/'Pixhawk6C_HIL_User_Guide.pdf')
print(len(d),'pages')
for start in range(0,len(d),4):
 thumb=Image.new('RGB',(842,1186),'#c4d3db')
 for j in range(start,min(start+4,len(d))):
  p=d[j];pm=p.get_pixmap(matrix=pdf.Matrix(1.2,1.2));im=Image.frombytes('RGB',(pm.width,pm.height),pm.samples)
  im.save(f/'Validation'/f'Manual_Page_{j+1}.png')
  im.thumbnail((417,589))
  thumb.paste(im,(((j-start)%2)*421,((j-start)//2)*593))
  t=[b for b in p.get_text('blocks') if 46<b[1]<790]
  print(j+1,round(max((b[3] for b in t),default=0)),t[0][4][:24].strip() if t else 'empty')
 thumb.save(f/'Validation'/f'Manual_Overview_{start//4}.png')