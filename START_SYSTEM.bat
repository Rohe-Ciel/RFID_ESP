@echo off
echo ========================================
echo   DEMARRAGE SYSTEME RFID + OpenPLC
echo ========================================
echo.
echo Ce script va :
echo  1. Verifier que l'ESP32 est programme
echo  2. Lancer le moniteur serie ESP32
echo  3. Lancer le pont Python (bridge.py)
echo.
echo PREREQUIS :
echo  - ESP32 deja programme (utilisez UPLOAD.bat si besoin)
echo  - OpenPLC doit etre deja demarre sur le Raspberry Pi
echo  - Python 3 + pymodbus installes
echo.
pause

cd /d "%~dp0"

echo.
echo ========================================
echo  Lancement du moniteur serie ESP32...
echo ========================================
echo.
start "ESP32 Monitor" cmd /k "platformio device monitor"

timeout /t 3

echo.
echo ========================================
echo  Lancement du pont Modbus (bridge.py)
echo ========================================
echo.

cd ..\OpenPLC
start "Modbus Bridge" cmd /k "python bridge.py"

echo.
echo ========================================
echo  SYSTEME DEMARRE !
echo ========================================
echo.
echo Fenetres ouvertes :
echo  - ESP32 Monitor : Affiche les badges detectes
echo  - Modbus Bridge : Transfert ESP32 -> OpenPLC
echo.
echo Pour arreter : Fermez toutes les fenetres
echo.
pause
