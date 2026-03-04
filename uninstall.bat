@echo off
echo Unregistering APL IME...
regsvr32 /u "%~dp0apl-ime.dll"
pause
