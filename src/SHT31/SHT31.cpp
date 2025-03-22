/*!
 *  @file Adafruit_SHT31.cpp
 *
 *  @mainpage Adafruit SHT31 Digital Humidity & Temp Sensor
 *
 *  @section intro_sec Introduction
 *
 *  This is a library for the SHT31 Digital Humidity & Temp Sensor
 *
 *  Designed specifically to work with the SHT31 Digital sensor from Adafruit
 *
 *  Pick one up today in the adafruit shop!
 *  ------> https://www.adafruit.com/product/2857
 *
 *  These sensors use I2C to communicate, 2 pins are required to interface
 *
 *  Adafruit invests time and resources providing this open source code,
 *  please support Adafruit andopen-source hardware by purchasing products
 *  from Adafruit!
 *
 *  @section author Author
 *
 *  Limor Fried/Ladyada (Adafruit Industries).
 *
 *  @section license License
 *
 *  BSD license, all text above must be included in any redistribution
 */

#include "sensor/SHT31.h"
#include <cmath>

#define _sleep_us busy_wait_us
#define _sleep_ms busy_wait_ms

/*!
* @brief  SHT31 constructor using i2c
*/
SHT31::SHT31()
:  _humidity{NAN}, _temp{NAN}, _i2c{}
{}
 
bool SHT31::begin(i2c_inst_t* i2c) {
  _i2c.begin(i2c);

  reset();
  return readStatus() != 0xFFFF;
}

/**
* Gets the current status register contents.
*
* @return The 16-bit status register.
*/
uint16_t SHT31::readStatus(void) {
  writeCommand(SHT31_READSTATUS);

  _i2c.requestFrom(SHT31_DEFAULT_ADDR, 3);
  uint16_t stat = (_i2c.read() << 8) | _i2c.read();
  _i2c.read(); // Read CRC
  _i2c.endTransmission();

  return stat;
}
 
/**
* Performs a reset of the sensor to put it into a known state.
*/
void SHT31::reset(void) {
  writeCommand(SHT31_SOFTRESET);
  _sleep_ms(10);
}
 
 /**
  * Enables or disabled the heating element.
  *
  * @param h True to enable the heater, False to disable it.
  */
 void SHT31::heater(bool h) {
   if (h)
     writeCommand(SHT31_HEATEREN);
   else
     writeCommand(SHT31_HEATERDIS);
   _sleep_ms(1);
 }

/*!
*  @brief  Return sensor heater state
*  @return heater state (TRUE = enabled, FALSE = disabled)
*/
bool SHT31::isHeaterEnabled() {
  uint16_t regValue = readStatus();
  return (regValue & (1 << SHT31_REG_HEATER_BIT)) != 0;
}

/**
* Gets a single temperature reading from the sensor.
*
* @return A float value indicating the temperature.
*/
float SHT31::readTemperature(void) {
  if (!readTempHum())
    return NAN;

  return _temp;
}

/**
* Gets a single relative humidity reading from the sensor.
*
* @return A float value representing relative humidity.
*/
float SHT31::readHumidity(void) {
  if (!readTempHum())
    return NAN;

  return _humidity;
}

/**
* Gets a reading of both temperature and relative humidity from the sensor.
*
* @param temperature_out  Where to write the temperature float.
* @param humidity_out     Where to write the relative humidity float.
* @return True if the read was successful, false otherwise
*/
bool SHT31::readBoth(float *temperature_out, float *humidity_out) {
  if (!readTempHum()) {
    *temperature_out = *humidity_out = NAN;
    return false;
  }

  *temperature_out = _temp;
  *humidity_out = _humidity;
  return true;
}

/**
* Performs a CRC8 calculation on the supplied values.
*
* @param data  Pointer to the data to use when calculating the CRC8.
* @param len   The number of bytes in 'data'.
*
* @return The computed CRC8 value.
*/
static uint8_t crc8(const uint8_t *data, int len) {
  /*
  *
  * CRC-8 formula from page 14 of SHT spec pdf
  *
  * Test data 0xBE, 0xEF should yield 0x92
  *
  * Initialization data 0xFF
  * Polynomial 0x31 (x8 + x5 +x4 +1)
  * Final XOR 0x00
  */

  const uint8_t POLYNOMIAL(0x31);
  uint8_t crc(0xFF);

  for (int j = len; j; --j) {
    crc ^= *data++;

    for (int i = 8; i; --i) {
      crc = (crc & 0x80) ? (crc << 1) ^ POLYNOMIAL : (crc << 1);
    }
  }
  return crc;
}

/**
* Internal function to perform a temp + humidity read.
*
* @return True if successful, otherwise false.
*/
bool SHT31::readTempHum(void) {
  uint8_t tempBytes[2];
  uint8_t humBytes[2];

  writeCommand(SHT31_MEAS_HIGHREP);

  _sleep_ms(20);

  _i2c.requestFrom(SHT31_DEFAULT_ADDR, 6);
  tempBytes[0] = _i2c.read();
  tempBytes[1] = _i2c.read();
  uint8_t tempCrc = _i2c.read();
  humBytes[0] = _i2c.read();
  humBytes[1] = _i2c.read();
  uint8_t humCrc = _i2c.read();
  _i2c.endTransmission();

  if (tempCrc != crc8(tempBytes, 2) ||
      humCrc != crc8(humBytes, 2))
    return false;

  int32_t stemp = (int32_t)(((uint32_t)tempBytes[0] << 8) | tempBytes[1]);
  // simplified (65536 instead of 65535) integer version of:
  // temp = (stemp * 175.0f) / 65535.0f - 45.0f;
  stemp = ((4375 * stemp) >> 14) - 4500;
  _temp = (float)stemp / 100.0f;

  uint32_t shum = ((uint32_t)humBytes[0] << 8) | humBytes[1];
  // simplified (65536 instead of 65535) integer version of:
  // humidity = (shum * 100.0f) / 65535.0f;
  shum = (625 * shum) >> 12;
  _humidity = (float)shum / 100.0f;

  return true;
}
 
/**
* Internal function to perform and I2C write.
*
* @param cmd   The 16-bit command ID to send.
*/
void SHT31::writeCommand(uint16_t command) {
  _i2c.beginTransmission(SHT31_DEFAULT_ADDR);
  _i2c.write(command >> 8);
  _i2c.write(command & 0xFF);
  _i2c.endTransmission();
}
