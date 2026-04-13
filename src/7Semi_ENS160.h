#ifndef _7SEMI_ENS160_H_
#define _7SEMI_ENS160_H_

#include <Arduino.h>
#include <Wire.h>

#include "7Semi_I2C_Interface.h"
#include "7Semi_SPI_Interface.h"
#include "BusIO_7Semi.h"

/**
 * Default I2C address of ENS160
 *
 * - 7-bit address
 * - Can be changed if hardware supports it
 */
#define ENS160_DEFAULT_ADDRESS 0x53

/**
 * ENS160 Register Map
 *
 * - Used internally for I2C communication
 */
#define ENS160_REG_PART_ID 0x00
#define ENS160_REG_OPMODE 0x10
#define ENS160_REG_CONFIG 0x11
#define ENS160_REG_COMMAND 0x12
#define ENS160_REG_TEMP_IN 0x13
#define ENS160_REG_RH_IN 0x15
#define ENS160_REG_DEVICE_STATUS 0x20
#define ENS160_REG_DATA_AQI 0x21
#define ENS160_REG_DATA_TVOC 0x22
#define ENS160_REG_DATA_ECO2 0x24
#define ENS160_REG_DATA_T 0x30
#define ENS160_REG_DATA_RH 0x32
#define ENS160_REG_DATA_MISR 0x38
#define ENS160_REG_GPR_WRITE 0x40
#define ENS160_REG_GPR_READ 0x48

#define ENS160_FIRMVARE_VERSION 0x0E
#define ENS160_CLEAR_GRP_READ_REG 0xCC

#define ENS160_PART_ID 0x160

#define ENS160_RESPONSE_TIME_MS 60000
#define ENS160_WARMUP_TIME 180000
#define ENS160_STARTUP_TIME 60 * 60 * 1000

#define ENS160_OP_MODE_STATUS (1 << 7)
#define ENS160_INVALID_OP_MODE (1 << 6)
#define ENS160_OPERATION_PHASE (3 << 2)
#define ENS160_NEW_DATA_IN_REG (1 << 1)
#define ENS160_NEW_DATA_IN_GRP (1 << 0)

/**
 * System status register masks
 *
 * - ACTIVE mask indicates measurement ready
 */
#define ENS160_SYS_ACTIVE_MASK 0x01

enum OperationMode
{
    ENS160_DEEP_SLEEP_MODE = 0x00, // Standby, Power saving mode
    ENS160_IDLE_MODE = 0x01,       // Low power mode
    ENS160_STANDARD_MODE = 0x02,   // Gas sensing mode
    ENS160_RESET = 0xF0            // Software reset
};

enum OperationPhase
{
    ENS160_NORNAL_OPERATION = 0x00,      // Standby, Power saving mode
    ENS160_WARMUP_PHASE = 0x01,          // Low power mode
    ENS160_INITIAL_STARTUP_PHASE = 0x02, // Gas sensing mode
    ENS160_INVALIDE_OUTPUT = 0x03        // Software reset
};

/**
 * ENS160 Temperature & Humidity Sensor Class
 *
 * - Supports single-shot and continuous modes
 * - Provides temperature in Kelvin, Celsius, Fahrenheit
 * - Provides relative and absolute humidity
 * - Performs CRC7 validation automatically
 * - Designed for 7Semi professional embedded libraries
 */
class ENS160_7Semi
{
public:
    ENS160_7Semi();

    ~ENS160_7Semi();

    /**
     * Initialize sensor
     *
     * - Configures I2C interface
     * - Verifies device presence
     * - Reads device ID
     * - Performs reset
     *
     * - Returns false if sensor not detected
     */
    bool begin(uint8_t i2cAddress = ENS160_DEFAULT_ADDRESS,
               TwoWire &i2cPort = Wire,
               uint32_t i2cClock = 400000);

    bool beginSPI(uint8_t csPin,
                  SPIClass &spiPort,
                  uint32_t spiClock = 1000000);

    bool setOpMode(OperationMode mode);

    bool getOpMode(uint8_t &mode);

    bool sleepMode();

    /**
     * Perform software reset
     */
    bool softReset();

    /**
     * Write interrupt configuration
     *
     * - intPolarity: true = active high, false = active low
     * - intDrive: true = push/pull, false = open drain
     *
     * - Returns false if read fails
     */
    bool setIntConfig(bool intPolarity, bool intDrive);

    /**
     * Read interrupt configuration
     *
     * - intPolarity: true = active high, false = active low
     * - intDrive: true = push/pull, false = open drain
     *
     * - Returns false if read fails
     */
    bool getIntConfig(bool &intPolarity, bool &intDrive);

    /**
     * Enable interrupt
     *
     * - intEnable: true = enable intrrupt, false = disable intrrupt
     * - intNewData: new data ready interrupt on pin
     * - intNewGrp: new data ready in general purpose register
     *
     * - Returns false if read fails
     */
    bool setInterrupt(bool intEnable, bool intNewData, bool intNewGrp);

    /**
     * Read Enabled interrupt
     *
     * - intEnable: true = enable intrrupt, false = disable intrrupt
     * - intNewData: new data ready interrupt on pin
     * - intNewGrp: new data ready in general purpose register
     *
     * - Returns false if read fails
     */
    bool getInterrupt(bool &intEnable, bool &intNewData, bool &intNewGrp);

    /**
     * Send command to sensor
     *
     * -Commands
     **- 0x00 NOP
     **- 0x0E Get FW version
     **- 0xCC Clear general purpose read resgister
     *
     * - Returns false if read fails
     */
    bool sendCommand(uint8_t cmd);

    /**
     * Read firmware version of ENS160 sensor
     *
     * - Sends GET_APPVER command (0x0E)
     * - Firmware version is returned in GPR_READ registers
     * - Major, Minor, and Release version are read separately
     *
     * - Returns false if communication fails or data is not ready
     */
    bool getFirmwareVersion(uint8_t &major,
                            uint8_t &minor,
                            uint8_t &release);

    /**
     * Clear read GPR
     *
     * - Clear general purpose read register
     *
     * - Returns false if read fails
     */
    bool clearGPR();

    /**
     * Set raw compensation temperature
     *
     * - For accurate air quality calculation, the sensor needs correct temperature compensation
     * - Writes signed 16-bit raw temperature value to the sensor
     *
     * - Returns false if write fails
     */
    bool setCompTemperatureRaw(uint16_t compTemperatureRaw);

    /**
     * Read raw compensation temperature
     *
     * - Reads current raw compensation temperature value from sensor
     * - Value is a signed 16-bit temperature representation
     *SS
     * - Returns false if read fails
     */
    bool getCompTemperatureRaw(uint16_t &compTemperatureRaw);

    /**
     * Set compensation temperature
     *
     * - Sets current ambient temperature for gas compensation
     * - Temperature is provided in degree Celsius
     *
     * - Returns false if write fails
     */
    bool setCompTemperature(float compensationTemperature);

    /**
     * Read compensation temperature
     *
     * - Reads current compensated ambient temperature
     * - Temperature value is returned in degree Celsius
     *
     * - Returns false if read fails
     */
    bool getCompTemperature(float &compensationTemperature);

    /**
     * Set raw compensation humidity
     *
     * - For accurate air quality calculation, the sensor needs correct humidity compensation
     * - Writes signed 16-bit raw humidity value to the sensor
     *
     * - Returns false if write fails
     */
    bool setCompHumidityRaw(uint16_t compHumidityRaw);

    /**
     * Read raw compensation humidity
     *
     * - Reads current raw compensation humidity value from sensor
     * - Value is a signed 16-bit humidity representation
     *
     * - Returns false if read fails
     */
    bool getCompHumidityRaw(uint16_t &compHumidityRaw);

    /**
     * Set compensation humidity
     *
     * - Sets current ambient humidity for gas compensation
     * - Humidity is provided in percent relative humidity (%RH)
     *
     * - Returns false if write fails
     */
    bool setCompHumidity(float humidity);

    /**
     * Read compensation humidity
     *
     * - Reads current compensated ambient humidity
     * - Humidity value is returned in percent relative humidity (%RH)
     *
     * - Returns false if read fails
     */
    bool getCompHumidity(float &humidity);

    /**
     * Read sensor status register
     *
     * - Read current status of the ENS160 sensor.
     * - Bit 0    General perpose data ready status
     * - Bit 1    Data register data ready status
     * - Bit 2-3  Operation phase
     * - Bit 6    High = Invalide Operation mode
     * - Bit 7    High = Operation Mode running
     *
     * - Returns false if read fails
     */
    bool getStatus(uint8_t &status);

    /**
     * Wait until new DATA register values are available
     *
     * - Blocks execution until the sensor indicates that new measurement
     *   data is available in the DATA registers.
     * -This is typically used to wait for updated AQI, TVOC, and eCO2 values.
     *
     * - Returns false if read fails or timeout
     */
    bool waitRegDataReady();

    /**
     * Wait until new GPR register data is available
     *
     * -Blocks execution until the sensor indicates that new data is available
     *  in the General Purpose Read (GPR) registers.
     * -This is typically used for command-based outputs.
     *
     * - Returns false if read fails or timeout
     */
    bool waitGPRDataReady();

    /**
     * Check if new data is available
     *
     * - Read current status of the ENS160 sensor.
     * - newDataReg    Data register data ready status
     * - newDataGPR    General perpose data ready status
     *
     * - Returns false if read fails
     */
    bool checkDataReady(bool &newDataReg, bool &newDataGPR);

    /**
     * Read operation mode status
     *
     * - Read current status of the ENS160 sensor.
     * - isOpModeRunning    High = Operation Mode running
     * - invalidOpMode      High = Invalide Operation mode
     * - operationPhase        Operation mode state
     *
     * - Returns false if read fails
     */
    bool getOpStatus(bool &isOpModeRunning, bool &invalidOpMode, uint8_t &operationPhase);

    /**
     * Read Air Quality Index (UBA AQI)
     *
     * This Air Quality Index is defined by the German Environment Agency (UBA).
     * It represents indoor air quality on a scale from 1 to 5.
     *
     * Scale:
     *   1 = Excellent
     *   2 = Good
     *   3 = Moderate
     *   4 = Poor
     *   5 = Very Poor
     *
     *
     * - Returns false If the read operation failed
     */
    bool getUBA_AQI(uint8_t &UBA_AQI);

    /**
     * Read Total Volatile Organic Compounds (TVOC)
     *
     * -TVOC represents the total concentration of volatile organic compounds
     *  present in the air.
     * - TVOC uint is parts per billion (ppb).
     *
     * - Returns false if read fails
     */
    bool getTVOC(uint16_t &TVOC);

    /**
     * Read Ethanol concentration (ETOH)
     *
     * - the estimated ethanol concentration from the sensor.
     * - This value is derived from the same underlying measurement as TVOC,
     *   but interpreted using ethanol calibration.
     * - ETOH uint is parts per billion (ppb).
     *
     * - Returns false if read fails
     */
    bool getETOH(uint16_t &ETOH);

    /**
     * Read equivalent CO₂ (eCO2)
     *
     * - The estimated CO₂ (eCO2) concentration calculated by the sensor.
     * - This value is derived from VOC measurements and represents an equivalent
     * CO₂ level, not a direct CO₂ measurement.
     *
     * - Returns false if read fails
     */
    bool getECO2(uint16_t &ECO2);

    /**
     * Read temperature data used for calculation
     *
     * - Reads the internal temperature value used by gas calculations
     * - This value is provided by TEMP_IN (or compensated temperature input)
     * - This is not atmoTemperature
     *
     * - Returns false if read fails
     */
    bool getDataTemperatureRaw(uint16_t &dataTemperatureRaw);

    /**
     * Read internal temperature in Celsius (DATA_T)
     *
     * - Converts internal sensor temperature from Kelvin*64 to Celsius
     *
     * - Returns false if read fails
     */
    bool getDataTemperature(float &temperature);

    /**
     * Read internal humidity in percent (%RH)
     *
     * - Converts internal humidity data from RAW format to %RH
     *
     * - Returns false if read fails
     */
    bool getDataHumidity(float &humidity);

    /**
     * Read internal sensor humidity (DATA_RH)
     *
     * - Reads the relative humidity value used internally by the ENS160
     * - Value format: %RH * 512
     *
     * - Returns false if read fails
     */
    bool getDataHumidityRaw(uint16_t &dataHumidityRaw);

    /**
     * Read DATA_MISR checksum
     *
     * - Returns CRC of last DATA_* register transaction
     * - Used to verify I2C/SPI data integrity
     *
     * - Returns false if read fails
     */
    bool getDataMISR(uint8_t &misr);

    /**
     * Update software MISR (CRC calculation helper)
     *
     * - Updates local CRC based on received data byte
     * - Used to compare with hardware DATA_MISR register
     */
    void updateMISR(uint8_t data);

    /**
     * Get current computed MISR value (software copy)
     */
    uint8_t getMISR();

    /**
     * Write General Purpose Register block (GPR_WRITE)
     *
     * - Sends up to 8 bytes of data to ENS160
     * - Only valid in IDLE mode (OPMODE = 0x01)
     * - Not allowed in DEEP SLEEP or low-power states
     *
     * - Returns false if write fails
     */
    bool writeGPR(uint8_t *data, uint8_t length);

    /**
     * Read General Purpose Register block (GPR_READ)
     *
     * - Reads 8 bytes of data from ENS160
     * - New data is indicated by NEW_GPR flag in DEVICE_STATUS
     * - Can trigger interrupt if enabled
     *
     * - Returns false if read fails
     */
    bool readGPR(uint8_t *data, uint8_t length);

    /**
     * Read device part ID
     */
    bool readDeviceId(uint16_t &partID);

    /**
     * Read silicon die revision
     */
    bool readDieRevision(uint8_t &dieRev);

    /**
     * Read unique 64-bit device ID
     */
    bool readUID(uint8_t *uid);

    /**
     * Enable MISR
     *
     * - Check data read correct or not using MISR
     * - If enabled: sensor data is checked for errors using MISR
     * - If disabled: data is read directly without error checking
     */
    void enableMISR(bool enable);

private:
    I2C_Interface i2c;
    SPI_Interface spi;

    Interface_7Semi *iface = nullptr;
    BusIO_7Semi<Interface_7Semi> *bus = nullptr;

    uint8_t misr = 0;
    bool check_misr = false;

    bool checkMISR(uint8_t *data, uint8_t len);

    bool checkMISR(uint8_t data);

    bool checkMISR(uint8_t data1, uint8_t data2);

    bool read(uint8_t reg, uint8_t &data);

    bool read(uint8_t reg, uint8_t *data, uint8_t len);
};

#endif
