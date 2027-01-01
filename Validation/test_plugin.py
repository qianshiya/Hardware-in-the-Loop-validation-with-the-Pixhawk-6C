from pathlib import Path
import ctypes as c,time,os,mmap,struct,uuid,math,json,csv
base=Path(__file__).resolve().parents[1]/'Portable'
for tag,dt,frames,buslen,n,ofs in [('49',.05,240,104,3,72),('410',.1,1000,248,12,144)]:
 dll=c.CDLL(str(base/'Core'/('StudyView'+tag+'.dll')))
 token='Local\\TEST'+uuid.uuid4().hex
 os.environ['PAPER'+tag+'_BUS']=token
 bus=mmap.mmap(-1,buslen,tagname=token)
 rows=list(csv.DictReader((base/'Previous_Runs'/tag/'circle/trace.csv').open()))
 vals=(c.c_double*60)()
 dll.DllReInitModel()
 mx=0
 for i in range(frames):
  group=rows[i*(n//3):(i+1)*(n//3)]
  speeds=[float(row['v'+axis+('_mean' if n==3 else '')]) for row in group for axis in 'xyz']
  struct.pack_into('<'+str(n+5)+'d',bus,8,*speeds,0.,0.,0.,9.81,0.)
  struct.pack_into('<i',bus,0,i+1)
  dll.Dllstep()
  assert struct.unpack_from('<i',bus,4)[0]==i+1
  pt=struct.unpack_from('<'+str(n+1)+'d',bus,ofs)
  assert abs(pt[-1]-(i+1)*dt)<1e-9
  mx=max(mx,max(abs(a-float(row[axis])) for a,(row,axis) in zip(pt,[(row,k) for row in group for k in 'xyz'])))
  if i==0:
   sample=[]
   for j in range(11):
    dll.DlloutVehileInfo60d(vals,60)
    sample.append(vals[6])
    time.sleep(.11 if n==12 else .022)
   assert all(x<=y for x,y in zip(sample,sample[1:])) and abs(sample[-1]-pt[0])<1e-9 and len(set(sample))>=7
   print(tag,'first frame interpolation (m)',sample)
 assert mx<1e-12
 print(tag,'frames',frames,'max feedback deviation (m)',mx)
 dll.DllDestroyModel();bus.close()