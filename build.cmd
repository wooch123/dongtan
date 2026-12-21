@echo off
setlocal
cd /d "%~dp0"
set "entry=src\main.cpp"
set "out=DongtanPlus.exe"
set "subsystem=WINDOWS"
if "%~1"=="" goto tools
if /i "%~1"=="suite" goto tools
if /i "%~1"=="verify" goto qa
if /i "%~1"=="motion" goto qa
echo Usage: build.cmd [verify ^| motion ^| suite]
exit /b 2

:qa
set "entry=qa\%~1.cpp"
set "out=build\%~1.exe"
set "subsystem=CONSOLE"

:tools
where cl >nul 2>nul
if errorlevel 1 (
  for /f "usebackq delims=" %%I in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do call "%%I\VC\Auxiliary\Build\vcvars64.bat" >nul
)
where cl >nul 2>nul || (echo MSVC x64 tools not found & exit /b 1)
setlocal EnableDelayedExpansion
set "flags=/nologo /MP /W3 /std:c++20 /O2 /EHsc /MT /utf-8 /DUNICODE /D_UNICODE /DNOMINMAX /DWIN32_LEAN_AND_MEAN"
set "libs=user32.lib shell32.lib gdi32.lib ole32.lib windowscodecs.lib d3d11.lib dxgi.lib d3dcompiler.lib"
rem Build fresh lists from source. Separate object directories allow identical file names.
set "objects="
for %%D in (src src\mobility src\places) do (
    if not exist "build\%%D" mkdir "build\%%D"
    set "sources="
    for %%F in (%%D\*.cpp) do if /i not "%%F"=="src\main.cpp" (
        set sources=!sources! "%%F"
        set objects=!objects! "build\%%D\%%~nF.obj"
    )
    cl %flags% /c /Fo:build\%%D\ !sources!
    if errorlevel 1 exit /b 1
)
cl %flags% /Fo:build\ /Fe:%out% %entry% !objects! /link /SUBSYSTEM:%subsystem% %libs%
if errorlevel 1 exit /b 1
if /i "%subsystem%"=="CONSOLE" exit /b 0
start "" /wait /b DongtanPlus.exe --pack-shaders
if errorlevel 1 exit /b 1
if /i not "%~1"=="suite" exit /b 0
rem Link the two QA entry points against the same fresh engine objects.
rem Do not read cached objects or wildcard files from an earlier build.
for %%G in (verify motion) do (
    cl %flags% /Fo:build\ /Fe:build\%%G.exe qa\%%G.cpp !objects! /link /SUBSYSTEM:CONSOLE %libs%
    if errorlevel 1 exit /b 1
)
exit /b 0
