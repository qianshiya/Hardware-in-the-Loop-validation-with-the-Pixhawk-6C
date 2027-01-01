"""Rebuild the 64-bit Windows plant DLL. The first argument is the path to MinGW-w64 gcc.exe."""
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
src=Path(__file__).resolve().parent
cc=Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory() as name:
    temp=Path(name)
    shutil.copyfile(src/"plant410.c",temp/"plant410.c")
    subprocess.run([str(cc),"-std=c11","-O2","-shared","-static-libgcc","plant410.c","-o","Paper410BenchPlant.dll"],
                   cwd=temp,env=dict(os.environ,PATH=str(cc.parent)+os.pathsep+os.environ["PATH"]),check=True)
    shutil.copyfile(temp/"Paper410BenchPlant.dll",src.parent/"Runtime/Paper410BenchPlant.dll")
