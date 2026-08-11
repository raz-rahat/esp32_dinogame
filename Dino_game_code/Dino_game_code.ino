#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>

// --- User config: change pins to match your wiring ---
#define TOUCH_SENSOR_PIN 15  // now used as the push button (jump) pin
#define BUZZER_PIN 12
// ----------------------------------------------------

#include "t-rex-duino.h"

void setup() {
  Serial.begin(9600);
  Serial.println("=== DINO GAME - BUTTON BUILD v3 - GPIO5 ===");
  Wire.begin(8, 9);  // ESP32-S3 has no GPIO22, so SDA=8, SCL=9 are used instead
  pinMode(TOUCH_SENSOR_PIN, INPUT);  // TTP223 module drives the line itself (no pull-up needed)
  pinMode(BUZZER_PIN, OUTPUT);
}

unsigned long _lastDebugPrint = 0;

void loop() {
  runDinoGame();
}