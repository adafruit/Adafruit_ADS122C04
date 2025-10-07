/*!
 * @file Adafruit_ADS122C04.cpp
 *
 * @mainpage Adafruit ADS122C04 24-bit ADC library
 *
 * @section intro_sec Introduction
 *
 * This is a library for the Adafruit ADS122C04 24-bit ADC breakout
 *
 * Designed specifically to work with the Adafruit ADS122C04 breakout
 * ----> https://www.adafruit.com/product/4682
 *
 * This ADC uses I2C to communicate, 2 pins are required to interface.
 *
 * Adafruit invests time and resources providing this open source code,
 * please support Adafruit and open-source hardware by purchasing
 * products from Adafruit!
 *
 * @section author Author
 *
 * Written by Limor "ladyada" Fried with assistance from Claude Code
 * for Adafruit Industries.
 *
 * @section license License
 *
 * MIT license, all text above must be included in any redistribution
 */

#include "Adafruit_ADS122C04.h"

/*!
 * @brief Constructor for ADS122C04 class
 */
Adafruit_ADS122C04::Adafruit_ADS122C04() {
  i2c_dev = nullptr;
  generic_dev = nullptr;
  _ref_voltage = 2.048f;                  // Default internal reference
  _gain_value = 1;                        // Default gain
  _pga_enabled = false;                   // Default PGA disabled
  _mux_setting = ADS122C04_MUX_AIN0_AIN1; // Default differential
  _last_data_valid = true;                // Assume valid until proven otherwise
  _crc_mode = ADS122C04_CRC_DISABLED;     // Default CRC disabled
}

/*!
 * @brief Destructor for ADS122C04 class
 */
Adafruit_ADS122C04::~Adafruit_ADS122C04() {
  if (i2c_dev) {
    delete i2c_dev;
  }
  if (generic_dev) {
    delete generic_dev;
  }
}

/*!
 * @brief Initialize the ADS122C04 sensor
 * @param i2c_address The I2C address to use (default 0x40)
 * @param wire The I2C bus to use (default &Wire)
 * @return true if device found and initialized, false otherwise
 */
bool Adafruit_ADS122C04::begin(uint8_t i2c_address, TwoWire* wire) {
  if (i2c_dev) {
    delete i2c_dev;
  }

  i2c_dev = new Adafruit_I2CDevice(i2c_address, wire);

  if (!i2c_dev->begin()) {
    return false;
  }

  if (generic_dev) {
    delete generic_dev;
  }
  generic_dev = new Adafruit_GenericDevice(this, generic_read, generic_write,
                                           generic_readreg, generic_writereg);
  generic_dev->begin();

  if (!reset()) {
    return false;
  }

  // Update cached configuration for voltage calculations
  updateCachedConfig();
  return true;
}

/*!
 * @brief Reset the ADS122C04 device
 * @return true if reset command sent successfully, false otherwise
 */
bool Adafruit_ADS122C04::reset() {
  return writeCommand(ADS122C04_CMD_RESET);
}

/*!
 * @brief Enter power-down mode
 * @return true if powerdown command sent successfully, false otherwise
 */
bool Adafruit_ADS122C04::powerdown() {
  return writeCommand(ADS122C04_CMD_POWERDOWN);
}

/*!
 * @brief Start/sync conversion
 * @return true if start/sync command sent successfully, false otherwise
 */
bool Adafruit_ADS122C04::startSync() {
  return writeCommand(ADS122C04_CMD_STARTSYNC);
}

/*!
 * @brief Read ADC conversion data with automatic CRC/data integrity validation
 * @return 24-bit conversion result as signed int32_t, 0xEE000000 if read failed
 * or validation failed
 */
int32_t Adafruit_ADS122C04::readData() {
  uint8_t cmd = ADS122C04_CMD_RDATA;
  
  _last_data_valid = false;

  // Determine buffer size based on cached CRC mode
  uint8_t buffer_size;
  switch (_crc_mode) {
    case ADS122C04_CRC_DISABLED:
      buffer_size = 3; // 3 bytes data only
      break;
    case ADS122C04_CRC_INVERTED:
      buffer_size = 6; // 3 bytes data + 3 bytes inverted
      break;
    case ADS122C04_CRC_CRC16:
      buffer_size = 5; // 3 bytes data + 2 bytes CRC
      break;
    default:
      return 0xEE000000;
  }

  uint8_t buffer[6]; // Maximum possible size
  if (!i2c_dev->write_then_read(&cmd, 1, buffer, buffer_size)) {
    return 0xEE000000;
  }

  // Validate data integrity based on cached mode
  if (_crc_mode == ADS122C04_CRC_INVERTED) {
    // Validate inverted data
    for (int i = 0; i < 3; i++) {
      if (buffer[i] != (uint8_t)(~buffer[i + 3])) {
        return 0xEE000000; // Validation failed
      }
    }
  } else if (_crc_mode == ADS122C04_CRC_CRC16) {
    // Validate CRC16
    uint16_t received_crc = (buffer[3] << 8) | buffer[4];
    uint16_t calculated_crc = calculateCRC16(buffer, 3);
    if (received_crc != calculated_crc) {
      return 0xEE000000; // CRC validation failed
    }
  }

  _last_data_valid = true;

  // Extract and convert the 24-bit data (always in first 3 bytes)
  uint32_t raw_result = ((uint32_t)buffer[0] << 16) |
                        ((uint32_t)buffer[1] << 8) | (uint32_t)buffer[2];

  // Convert to signed 24-bit value
  int32_t signed_result;
  if (raw_result & 0x800000) {
    signed_result = (int32_t)(raw_result | 0xFF000000);
  } else {
    signed_result = (int32_t)raw_result;
  }

  return signed_result;
}

/*!
 * @brief Read a register value
 * @param regaddr Register address to read (0x00-0x03)
 * @param value Pointer to store the register value
 * @return true if read successful, false otherwise
 */
bool Adafruit_ADS122C04::readRegister(uint8_t regaddr, uint8_t* value) {
  uint8_t cmd = ADS122C04_CMD_RREG | ((regaddr & 0x03) << 2);

  return i2c_dev->write_then_read(&cmd, 1, value, 1);
}

/*!
 * @brief Write a value to a register
 * @param regaddr Register address to write (0x00-0x03)
 * @param value Value to write to the register
 * @return true if write successful, false otherwise
 */
bool Adafruit_ADS122C04::writeRegister(uint8_t regaddr, uint8_t value) {
  uint8_t buffer[2];
  buffer[0] = ADS122C04_CMD_WREG | ((regaddr & 0x03) << 2);
  buffer[1] = value;

  return i2c_dev->write(buffer, 2);
}

/*!
 * @brief Get a GenericDevice instance for BusIO register access
 * @return Pointer to GenericDevice instance
 */
Adafruit_GenericDevice* Adafruit_ADS122C04::getGenericDevice() {
  if (!generic_dev) {
    generic_dev = new Adafruit_GenericDevice(this, generic_read, generic_write,
                                             generic_readreg, generic_writereg);
    generic_dev->begin();
  }
  return generic_dev;
}

/*!
 * @brief Enable or disable temperature sensor mode
 * @param enable true to enable temperature sensor, false to disable
 * @return true if successful
 */
bool Adafruit_ADS122C04::enableTempSensor(bool enable) {
  Adafruit_BusIO_Register config1(generic_dev, ADS122C04_REG_CONFIG1);
  Adafruit_BusIO_RegisterBits ts_bit(&config1, 1, 0);
  return ts_bit.write(enable ? 1 : 0);
}

/*!
 * @brief Check if temperature sensor is enabled
 * @return true if temperature sensor is enabled
 */
bool Adafruit_ADS122C04::isTempSensorEnabled() {
  Adafruit_BusIO_Register config1(generic_dev, ADS122C04_REG_CONFIG1);
  Adafruit_BusIO_RegisterBits ts_bit(&config1, 1, 0);
  return ts_bit.read();
}

/*!
 * @brief Set voltage reference source
 * @param vref Voltage reference selection
 * @return true if successful
 */
bool Adafruit_ADS122C04::setVoltageReference(ads122c04_vref_t vref) {
  Adafruit_BusIO_Register config1(generic_dev, ADS122C04_REG_CONFIG1);
  Adafruit_BusIO_RegisterBits vref_bits(&config1, 2, 1);
  bool success = vref_bits.write((uint8_t)vref);
  if (success) {
    updateCachedConfig();
  }
  return success;
}

/*!
 * @brief Get voltage reference source
 * @return Current voltage reference selection
 */
ads122c04_vref_t Adafruit_ADS122C04::getVoltageReference() {
  Adafruit_BusIO_Register config1(generic_dev, ADS122C04_REG_CONFIG1);
  Adafruit_BusIO_RegisterBits vref_bits(&config1, 2, 1);
  return (ads122c04_vref_t)vref_bits.read();
}

/*!
 * @brief Set conversion mode
 * @param continuous true for continuous mode, false for single-shot
 * @return true if successful
 */
bool Adafruit_ADS122C04::setContinuousMode(bool continuous) {
  Adafruit_BusIO_Register config1(generic_dev, ADS122C04_REG_CONFIG1);
  Adafruit_BusIO_RegisterBits cm_bit(&config1, 1, 3);
  return cm_bit.write(continuous ? 1 : 0);
}

/*!
 * @brief Get conversion mode
 * @return true if continuous mode, false if single-shot
 */
bool Adafruit_ADS122C04::getContinuousMode() {
  Adafruit_BusIO_Register config1(generic_dev, ADS122C04_REG_CONFIG1);
  Adafruit_BusIO_RegisterBits cm_bit(&config1, 1, 3);
  return cm_bit.read();
}

/*!
 * @brief Set operating mode
 * @param turbo true for turbo mode, false for normal mode
 * @return true if successful
 */
bool Adafruit_ADS122C04::setTurboMode(bool turbo) {
  Adafruit_BusIO_Register config1(generic_dev, ADS122C04_REG_CONFIG1);
  Adafruit_BusIO_RegisterBits mode_bit(&config1, 1, 4);
  return mode_bit.write(turbo ? 1 : 0);
}

/*!
 * @brief Get operating mode
 * @return true if turbo mode, false if normal mode
 */
bool Adafruit_ADS122C04::getTurboMode() {
  Adafruit_BusIO_Register config1(generic_dev, ADS122C04_REG_CONFIG1);
  Adafruit_BusIO_RegisterBits mode_bit(&config1, 1, 4);
  return mode_bit.read();
}

/*!
 * @brief Set data rate
 * @param rate Data rate selection
 * @return true if successful
 */
bool Adafruit_ADS122C04::setDataRate(ads122c04_rate_t rate) {
  Adafruit_BusIO_Register config1(generic_dev, ADS122C04_REG_CONFIG1);
  Adafruit_BusIO_RegisterBits dr_bits(&config1, 3, 5);
  return dr_bits.write((uint8_t)rate);
}

/*!
 * @brief Get data rate
 * @return Current data rate selection
 */
ads122c04_rate_t Adafruit_ADS122C04::getDataRate() {
  Adafruit_BusIO_Register config1(generic_dev, ADS122C04_REG_CONFIG1);
  Adafruit_BusIO_RegisterBits dr_bits(&config1, 3, 5);
  return (ads122c04_rate_t)dr_bits.read();
}

/*!
 * @brief Check if new conversion data is ready
 * @return true if new data is ready
 */
bool Adafruit_ADS122C04::isDataReady() {
  Adafruit_BusIO_Register config2(generic_dev, ADS122C04_REG_CONFIG2);
  Adafruit_BusIO_RegisterBits drdy_bit(&config2, 1, 7);
  return drdy_bit.read();
}

/*!
 * @brief Enable or disable data counter
 * @param enable true to enable data counter
 * @return true if successful
 */
bool Adafruit_ADS122C04::enableDataCounter(bool enable) {
  Adafruit_BusIO_Register config2(generic_dev, ADS122C04_REG_CONFIG2);
  Adafruit_BusIO_RegisterBits dcnt_bit(&config2, 1, 6);
  return dcnt_bit.write(enable ? 1 : 0);
}

/*!
 * @brief Check if data counter is enabled
 * @return true if data counter is enabled
 */
bool Adafruit_ADS122C04::isDataCounterEnabled() {
  Adafruit_BusIO_Register config2(generic_dev, ADS122C04_REG_CONFIG2);
  Adafruit_BusIO_RegisterBits dcnt_bit(&config2, 1, 6);
  return dcnt_bit.read();
}

/*!
 * @brief Set CRC mode
 * @param crc CRC mode selection
 * @return true if successful
 */
bool Adafruit_ADS122C04::setCRCMode(ads122c04_crc_t crc) {
  Adafruit_BusIO_Register config2(generic_dev, ADS122C04_REG_CONFIG2);
  Adafruit_BusIO_RegisterBits crc_bits(&config2, 2, 4);
  bool success = crc_bits.write((uint8_t)crc);
  if (success) {
    _crc_mode = crc; // Update cache
  }
  return success;
}

/*!
 * @brief Get CRC mode
 * @return Current CRC mode selection
 */
ads122c04_crc_t Adafruit_ADS122C04::getCRCMode() {
  Adafruit_BusIO_Register config2(generic_dev, ADS122C04_REG_CONFIG2);
  Adafruit_BusIO_RegisterBits crc_bits(&config2, 2, 4);
  return (ads122c04_crc_t)crc_bits.read();
}

/*!
 * @brief Enable or disable burn-out current sources
 * @param enable true to enable 10µA burn-out current sources
 * @return true if successful
 */
bool Adafruit_ADS122C04::enableBurnOutCurrent(bool enable) {
  Adafruit_BusIO_Register config2(generic_dev, ADS122C04_REG_CONFIG2);
  Adafruit_BusIO_RegisterBits bcs_bit(&config2, 1, 3);
  return bcs_bit.write(enable ? 1 : 0);
}

/*!
 * @brief Check if burn-out current sources are enabled
 * @return true if burn-out current sources are enabled
 */
bool Adafruit_ADS122C04::isBurnOutCurrentEnabled() {
  Adafruit_BusIO_Register config2(generic_dev, ADS122C04_REG_CONFIG2);
  Adafruit_BusIO_RegisterBits bcs_bit(&config2, 1, 3);
  return bcs_bit.read();
}

/*!
 * @brief Set IDAC current
 * @param current IDAC current selection
 * @return true if successful
 */
bool Adafruit_ADS122C04::setIDACCurrent(ads122c04_idac_t current) {
  Adafruit_BusIO_Register config2(generic_dev, ADS122C04_REG_CONFIG2);
  Adafruit_BusIO_RegisterBits idac_bits(&config2, 3, 0);
  return idac_bits.write((uint8_t)current);
}

/*!
 * @brief Get IDAC current
 * @return Current IDAC current selection
 */
ads122c04_idac_t Adafruit_ADS122C04::getIDACCurrent() {
  Adafruit_BusIO_Register config2(generic_dev, ADS122C04_REG_CONFIG2);
  Adafruit_BusIO_RegisterBits idac_bits(&config2, 3, 0);
  return (ads122c04_idac_t)idac_bits.read();
}

/*!
 * @brief Set IDAC1 routing
 * @param route IDAC1 routing selection
 * @return true if successful
 */
bool Adafruit_ADS122C04::setIDAC1Route(ads122c04_idac_route_t route) {
  Adafruit_BusIO_Register config3(generic_dev, ADS122C04_REG_CONFIG3);
  Adafruit_BusIO_RegisterBits i1mux_bits(&config3, 3, 5);
  return i1mux_bits.write((uint8_t)route);
}

/*!
 * @brief Get IDAC1 routing
 * @return Current IDAC1 routing selection
 */
ads122c04_idac_route_t Adafruit_ADS122C04::getIDAC1Route() {
  Adafruit_BusIO_Register config3(generic_dev, ADS122C04_REG_CONFIG3);
  Adafruit_BusIO_RegisterBits i1mux_bits(&config3, 3, 5);
  return (ads122c04_idac_route_t)i1mux_bits.read();
}

/*!
 * @brief Set IDAC2 routing
 * @param route IDAC2 routing selection
 * @return true if successful
 */
bool Adafruit_ADS122C04::setIDAC2Route(ads122c04_idac_route_t route) {
  Adafruit_BusIO_Register config3(generic_dev, ADS122C04_REG_CONFIG3);
  Adafruit_BusIO_RegisterBits i2mux_bits(&config3, 3, 2);
  return i2mux_bits.write((uint8_t)route);
}

/*!
 * @brief Get IDAC2 routing
 * @return Current IDAC2 routing selection
 */
ads122c04_idac_route_t Adafruit_ADS122C04::getIDAC2Route() {
  Adafruit_BusIO_Register config3(generic_dev, ADS122C04_REG_CONFIG3);
  Adafruit_BusIO_RegisterBits i2mux_bits(&config3, 3, 2);
  return (ads122c04_idac_route_t)i2mux_bits.read();
}

/*!
 * @brief Set input multiplexer configuration
 * @param mux Input multiplexer selection
 * @return true if successful
 */
bool Adafruit_ADS122C04::setMux(ads122c04_mux_t mux) {
  Adafruit_BusIO_Register config0(generic_dev, ADS122C04_REG_CONFIG0);
  Adafruit_BusIO_RegisterBits mux_bits(&config0, 4, 4);
  bool success = mux_bits.write((uint8_t)mux);
  if (success) {
    updateCachedConfig();
  }
  return success;
}

/*!
 * @brief Get input multiplexer configuration
 * @return Current input multiplexer selection
 */
ads122c04_mux_t Adafruit_ADS122C04::getMux() {
  Adafruit_BusIO_Register config0(generic_dev, ADS122C04_REG_CONFIG0);
  Adafruit_BusIO_RegisterBits mux_bits(&config0, 4, 4);
  return (ads122c04_mux_t)mux_bits.read();
}

/*!
 * @brief Set gain configuration
 * @param gain Gain selection
 * @return true if successful
 */
bool Adafruit_ADS122C04::setGain(ads122c04_gain_t gain) {
  Adafruit_BusIO_Register config0(generic_dev, ADS122C04_REG_CONFIG0);
  Adafruit_BusIO_RegisterBits gain_bits(&config0, 3, 1);
  bool success = gain_bits.write((uint8_t)gain);
  if (success) {
    updateCachedConfig();
  }
  return success;
}

/*!
 * @brief Get gain configuration
 * @return Current gain selection
 */
ads122c04_gain_t Adafruit_ADS122C04::getGain() {
  Adafruit_BusIO_Register config0(generic_dev, ADS122C04_REG_CONFIG0);
  Adafruit_BusIO_RegisterBits gain_bits(&config0, 3, 1);
  return (ads122c04_gain_t)gain_bits.read();
}

/*!
 * @brief Enable or disable the internal PGA
 * @param enable true to enable PGA, false to bypass PGA
 * @return true if successful
 */
bool Adafruit_ADS122C04::enablePGA(bool enable) {
  Adafruit_BusIO_Register config0(generic_dev, ADS122C04_REG_CONFIG0);
  Adafruit_BusIO_RegisterBits pga_bit(&config0, 1, 0);
  bool success = pga_bit.write(enable ? 0 : 1);
  if (success) {
    updateCachedConfig();
  }
  return success;
}

/*!
 * @brief Check if PGA is enabled
 * @return true if PGA is enabled, false if bypassed
 */
bool Adafruit_ADS122C04::isPGAEnabled() {
  Adafruit_BusIO_Register config0(generic_dev, ADS122C04_REG_CONFIG0);
  Adafruit_BusIO_RegisterBits pga_bit(&config0, 1, 0);
  return pga_bit.read() == 0;
}

/*!
 * @brief Generic read function for data (RDATA command)
 */
bool Adafruit_ADS122C04::generic_read(void* obj, uint8_t* buffer, size_t len) {
  Adafruit_ADS122C04* dev = (Adafruit_ADS122C04*)obj;
  uint8_t cmd = ADS122C04_CMD_RDATA;
  return dev->i2c_dev->write_then_read(&cmd, 1, buffer, len);
}

/*!
 * @brief Generic write function (not used for ADS122C04)
 */
bool Adafruit_ADS122C04::generic_write(void* obj, const uint8_t* buffer,
                                       size_t len) {
  Adafruit_ADS122C04* dev = (Adafruit_ADS122C04*)obj;
  return dev->i2c_dev->write(buffer, len);
}

/*!
 * @brief Generic register read function using RREG command
 */
bool Adafruit_ADS122C04::generic_readreg(void* obj, uint8_t* addr_buf,
                                         uint8_t addrsiz, uint8_t* data,
                                         uint16_t datalen) {
  if (addrsiz != 1 || datalen != 1)
    return false;

  Adafruit_ADS122C04* dev = (Adafruit_ADS122C04*)obj;
  uint8_t cmd = ADS122C04_CMD_RREG | ((addr_buf[0] & 0x03) << 2);
  return dev->i2c_dev->write_then_read(&cmd, 1, data, 1);
}

/*!
 * @brief Generic register write function using WREG command
 */
bool Adafruit_ADS122C04::generic_writereg(void* obj, uint8_t* addr_buf,
                                          uint8_t addrsiz, const uint8_t* data,
                                          uint16_t datalen) {
  if (addrsiz != 1 || datalen != 1)
    return false;

  Adafruit_ADS122C04* dev = (Adafruit_ADS122C04*)obj;
  uint8_t buffer[2];
  buffer[0] = ADS122C04_CMD_WREG | ((addr_buf[0] & 0x03) << 2);
  buffer[1] = data[0];
  return dev->i2c_dev->write(buffer, 2);
}

/*!
 * @brief Write a command byte to the device
 * @param cmd Command byte to send
 * @return true if command sent successfully, false otherwise
 */
bool Adafruit_ADS122C04::writeCommand(uint8_t cmd) {
  return i2c_dev->write(&cmd, 1);
}

/*!
 * @brief Read voltage using cached configuration
 * @return Voltage in volts
 */
float Adafruit_ADS122C04::readVoltage() {
  int32_t raw_data = readData();
  return convertToVoltage(raw_data);
}

/*!
 * @brief Convert raw ADC data to voltage
 * @param raw_data Raw 24-bit ADC data (signed)
 * @return Voltage in volts, or NaN on error
 */
float Adafruit_ADS122C04::convertToVoltage(int32_t raw_data) {
  // Check for communication error
  if (raw_data == 0xEE000000) {
    return NAN; // Return NaN on communication failure
  }

  // Get the actual effective gain considering single-ended mode restrictions
  float effective_gain = getEffectiveGain();
  float voltage = (float)raw_data * _ref_voltage /
                  (effective_gain * 8388608.0f); // 2^23 = 8388608

  return voltage;
}

/*!
 * @brief Get the effective gain used for voltage calculations
 * @return Effective gain value considering PGA bypass and single-ended
 * restrictions
 */
float Adafruit_ADS122C04::getEffectiveGain() {
  // Check if using single-ended mode (MUX = 0x08-0x0B: AIN0-AIN3 single-ended)
  bool is_single_ended = (_mux_setting >= ADS122C04_MUX_AIN0 &&
                          _mux_setting <= ADS122C04_MUX_AIN3);

  if (is_single_ended) {
    // Single-ended: PGA automatically bypassed, gain limited to 1, 2, or 4
    uint8_t limited_gain = (_gain_value > 4) ? 4 : _gain_value;
    return (float)limited_gain;
  } else {
    // Differential: use normal PGA enable/disable logic
    return _pga_enabled ? (float)_gain_value : 1.0f;
  }
}

/*!
 * @brief Set the reference voltage for voltage calculations
 * @param ref_voltage Reference voltage in volts (typically 2.048V for internal
 * reference)
 */
void Adafruit_ADS122C04::setReferenceVoltage(float ref_voltage) {
  _ref_voltage = ref_voltage;
}

/*!
 * @brief Read temperature using internal temperature sensor
 * @return Temperature in degrees Celsius, or NaN on error
 */
float Adafruit_ADS122C04::readTemperature() {
  int32_t raw_data = readData();
  return convertToTemperature(raw_data);
}

/*!
 * @brief Convert raw ADC data to temperature when in temperature sensor mode
 * @param raw_data Raw 24-bit ADC data (signed)
 * @return Temperature in degrees Celsius, or NaN on error
 */
float Adafruit_ADS122C04::convertToTemperature(int32_t raw_data) {
  // Check for communication error
  if (raw_data == 0xEE000000) {
    return NAN; // Return NaN on communication failure
  }

  // Temperature data is 14-bit effective result, left-justified in 24-bit
  // result Extract the 14 MSBs by right-shifting by 10 bits (24 - 14 = 10)
  int16_t temp_code = (int16_t)(raw_data >> 10);

  // Convert to temperature using the formula from datasheet:
  // One 14-bit LSB equals 0.03125°C
  float temperature = (float)temp_code * 0.03125f;

  return temperature;
}

/*!
 * @brief Calculate CRC16-CCITT for data integrity validation
 * @param data Pointer to data bytes
 * @param length Number of bytes to calculate CRC for
 * @return 16-bit CRC value
 */
uint16_t Adafruit_ADS122C04::calculateCRC16(const uint8_t* data,
                                            size_t length) {
  uint16_t crc = 0xFFFF;              // Initial value per datasheet
  const uint16_t polynomial = 0x1021; // CRC-16-CCITT polynomial

  for (size_t i = 0; i < length; i++) {
    crc ^= (uint16_t)data[i] << 8;

    for (int j = 0; j < 8; j++) {
      if (crc & 0x8000) {
        crc = (crc << 1) ^ polynomial;
      } else {
        crc <<= 1;
      }
    }
  }

  return crc;
}

/*!
 * @brief Get the validation status of the last data read
 * @return true if last data read passed CRC/integrity validation, false
 * otherwise
 */
bool Adafruit_ADS122C04::getLastDataValid() {
  return _last_data_valid;
}

/*!
 * @brief Validate data integrity (convenience function to check last read)
 * @return true if last data read was valid
 */
bool Adafruit_ADS122C04::validateData() {
  return _last_data_valid;
}

/*!
 * @brief Update cached configuration for voltage calculations
 */
void Adafruit_ADS122C04::updateCachedConfig() {
  // Read current gain setting
  ads122c04_gain_t gain = getGain();
  switch (gain) {
    case ADS122C04_GAIN_1:
      _gain_value = 1;
      break;
    case ADS122C04_GAIN_2:
      _gain_value = 2;
      break;
    case ADS122C04_GAIN_4:
      _gain_value = 4;
      break;
    case ADS122C04_GAIN_8:
      _gain_value = 8;
      break;
    case ADS122C04_GAIN_16:
      _gain_value = 16;
      break;
    case ADS122C04_GAIN_32:
      _gain_value = 32;
      break;
    case ADS122C04_GAIN_64:
      _gain_value = 64;
      break;
    case ADS122C04_GAIN_128:
      _gain_value = 128;
      break;
    default:
      _gain_value = 1;
      break;
  }

  // Read current PGA setting
  _pga_enabled = isPGAEnabled();

  // Read current MUX setting
  _mux_setting = getMux();
  
  // Read current CRC mode
  _crc_mode = getCRCMode();
}