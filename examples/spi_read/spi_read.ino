/**
  * ENS160 Air Quality Sensor
  *
  * Features Covered:
  * * Sensor initialization (SPI mode)
  * * AQI (Air Quality Index) reading
  * * TVOC (Total Volatile Organic Compounds)
  * * eCO2 (Equivalent CO₂)
  *
  * ---
  * Hardware Setup:
  * ---
  * Sensor Interface : SPI
  * Default SPI Mode : MODE0
  *
  * ---
  * Pin Connections (Arduino UNO):
  * ---
  * ENS160      →     Arduino UNO
  * ---
  * CS          →     D10
  * SCK         →     D13
  * MISO        →     D12
  * MOSI        →     D11
  */


#include <7Semi_ENS160.h>

ENS160_7Semi ens160;

#define ENS160_CS_PIN 10

void setup() {
  Serial.begin(115200);

    Serial.println(" 7Semi ENS160 SPI Example");

  if (!ens160.beginSPI(ENS160_CS_PIN, SPI, 1000000)) {
    Serial.println("SPI initialization failed");
    while (1)
      ;
  }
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

  Serial.println("-------------------------------\n");

  delay(1000);
}
