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
#include <Adafruit_GenericDevice.h>
#include <Adafruit_I2CDevice.h>
#include <Wire.h>

#include "Arduino.h"

/*! Default I2C address when A0=DGND, A1=DGND */
#define ADS122C04_DEFAULT_ADDR 0x40

/*! Configuration register addresses */
#define ADS122C04_REG_CONFIG0 0x00 /*!< Configuration register 0 */
#define ADS122C04_REG_CONFIG1 0x01 /*!< Configuration register 1 */
#define ADS122C04_REG_CONFIG2 0x02 /*!< Configuration register 2 */
#define ADS122C04_REG_CONFIG3 0x03 /*!< Configuration register 3 */

/*! Command bytes */
#define ADS122C04_CMD_RESET 0x06      /*!< Reset command */
#define ADS122C04_CMD_POWERDOWN 0x02  /*!< Power-down command */
#define ADS122C04_CMD_STARTSYNC 0x08  /*!< Start/sync command */
#define ADS122C04_CMD_RDATA 0x10      /*!< Read data command */
#define ADS122C04_CMD_RREG 0x20       /*!< Read register command */
#define ADS122C04_CMD_WREG 0x40       /*!< Write register command */

/*! Voltage reference selection */
typedef enum {
  ADS122C04_VREF_INTERNAL = 0x00, /*!< Internal 2.048V reference */
  ADS122C04_VREF_EXTERNAL = 0x01, /*!< External reference (REFP/REFN) */
  ADS122C04_VREF_SUPPLY = 0x02,   /*!< Analog supply (AVDD-AVSS) */
} ads122c04_vref_t;

/*! Input multiplexer selection */
typedef enum {
  ADS122C04_MUX_AIN0_AIN1 = 0x00, /*!< AINP=AIN0, AINN=AIN1 (default) */
  ADS122C04_MUX_AIN0_AIN2 = 0x01, /*!< AINP=AIN0, AINN=AIN2 */
  ADS122C04_MUX_AIN0_AIN3 = 0x02, /*!< AINP=AIN0, AINN=AIN3 */
  ADS122C04_MUX_AIN1_AIN0 = 0x03, /*!< AINP=AIN1, AINN=AIN0 */
  ADS122C04_MUX_AIN1_AIN2 = 0x04, /*!< AINP=AIN1, AINN=AIN2 */
  ADS122C04_MUX_AIN1_AIN3 = 0x05, /*!< AINP=AIN1, AINN=AIN3 */
  ADS122C04_MUX_AIN2_AIN3 = 0x06, /*!< AINP=AIN2, AINN=AIN3 */
  ADS122C04_MUX_AIN3_AIN2 = 0x07, /*!< AINP=AIN3, AINN=AIN2 */
  ADS122C04_MUX_AIN0 = 0x08,      /*!< AINP=AIN0, AINN=AVSS */
  ADS122C04_MUX_AIN1 = 0x09,      /*!< AINP=AIN1, AINN=AVSS */
  ADS122C04_MUX_AIN2 = 0x0A,      /*!< AINP=AIN2, AINN=AVSS */
  ADS122C04_MUX_AIN3 = 0x0B,      /*!< AINP=AIN3, AINN=AVSS */
  ADS122C04_MUX_REFPN_4 = 0x0C,   /*!< (REFP-REFN)/4 monitor */
  ADS122C04_MUX_SUPPLY_4 = 0x0D,  /*!< (AVDD-AVSS)/4 monitor */
  ADS122C04_MUX_SHORTED = 0x0E,   /*!< Inputs shorted to (AVDD+AVSS)/2 */
} ads122c04_mux_t;

/*! Gain selection */
typedef enum {
  ADS122C04_GAIN_1 = 0x00,   /*!< Gain = 1 (default) */
  ADS122C04_GAIN_2 = 0x01,   /*!< Gain = 2 */
  ADS122C04_GAIN_4 = 0x02,   /*!< Gain = 4 */
  ADS122C04_GAIN_8 = 0x03,   /*!< Gain = 8 */
  ADS122C04_GAIN_16 = 0x04,  /*!< Gain = 16 */
  ADS122C04_GAIN_32 = 0x05,  /*!< Gain = 32 */
  ADS122C04_GAIN_64 = 0x06,  /*!< Gain = 64 */
  ADS122C04_GAIN_128 = 0x07, /*!< Gain = 128 */
} ads122c04_gain_t;

/*! Data rate selection */
typedef enum {
  ADS122C04_RATE_20SPS = 0x00,   /*!< 20 SPS (normal) / 40 SPS (turbo) */
  ADS122C04_RATE_45SPS = 0x01,   /*!< 45 SPS (normal) / 90 SPS (turbo) */
  ADS122C04_RATE_90SPS = 0x02,   /*!< 90 SPS (normal) / 180 SPS (turbo) */
  ADS122C04_RATE_175SPS = 0x03,  /*!< 175 SPS (normal) / 350 SPS (turbo) */
  ADS122C04_RATE_330SPS = 0x04,  /*!< 330 SPS (normal) / 660 SPS (turbo) */
  ADS122C04_RATE_600SPS = 0x05,  /*!< 600 SPS (normal) / 1200 SPS (turbo) */
  ADS122C04_RATE_1000SPS = 0x06, /*!< 1000 SPS (normal) / 2000 SPS (turbo) */
} ads122c04_rate_t;

/*! CRC mode selection */
typedef enum {
  ADS122C04_CRC_DISABLED = 0x00, /*!< CRC disabled (default) */
  ADS122C04_CRC_INVERTED = 0x01, /*!< Inverted data output */
  ADS122C04_CRC_CRC16 = 0x02,    /*!< CRC16 enabled */
} ads122c04_crc_t;

/*! IDAC current selection */
typedef enum {
  ADS122C04_IDAC_OFF = 0x00,    /*!< IDAC off (default) */
  ADS122C04_IDAC_10UA = 0x01,   /*!< 10 µA */
  ADS122C04_IDAC_50UA = 0x02,   /*!< 50 µA */
  ADS122C04_IDAC_100UA = 0x03,  /*!< 100 µA */
  ADS122C04_IDAC_250UA = 0x04,  /*!< 250 µA */
  ADS122C04_IDAC_500UA = 0x05,  /*!< 500 µA */
  ADS122C04_IDAC_1000UA = 0x06, /*!< 1000 µA */
  ADS122C04_IDAC_1500UA = 0x07, /*!< 1500 µA */
} ads122c04_idac_t;

/*! IDAC routing selection */
typedef enum {
  ADS122C04_IDAC_ROUTE_DISABLED = 0x00, /*!< IDAC disabled (default) */
  ADS122C04_IDAC_ROUTE_AIN0 = 0x01,     /*!< IDAC connected to AIN0 */
  ADS122C04_IDAC_ROUTE_AIN1 = 0x02,     /*!< IDAC connected to AIN1 */
  ADS122C04_IDAC_ROUTE_AIN2 = 0x03,     /*!< IDAC connected to AIN2 */
  ADS122C04_IDAC_ROUTE_AIN3 = 0x04,     /*!< IDAC connected to AIN3 */
  ADS122C04_IDAC_ROUTE_REFP = 0x05,     /*!< IDAC connected to REFP */
  ADS122C04_IDAC_ROUTE_REFN = 0x06,     /*!< IDAC connected to REFN */
} ads122c04_idac_route_t;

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
  int32_t readData();
  float readVoltage();
  float convertToVoltage(int32_t raw_data);
  float getEffectiveGain();
  float readTemperature();
  float convertToTemperature(int32_t raw_data);
  void setReferenceVoltage(float ref_voltage);
  bool readRegister(uint8_t regaddr, uint8_t* value);
  bool writeRegister(uint8_t regaddr, uint8_t value);

  Adafruit_GenericDevice* getGenericDevice();

  // Configuration Register 0 functions
  bool setMux(ads122c04_mux_t mux);
  ads122c04_mux_t getMux();
  bool setGain(ads122c04_gain_t gain);
  ads122c04_gain_t getGain();
  bool enablePGA(bool enable);
  bool isPGAEnabled();

  // Configuration Register 1 functions
  bool enableTempSensor(bool enable);
  bool isTempSensorEnabled();
  bool setVoltageReference(ads122c04_vref_t vref);
  ads122c04_vref_t getVoltageReference();
  bool setContinuousMode(bool continuous);
  bool getContinuousMode();
  bool setTurboMode(bool turbo);
  bool getTurboMode();
  bool setDataRate(ads122c04_rate_t rate);
  ads122c04_rate_t getDataRate();

  // Configuration Register 2 functions
  bool isDataReady();
  bool enableDataCounter(bool enable);
  bool isDataCounterEnabled();
  bool setCRCMode(ads122c04_crc_t crc);
  ads122c04_crc_t getCRCMode();
  bool enableBurnOutCurrent(bool enable);
  bool isBurnOutCurrentEnabled();
  bool setIDACCurrent(ads122c04_idac_t current);
  ads122c04_idac_t getIDACCurrent();

  // Configuration Register 3 functions
  bool setIDAC1Route(ads122c04_idac_route_t route);
  ads122c04_idac_route_t getIDAC1Route();
  bool setIDAC2Route(ads122c04_idac_route_t route);
  ads122c04_idac_route_t getIDAC2Route();

  // CRC and data validation functions
  bool validateData();
  bool getLastDataValid();
  uint16_t calculateCRC16(const uint8_t* data, size_t length);

 private:
  static bool generic_read(void* obj, uint8_t* buffer, size_t len);
  static bool generic_write(void* obj, const uint8_t* buffer, size_t len);
  static bool generic_readreg(void* obj, uint8_t* addr_buf, uint8_t addrsiz,
                              uint8_t* data, uint16_t datalen);
  static bool generic_writereg(void* obj, uint8_t* addr_buf, uint8_t addrsiz,
                               const uint8_t* data, uint16_t datalen);

  bool writeCommand(uint8_t cmd);
  void updateCachedConfig();

  Adafruit_I2CDevice* i2c_dev; /*!< I2C device */
  Adafruit_GenericDevice*
      generic_dev; /*!< Generic device for register access */

  // Cached configuration for voltage calculations
  float _ref_voltage;  /*!< Reference voltage (2.048V internal or external) */
  uint8_t _gain_value; /*!< PGA gain value (1, 2, 4, 8, 16, 32, 64, 128) */
  bool _pga_enabled;   /*!< PGA enabled status */
  ads122c04_mux_t
      _mux_setting; /*!< Cached MUX setting for single-ended detection */

  // CRC validation state
  bool _last_data_valid; /*!< True if last data read passed CRC validation */
  ads122c04_crc_t _crc_mode; /*!< Cached CRC mode to avoid I2C reads */
};

#endif