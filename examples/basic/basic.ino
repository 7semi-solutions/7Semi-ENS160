/**
  * ENS160 Air Quality Sensor
  *
  * Features Covered:
  * * Sensor initialization (I2C mode)
  * * AQI (Air Quality Index) reading
  * * TVOC (Total Volatile Organic Compounds)
  * * eCO2 (Equivalent CO₂)
  *
  * ---
  * Hardware Setup:
  * ---
  * Sensor Interface : I2C
  * Default address  : 0x53
  *
  * ---
  * Pin Connections (Arduino UNO):
  * ---
  * ENS160      →     Arduino UNO
  * ---
  * SCL          →     A5
  * SDA          →     A4
  */

#include <7Semi_ENS160.h>

ENS160_7Semi ens160;

void setup() {
  Serial.begin(115200);

  Serial.println(" 7Semi ENS160 I2C Example");

  if (!ens160.begin(0x53, Wire, 400000)) {
    Serial.println("ENS160 initialization failed");
    while (1)
      ;
  }

  if (!ens160.setOpMode(ENS160_STANDARD_MODE)) {
    Serial.println("Failed to set operation mode.");
  }
  ens160.setCompTemperature(25.0f);
  ens160.setCompHumidity(50.0f);
  Serial.print("Temperature set: ");
  Serial.println(25.0f);

  Serial.print("Humidity set: ");
  Serial.println(50.0f);

  float t, h;
  ens160.getCompTemperature(t);
  ens160.getCompHumidity(h);

  Serial.print("Temperature get: ");
  Serial.println(t);

  Serial.print("Humidity get: ");
  Serial.println(h);
  Serial.println("ENS160 initialized");
}

void loop() {
  uint8_t aqi = 0;
  uint16_t tvoc = 0;
  uint16_t eco2 = 0;

  if (!ens160.getUBA_AQI(aqi)) {
    Serial.println("Failed to read AQI");
  }

  if (!ens160.getTVOC(tvoc)) {
    Serial.println("Failed to read TVOC");
  }

  if (!ens160.getECO2(eco2)) {
    Serial.println("Failed to read eCO2");
  }

  Serial.print("AQI   : ");
  Serial.println(aqi);

  Serial.print("TVOC  : ");
  Serial.print(tvoc);
  Serial.println(" ppb");

  Serial.print("eCO2  : ");
  Serial.print(eco2);
  Serial.println(" ppm");

  Serial.println("-------------------------\n");

  delay(200);
}
