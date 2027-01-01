"""Capture only the CopterSim and RflySim3D windows, excluding the desktop."""
import ctypes as ct
from pathlib import Path
import sys
from PIL import Image,ImageStat
import win32gui as gui
import win32ui as ui
out=Path(__file__).resolve().parents[1]/"Screenshots"
ct.windll.user32.SetProcessDPIAware()
def capture(handle,_):
    title=gui.GetWindowText(handle)
    if not gui.IsWindowVisible(handle) or not title.startswith(("CopterSim Free","RflySim3D UE4")):
        return
    l,t,r,b=gui.GetWindowRect(handle)
    w,h=r-l,b-t
    if w<300 or h<200:
        return
    window=gui.GetWindowDC(handle)
    dc=ui.CreateDCFromHandle(window)
    memory=dc.CreateCompatibleDC()
    bitmap=ui.CreateBitmap()
    bitmap.CreateCompatibleBitmap(dc,w,h)
    memory.SelectObject(bitmap)
    try:
        ok=ct.windll.user32.PrintWindow(handle,memory.GetSafeHdc(),2)
        im=Image.frombuffer("RGB",(w,h),bitmap.GetBitmapBits(True),"raw","BGRX",0,1)
        print(title,w,h,ok,ImageStat.Stat(im).stddev)
        if ok and max(ImageStat.Stat(im).stddev)>8:
            im.save(out/(sys.argv[1]+"_"+title.split()[0]+".png"))
    finally:
        memory.DeleteDC()
        dc.DeleteDC()
        gui.ReleaseDC(handle,window)
        gui.DeleteObject(bitmap.GetHandle())
gui.EnumWindows(capture,None)
