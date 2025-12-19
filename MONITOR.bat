@echo off
echo ========================================
echo   Moniteur Serie ESP32
echo ========================================
echo.
echo Pour quitter: Ctrl+C
echo.

cd /d "%~dp0"

platformio device monitor

pause
