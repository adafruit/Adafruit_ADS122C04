/*!
 * @file crc_manual_test.ino
 *
 * Manual test of CRC16 calculation with actual hardware data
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
  
  Serial.println(F("CRC16 Manual Test"));
  
  if (!ads.begin()) {
    Serial.println(F("Failed to initialize ADS122C04!"));
    while (1) delay(10);
  }
  
  // Test with actual data from hardware debug session
  uint8_t test_data1[] = {0x54, 0x15, 0xF5};
  uint16_t calculated_crc1 = ads.calculateCRC16(test_data1, 3);
  uint16_t received_crc1 = 0x323C;
  
  Serial.println(F("Test 1 from hardware:"));
  Serial.print(F("  Data: 0x54 0x15 0xF5"));
  Serial.print(F("  Calculated CRC: 0x"));
  Serial.println(calculated_crc1, HEX);
  Serial.print(F("  Received CRC: 0x"));
  Serial.println(received_crc1, HEX);
  Serial.print(F("  Match: "));
  Serial.println((calculated_crc1 == received_crc1) ? F("YES") : F("NO"));
  Serial.println();
  
  uint8_t test_data2[] = {0x54, 0x19, 0x92};
  uint16_t calculated_crc2 = ads.calculateCRC16(test_data2, 3);
  uint16_t received_crc2 = 0x6B10;
  
  Serial.println(F("Test 2 from hardware:"));
  Serial.print(F("  Data: 0x54 0x19 0x92"));
  Serial.print(F("  Calculated CRC: 0x"));
  Serial.println(calculated_crc2, HEX);
  Serial.print(F("  Received CRC: 0x"));
  Serial.println(received_crc2, HEX);
  Serial.print(F("  Match: "));
  Serial.println((calculated_crc2 == received_crc2) ? F("YES") : F("NO"));
  Serial.println();
  
  uint8_t test_data3[] = {0x54, 0x1A, 0x73};
  uint16_t calculated_crc3 = ads.calculateCRC16(test_data3, 3);
  uint16_t received_crc3 = 0xD34C;
  
  Serial.println(F("Test 3 from hardware:"));
  Serial.print(F("  Data: 0x54 0x1A 0x73"));
  Serial.print(F("  Calculated CRC: 0x"));
  Serial.println(calculated_crc3, HEX);
  Serial.print(F("  Received CRC: 0x"));
  Serial.println(received_crc3, HEX);
  Serial.print(F("  Match: "));
  Serial.println((calculated_crc3 == received_crc3) ? F("YES") : F("NO"));
  Serial.println();
  
  Serial.println(F("If none match, there might be an issue with:"));
  Serial.println(F("1. CRC polynomial"));
  Serial.println(F("2. Initial value"));
  Serial.println(F("3. Bit ordering"));
  Serial.println(F("4. Data ordering"));
}

void loop() {
  delay(1000);
}