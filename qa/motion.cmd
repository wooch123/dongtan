@echo off
setlocal
cd /d "%~dp0.."
call build.cmd motion
if errorlevel 1 exit /b 1
build\motion.exe %*
exit /b %errorlevel%
