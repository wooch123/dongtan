@echo off
setlocal
cd /d "%~dp0..\.."
if /i not "%~1"=="--reuse" (
    call build.cmd verify
    if errorlevel 1 exit /b 1
)
where cl >nul 2>nul
if errorlevel 1 (
  for /f "usebackq delims=" %%I in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do call "%%I\VC\Auxiliary\Build\vcvars64.bat" >nul
)
cl /nologo /W3 /std:c++20 /O2 /EHsc /MT /utf-8 /DUNICODE /D_UNICODE /DNOMINMAX /DWIN32_LEAN_AND_MEAN /Fo:build\ /Fe:build\level_run.exe qa\mobility\level_run.cpp /link /SUBSYSTEM:CONSOLE build\src\*.obj build\src\mobility\*.obj build\src\places\*.obj user32.lib shell32.lib gdi32.lib ole32.lib windowscodecs.lib d3d11.lib dxgi.lib d3dcompiler.lib
if errorlevel 1 exit /b 1
if /i "%~1"=="--reuse" shift
build\level_run.exe %1 --compact-textures
exit /b %errorlevel%
