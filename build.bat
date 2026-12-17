@echo off
cd /d "%~dp0"
nasm -f win64 photon_mc.asm -o photon_mc.obj
if errorlevel 1 exit /b 1
gcc -O3 -Wall -Wextra support.c photon_mc.obj -lm -o photon_mc.exe
if errorlevel 1 exit /b 1
echo Build complete.
