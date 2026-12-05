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

// Number of samples collected per test
const int SAMPLES = 200;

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
unsigned long t_first = 0;       // micros() at first sample of the test
unsigned long t_last = 0;        // micros() at most recent sample
unsigned long max_interval = 0;  // longest gap between samples, in us
int reading_count = 0;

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

  // Reset counters. Timing starts at the first sample, not here, so
  // the setup below is excluded from the measurement.
  reading_count = 0;
  max_interval = 0;

  // Configure for this test
  ads.setTurboMode(turbo_mode);
  ads.setDataRate(test_rates[current_test]);
  
  Serial.print(F("Testing "));
  Serial.print(rate_names[current_test]);
  if (turbo_mode) {
    Serial.print(F(" + Turbo"));
  }
  Serial.print(F(" - collecting "));
  Serial.print(SAMPLES);
  Serial.println(F(" samples..."));

  // Start continuous conversion
  ads.startSync();
}

void loop() {
  if (ads.isDataReady()) {
    unsigned long now = micros();
    uint32_t data = ads.readData();

    if (reading_count == 0) {
      t_first = now;  // clock starts at the first sample
    } else {
      unsigned long interval = now - t_last;
      if (interval > max_interval) max_interval = interval;
    }
    t_last = now;
    reading_count++;

    // After SAMPLES readings, calculate the rate and move to next test
    if (reading_count >= SAMPLES) {
      // N samples span N-1 intervals, measured first sample to last
      float sps = (reading_count - 1) * 1e6 / (float)(t_last - t_first);

      Serial.print(F("  Measured SPS: "));
      Serial.print(sps, 1);
      Serial.print(F(" | Max interval: "));
      Serial.print(max_interval);
      Serial.print(F(" us | Expected: "));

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