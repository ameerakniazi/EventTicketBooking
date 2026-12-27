@echo off
cd /d "%~dp0"
if not exist build mkdir build
"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath > build\vspath.txt
set /p VSPATH=<build\vspath.txt
call "%VSPATH%\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++17 /EHsc main.cpp TicketSystem.cpp /Fobuild\ /Febuild\EventTicketBooking.exe /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib comctl32.lib
if errorlevel 1 (
    pause
    exit /b 1
)
start "" "build\EventTicketBooking.exe"
