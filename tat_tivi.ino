#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>

const uint16_t kIrLedPin = 4;   // Chân DAT nối GPIO 4
const uint8_t kButtonPin = 9;   // Nút BOOT là GPIO 9
const uint8_t kLedPin = 8;      // Đèn LED trên mạch là GPIO 8

IRsend irsend(kIrLedPin);

void setup() {
  Serial.begin(115200);
  irsend.begin();
  pinMode(kButtonPin, INPUT_PULLUP);
  pinMode(kLedPin, OUTPUT);
  digitalWrite(kLedPin, HIGH);
}

void blinkLed() {
  digitalWrite(kLedPin, LOW);
  delay(30);
  digitalWrite(kLedPin, HIGH);
}

void sendAllTVPowerCodes() {
  irsend.sendSAMSUNG(0xE0E040BF, 32); blinkLed(); delay(150);
  irsend.sendNEC(0x20DF10EF, 32); blinkLed(); delay(150);
  for (int i = 0; i < 3; i++) { irsend.sendSony(0xA90, 12); delay(40); }
  blinkLed(); delay(150);
  irsend.sendNEC(0x40BE629D, 32); blinkLed(); delay(150);
  irsend.sendNEC(0x00FF00FF, 32); blinkLed(); delay(150);
  irsend.sendNEC(0x02FD48B7, 32); blinkLed(); delay(150);
  irsend.sendPanasonic(0x4004, 0x100BCBD); blinkLed(); delay(150);
  irsend.sendSharpRaw(0x41A2, 15); blinkLed(); delay(150);
  irsend.sendRC5(0x00C, 12); blinkLed(); delay(150);
  irsend.sendRC5(0x80C, 12); blinkLed(); delay(150);
  irsend.sendNEC(0x807F02FD, 32); blinkLed(); delay(150);
}

void loop() {
  if (digitalRead(kButtonPin) == LOW) {
    delay(50);
    if (digitalRead(kButtonPin) == LOW) {
      sendAllTVPowerCodes();
      while (digitalRead(kButtonPin) == LOW) { delay(10); }
    }
  }
}
