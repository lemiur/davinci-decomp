@echo off
rem Builds build\tools\dvc.exe from tools\c\*.c with an x64 MSVC. Run it from any prompt: it finds Visual Studio
rem with vswhere unless a developer prompt is already set up (cl on PATH). Set DVC_VCVARS to a vcvars64.bat to
rem choose the Visual Studio yourself.
setlocal
where cl >nul 2>&1 && goto build
if defined DVC_VCVARS goto vcvars
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo build-tools: no vswhere.exe. Install Visual Studio with "Desktop development with C++", or set DVC_VCVARS.
    exit /b 1
)
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR (
    echo build-tools: no Visual Studio with the x64 C++ tools. Install "Desktop development with C++".
    exit /b 1
)
set "DVC_VCVARS=%VSDIR%\VC\Auxiliary\Build\vcvars64.bat"
:vcvars
if not exist "%DVC_VCVARS%" (
    echo build-tools: %DVC_VCVARS% not found.
    exit /b 1
)
rem vcvars64.bat runs vswhere.exe itself and expects it on PATH.
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" set "PATH=%PATH%;%ProgramFiles(x86)%\Microsoft Visual Studio\Installer"
call "%DVC_VCVARS%" >nul || exit /b 1
:build
cd /d "%~dp0.." || exit /b 1
if not exist build\tools mkdir build\tools
if not exist build\tools\o mkdir build\tools\o
cl /nologo /std:c11 /O2 /W4 /wd4996 /wd4100 /Fobuild\tools\o\ /Febuild\tools\dvc.exe tools\c\*.c winhttp.lib bcrypt.lib || exit /b 1
echo build-tools: build\tools\dvc.exe
