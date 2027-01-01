@echo off
setlocal
chcp 65001 >nul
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
echo RflySim installation not found. Check PSP_PATH or enter the RflySim root. 
goto failed
:mismatch
echo Offline packages require CPython 3.12 x64. Environment unchanged. 
goto failed
:exists
echo Local_Packages already exists. No files overwritten. Check Verify.cmd results. 
:failed
echo Note the error above. Task stopped. 
if not defined PAPER_AUTOCHECK pause
exit /b 1
