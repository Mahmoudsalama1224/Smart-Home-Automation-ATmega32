@echo off
set PATH=C:\WinAVR-20100110\bin;C:\WinAVR-20100110\utils\bin;%PATH%
cd /d "%~dp0"
make clean
make
pause
