"""Check the installation, software versions and hashes without opening a serial port."""
from pathlib import Path
import os,sys,hashlib,ctypes,struct
p=Path(__file__).resolve().parent;r=p.parent
print(sys.version);print('toolchain',os.environ['RFROOT'])
if struct.calcsize('P')!=8:raise RuntimeError('required x64')
for lib in ['StudyView49.dll','StudyView410.dll']:
 x=ctypes.CDLL(str(p/lib));print(lib,'loaded')
if (r/'SHA256SUMS.txt').exists():
 ls=(r/'SHA256SUMS.txt').read_text(encoding='utf8').splitlines()
 for line in ls:
  h,n=line.split('  ',1)
  dest=(r/n).resolve()
  if not dest.is_relative_to(r) or not dest.is_file() or hashlib.sha256(dest.read_bytes()).hexdigest()!=h:raise RuntimeError('Missing or modified file '+n)
 print('installation files verified',len(ls))
import tkinter
try:
 import serial
 from pymavlink import mavutil
 print('PySerial',serial.__version__,'MAVLink',mavutil.__file__)
except ImportError:
 print('Missing bench packages. Replay is available. For CPython 3.12 x64 run InstallOffline.cmd. ')
 raise
print('Environment check complete. No board was accessed. ')