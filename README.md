# Smart Door Lock System Using Arduino and RFID 
An RFID-based Smart Door Lock System using Arduino, MFRC522, I2C LCD, and Servo motor for automated access control
Smart Door Lock System using Arduino and RFID

This is an Arduino-based Smart Door Lock System that uses an RFID reader to control a physical sliding door bolt. When an authorized RFID card or tag is scanned, the servo motor pulls the door latch open for 3 seconds and automatically locks it again. The system status is displayed on a 16x2 I2C LCD screen.

Project Setup


Components Used

• Arduino Uno
• MFRC522 RFID Reader Module with RFID Card/Tag
• 16x2 LCD Display with I2C Module (Address: 0x27)
• SG90 Micro Servo Motor
• Metal Sliding Door Bolt (Latch)
• Breadboard and Jumper Wires

Pin Connections


Component	Module Pin	Arduino Pin
MFRC522 RFID
	SDA (SS)	D10
MFRC522 RFID
	SCK	D13
MFRC522 RFID
	MOSI	D11
MFRC522 RFID
	MISO	D12
MFRC522 RFID
	RST	D8
MFRC522 RFID
	3.3V / GND	3.3V / GND
SG90 Servo
	Signal	D6
SG90 Servo
	VCC / GND	5V / GND
I2C LCD
	SDA	A4
I2C LCD
	SCL	A5
I2C LCD
	VCC / GND	5V / GND


Libraries Required

Before uploading the code, make sure these libraries are installed in the Arduino IDE:
• MFRC522
• LiquidCrystal_I2C
• Servo (built-in)

How It Works

1. When powered on, the servo stays at 0 degrees (locked position) and the LCD shows "Scan your card".
2. Once an RFID card is placed near the MFRC522 sensor, the Arduino reads its UID and displays "Checking...".
3. If the card UID matches the authorized UID stored in the code, the LCD displays "Access Granted" and the servo rotates to 90 degrees to unlock the latch for 3 seconds.
4. After 3 seconds, the servo moves back to 0 degrees to lock the door again.
5. If an unknown card is scanned, the LCD displays "Access Denied" and the door stays locked.
