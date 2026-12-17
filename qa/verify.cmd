@echo off
setlocal
cd /d "%~dp0.."
call build.cmd verify
if errorlevel 1 exit /b 1
build\verify.exe %*
exit /b %errorlevel%
