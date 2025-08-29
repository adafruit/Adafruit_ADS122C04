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

  return i2c_dev->begin();
}