#include <Arduino.h>
#include <TMCStepper.h>

constexpr uint8_t PIN_EN = 4, PIN_TX = 17, PIN_RX = 18;

void setup() {
  pinMode(PIN_EN, OUTPUT);
  digitalWrite(PIN_EN, HIGH);          // tắt driver
  Serial.begin(115200);
  delay(1000);
  Serial1.begin(115200, SERIAL_8N1, PIN_RX, PIN_TX);
}

void loop() {
  for (uint8_t a = 0; a < 4; a++) {
    TMC2209Stepper d(&Serial1, 0.11f, a);
    d.begin();
    Serial.printf("dia chi %u -> version 0x%02X\n", a, d.version());
    delay(200);
  }
  Serial.println("---");
  delay(2000);
}