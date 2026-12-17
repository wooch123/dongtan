@echo off
setlocal
cd /d "%~dp0"
if not exist DongtanPlus.exe call build.cmd
if errorlevel 1 exit /b 1
start "" ".\DongtanPlus.exe" --compact-textures %*
