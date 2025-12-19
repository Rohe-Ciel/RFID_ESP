@echo off
echo ========================================
echo   ESP32 RFID -> OpenPLC (Modbus TCP)
echo ========================================
echo.

cd /d "%~dp0"

platformio run --target upload && platformio device monitor

pause
