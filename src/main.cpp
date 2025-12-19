#include <Arduino.h>
#include <WiFi.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ModbusIP_ESP8266.h>

// Configuration WiFi
const char* ssid = "Tell_Yr_Wifi_Said_Hie";
const char* password = "Elleapasditbonjourducoupellesestfait";

// Configuration OpenPLC
IPAddress openplc_ip(192, 168, 1, 23);     // IP du Raspberry Pi
const uint16_t MODBUS_PORT = 502;

// Pins RC522
#define SS_PIN    7
#define RST_PIN   1
#define SCK_PIN   6
#define MOSI_PIN  5
#define MISO_PIN  4

// Registres Modbus (OpenPLC)
// Les %MW (Memory Words) commencent à l'adresse 2048 dans OpenPLC
#define HOLDING_REG_BASE       2048
#define HOLDING_REG_UID_BYTE1  (HOLDING_REG_BASE + 0)    // %MW0
#define HOLDING_REG_UID_BYTE2  (HOLDING_REG_BASE + 1)    // %MW1
#define HOLDING_REG_UID_BYTE3  (HOLDING_REG_BASE + 2)    // %MW2
#define HOLDING_REG_UID_BYTE4  (HOLDING_REG_BASE + 3)    // %MW3
// Les %MX (Memory Bits) commencent à l'adresse 2048 pour les coils
#define COIL_BADGE_DETECTED    2848  // %MX100.0 = 2048 + 100*8 + 0 = 2848

MFRC522 mfrc522(SS_PIN, RST_PIN);
ModbusIP mb;
WiFiClient client;

String lastUID = "";
bool badgePresent = false;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=== ESP32-C3 RFID vers OpenPLC ===");

  // Initialisation SPI et RC522
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
  mfrc522.PCD_Init();
  Serial.println("RC522 initialisé");
  mfrc522.PCD_DumpVersionToSerial();

  // Connexion WiFi
  Serial.print("Connexion WiFi à ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connecté !");
  Serial.print("Adresse IP ESP32 : ");
  Serial.println(WiFi.localIP());

  // Initialisation client Modbus TCP
  mb.client();

  Serial.println("Prêt à communiquer avec OpenPLC");
  Serial.println("------------------------------");
}

void sendToOpenPLC(byte* uid, byte uidSize) {
  Serial.print("Envoi vers OpenPLC (");
  Serial.print(openplc_ip);
  Serial.println(") ...");

  // Connexion au serveur Modbus (OpenPLC)
  if (!mb.isConnected(openplc_ip)) {
    mb.connect(openplc_ip, MODBUS_PORT);
    delay(100);
  }

  if (mb.isConnected(openplc_ip)) {
    // Envoi des octets de l'UID dans les registres Holding
    for (byte i = 0; i < 4 && i < uidSize; i++) {
      mb.writeHreg(openplc_ip, HOLDING_REG_UID_BYTE1 + i, uid[i]);
      delay(10);
    }

    // Activation du bit "badge détecté"
    mb.writeCoil(openplc_ip, COIL_BADGE_DETECTED, true);

    Serial.println("✓ Données envoyées avec succès !");
  } else {
    Serial.println("✗ Erreur : Impossible de se connecter à OpenPLC");
  }
}

void clearBadgeDetection() {
  if (mb.isConnected(openplc_ip)) {
    mb.writeCoil(openplc_ip, COIL_BADGE_DETECTED, false);
  }
}

void loop() {
  mb.task();  // Traitement Modbus

  // Vérifier si une carte est présente
  if (!mfrc522.PICC_IsNewCardPresent()) {
    if (badgePresent) {
      // Le badge a été retiré
      badgePresent = false;
      clearBadgeDetection();
      Serial.println("Badge retiré");
      Serial.println("------------------------------");
    }
    delay(100);
    return;
  }

  // Lire la carte
  if (!mfrc522.PICC_ReadCardSerial()) {
    delay(100);
    return;
  }

  // Construire l'UID en format texte
  String currentUID = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    currentUID += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    currentUID += String(mfrc522.uid.uidByte[i], HEX);
  }

  // Ne traiter que si c'est un nouveau badge ou qu'il n'était pas présent
  if (currentUID != lastUID || !badgePresent) {
    Serial.println("\n🔖 NOUVEAU BADGE DÉTECTÉ");
    Serial.print("UID : ");
    for (byte i = 0; i < mfrc522.uid.size; i++) {
      Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
      Serial.print(mfrc522.uid.uidByte[i], HEX);
    }
    Serial.println();
    Serial.print("UID (texte) : ");
    Serial.println(currentUID);

    MFRC522::PICC_Type piccType = mfrc522.PICC_GetType(mfrc522.uid.sak);
    Serial.print("Type : ");
    Serial.println(mfrc522.PICC_GetTypeName(piccType));

    // Envoi vers OpenPLC
    sendToOpenPLC(mfrc522.uid.uidByte, mfrc522.uid.size);

    lastUID = currentUID;
    badgePresent = true;
  }

  mfrc522.PICC_HaltA();
  delay(500);
}
