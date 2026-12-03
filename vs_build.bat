@echo off
setlocal
set VS_EXE=C:\Codes\BLACK\vs_buildtools.exe
set INSTALLPATH=C:/BuildTools
echo === VS Build Tools installer starting ===
"%VS_EXE%" --install --passive --norestart --installpath "%INSTALLPATH%" ^
  --add "Microsoft.VisualStudio.Workload.VCTools" ^
  --add "Microsoft.VisualStudio.Component.VC.Tools.x86.x64" ^
  --add "Microsoft.VisualStudio.Component.Windows10SDK.10.0.19041.0" ^
  --add "Microsoft.VisualStudio.Component.VC.ATLMFC"
set VS_EXIT=0
echo === VS install exit code: %VS_EXIT% ===
exit /b %VS_EXIT%
