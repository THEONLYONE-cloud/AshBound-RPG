@echo off
setlocal
cd /d "%~dp0"
set "config=Release"
if /i "%~1"=="Debug" set "config=Debug"
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%i"
if not defined VSROOT exit /b 1
"%VSROOT%\MSBuild\Current\Bin\MSBuild.exe" Ashbound.slnx /nologo /v:m /p:Configuration=%config% /p:Platform=x64 %~2
exit /b %errorlevel%

