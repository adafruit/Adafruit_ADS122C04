/*!
 * @file sps_test.ino
 *
 * SPS performance test for the ADS122C04 24-bit ADC
 * Tests all data rates with and without turbo mode
 *
 * Written by Limor "ladyada" Fried with assistance from Claude Code
 * for Adafruit Industries.
 *
 * MIT license, check license.txt for more information
 */

#include <Adafruit_ADS122C04.h>
#include <Wire.h>

Adafruit_ADS122C04 ads;

// Test configuration
ads122c04_rate_t test_rates[] = {
  ADS122C04_RATE_20SPS,
  ADS122C04_RATE_45SPS,
  ADS122C04_RATE_90SPS,
  ADS122C04_RATE_175SPS,
  ADS122C04_RATE_330SPS,
  ADS122C04_RATE_600SPS,
  ADS122C04_RATE_1000SPS
};

const char* rate_names[] = {
  "20 SPS",
  "45 SPS", 
  "90 SPS",
  "175 SPS",
  "330 SPS",
  "600 SPS",
  "1000 SPS"
};

int current_test = 0;
bool turbo_mode = false;
unsigned long test_start_time = 0;
unsigned long last_reading_time = 0;
int reading_count = 0;
float total_sps = 0;
int sps_measurements = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);
  
  Serial.println(F("ADS122C04 SPS Performance Test"));
  Serial.println(F("Testing all data rates with continuous mode"));

  if (!ads.begin()) {
    Serial.println(F("Failed to initialize ADS122C04! Check wiring."));
    while (1) delay(10);
  }
  
  Serial.println(F("ADS122C04 initialized successfully!"));
  
  // Speed up I2C to 400Kbit/s
  Wire.setClock(400000);
  Serial.print(F("I2C clock: "));
  Serial.print(Wire.getClock());
  Serial.println(F(" Hz"));

  // Configure for optimal performance
  ads.setMux(ADS122C04_MUX_AIN0);
  ads.setGain(ADS122C04_GAIN_1);
  ads.enablePGA(false);
  ads.enableTempSensor(false);
  ads.setContinuousMode(true);
  ads.enableDataCounter(false);
  ads.setCRCMode(ADS122C04_CRC_DISABLED);
  ads.enableBurnOutCurrent(false);
  ads.setIDACCurrent(ADS122C04_IDAC_OFF);
  ads.setIDAC1Route(ADS122C04_IDAC_ROUTE_DISABLED);
  ads.setIDAC2Route(ADS122C04_IDAC_ROUTE_DISABLED);
  
  Serial.println(F("Configuration complete"));
  Serial.println(F("Starting test in 2 seconds..."));
  delay(2000);
  
  startNextTest();
}

void startNextTest() {
  if (current_test >= 7) {
    if (!turbo_mode) {
      // Switch to turbo mode and restart
      turbo_mode = true;
      current_test = 0;
      Serial.println(F("\n=== SWITCHING TO TURBO MODE ===\n"));
    } else {
      // All tests complete
      Serial.println(F("\n=== ALL TESTS COMPLETE ==="));
      while(1) delay(1000);
    }
  }
  
  // Reset counters
  reading_count = 0;
  total_sps = 0;
  sps_measurements = 0;
  test_start_time = millis();
  
  // Configure for this test
  ads.setTurboMode(turbo_mode);
  ads.setDataRate(test_rates[current_test]);
  
  Serial.print(F("Testing "));
  Serial.print(rate_names[current_test]);
  if (turbo_mode) {
    Serial.print(F(" + Turbo"));
  }
  Serial.println(F(" - collecting 50 samples..."));
  
  // Start continuous conversion
  ads.startSync();
}

void loop() {
  if (ads.isDataReady()) {
    unsigned long current_time = millis();
    uint32_t data = ads.readData();
    
    reading_count++;
    
    if (reading_count > 1) {
      unsigned long interval = current_time - last_reading_time;
      if (interval > 0) {  // Avoid division by zero
        float sps = 1000.0 / interval;
        total_sps += sps;
        sps_measurements++;
      }
    }
    
    last_reading_time = current_time;
    
    // After 50 readings, calculate average and move to next test
    if (reading_count >= 50) {
      unsigned long total_time = current_time - test_start_time;
      float avg_sps_from_intervals = total_sps / sps_measurements;
      float avg_sps_from_total_time = (reading_count - 1) * 1000.0 / total_time;
      
      Serial.print(F("  Average SPS (interval): "));
      Serial.print(avg_sps_from_intervals, 1);
      Serial.print(F(" | Average SPS (total time): "));
      Serial.print(avg_sps_from_total_time, 1);
      Serial.print(F(" | Expected: "));
      
      // Calculate expected rate
      int base_rate;
      switch(test_rates[current_test]) {
        case ADS122C04_RATE_20SPS: base_rate = 20; break;
        case ADS122C04_RATE_45SPS: base_rate = 45; break;
        case ADS122C04_RATE_90SPS: base_rate = 90; break;
        case ADS122C04_RATE_175SPS: base_rate = 175; break;
        case ADS122C04_RATE_330SPS: base_rate = 330; break;
        case ADS122C04_RATE_600SPS: base_rate = 600; break;
        case ADS122C04_RATE_1000SPS: base_rate = 1000; break;
        default: base_rate = 0; break;
      }
      
      int expected_rate = turbo_mode ? base_rate * 2 : base_rate;
      Serial.print(expected_rate);
      Serial.println(F(" SPS"));
      
      current_test++;
      delay(1000);  // Brief pause between tests
      startNextTest();
    }
  }
}