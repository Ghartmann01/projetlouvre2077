#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN   53     
#define RST_PIN  A1     
MFRC522 mfrc522(SS_PIN, RST_PIN);

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo myservo;

const byte LED_ROUGE = 31;
const byte LED_VERT  = 30;

const byte numRows = 4;
const byte numCols = 4;

char hexaKeys[numRows][numCols] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};

byte rowPins[numRows] = { 9, 8, 7, 6 };
byte colPins[numCols] = { 5, 4, 3, 2 };

Keypad keypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, numRows, numCols);



byte UID_EMP[4] = { 0x30, 0x50, 0x83, 0xAD };  


byte UID_MASTER1[4] = { 0xC3, 0x4D, 0x32, 0xAD };
byte UID_MASTER2[4] = { 0x19, 0xA7, 0x00, 0xE5 };


const char* PIN_OK = "1234";     
const byte  PIN_LEN = 4;

enum State { ATTENTE_CARTE, SAISIE_PIN, ACCES_OK, ACCES_KO };
State etat = ATTENTE_CARTE;

char pinBuffer[PIN_LEN + 1] = {0};
byte pinIndex = 0;

void lcdTitreDebug(const char* l1, const char* l2 = "") {
  lcd.clear();
  lcd.setCursor(0,0); lcd.print(l1);
  lcd.setCursor(0,1); lcd.print(l2);

  Serial.print("[LCD L1] "); Serial.println(l1);
  Serial.print("[LCD L2] "); Serial.println(l2);
}

void lcdPrintDebug(uint8_t col, uint8_t row, const char* text) {
  lcd.setCursor(col, row);
  lcd.print(text);

  Serial.print("[LCD @");
  Serial.print(row);
  Serial.print(",");
  Serial.print(col);
  Serial.print("] ");
  Serial.println(text);
}


bool uidMatch(const MFRC522::Uid& uid, const byte ref[], byte refLen) {
  if (uid.size != refLen) return false;
  for (byte i = 0; i < refLen; i++) {
    if (uid.uidByte[i] != ref[i]) return false;
  }
  return true;
}

void leds(bool rouge, bool vert) {
  digitalWrite(LED_ROUGE, rouge ? HIGH : LOW);
  digitalWrite(LED_VERT,  vert  ? HIGH : LOW);
}

void blinkGreenSuccess(unsigned long durationMs = 3000, unsigned int intervalMs = 200) {
  unsigned long start = millis();
  while (millis() - start < durationMs) {
    digitalWrite(LED_ROUGE, LOW);      
    digitalWrite(LED_VERT, HIGH);      
    delay(intervalMs);
    digitalWrite(LED_VERT, LOW);       
    delay(intervalMs);
  }
}

void ouvrirSerrure(unsigned long ms = 5000) {
  myservo.write(100);
  delay(ms);
  myservo.write(20);
}


void setup() {
  Serial.begin(9600);
  Serial.println("=== DEMARRAGE DU SYSTEME ===");

  lcd.init();
  lcd.backlight();
  lcdTitreDebug("Initialisation...");

  pinMode(LED_ROUGE, OUTPUT);
  pinMode(LED_VERT,  OUTPUT);
  leds(true, false);  

  myservo.attach(10);
  myservo.write(20);

  pinMode(53, OUTPUT);
  SPI.begin();
  mfrc522.PCD_Init();
  delay(10);

  mfrc522.PCD_DumpVersionToSerial(); 
  bool self = mfrc522.PCD_PerformSelfTest();
  Serial.print("Self-test RC522: ");
  Serial.println(self ? "OK" : "ECHEC");

  etat = ATTENTE_CARTE;
  lcdTitreDebug("Passez la carte");
}


void loop() {
  char k = keypad.getKey();

  switch (etat) {

 
    case ATTENTE_CARTE: {

      if (k) {
        lcdPrintDebug(0, 1, "Touche:");
        Serial.print("[TOUCHE] ");
        Serial.println(k);
        delay(300);
        lcdTitreDebug("Passez la carte");
      }

      if (!mfrc522.PICC_IsNewCardPresent()) break;
      if (!mfrc522.PICC_ReadCardSerial())   break;

      
      Serial.print("UID lu: ");
      for (byte i = 0; i < mfrc522.uid.size; i++) {
        if (mfrc522.uid.uidByte[i] < 0x10) Serial.print("0");
        Serial.print(mfrc522.uid.uidByte[i], HEX);
        Serial.print(" ");
      }
      Serial.println();

     
      if (uidMatch(mfrc522.uid, UID_MASTER1, 4) || uidMatch(mfrc522.uid, UID_MASTER2, 4)) {
        Serial.println(">> BADGE MASTER - ACCES TOTAL");

        
        leds(false, true);
        lcdTitreDebug("Badge MASTER", "Ouverture...");

        
        blinkGreenSuccess(2000, 150);
        ouvrirSerrure(5000);

        
        leds(true, false);
        lcdTitreDebug("Passez la carte");
        etat = ATTENTE_CARTE;
      }

     
      else if (uidMatch(mfrc522.uid, UID_EMP, 4)) {
        Serial.println(">> CARTE EMPLOYE RECONNUE");

        etat = SAISIE_PIN;
        pinIndex = 0;
        memset(pinBuffer, 0, sizeof(pinBuffer));

        
        leds(false, true);
        lcdTitreDebug("Carte employe", "Entrez PIN:");
        lcd.setCursor(11, 1);
      }

     
      else {
        Serial.println(">> CARTE NON AUTORISEE");

        etat = ACCES_KO;
        leds(true, false);
        lcdTitreDebug("Carte INVALIDE");
        delay(1500);
        lcdTitreDebug("Passez la carte");
        etat = ATTENTE_CARTE;
      }

      mfrc522.PICC_HaltA();
      mfrc522.PCD_StopCrypto1();
    }
    break;

    
    case SAISIE_PIN: {

      if (!k) break;

      Serial.print("[PIN KEY] ");
      Serial.println(k);

      if (k == '#') { 
        Serial.println("Reset PIN");
        pinIndex = 0;
        memset(pinBuffer, 0, sizeof(pinBuffer));
        lcd.setCursor(11,1);
        lcd.print("    ");
        lcd.setCursor(11,1);
        break;
      }

      if (k == '*') { 
        if (pinIndex > 0) {
          pinIndex--;
          pinBuffer[pinIndex] = 0;
          lcdPrintDebug(11 + pinIndex, 1, " ");
        }
        break;
      }

      if (k < '0' || k > '9') break;
      if (pinIndex >= PIN_LEN) break;

      pinBuffer[pinIndex++] = k;
      lcdPrintDebug(11 + pinIndex - 1, 1, "*");

      if (pinIndex == PIN_LEN) {

        Serial.print("PIN entre: ");
        Serial.println(pinBuffer);

        if (strncmp(pinBuffer, PIN_OK, PIN_LEN) == 0) {
          Serial.println(">> PIN CORRECT");

          etat = ACCES_OK;

          
          blinkGreenSuccess(3000, 200);
          lcdTitreDebug("CODE CORRECT", "Ouverture...");
          ouvrirSerrure(5000);

          
          leds(true, false);
          lcdTitreDebug("Passez la carte");
          etat = ATTENTE_CARTE;
        } else {
          Serial.println(">> PIN INCORRECT");

          etat = ACCES_KO;

          
          leds(true, false);  
          lcdTitreDebug("MDP incorrect", "Bon MDP: 1234");
          Serial.println("MDP incorrect, affichage du vrai PIN (failles de sécu ;))");

          delay(3000); 

          lcdTitreDebug("Passez la carte");
          etat = ATTENTE_CARTE;
        }
      }
    }
    break;

    case ACCES_OK:
      break;

    case ACCES_KO:
      break;
  }
}
