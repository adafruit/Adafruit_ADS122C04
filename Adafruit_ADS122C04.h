/*!
 * @file Adafruit_ADS122C04.h
 *
 * This is a library for the Adafruit ADS122C04 24-bit ADC breakout
 * https://www.adafruit.com/product/4682
 *
 * Adafruit invests time and resources providing this open source code,
 * please support Adafruit and open-source hardware by purchasing
 * products from Adafruit!
 *
 * Written by Limor "ladyada" Fried with assistance from Claude Code
 * for Adafruit Industries.
 *
 * MIT license, all text here must be included in any redistribution.
 */

#ifndef ADAFRUIT_ADS122C04_H
#define ADAFRUIT_ADS122C04_H

#include <Adafruit_BusIO_Register.h>
#include <Adafruit_I2CDevice.h>
#include <Wire.h>

#include "Arduino.h"

/*! Default I2C address when A0=DGND, A1=DGND */
#define ADS122C04_DEFAULT_ADDR 0x40

/*! Configuration register addresses */
#define ADS122C04_REG_CONFIG0 0x00
#define ADS122C04_REG_CONFIG1 0x01
#define ADS122C04_REG_CONFIG2 0x02
#define ADS122C04_REG_CONFIG3 0x03

/*! Command bytes */
#define ADS122C04_CMD_RESET 0x06
#define ADS122C04_CMD_POWERDOWN 0x02
#define ADS122C04_CMD_STARTSYNC 0x08
#define ADS122C04_CMD_RDATA 0x10
#define ADS122C04_CMD_RREG 0x20
#define ADS122C04_CMD_WREG 0x40

/*!
 * @brief Main ADS122C04 class
 */
class Adafruit_ADS122C04 {
 public:
  /*! @brief Constructor */
  Adafruit_ADS122C04();
  /*! @brief Destructor */
  ~Adafruit_ADS122C04();

  /*! @brief Initialize the sensor
   *  @param i2c_address The I2C address (default 0x40)
   *  @param wire The I2C bus to use (default &Wire)
   *  @return True if initialization succeeded
   */
  bool begin(uint8_t i2c_address = ADS122C04_DEFAULT_ADDR,
             TwoWire* wire = &Wire);

  bool reset();
  bool powerdown();
  bool startSync();
  uint32_t readData();
  bool readRegister(uint8_t regaddr, uint8_t* value);
  bool writeRegister(uint8_t regaddr, uint8_t value);

 private:
  bool writeCommand(uint8_t cmd);
  Adafruit_I2CDevice* i2c_dev; /*!< I2C device */
};

#endif