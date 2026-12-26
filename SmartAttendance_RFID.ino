#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN 10
#define RST_PIN 9
#define BUZZER_PIN 3

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2); // If blank, try address 0x3F

String lastUID = "";
unsigned long lastScanTime = 0;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  pinMode(BUZZER_PIN, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0); lcd.print("Smart Attendance");
  lcd.setCursor(0,1); lcd.print("Scan your card");
  Serial.println("READY");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();

  // Prevent repeated marks while the same card remains on the reader
  if (uid != lastUID || millis() - lastScanTime > 3000) {
    Serial.println(uid); // Python app receives UID automatically
    lcd.clear();
    lcd.setCursor(0,0); lcd.print("Card detected");
    lcd.setCursor(0,1); lcd.print(uid.substring(0, 16));
    tone(BUZZER_PIN, 1800, 180);
    lastUID = uid;
    lastScanTime = millis();
    delay(700);
    lcd.clear();
    lcd.setCursor(0,0); lcd.print("Scan your card");
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
