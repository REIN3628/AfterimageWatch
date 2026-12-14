@echo off
cd /d "%~dp0"
if not exist capture mkdir capture
cd capture
"..\bin\x64\Release\AfterimageWatch.exe" --capture
echo.
echo Done. Screenshots were saved in the capture folder.
pause
