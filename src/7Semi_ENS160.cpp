#include "7Semi_ENS160.h"

ENS160_7Semi::ENS160_7Semi()
{
}

ENS160_7Semi::~ENS160_7Semi()
{
    if (bus)
    {
        delete bus;
        bus = nullptr;
    }
}

bool ENS160_7Semi::begin(uint8_t i2cAddress,
                         TwoWire &i2cPort,
                         uint32_t i2cClock)
{
    if (bus)
    {
        delete bus;
        bus = nullptr;
    }

    iface = &i2c;

    if (!i2c.beginI2C(i2cAddress, i2cPort, i2cClock))
        return false;

    bus = new BusIO_7Semi<Interface_7Semi>(*iface);

    if (!bus)
        return false;

    /**
     * Read Part ID for verification
     */

    uint16_t part_id = 0;
    if (!readDeviceId(part_id))
    {
        delete bus;
        bus = nullptr;
        return false;
    }
  
    if (part_id != ENS160_PART_ID)
        return false;

    /**
     * Perform sensor reset
     */
    if (!softReset())
        return false;

    delay(100);

    if(!setOpMode(ENS160_STANDARD_MODE))
        return false;

    return true;
}

bool ENS160_7Semi::beginSPI(uint8_t csPin,
                         SPIClass &spiPort,
                         uint32_t spiClock                        )
{
    if (bus)
    {
        delete bus;
        bus = nullptr;
    }

    iface = &spi;

    if (!spi.beginSPI(csPin, spiPort, spiClock, -1,-1,-1))
        return false;

    bus = new BusIO_7Semi<Interface_7Semi>(*iface);

    if (!bus)
        return false;

    /**
     * Read Part ID for verification
     */

    uint16_t part_id = 0;
    if (!readDeviceId(part_id))
        return false;
  
    if (part_id != ENS160_PART_ID)
        return false;

    /**
     * Perform sensor reset
     */
    if (!softReset())
        return false;

    delay(100);

    if(!setOpMode(ENS160_STANDARD_MODE))
        return false;
        
    return true;
}

bool ENS160_7Semi::setOpMode(OperationMode mode)
{
    if (!bus)
        return false;

    return bus->write(ENS160_REG_OPMODE, (uint8_t)mode);
}

bool ENS160_7Semi::getOpMode(uint8_t &mode)
{
    if (!bus)
        return false;

    return bus->read(ENS160_REG_OPMODE, mode);
}

bool ENS160_7Semi::sleepMode()
{
    return setOpMode(ENS160_DEEP_SLEEP_MODE);
}

/**
 * Perform soft reset
 *
 * - Sends reset command
 * - Waits for boot time
 */
bool ENS160_7Semi::softReset()
{
    return setOpMode(ENS160_RESET);
}

bool ENS160_7Semi::setIntConfig(bool intPolarity, bool intDrive)
{
    if (!bus)
        return false;

    uint8_t v = 0;

    v |= intDrive;
    v |= intPolarity << 1;

    // interrup pin drive and polarity bit position is 5 and 6 respectively
    if (!bus->writeBits(ENS160_REG_CONFIG, 5, 2, v))
        return false;

    return true;
}

bool ENS160_7Semi::getIntConfig(bool &intPolarity, bool &intDrive)
{
    if (!bus)
        return false;

    uint8_t v = 0;

    // interrup pin drive and polarity bit position is 5 and 6 respectively
    if (!bus->read(ENS160_REG_CONFIG, v))
        return false;

    

    intDrive =    (v >> 5) & 0x01;
    intPolarity = (v >> 6) & 0x01;

    return true;
}

bool ENS160_7Semi::setInterrupt(bool intEnable, bool intNewData, bool intNewGrp)
{
    if (!bus)
        return false;

    uint8_t v = 0;

    v |= intEnable;
    v |= intNewData << 1;
    v |= intNewGrp << 3;

    // interrup pin drive and polarity bit position is 5 and 6 respectively
    if (!bus->writeBits(ENS160_REG_CONFIG, 0, 4, v))
        return false;

    return true;
}

bool ENS160_7Semi::getInterrupt(bool &intEnable, bool &intNewData, bool &intNewGrp)
{
    if (!bus)
        return false;

    uint8_t v = 0;

    if (!bus->read(ENS160_REG_CONFIG, v))
        return false;



    intEnable =   v & 0x01;
    intNewData = (v >> 1) & 0x01;
    intNewGrp =  (v >> 3) & 0x01;

    // interrup pin drive and polarity bit position is 5 and 6 respectively

    return true;
}

bool ENS160_7Semi::sendCommand(uint8_t cmd)
{
    if (!bus)
        return false;

    if (!bus->write(ENS160_REG_COMMAND, cmd))
        return false;

    return true;
}

bool ENS160_7Semi::getFirmwareVersion(uint8_t &major,
                                      uint8_t &minor,
                                      uint8_t &release)
{
    if (!bus)
        return false;

    //Send GET_APPVER command
    if (!bus->write(ENS160_REG_COMMAND, (uint8_t)0x0E))
        return false;

    //Wait for GPR data ready
    if (!waitGPRDataReady())
        return false;

    uint8_t buf[3];

    //Read version from GPR registers
    if (!bus->read(0x04, buf, 3)) // GPR_READ4 start
        return false;

    major   = buf[0];
    minor   = buf[1];
    release = buf[2];

    return true;
}

bool ENS160_7Semi::clearGPR()
{
    return bus->write(ENS160_REG_COMMAND, (uint8_t)ENS160_CLEAR_GRP_READ_REG);
}

bool ENS160_7Semi::setCompTemperatureRaw(uint16_t compTemperatureRaw)
{
    if (!bus)
        return false;

    uint8_t data[2];

    data[0] = (uint8_t)(compTemperatureRaw & 0xFF);        // LSB
    data[1] = (uint8_t)((compTemperatureRaw >> 8) & 0xFF); // MSB

    return bus->write(ENS160_REG_TEMP_IN, data, 2);
}

bool ENS160_7Semi::getCompTemperatureRaw(uint16_t &compTemperatureRaw)
{
    if (!bus)
        return false;

    uint8_t data[2];

    if (!read(ENS160_REG_TEMP_IN, data, 2))
        return false;

    compTemperatureRaw = (int16_t)(((uint16_t)data[1] << 8) |
                                   (uint16_t)data[0]);

    return true;
}

bool ENS160_7Semi::getCompTemperature(float &compensationTemperature)
{
    if (!bus)
        return false;

    uint16_t raw = 0;

    if (!getCompTemperatureRaw(raw))
        return false;

    compensationTemperature = ((float)raw / 64.0f) - 273.15f;

    return true;
}

bool ENS160_7Semi::setCompTemperature(float compensationTemperature)
{
    if (!bus)
        return false;

    uint16_t raw = (uint16_t)((compensationTemperature + 273.15f) * 64.0f);

    return setCompTemperatureRaw(raw);
}

bool ENS160_7Semi::setCompHumidityRaw(uint16_t compHumidityRaw)
{
    if (!bus)
        return false;

    uint8_t data[2];

    data[0] = (uint8_t)(compHumidityRaw & 0xFF);        // LSB
    data[1] = (uint8_t)((compHumidityRaw >> 8) & 0xFF); // MSB

    return bus->write(ENS160_REG_RH_IN, data, 2);
}

bool ENS160_7Semi::getCompHumidityRaw(uint16_t &compHumidityRaw)
{
    if (!bus)
        return false;

    uint8_t data[2];

    if(!read(ENS160_REG_RH_IN, data, 2))
        return false;

    compHumidityRaw = (uint16_t)(((uint16_t)data[1] << 8) |
                                (uint16_t)data[0]);

    return true;
}

bool ENS160_7Semi::setCompHumidity(float humidity)
{
    if (!bus)
        return false;

    uint16_t v = (uint16_t)(humidity * 512.0f);

    return setCompHumidityRaw(v);
}

bool ENS160_7Semi::getCompHumidity(float &humidity)
{
    if (!bus)
        return false;

    uint16_t raw = 0;

    if (!getCompHumidityRaw(raw))
        return false;

    humidity = (float)raw / 512.0f;

    return true;
}

bool ENS160_7Semi::getStatus(uint8_t &status)
{
    if (!bus)
        return false;

    return bus->read(ENS160_REG_DEVICE_STATUS, status);
}

bool ENS160_7Semi::waitRegDataReady()
{
    if (!bus)
        return false;

    uint8_t counter = 0;
    bool newDataReg = false;

    while (!newDataReg)
    {
        uint8_t v = 0;

        if(!read(ENS160_REG_DEVICE_STATUS, v));
            

        newDataReg = (v & ENS160_NEW_DATA_IN_REG) != 1;

        if (counter++ > 250)
            return false;
    }

    return true;
}

bool ENS160_7Semi::waitGPRDataReady()
{
    if (!bus)
        return false;

    uint8_t counter = 0;
    bool newDataGPR = false;

    while (!newDataGPR)
    {
        uint8_t v = 0;

        if(!read(ENS160_REG_DEVICE_STATUS, v))
            return false;

        newDataGPR = (v & ENS160_NEW_DATA_IN_GRP) != 1;

        if (counter++ > 250)
            return false;
    }

    return true;
}

bool ENS160_7Semi::checkDataReady(bool &newDataReg, bool &newDataGPR)
{
    if (!bus)
        return false;

    uint8_t v = 0;
    if (!read(ENS160_REG_DEVICE_STATUS, v))
        return false;

    newDataGPR = (v & ENS160_NEW_DATA_IN_GRP) == 1;
    newDataReg = (v & ENS160_NEW_DATA_IN_REG) == 1;

    return true;
}

bool ENS160_7Semi::getOpStatus(bool &isOpModeRunning, bool &invalidOpMode, uint8_t &operationPhase)
{
    if (!bus)
        return false;

    uint8_t v = 0;

    if (!read(ENS160_REG_DEVICE_STATUS, v))
        return false;

    isOpModeRunning = (v & ENS160_OP_MODE_STATUS) == 1;
    invalidOpMode = (v & ENS160_INVALID_OP_MODE) == 1;
    operationPhase = (v & ENS160_OPERATION_PHASE) == 1;

    return true;
}

bool ENS160_7Semi::getUBA_AQI(uint8_t &UBA_AQI)
{
    if (!bus)
        return false;

    if (!waitRegDataReady())
        return false;

    if (!read(ENS160_REG_DATA_AQI, UBA_AQI))
        return false;

    UBA_AQI &= 0x07;

    return true;
}

bool ENS160_7Semi::getTVOC(uint16_t &TVOC)
{
    if (!bus)
        return false;

    uint8_t data[2];

    if (!waitRegDataReady())
        return false;

    if (!read(ENS160_REG_DATA_TVOC, data, 2))
        return false;

    TVOC = (data[1] << 8) | data[0];

    return true;
}

bool ENS160_7Semi::getETOH(uint16_t &ETOH)
{
    if (!bus)
        return false;

    uint8_t data[2];

    if (!waitRegDataReady())
        return false;

    if (!read(ENS160_REG_DATA_TVOC, data, 2))
        return false;

    ETOH = (data[1] << 8) | data[0];

    return true;
}

bool ENS160_7Semi::getECO2(uint16_t &ECO2)
{
    if (!bus)
        return false;

    uint8_t data[2];

    if (!waitRegDataReady())
        return false;

    if (!read(ENS160_REG_DATA_ECO2, data, 2))
        return false;

    ECO2 = (data[1] << 8) | data[0];

    return true;
}

bool ENS160_7Semi::getDataTemperatureRaw(uint16_t &dataTemperatureRaw)
{
    if (!bus)
        return false;

    uint8_t data[2];

    if (!read(ENS160_REG_DATA_T, data, 2))
        return false;

    dataTemperatureRaw = (uint16_t)(((uint16_t)data[1] << 8) |
                                    (uint16_t)data[0]);

    return true;
}

bool ENS160_7Semi::getDataTemperature(float &temperature)
{
    uint16_t raw = 0;

    if (!getDataTemperatureRaw(raw))
        return false;

    temperature = ((float)raw / 64.0f) - 273.15f;

    return true;
}

bool ENS160_7Semi::getDataHumidityRaw(uint16_t &dataHumidityRaw)
{
    if (!bus)
        return false;

    uint8_t data[2];

    if (!read(ENS160_REG_DATA_RH, data, 2))
        return false;

    dataHumidityRaw = (uint16_t)(((uint16_t)data[1] << 8) |
                                 (uint16_t)data[0]);

    return true;
}

bool ENS160_7Semi::getDataHumidity(float &humidity)
{
    uint16_t raw = 0;

    if (!getDataHumidityRaw(raw))
        return false;

    humidity = (float)raw / 512.0f;

    return true;
}

bool ENS160_7Semi::getDataMISR(uint8_t &misr)
{
    if (!bus)
        return false;

    return bus->read(ENS160_REG_DATA_MISR, misr);
}

void ENS160_7Semi::updateMISR(uint8_t data)
{
    uint8_t POLY = 0x1D;

    uint8_t xorVal = ((misr << 1) ^ data) & 0xFF;

    if ((misr & 0x80) == 0)
        misr = xorVal;
    else
        misr = xorVal ^ POLY;
}

uint8_t ENS160_7Semi::getMISR()
{
    return misr;
}

bool ENS160_7Semi::writeGPR(uint8_t *data, uint8_t length)
{
    if (!bus)
        return false;

    if (length > 8)
        return false;

    return bus->write(ENS160_REG_GPR_WRITE, data, length);
}

bool ENS160_7Semi::readGPR(uint8_t *data, uint8_t length)
{
    if (!bus)
        return false;

    if (length > 8)
        return false;

    return bus->read(ENS160_REG_GPR_READ, data, length);
}

bool ENS160_7Semi::readDeviceId(uint16_t &partID)
{
    uint8_t buf[2];

    if (!bus)
        return false;

    if (!read(ENS160_REG_PART_ID, buf, 2))
        return false;

    partID = ((uint16_t)buf[1] << 8) | buf[0];

    return true;
}

bool ENS160_7Semi::checkMISR(uint8_t *data, uint8_t len)
{

    if (!bus || !data || len == 0)
        return false;

    for (int retry = 0; retry < 5; retry++)
    {
        uint8_t sensor_misr = 0;

        for (int i = 0; i < len; i++)
            updateMISR(data[i]);

        // Read MISR of that transaction
        if (!getDataMISR(sensor_misr))
            return false;

        if (sensor_misr != misr)
        {
            misr = sensor_misr;
            continue;

            if(retry > 4)
               return false;
        }
    }

    return true;
}

bool ENS160_7Semi::checkMISR(uint8_t data)
{

    if (!bus)
        return false;

    uint8_t sensor_misr = 0;

    updateMISR(data);

    // Read MISR of that transaction
    if (!getDataMISR(sensor_misr))
        return false;

    if (sensor_misr != misr)
    {
        misr = sensor_misr;
        return false;
    }

    return true;
}

void ENS160_7Semi::enableMISR(bool enable)
{
    check_misr = enable;
}

bool ENS160_7Semi::read(uint8_t reg, uint8_t &data)
{
    if (!bus)
        return false;

    if (!bus->read(reg, data))
        return false;

    //check misr, if misr check is enabled
    if (check_misr)
        return checkMISR(data);

    return true;
}

bool ENS160_7Semi::read(uint8_t reg, uint8_t *data, uint8_t len)
{

    if (!bus)
        return false;

    if (!bus->read(reg, data, len))
        return false;

    if (check_misr)
        return checkMISR(data, len);

    return true;
}
