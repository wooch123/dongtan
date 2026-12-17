@echo off
setlocal
cd /d "%~dp0"
if not exist ".\DongtanPlus.exe" (
  echo Extract this file next to DongtanPlus.exe and the assets folder.
  pause
  exit /b 1
)
echo Dongtan Plus - comparing 8 scenes. Please wait about 30-60 seconds.
set "open=--open-logs"
if /i "%~1"=="--quiet" set "open="
start "" /b /wait ".\DongtanPlus.exe" --diagnose %open%
if errorlevel 1 (
  echo Test failed. Check last-error.txt and the newest file in logs.
  if defined open pause
  exit /b 1
)
echo Completed. The eight summaries are at the end of the newest log.
exit /b 0
