@echo off
cd /d "%~dp0"
if not exist photon_mc.exe call build.bat
if not exist photon_mc.exe exit /b 1
set N=%1
if "%N%"=="" set N=1000000
photon_mc.exe %N% 123456789
