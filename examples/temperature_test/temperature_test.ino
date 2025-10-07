/*!
 * @file temperature_test.ino
 *
 * Simple temperature reading test for the ADS122C04 24-bit ADC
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
  
  Serial.println(F("Adafruit ADS122C04 Temperature Test!"));

  if (!ads.begin()) {
    Serial.println(F("Failed to initialize ADS122C04! Check wiring."));
    while (1) delay(10);
  }
  
  Serial.println(F("ADS122C04 found and initialized successfully!"));
  
  // Enable temperature sensor mode
  Serial.print(F("Enabling temperature sensor... "));
  if (ads.enableTempSensor(true)) {
    Serial.println(F("OK"));
  } else {
    Serial.println(F("FAILED"));
    while (1) delay(10);
  }
  
  // Verify temperature sensor is enabled
  if (ads.isTempSensorEnabled()) {
    Serial.println(F("Temperature sensor is ENABLED"));
  } else {
    Serial.println(F("Temperature sensor is DISABLED"));
    while (1) delay(10);
  }
  
  // Set continuous mode for regular readings
  ads.setContinuousMode(true);
  Serial.println(F("Continuous mode enabled"));
  
  // Set a reasonable data rate
  ads.setDataRate(ADS122C04_RATE_20SPS);
  Serial.println(F("Data rate set to 20 SPS"));
  
  Serial.println(F("Setup complete - reading temperature"));
  Serial.println();
  
  // Start continuous conversion
  ads.startSync();
}

void loop() {
  if (ads.isDataReady()) {
    // Read temperature using the new temperature function
    float temperature = ads.readTemperature();
    
    // Check for communication error
    if (isnan(temperature)) {
      Serial.println(F("Error: Failed to read temperature data"));
      return;
    }
    
    // Display temperature reading
    Serial.print(F("Temperature: "));
    Serial.print(temperature, 3);
    Serial.println(F("°C"));
    
    // Also show raw data for debugging if needed
    int32_t raw_temp_data = ads.readData();
    if (raw_temp_data != 0xEE000000) {
      Serial.print(F("  Raw Data: 0x"));
      Serial.print((uint32_t)raw_temp_data & 0xFFFFFF, HEX);
      Serial.print(F(" ("));
      Serial.print(raw_temp_data);
      Serial.println(F(" counts)"));
    }
  }
  
  delay(1000); // Read once per second
}