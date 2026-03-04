@echo off
echo Registering APL IME...
regsvr32 "%~dp0apl-ime.dll"
echo.
echo If registration succeeded, go to:
echo   Settings ^> Time ^& Language ^> Language ^> English ^> Keyboard
echo   Add "APL Keyboard"
echo.
echo Then use Win+Space to toggle.
pause
