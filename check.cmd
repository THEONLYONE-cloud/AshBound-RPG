@echo off
setlocal
cd /d "%~dp0"
call build.cmd Release "/p:RunChecks=true" || exit /b 1
cd build\checks
Check.exe
exit /b %errorlevel%

