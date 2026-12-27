@echo off
cd /d "%~dp0"
if not exist build mkdir build

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VSPATH="
if not exist "%VSWHERE%" goto gcc
"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath > build\vspath.txt
set /p VSPATH=<build\vspath.txt
if not defined VSPATH goto gcc

echo Building with Visual Studio
call "%VSPATH%\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /EHsc main.cpp util.cpp TicketSystem.cpp /Fobuild\ /Febuild\EventTicketBooking.exe /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib comctl32.lib
if errorlevel 1 goto failed
goto run

:gcc
set "PATH=%PATH%;C:\msys64\ucrt64\bin;C:\msys64\mingw64\bin;C:\mingw64\bin;C:\MinGW\bin"
set "PATH=%PATH%;%ProgramFiles%\CodeBlocks\MinGW\bin;%ProgramFiles(x86)%\CodeBlocks\MinGW\bin"
set "PATH=%PATH%;%ProgramFiles%\Dev-Cpp\MinGW64\bin;%ProgramFiles(x86)%\Dev-Cpp\MinGW64\bin"

echo Building with g++
g++ -std=c++11 main.cpp util.cpp TicketSystem.cpp -o build\EventTicketBooking.exe -static -mwindows -lcomctl32
if errorlevel 1 goto failed

:run
start "" "build\EventTicketBooking.exe"
exit /b 0

:failed
echo Could not build. Install g++ or Visual Studio with C++, and close the app if it is open.
pause
exit /b 1
