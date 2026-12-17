@echo off
setlocal
cd /d "%~dp0..\.."
if not exist "build\src\places\storefront.obj" (
    echo Run build.cmd first.
    exit /b 1
)
where cl >nul 2>nul
if errorlevel 1 (
    for /f "usebackq delims=" %%I in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do call "%%I\VC\Auxiliary\Build\vcvars64.bat" >nul
)
cl /nologo /W3 /std:c++20 /O2 /EHsc /MT /utf-8 /Fo:build\places-check.obj /Fe:build\places-check.exe qa\places\check.cpp build\src\*.obj build\src\places\*.obj build\src\mobility\*.obj /link user32.lib shell32.lib gdi32.lib ole32.lib windowscodecs.lib d3d11.lib dxgi.lib d3dcompiler.lib
if errorlevel 1 exit /b 1
build\places-check.exe
exit /b %errorlevel%
