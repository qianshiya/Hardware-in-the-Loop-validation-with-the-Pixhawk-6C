from pathlib import Path
import hashlib
root=Path(__file__).resolve().parents[1]/'Portable'
def cmd(p,t):
 p.parent.mkdir(exist_ok=True,parents=True)
 p.write_bytes(('@echo off\nsetlocal\nchcp 65001 >nul\n'+t.strip()+'\n').replace('\n','\r\n').encode('utf8'))
cmd(root/'Launch.cmd',r'''
set "PYTHONIOENCODING=utf-8"
set "PYTHONNOUSERSITE=1"
set "RFROOT=%PSP_PATH%"
if exist "%RFROOT%\Python38\python.exe" goto run
for %%D in ("E:\Drone\PX4PSP" "D:\PX4PSP" "C:\PX4PSP" "D:\Drone\PX4PSP") do if exist "%%~D\Python38\python.exe" set "RFROOT=%%~D"
if exist "%RFROOT%\Python38\python.exe" goto run
set /p "RFROOT=RflySim root (contains CopterSim, RflySim3D and Python38): "
set "RFROOT=%RFROOT:"=%"
:run
if not exist "%RFROOT%\Python38\python.exe" goto missing
if not exist "%RFROOT%\CopterSim\CopterSim.exe" goto missing
if not exist "%RFROOT%\RflySim3D\RflySim3D\Binaries\Win64\RflySim3D.exe" goto missing
set "PYTHONPATH=%~dp0Local_Packages"
if /i "%~1"=="deps" goto deps
if /i "%~1"=="verify" goto verify
"%RFROOT%\Python38\python.exe" -B -X utf8 -u "%~dp0Core\panel.py" "%~1"
if errorlevel 1 goto failed
exit /b 0
:verify
"%RFROOT%\Python38\python.exe" -B -X utf8 -u "%~dp0Core\verify_env.py"
if errorlevel 1 goto failed
if not defined PAPER_AUTOCHECK pause
exit /b 0
:deps
"%RFROOT%\Python38\python.exe" -B -X utf8 -c "import sys,struct;sys.exit(0 if (sys.version_info[:2]==(3,12) and struct.calcsize('P')==8) else 1)"
if errorlevel 1 goto mismatch
if exist "%~dp0Local_Packages" goto exists
"%RFROOT%\Python38\python.exe" -B -X utf8 -m pip install --no-compile --no-index --ignore-installed --disable-pip-version-check --require-hashes --target "%~dp0Local_Packages" --find-links "%~dp0Offline_Packages" -r "%~dp0Offline_Packages\requirements.txt"
if errorlevel 1 goto failed
goto verify
:missing
echo MissingFull durationof RflySim directory. Check PSP_PATH, or enter a directory containing Python38, CopterSim and RflySim3D installation root. 
goto failed
:mismatch
echo Offline_PackagesRequires CPython 3.12 x64, Environment unchanged. 
goto failed
:exists
echo Local_PackagesDirectory exists. No files overwritten. First inspectverify_envresults. 
:failed
echo Note the error above. Task stopped. 
if not defined PAPER_AUTOCHECK pause
exit /b 1
''')
for name,v in [('01_12s_Sine_and_Circle',12),('02_60s_Inspection',60),('03_100s_Four_Controllers',100)]:
 cmd(root/name/'OpenSeries.cmd',r'call "%~dp0..\Launch.cmd" '+str(v))
for f,k in [('Verify.cmd','verify'),('InstallOffline.cmd','deps')]:
 cmd(root/f,r'call "%~dp0Launch.cmd" '+k)
for file in ['live.py','preview.py']:
 p=root/'Core'/file
 s=p.read_text(encoding='utf8')
 s=s.replace("if __name__=='__main__':","if __name__=='__main__':\n    import signal\n    if hasattr(signal,'SIGBREAK'):signal.signal(signal.SIGBREAK,signal.default_int_handler)")
 p.write_text(s,encoding='utf8')
p=root/'Core/panel.py'
s=p.read_text(encoding='utf8')
s=s[:s.index("if '--qa' in sys.argv:")]+"""win.mainloop()
"""
s=s.replace('win=tk.Tk()',"""k32=ct.WinDLL('kernel32',use_last_error=True)
k32.CreateMutexW.restype=ct.c_void_p
mutex=k32.CreateMutexW(None,False,r'Local\\StudyRfly6cPanel_v1')
if not mutex or ct.get_last_error()==183:
    ct.windll.user32.MessageBoxW(0,'PanelAlready open, Use the existing window. ','Research bench',0)
    raise SystemExit
win=tk.Tk()""")
p.write_text(s,encoding='utf8')
for grp in ['01_12s_Sine_and_Circle','02_60s_Inspection','03_100s_Four_Controllers']:
 sub=root/grp
 t={'01':'Cases 01-02 cover sine tracking and 03-06 cover circular tracking. Standalone paper49 runs use FSMC-SCFO. Use the 100 s series for four controllers and select First 12 s only for a shorter replay.','02':'Cases 07 and 08 cover takeoff, two transits, observation, hover and return. FSMC-SCFO runs for 60 s. Do not extrapolate to 100 s.','03':'Cases 09-12 compute all four controllers and display one. Results include 12 s and 100 s windows. The playback limit never truncates the bench run.'}[grp[:2]]
 (sub/'Series_Notes.txt').write_text(t+'\nDouble-click“OpenSeries.cmd”. threeentryShare the parentCorefile, Keep this folder with its parent. ',encoding='utf-8-sig')
print('Create seriesentry')