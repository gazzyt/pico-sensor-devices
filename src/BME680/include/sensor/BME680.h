#ifndef _BME680_H_
#define _BME680_H_
/*!
 * @file Adafruit_BME680.h
 *
 * Adafruit BME680 temperature, humidity, barometric pressure and gas sensor
 * driver
 *
 * This is the documentation for Adafruit's BME680 driver for the
 * Arduino platform.  It is designed specifically to work with the
 * Adafruit BME680 breakout: https://www.adafruit.com/products/3660
 *
 * These sensors use I2C to communicate, 2 pins (SCL+SDA) are required
 * to interface with the breakout.
 *
 * Adafruit invests time and resources providing this open source code,
 * please support Adafruit and open-source hardware by purchasing
 * products from Adafruit!
 *
 * Written by Ladyada for Adafruit Industries.
 *
 * BSD license, all text here must be included in any redistribution.
 *
 */

#include "bme68x.h"
#include "sensor/Wire.h"

#define BME68X_DEFAULT_ADDRESS (0x77)    ///< The default I2C address
#define BME68X_ALT_ADDRESS (0x76)        ///< Alternate I2C address

 /*! BME680 Class for I2C usage.
  *  Wraps the Bosch library
  */
class BME680 {
public:
  /** Value returned by remainingReadingMicros indicating no asynchronous
  * reading has been initiated by beginReading. **/
  static constexpr int reading_not_started = -1;
  /** Value returned by remainingReadingMicros indicating asynchronous reading
  * is complete and calling endReading will not block. **/
  static constexpr int reading_complete = 0;

  BME680(uint8_t addr = BME68X_DEFAULT_ADDRESS);

  bool begin(i2c_inst_t* i2c, bool initSettings = true);
  float readTemperature();
  float readPressure();
  float readHumidity();
  uint32_t readGas();
  float readAltitude(float seaLevel);

  bool setTemperatureOversampling(uint8_t os);
  bool setPressureOversampling(uint8_t os);
  bool setHumidityOversampling(uint8_t os);
  bool setIIRFilterSize(uint8_t fs);
  bool setGasHeater(uint16_t heaterTemp, uint16_t heaterTime);
  bool setODR(uint8_t odr);

  // Perform a reading in blocking mode.
  bool performReading();

  uint64_t beginReading();

  bool endReading();

  int remainingReadingMicros();

  /** Temperature (Celsius) assigned after calling performReading() or
  * endReading() **/
  float temperature;
  /** Pressure (Pascals) assigned after calling performReading() or endReading()
  * **/
  uint32_t pressure;
  /** Humidity (RH %) assigned after calling performReading() or endReading()
  * **/
  float humidity;
  /** Gas resistor (ohms) assigned after calling performReading() or
  * endReading() **/
  uint32_t gas_resistance;

private:
  /** Our hardware interface functions **/
  static int8_t i2c_read(uint8_t reg_addr, uint8_t *reg_data, uint32_t len,
    void *interface);
  static int8_t i2c_write(uint8_t reg_addr, const uint8_t *reg_data, uint32_t len,
      void *interface);
  static void delay_usec(uint32_t us, void *intf_ptr);


private:
  Wire _i2c;
  uint8_t _addr;

  int32_t _sensorID;
  uint64_t _meas_start = 0;
  uint32_t _meas_period = 0;

  struct bme68x_dev gas_sensor;
  struct bme68x_conf gas_conf;
  struct bme68x_heatr_conf gas_heatr_conf;
};

#endif