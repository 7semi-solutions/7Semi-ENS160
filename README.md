# 7Semi ENS160 Arduino Library

Arduino driver for the ScioSense ENS160 digital air quality sensor.

The ENS160 sensor provides accurate **air quality measurements** including **AQI, TVOC, and eCO₂**, with support for environmental compensation and both **I²C and SPI interfaces**, making it ideal for indoor air monitoring applications.

---

## Features

* AQI (Air Quality Index) measurement

* TVOC measurement (ppb)

* eCO₂ measurement (ppm)

* I²C and SPI communication support

* Temperature compensation input

* Humidity compensation input

* Interrupt configuration support

* Firmware version reading

* MISR (data integrity check support)

---

## Connections / Wiring

The ENS160 supports both **I²C and SPI interfaces**.

---

## I²C Connection

| ENS160 Pin | MCU Pin | Notes                |
| ---------- | ------- | -------------------- |
| VCC        | 3.3V    | Check module support |
| GND        | GND     | Common ground        |
| SDA        | SDA     | I²C data             |
| SCL        | SCL     | I²C clock            |

---

### I²C Notes

* Default I²C address: `0x53`

* Supported bus speeds:

  * 100 kHz
  * 400 kHz (recommended)

---

## SPI Connection (Arduino UNO Example)

| ENS160 Pin | Arduino UNO |
| ---------- | ----------- |
| CS         | D10         |
| SCK        | D13         |
| MISO       | D12         |
| MOSI       | D11         |
| VCC        | 3.3V / 5V   |
| GND        | GND         |

---

### SPI Notes

* SPI Mode: MODE0

* Recommended clock:

  * 1 MHz to 4 MHz

---

## Installation

* Arduino Library Manager

  1. Open Arduino IDE
  2. Go to Library Manager
  3. Search for **7Semi ENS160**
  4. Click Install

* Manual Installation

  1. Download this repository as ZIP
  2. Arduino IDE → Sketch → Include Library → Add .ZIP Library

---

## Library Overview

### Reading AQI

```cpp
uint8_t aqi;

sensor.getUBA_AQI(aqi);
```

* Returns AQI value (1 to 5)

---

### Reading TVOC

```cpp
uint16_t tvoc;

sensor.getTVOC(tvoc);
```

* Returns TVOC in ppb

---

### Reading eCO₂

```cpp
uint16_t eco2;

sensor.getECO2(eco2);
```

* Returns equivalent CO₂ in ppm

---

## Combined Reading

```cpp
uint8_t aqi;
uint16_t tvoc, eco2;

sensor.getUBA_AQI(aqi);
sensor.getTVOC(tvoc);
sensor.getECO2(eco2);
```

* Reads all air quality parameters

---

## Environmental Compensation

Set ambient temperature and humidity for improved accuracy:

```cpp
sensor.setCompTemperature(25.0f);  // °C
sensor.setCompHumidity(50.0f);     // %RH
```

* Temperature format: `(°C + 273.15) × 64`
* Humidity format: `%RH × 512`

---

## Operation Mode

```cpp
sensor.setOpMode(ENS160_STANDARD_MODE);
```

* Enables gas sensing mode

---

## Interrupt Configuration

```cpp
sensor.setInterrupt(true, true, true);
```

* Enables interrupt for new data

---

## Firmware Version

```cpp
uint8_t major, minor, release;

sensor.getFirmwareVersion(major, minor, release);
```

* Reads sensor firmware version

---

## Soft Reset

```cpp
sensor.softReset();
```

* Resets sensor to default state

---

## Important Notes

* Sensor requires **warm-up time (~3 seconds minimum)**

* First readings may be invalid

* AQI value `0` indicates data not ready

* Ensure correct register mapping:

---
