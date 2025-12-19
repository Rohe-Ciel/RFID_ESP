# 🚀 ESP32 RFID → OpenPLC via Modbus TCP

## 📋 Description

Ce projet permet de lire des badges RFID avec un ESP32-C3 et d'envoyer l'UID à OpenPLC via Modbus TCP.

## 🔌 Architecture système

```
┌─────────────┐     SPI      ┌──────────────┐
│   RC522     │◄────────────►│   ESP32-C3   │
│ (Lecteur    │              │              │
│  RFID)      │              │              │
└─────────────┘              └──────┬───────┘
                                    │ WiFi
                                    │ Modbus TCP
                                    │ (port 502)
                                    ▼
                             ┌──────────────┐
                             │ Raspberry Pi │
                             │   OpenPLC    │
                             └──────────────┘
```

## 📁 Fichiers `.bat` disponibles

### 1. **UPLOAD.bat** - Upload rapide
Double-cliquez pour :
- Compiler le code
- Envoyer sur l'ESP32
- Ouvrir le moniteur série

**Utilisation** : Première fois ou après modification du code

---

### 2. **COMPILE.bat** - Compilation complète
Compile avec affichage détaillé des étapes.

---

### 3. **MONITOR.bat** - Moniteur série uniquement
Affiche les messages de l'ESP32 sans recompiler.

**Utilisation** : Pour voir les logs quand le code est déjà uploadé

---

### 4. **START_SYSTEM.bat** - Lancement du système complet
Lance **automatiquement** :
1. Moniteur série ESP32
2. Script pont Python (`bridge.py`)

**Utilisation** : Pour démarrer tout le système RFID + OpenPLC

---

## 🛠️ Configuration WiFi

Avant d'uploader, vérifiez les paramètres dans [src/main.cpp](src/main.cpp) :

```cpp
// Configuration WiFi
const char* ssid = "Tell_Yr_Wifi_Said_Hie";
const char* password = "Elleapasditbonjourducoupellesestfait";

// Configuration OpenPLC
IPAddress openplc_ip(192, 168, 1, 23);  // IP du Raspberry Pi
```

**Modifiez** :
- `ssid` : Nom de votre réseau WiFi
- `password` : Mot de passe WiFi
- `openplc_ip` : Adresse IP du Raspberry Pi avec OpenPLC

---

## 🔌 Connexions matérielles

### ESP32-C3 ↔ RC522

| RC522 | ESP32-C3 | Broche |
|-------|----------|--------|
| SDA   | GPIO 7   | SS     |
| SCK   | GPIO 6   | SCK    |
| MOSI  | GPIO 5   | MOSI   |
| MISO  | GPIO 4   | MISO   |
| RST   | GPIO 1   | RST    |
| 3.3V  | 3.3V     | Power  |
| GND   | GND      | Ground |

⚠️ **IMPORTANT** : Le RC522 fonctionne en **3.3V uniquement** !

---

## 📡 Registres Modbus utilisés

### ESP32 → OpenPLC (écrit par l'ESP32)

| Registre | Type | Adresse | Description |
|----------|------|---------|-------------|
| %MW0 | Holding Register | 2048 | UID octet 1 |
| %MW1 | Holding Register | 2049 | UID octet 2 |
| %MW2 | Holding Register | 2050 | UID octet 3 |
| %MW3 | Holding Register | 2051 | UID octet 4 |
| %MX100.0 | Coil | 2848 | Badge détecté (true/false) |

### OpenPLC (lu par `bridge.py`)

Le script Python `bridge.py` lit ces registres et les transfère dans :
- `%QW0` à `%QW3` : UID
- `%QX0.0` : Badge détecté

---

## 🚀 Utilisation rapide

### Première installation

1. **Brancher l'ESP32** en USB
2. **Double-cliquer** sur [UPLOAD.bat](UPLOAD.bat)
3. Attendre la compilation et l'upload
4. Le moniteur série s'ouvre automatiquement

### Utilisation quotidienne

1. **Démarrer OpenPLC** sur le Raspberry Pi
2. **Brancher l'ESP32** (USB ou alimentation 5V)
3. **Double-cliquer** sur [START_SYSTEM.bat](START_SYSTEM.bat)
4. **Approcher un badge** RFID du RC522

### Moniteur série - Ce que vous verrez

```
╔═══════════════════════════════════════════════════════════╗
║        ESP32-C3 RFID vers OpenPLC                         ║
╚═══════════════════════════════════════════════════════════╝

RC522 initialisé
Version: 0x92

Connexion WiFi à Tell_Yr_Wifi_Said_Hie...
WiFi connecté !
Adresse IP ESP32 : 192.168.1.50

Prêt à communiquer avec OpenPLC
------------------------------

Badge détecté: A3 2F B2 04
Envoi vers OpenPLC (192.168.1.23) ...
✓ Données envoyées avec succès !

Badge retiré
```

---

## 🐛 Dépannage

### ESP32 non détecté
- Vérifiez que le câble USB est un câble **données** (pas juste charge)
- Installez les drivers USB-Serial (CP2102 ou CH340)
- Maintenez le bouton **BOOT** pendant l'upload

### RC522 non détecté
```
❌ ERREUR: RC522 non détecté !
```
- Vérifiez les **connexions SPI** (voir tableau ci-dessus)
- Le RC522 doit être alimenté en **3.3V** (pas 5V !)
- Version firmware attendue : `0x92`

### WiFi ne se connecte pas
```
Connexion WiFi à ...
....................
```
- Vérifiez le **SSID** et **mot de passe** dans [src/main.cpp](src/main.cpp)
- Le WiFi doit être en **2.4 GHz** (l'ESP32-C3 ne supporte pas le 5 GHz)
- Vérifiez que le réseau est accessible

### Erreur Modbus
```
✗ Erreur : Impossible de se connecter à OpenPLC
```
- Vérifiez que **OpenPLC est démarré** sur le Raspberry Pi
- Vérifiez l'**IP du Raspberry** dans le code (`openplc_ip`)
- Testez la connexion : `ping 192.168.1.23`
- OpenPLC doit écouter sur le port **502** (Modbus TCP)

---

## 📚 Fichiers du projet

```
RFID esp/
│
├── UPLOAD.bat              ✅ Upload rapide
├── COMPILE.bat             ✅ Compilation complète
├── MONITOR.bat             ✅ Moniteur série seul
├── START_SYSTEM.bat        ✅ Lancement système complet
├── README_UTILISATION.md   📖 Ce fichier
│
├── platformio.ini          ⚙️  Configuration PlatformIO
│
└── src/
    └── main.cpp            💻 Code source ESP32

OpenPLC/
│
├── bridge.py               🐍 Script pont Modbus
└── final.st                📄 Programme OpenPLC (Structured Text)
```

---

## 🔐 Sécurité

### Clés RFID par défaut
```cpp
FF FF FF FF FF FF
```

Cette clé est utilisée en **usine**. Pour sécuriser vos badges :
1. Changez les clés d'authentification
2. Modifiez les Access Bits
3. Ne stockez jamais de données sensibles en clair

### WiFi
- Utilisez un **mot de passe fort** pour votre réseau
- Évitez de hardcoder les identifiants (utilisez SPIFFS ou EEPROM)

---

## 📝 TODO

- [ ] Ajouter chiffrement TLS pour Modbus
- [ ] Interface web de configuration (SSID, IP OpenPLC)
- [ ] Stockage des UIDs autorisés en EEPROM
- [ ] Mode AP (Access Point) pour configuration initiale
- [ ] Historique des accès (horodatage)

---

## 📄 Licence

Code libre pour usage éducatif - BTS CIEL

**Version 1.0** - Décembre 2024
