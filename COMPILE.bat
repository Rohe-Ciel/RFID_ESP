@echo off
echo ========================================
echo   Compilation ESP32 RFID Modbus
echo ========================================
echo.

cd /d "%~dp0"

echo [1/3] Compilation...
platformio run
if %errorlevel% neq 0 (
    echo.
    echo ERREUR: La compilation a echoue !
    pause
    exit /b 1
)

echo.
echo [2/3] Upload sur ESP32...
platformio run --target upload
if %errorlevel% neq 0 (
    echo.
    echo ERREUR: L'upload a echoue !
    echo Verifiez que l'ESP32 est bien branche.
    pause
    exit /b 1
)

echo.
echo [3/3] Ouverture du moniteur serie...
echo Pour quitter: Ctrl+C
echo.
platformio device monitor

pause
