/*!
 * @file crc_debug.ino
 *
 * Debug CRC16 calculation for ADS122C04 by manually testing CRC algorithm
 * against known test vectors from the datasheet
 *
 * Written by Limor "ladyada" Fried with assistance from Claude Code
 * for Adafruit Industries.
 *
 * MIT license, check license.txt for more information
 */

#include <Adafruit_ADS122C04.h>

Adafruit_ADS122C04 ads;

void testCRC16Algorithm() {
  Serial.println(F("Testing CRC16-CCITT algorithm with known values..."));
  
  // Test with simple data patterns to verify CRC implementation
  uint8_t test1[] = {0x00, 0x00, 0x00};
  uint16_t crc1 = ads.calculateCRC16(test1, 3);
  Serial.print(F("CRC of {0x00, 0x00, 0x00} = 0x"));
  Serial.println(crc1, HEX);
  
  uint8_t test2[] = {0xFF, 0xFF, 0xFF};
  uint16_t crc2 = ads.calculateCRC16(test2, 3);
  Serial.print(F("CRC of {0xFF, 0xFF, 0xFF} = 0x"));
  Serial.println(crc2, HEX);
  
  uint8_t test3[] = {0x01, 0x02, 0x03};
  uint16_t crc3 = ads.calculateCRC16(test3, 3);
  Serial.print(F("CRC of {0x01, 0x02, 0x03} = 0x"));
  Serial.println(crc3, HEX);
  
  Serial.println();
}

void testCRC16Mode() {
  Serial.println(F("Testing CRC16 mode with live data..."));
  
  // Set CRC16 mode
  if (!ads.setCRCMode(ADS122C04_CRC_CRC16)) {
    Serial.println(F("Failed to set CRC16 mode"));
    return;
  }
  
  // Wait for data to be ready
  delay(500);
  
  // Test a few readings
  for (int i = 0; i < 3; i++) {
    Serial.print(F("Reading "));
    Serial.print(i + 1);
    Serial.print(F(": "));
    
    int32_t data = ads.readData();
    bool valid = ads.getLastDataValid();
    
    Serial.print(F("Data=0x"));
    Serial.print((uint32_t)data & 0xFFFFFF, HEX);
    Serial.print(F(", Valid="));
    Serial.println(valid ? F("YES") : F("NO"));
    
    delay(1000);
  }
  
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);
  
  Serial.println(F("ADS122C04 CRC16 Debug Test"));
  Serial.println();

  if (!ads.begin()) {
    Serial.println(F("Failed to initialize ADS122C04! Check wiring."));
    while (1) delay(10);
  }
  
  Serial.println(F("ADS122C04 initialized successfully"));
  
  // Basic setup
  ads.enableTempSensor(false);
  ads.setMux(ADS122C04_MUX_AIN0_AIN1);
  ads.setGain(ADS122C04_GAIN_1);
  ads.enablePGA(true);
  ads.setVoltageReference(ADS122C04_VREF_INTERNAL);
  ads.setContinuousMode(true);
  ads.setDataRate(ADS122C04_RATE_20SPS);
  ads.enableDataCounter(false); // Disable data counter
  
  ads.startSync();
  delay(200);
  
  Serial.println(F("Setup complete"));
  Serial.println();
  
  // Test the CRC algorithm first
  testCRC16Algorithm();
  
  // Test CRC16 mode
  testCRC16Mode();
}

void loop() {
  // Run tests once in setup
  delay(1000);
}