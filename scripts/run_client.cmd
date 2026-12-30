@echo off
setlocal
set RUNDIR=%~dp0..\out\one-build\run
for /f "delims=" %%F in ('dir /b /o-d "%RUNDIR%\srcgate-*.exe" 2^>nul') do (
    echo Launching %%F...
    start "Roblox 2008" /D "%RUNDIR%" "%RUNDIR%\%%F"
    exit /b 0
)
echo No built srcgate-*.exe found in %RUNDIR%. Run the build gate first.
pause
