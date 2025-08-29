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
}

/*!
 * @brief Destructor for ADS122C04 class
 */
Adafruit_ADS122C04::~Adafruit_ADS122C04() {
  if (i2c_dev) {
    delete i2c_dev;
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

  return reset();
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
 * @brief Write a command byte to the device
 * @param cmd Command byte to send
 * @return true if command sent successfully, false otherwise
 */
/*!
 * @brief Read ADC conversion data
 * @return 24-bit conversion result as uint32_t, 0 if read failed
 */
uint32_t Adafruit_ADS122C04::readData() {
  uint8_t cmd = ADS122C04_CMD_RDATA;
  uint8_t buffer[3];

  if (!i2c_dev->write_then_read(&cmd, 1, buffer, 3)) {
    return 0;
  }

  uint32_t result = ((uint32_t)buffer[0] << 16) | ((uint32_t)buffer[1] << 8) |
                    (uint32_t)buffer[2];

  return result;
}

/*!
 * @brief Read a register value
 * @param regaddr Register address to read (0x00-0x03)
 * @param value Pointer to store the register value
 * @return true if read successful, false otherwise
 */
bool Adafruit_ADS122C04::readRegister(uint8_t regaddr, uint8_t* value) {
  uint8_t cmd = ADS122C04_CMD_RREG | (regaddr & 0x03);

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
  buffer[0] = ADS122C04_CMD_WREG | (regaddr & 0x03);
  buffer[1] = value;

  return i2c_dev->write(buffer, 2);
}

/*!
 * @brief Write a command byte to the device
 * @param cmd Command byte to send
 * @return true if command sent successfully, false otherwise
 */
bool Adafruit_ADS122C04::writeCommand(uint8_t cmd) {
  return i2c_dev->write(&cmd, 1);
}