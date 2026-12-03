@echo off
set VSCMD_DEBUG=3
echo === Running VsDevCmd (debug) ===
call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\vsdevcmd.bat" -host_arch x64 -arch x64
echo === VsDevCmd exit: %errorlevel% ===
