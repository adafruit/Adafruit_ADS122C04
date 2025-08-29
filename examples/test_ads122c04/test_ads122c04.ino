/*!
 * @file test_ads122c04.ino
 *
 * Basic test example for the ADS122C04 24-bit ADC
 *
 * Written by Limor "ladyada" Fried with assistance from Claude Code
 * for Adafruit Industries.
 *
 * MIT license, check license.txt for more information
 */

#include <Adafruit_ADS122C04.h>

Adafruit_ADS122C04 ads;

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);
  
  Serial.println("Adafruit ADS122C04 test!");

  if (!ads.begin()) {
    Serial.println("Failed to initialize ADS122C04! Check wiring.");
    while (1) delay(10);
  }
  
  Serial.println("ADS122C04 found and initialized successfully!");
}

void loop() {
  Serial.println("ADS122C04 test loop...");
  delay(1000);
}