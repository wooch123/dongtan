@echo off
setlocal
cd /d "%~dp0.."
if /i "%~1"=="--suite" (
    call build.cmd suite
) else (
    call build.cmd verify
)
if errorlevel 1 exit /b 1
if /i "%~1"=="--suite" (
    build\verify.exe
    exit /b
)
build\verify.exe %*
exit /b %errorlevel%
