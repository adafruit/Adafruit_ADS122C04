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
  
  Serial.println(F("Adafruit ADS122C04 test!"));

  if (!ads.begin()) {
    Serial.println(F("Failed to initialize ADS122C04! Check wiring."));
    while (1) delay(10);
  }
  
  Serial.println(F("ADS122C04 found and initialized successfully!"));
  
  Serial.print(F("Setting mux to AIN0 single-ended... "));
  if (ads.setMux(ADS122C04_MUX_AIN0)) {
    Serial.println(F("OK"));
    
    ads122c04_mux_t mux = ads.getMux();
    Serial.print(F("Current mux setting: "));
    switch(mux) {
      case ADS122C04_MUX_AIN0_AIN1: Serial.println(F("AIN0-AIN1 differential")); break;
      case ADS122C04_MUX_AIN0_AIN2: Serial.println(F("AIN0-AIN2 differential")); break;
      case ADS122C04_MUX_AIN0_AIN3: Serial.println(F("AIN0-AIN3 differential")); break;
      case ADS122C04_MUX_AIN1_AIN0: Serial.println(F("AIN1-AIN0 differential")); break;
      case ADS122C04_MUX_AIN1_AIN2: Serial.println(F("AIN1-AIN2 differential")); break;
      case ADS122C04_MUX_AIN1_AIN3: Serial.println(F("AIN1-AIN3 differential")); break;
      case ADS122C04_MUX_AIN2_AIN3: Serial.println(F("AIN2-AIN3 differential")); break;
      case ADS122C04_MUX_AIN3_AIN2: Serial.println(F("AIN3-AIN2 differential")); break;
      case ADS122C04_MUX_AIN0: Serial.println(F("AIN0 single-ended")); break;
      case ADS122C04_MUX_AIN1: Serial.println(F("AIN1 single-ended")); break;
      case ADS122C04_MUX_AIN2: Serial.println(F("AIN2 single-ended")); break;
      case ADS122C04_MUX_AIN3: Serial.println(F("AIN3 single-ended")); break;
      case ADS122C04_MUX_REFPN_4: Serial.println(F("(REFP-REFN)/4 monitor")); break;
      case ADS122C04_MUX_SUPPLY_4: Serial.println(F("(AVDD-AVSS)/4 monitor")); break;
      case ADS122C04_MUX_SHORTED: Serial.println(F("Inputs shorted")); break;
      default: Serial.println(F("Unknown")); break;
    }
  } else {
    Serial.println(F("FAILED"));
  }
  
  Serial.print(F("Setting gain to 1... "));
  if (ads.setGain(ADS122C04_GAIN_1)) {
    Serial.println(F("OK"));
    
    ads122c04_gain_t gain = ads.getGain();
    Serial.print(F("Current gain setting: "));
    switch(gain) {
      case ADS122C04_GAIN_1: Serial.println(F("Gain = 1")); break;
      case ADS122C04_GAIN_2: Serial.println(F("Gain = 2")); break;
      case ADS122C04_GAIN_4: Serial.println(F("Gain = 4")); break;
      case ADS122C04_GAIN_8: Serial.println(F("Gain = 8")); break;
      case ADS122C04_GAIN_16: Serial.println(F("Gain = 16")); break;
      case ADS122C04_GAIN_32: Serial.println(F("Gain = 32")); break;
      case ADS122C04_GAIN_64: Serial.println(F("Gain = 64")); break;
      case ADS122C04_GAIN_128: Serial.println(F("Gain = 128")); break;
      default: Serial.println(F("Unknown")); break;
    }
  } else {
    Serial.println(F("FAILED"));
  }
  
  Serial.print(F("Disabling PGA... "));
  if (ads.enablePGA(false)) {
    Serial.println(F("OK"));
  } else {
    Serial.println(F("FAILED"));
  }
  
  Serial.print(F("PGA is now: "));
  Serial.println(ads.isPGAEnabled() ? F("Enabled") : F("Disabled"));
  
  ads.enableTempSensor(false);
  Serial.print(F("Temp sensor: "));
  Serial.println(ads.isTempSensorEnabled() ? F("Enabled") : F("Disabled"));
  
  ads.setContinuousMode(true);
  Serial.print(F("Continuous mode: "));
  Serial.println(ads.getContinuousMode() ? F("Enabled") : F("Disabled"));
  
  ads.setTurboMode(false);
  Serial.print(F("Turbo mode: "));
  Serial.println(ads.getTurboMode() ? F("Enabled") : F("Disabled"));
  
  ads.setDataRate(ADS122C04_RATE_20SPS);
  Serial.print(F("Data rate: "));
  ads122c04_rate_t rate = ads.getDataRate();
  switch(rate) {
    case ADS122C04_RATE_20SPS: Serial.println(F("20/40 SPS")); break;
    case ADS122C04_RATE_45SPS: Serial.println(F("45/90 SPS")); break;
    case ADS122C04_RATE_90SPS: Serial.println(F("90/180 SPS")); break;
    case ADS122C04_RATE_175SPS: Serial.println(F("175/350 SPS")); break;
    case ADS122C04_RATE_330SPS: Serial.println(F("330/660 SPS")); break;
    case ADS122C04_RATE_600SPS: Serial.println(F("600/1200 SPS")); break;
    case ADS122C04_RATE_1000SPS: Serial.println(F("1000/2000 SPS")); break;
    default: Serial.println(F("Unknown")); break;
  }
  
  ads.enableDataCounter(false);
  Serial.print(F("Data counter: "));
  Serial.println(ads.isDataCounterEnabled() ? F("Enabled") : F("Disabled"));
  
  // CRC functionality verified - keeping disabled for normal operation
  ads.setCRCMode(ADS122C04_CRC_DISABLED);
  Serial.print(F("CRC mode: "));
  ads122c04_crc_t crc = ads.getCRCMode();
  switch(crc) {
    case ADS122C04_CRC_DISABLED: Serial.println(F("Disabled")); break;
    case ADS122C04_CRC_INVERTED: Serial.println(F("Inverted")); break;
    case ADS122C04_CRC_CRC16: Serial.println(F("CRC16")); break;
    default: Serial.println(F("Unknown")); break;
  }
  
  ads.enableBurnOutCurrent(false);
  Serial.print(F("Burn-out current: "));
  Serial.println(ads.isBurnOutCurrentEnabled() ? F("Enabled") : F("Disabled"));
  
  ads.setIDACCurrent(ADS122C04_IDAC_OFF);
  Serial.print(F("IDAC current: "));
  ads122c04_idac_t idac = ads.getIDACCurrent();
  switch(idac) {
    case ADS122C04_IDAC_OFF: Serial.println(F("Off")); break;
    case ADS122C04_IDAC_10UA: Serial.println(F("10 µA")); break;
    case ADS122C04_IDAC_50UA: Serial.println(F("50 µA")); break;
    case ADS122C04_IDAC_100UA: Serial.println(F("100 µA")); break;
    case ADS122C04_IDAC_250UA: Serial.println(F("250 µA")); break;
    case ADS122C04_IDAC_500UA: Serial.println(F("500 µA")); break;
    case ADS122C04_IDAC_1000UA: Serial.println(F("1000 µA")); break;
    case ADS122C04_IDAC_1500UA: Serial.println(F("1500 µA")); break;
    default: Serial.println(F("Unknown")); break;
  }
  
  ads.setIDAC1Route(ADS122C04_IDAC_ROUTE_DISABLED);
  Serial.print(F("IDAC1 route: "));
  ads122c04_idac_route_t route1 = ads.getIDAC1Route();
  switch(route1) {
    case ADS122C04_IDAC_ROUTE_DISABLED: Serial.println(F("Disabled")); break;
    case ADS122C04_IDAC_ROUTE_AIN0: Serial.println(F("AIN0")); break;
    case ADS122C04_IDAC_ROUTE_AIN1: Serial.println(F("AIN1")); break;
    case ADS122C04_IDAC_ROUTE_AIN2: Serial.println(F("AIN2")); break;
    case ADS122C04_IDAC_ROUTE_AIN3: Serial.println(F("AIN3")); break;
    case ADS122C04_IDAC_ROUTE_REFP: Serial.println(F("REFP")); break;
    case ADS122C04_IDAC_ROUTE_REFN: Serial.println(F("REFN")); break;
    default: Serial.println(F("Unknown")); break;
  }
  
  ads.setIDAC2Route(ADS122C04_IDAC_ROUTE_DISABLED);
  Serial.print(F("IDAC2 route: "));
  ads122c04_idac_route_t route2 = ads.getIDAC2Route();
  switch(route2) {
    case ADS122C04_IDAC_ROUTE_DISABLED: Serial.println(F("Disabled")); break;
    case ADS122C04_IDAC_ROUTE_AIN0: Serial.println(F("AIN0")); break;
    case ADS122C04_IDAC_ROUTE_AIN1: Serial.println(F("AIN1")); break;
    case ADS122C04_IDAC_ROUTE_AIN2: Serial.println(F("AIN2")); break;
    case ADS122C04_IDAC_ROUTE_AIN3: Serial.println(F("AIN3")); break;
    case ADS122C04_IDAC_ROUTE_REFP: Serial.println(F("REFP")); break;
    case ADS122C04_IDAC_ROUTE_REFN: Serial.println(F("REFN")); break;
    default: Serial.println(F("Unknown")); break;
  }
  
  Serial.println(F("Setup complete - using continuous mode"));
  
  // Start continuous conversion
  ads.startSync();
}

void loop() {
  if (ads.isDataReady()) {
    int32_t raw_data = ads.readData();
    float voltage = ads.convertToVoltage(raw_data);
    
    // Check for communication error
    if (raw_data == 0xEE000000) {
      Serial.println(F("Error: Failed to read ADC data"));
      return;
    }
    
    // Get current settings for display
    ads122c04_gain_t gain_setting = ads.getGain();
    bool pga_enabled = ads.isPGAEnabled();
    ads122c04_mux_t mux_setting = ads.getMux();
    float effective_gain = ads.getEffectiveGain();
    ads122c04_crc_t crc_mode = ads.getCRCMode();
    bool data_valid = ads.getLastDataValid();
    
    Serial.print(F("ADC Data: 0x"));
    Serial.print((uint32_t)raw_data & 0xFFFFFF, HEX);
    Serial.print(F(" (Raw: "));
    Serial.print(raw_data);
    Serial.print(F(", Voltage: "));
    Serial.print(voltage, 6);
    Serial.print(F(" V, Effective Gain: "));
    Serial.print(effective_gain, 1);
    Serial.print(F(", PGA: "));
    Serial.print(pga_enabled ? F("ON") : F("OFF"));
    Serial.print(F(", MUX: "));
    bool is_single_ended = (mux_setting >= ADS122C04_MUX_AIN0 && mux_setting <= ADS122C04_MUX_AIN3);
    Serial.print(is_single_ended ? F("SE") : F("DIFF"));
    
    // Show CRC validation status if CRC is enabled
    if (crc_mode != ADS122C04_CRC_DISABLED) {
      Serial.print(F(", CRC: "));
      Serial.print(data_valid ? F("VALID") : F("INVALID"));
    }
    
    Serial.println(F(")"));
  }
}