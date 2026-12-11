#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define SS_PIN 10
#define RST_PIN 8
#define SERVO_PIN 6

LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 mfrc522(SS_PIN, RST_PIN);
Servo myServo;

// 👉 PUT YOUR CARD UID HERE (from your test)
byte allowedUID[4] = {0x62, 0x06, 0xAC, 0x5C};

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();

  lcd.init();
  lcd.backlight();

  myServo.attach(SERVO_PIN);
  myServo.write(0); // Lock position

  lcd.setCursor(0, 0);
  lcd.print("Scan your card");
}

void loop() {
  // Wait for card
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Checking...");

  bool accessGranted = true;

  // Compare UID
  for (byte i = 0; i < 4; i++) {
    if (mfrc522.uid.uidByte[i] != allowedUID[i]) {
      accessGranted = false;
      break;
    }
  }

  if (accessGranted) {
    Serial.println("Access Granted");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Granted");

    myServo.write(90); // Unlock
    delay(3000);
    myServo.write(0);  // Lock again

  } else {
    Serial.println("Access Denied");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Denied");
    delay(2000);
  }

  // Stop reading
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scan your card");
}
