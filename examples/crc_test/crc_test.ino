/*!
 * @file crc_test.ino
 *
 * Simple CRC and data integrity test for the ADS122C04 24-bit ADC
 * Tests all three CRC modes with automatic validation in the library
 *
 * Written by Limor "ladyada" Fried with assistance from Claude Code
 * for Adafruit Industries.
 *
 * MIT license, check license.txt for more information
 */

#include <Adafruit_ADS122C04.h>

Adafruit_ADS122C04 ads;

void testCRCMode(ads122c04_crc_t mode, const char* modeName) {
  Serial.println(F("========================================"));
  Serial.print(F("Testing CRC Mode: "));
  Serial.println(modeName);
  Serial.println(F("========================================"));
  
  // Set the CRC mode
  if (!ads.setCRCMode(mode)) {
    Serial.println(F("Failed to set CRC mode!"));
    return;
  }
  
  // Verify the mode was set
  ads122c04_crc_t currentMode = ads.getCRCMode();
  if (currentMode != mode) {
    Serial.print(F("CRC mode mismatch! Expected: "));
    Serial.print((int)mode);
    Serial.print(F(", Got: "));
    Serial.println((int)currentMode);
    return;
  }
  
  Serial.println(F("CRC mode set successfully"));
  delay(100); // Let settings take effect
  
  // Take several readings to test consistency and validation
  int valid_count = 0;
  int total_count = 5; // Reduced for debugging
  
  for (int i = 0; i < total_count; i++) {
    Serial.print(F("Reading "));
    Serial.print(i + 1);
    Serial.print(F(": "));
    
    if (mode == ADS122C04_CRC_CRC16) {
      // Debug CRC16 mode - just use library validation but show more detail
      Serial.println();
      int32_t data = ads.readData();
      bool is_valid = ads.getLastDataValid();
      
      Serial.print(F("  Library result: "));
      if (is_valid) {
        Serial.print(F("VALID - 0x"));
        Serial.print((uint32_t)data & 0xFFFFFF, HEX);
        Serial.print(F(" ("));
        Serial.print(data);
        Serial.println(F(" counts)"));
        valid_count++;
      } else {
        Serial.println(F("INVALID - CRC mismatch detected"));
      }
    } else {
      // Normal testing for other modes
      int32_t data = ads.readData();
      bool is_valid = ads.getLastDataValid();
      
      if (data == 0xEE000000 || !is_valid) {
        Serial.println(F("INVALID or ERROR"));
      } else {
        Serial.print(F("0x"));
        Serial.print((uint32_t)data & 0xFFFFFF, HEX);
        Serial.print(F(" ("));
        Serial.print(data);
        Serial.print(F(" counts) - VALID"));
        valid_count++;
      }
      Serial.println();
    }
    
    delay(500);
  }
  
  Serial.print(F("Summary: "));
  Serial.print(valid_count);
  Serial.print(F("/"));
  Serial.print(total_count);
  Serial.print(F(" readings valid ("));
  Serial.print((valid_count * 100) / total_count);
  Serial.println(F("%)"));
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);
  
  Serial.println(F("Adafruit ADS122C04 CRC Test!"));
  Serial.println();

  if (!ads.begin()) {
    Serial.println(F("Failed to initialize ADS122C04! Check wiring."));
    while (1) delay(10);
  }
  
  Serial.println(F("ADS122C04 found and initialized successfully!"));
  
  // Set up for normal ADC readings
  ads.enableTempSensor(false);
  ads.setMux(ADS122C04_MUX_AIN0_AIN1); // Differential AIN0-AIN1
  ads.setGain(ADS122C04_GAIN_1);
  ads.enablePGA(true);
  ads.setVoltageReference(ADS122C04_VREF_INTERNAL);
  ads.setContinuousMode(true);
  ads.setDataRate(ADS122C04_RATE_20SPS);
  
  // IMPORTANT: Disable data counter to avoid interfering with CRC bytes
  ads.enableDataCounter(false);
  Serial.println(F("Data counter disabled for clean CRC testing"));
  
  Serial.println(F("Configuration complete - starting CRC tests"));
  Serial.println();
  
  // Start conversion
  ads.startSync();
  delay(200); // Wait for first conversion
}

void loop() {
  // Test all three CRC modes
  testCRCMode(ADS122C04_CRC_DISABLED, "Disabled (Normal)");
  testCRCMode(ADS122C04_CRC_INVERTED, "Inverted Data Validation");
  testCRCMode(ADS122C04_CRC_CRC16, "CRC16 Checksum Validation");
  
  Serial.println(F("All CRC tests complete. Restarting in 5 seconds..."));
  Serial.println();
  delay(5000);
}