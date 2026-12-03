@echo off
setlocal
set VCVARS="C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
set CMAKE_BIN=C:\cmake\cmake-3.28.1-windows-x86_64\bin
set QT_BIN=C:\Qt\6.7.3\msvc2022_64\bin

echo === Sourcing VS 2022 Developer Command Prompt (x64) ===
call %VCVARS%
if errorlevel 1 (
    echo Failed to source VsDevCmd
    exit /b 1
)

echo === Augmenting PATH ===
set PATH=%PATH%;%CMAKE_BIN%;%QT_BIN%
echo PATH now includes cmake and Qt: %PATH%

echo === Running build.ps1 ===
powershell -NoProfile -ExecutionPolicy Bypass -File "C:\Codes\BLACK\build.ps1"
