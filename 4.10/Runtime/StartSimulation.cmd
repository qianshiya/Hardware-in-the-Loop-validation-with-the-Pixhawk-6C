@echo off
setlocal
chcp 65001 >nul
set "PYTHONIOENCODING=utf-8"
set "RFROOT=%PSP_PATH%"
if exist "%RFROOT%\Python38\python.exe" goto run
for %%D in ("E:\Drone\PX4PSP" "D:\PX4PSP" "C:\PX4PSP" "D:\Drone\PX4PSP") do if exist "%%~D\Python38\python.exe" set "RFROOT=%%~D"
if exist "%RFROOT%\Python38\python.exe" goto run
set /p "RFROOT=RflySim folder (contains CopterSim and Python38): "
set "RFROOT=%RFROOT:"=%"
:run
if not exist "%RFROOT%\Python38\python.exe" goto missing
if /i "%~1"=="check" goto check
if /i "%~1"=="deps" goto deps
"%RFROOT%\Python38\python.exe" -X utf8 -u "%~dp0menu.py" %1 %2
goto done
:check
"%RFROOT%\Python38\python.exe" -X utf8 -u "%~dp0metrics.py"
if errorlevel 1 goto done
"%RFROOT%\Python38\python.exe" -X utf8 -u "%~dp0plots.py"
goto done
:deps
"%RFROOT%\Python38\python.exe" -m pip install pyserial==3.5 pymavlink==2.4.47 numpy==1.26.4 matplotlib==3.10.3
goto done
:missing
echo RflySim Python interpreter not found.
pause
exit /b 2
:done
set "RESULT=%ERRORLEVEL%"
if not defined PAPER49_NONINTERACTIVE pause
exit /b %RESULT%
