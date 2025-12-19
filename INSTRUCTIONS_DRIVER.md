# Instructions pour installer le driver ESP32-C3

## Le problème
L'ESP32-C3-DevKitM-1 utilise un USB natif qui nécessite un driver spécifique sur Windows.

## Solution 1 : Driver Espressif USB JTAG/Serial

### Téléchargement automatique via Zadig (recommandé)

1. Téléchargez Zadig : https://zadig.akeo.ie/
2. Lancez Zadig.exe
3. Allez dans "Options" → Cochez "List All Devices"
4. Dans la liste déroulante, cherchez :
   - "USB JTAG/serial debug unit"
   - OU "ESP32-C3"
   - OU un périphérique inconnu
5. Sélectionnez le driver "USB Serial (CDC)" dans la liste de droite
6. Cliquez sur "Install Driver" ou "Replace Driver"
7. Attendez la fin de l'installation
8. Débranchez et rebranchez l'ESP32

## Solution 2 : Driver Silicon Labs (si ESP32-C3 avec puce externe)

Si votre carte a une puce CP2102 ou CP2104 :
- Téléchargez : https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers
- Installez le driver Windows Universal
- Redémarrez l'ordinateur

## Solution 3 : Installation manuelle du driver

1. Dans le Gestionnaire de périphériques, trouvez le périphérique inconnu
2. Clic droit → "Mettre à jour le pilote"
3. Choisir "Rechercher automatiquement les pilotes"
4. Laissez Windows chercher et installer

## Vérification après installation

Dans le Gestionnaire de périphériques, vous devriez voir :
- "Ports (COM et LPT)"
  - "USB-ENHANCED-SERIAL CH9102 (COMx)"
  - OU "USB Serial Device (COMx)"
  - OU "USB JTAG/serial debug unit (COMx)"

Le numéro COMx est votre port série !
