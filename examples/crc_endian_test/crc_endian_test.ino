/*!
 * @file crc_endian_test.ino
 *
 * Test different CRC endianness possibilities for ADS122C04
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
  
  Serial.println(F("CRC16 Endianness Test"));
  
  if (!ads.begin()) {
    Serial.println(F("Failed to initialize ADS122C04!"));
    while (1) delay(10);
  }
  
  // Test with actual data from hardware debug session
  uint8_t test_data[] = {0x54, 0x15, 0xF5};
  uint16_t calculated_crc = ads.calculateCRC16(test_data, 3);
  
  // Received as: 0x32, 0x3C (bytes 3 and 4 from I2C)
  uint16_t received_crc_be = 0x323C; // Big-endian interpretation
  uint16_t received_crc_le = 0x3C32; // Little-endian interpretation
  
  Serial.println(F("Test with hardware data: 0x54 0x15 0xF5"));
  Serial.print(F("  Calculated CRC: 0x"));
  Serial.println(calculated_crc, HEX);
  Serial.println();
  
  Serial.print(F("  Received bytes from I2C: 0x32 0x3C"));
  Serial.println();
  Serial.print(F("  Big-endian (0x323C): "));
  Serial.print((calculated_crc == received_crc_be) ? F("MATCH") : F("NO MATCH"));
  Serial.println();
  Serial.print(F("  Little-endian (0x3C32): "));
  Serial.print((calculated_crc == received_crc_le) ? F("MATCH") : F("NO MATCH"));
  Serial.println();
  Serial.println();
  
  // Maybe the CRC is calculated on different data?
  // Test if CRC includes some additional byte or different ordering
  
  // Test 1: Maybe CRC includes a command byte or status
  uint8_t test_with_cmd[] = {0x10, 0x54, 0x15, 0xF5}; // Include RDATA command
  uint16_t crc_with_cmd = ads.calculateCRC16(test_with_cmd, 4);
  Serial.print(F("CRC with RDATA cmd (0x10 0x54 0x15 0xF5): 0x"));
  Serial.print(crc_with_cmd, HEX);
  Serial.print(F(" - Match: "));
  Serial.println((crc_with_cmd == received_crc_be || crc_with_cmd == received_crc_le) ? F("YES") : F("NO"));
  
  // Test 2: Maybe bytes are in different order  
  uint8_t test_reversed[] = {0xF5, 0x15, 0x54}; // Reverse order
  uint16_t crc_reversed = ads.calculateCRC16(test_reversed, 3);
  Serial.print(F("CRC with reversed data (0xF5 0x15 0x54): 0x"));
  Serial.print(crc_reversed, HEX);
  Serial.print(F(" - Match: "));
  Serial.println((crc_reversed == received_crc_be || crc_reversed == received_crc_le) ? F("YES") : F("NO"));
  
  // Test 3: Try with a different initial value
  Serial.println();
  Serial.println(F("Note: Current implementation uses:"));
  Serial.println(F("  Polynomial: 0x1021"));
  Serial.println(F("  Initial: 0xFFFF"));  
  Serial.println(F("  Bit order: MSB first"));
}

void loop() {
  delay(1000);
}