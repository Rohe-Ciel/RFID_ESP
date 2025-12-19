@echo off
echo ========================================
echo   Deblocage du port COM
echo ========================================
echo.

echo Arret de tous les processus PlatformIO...
taskkill /F /IM platformio-device-monitor.exe 2>nul
taskkill /F /IM pio.exe 2>nul
taskkill /F /IM python.exe 2>nul

echo.
echo Processus arretes !
echo.
echo Vous pouvez maintenant relancer UPLOAD.bat
echo.
pause
