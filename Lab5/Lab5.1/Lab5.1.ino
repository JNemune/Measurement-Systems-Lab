#include <Arduino.h>
#include <Wire.h>
#include <BMx280I2C.h>

#define I2C_ADDRESS 0x76

BMx280I2C bmx280(I2C_ADDRESS);

const float seaLevelPressure = 101325;  // Reference pressure at sea level (Pa)

void setup() {
  Serial.begin(9600);
  while (!Serial)
    ;

  Wire.begin();

  if (!bmx280.begin()) {
    Serial.println("begin() failed. Check your BMx280 Interface and I2C Address.");
    while (1)
      ;
  }

  bmx280.resetToDefaults();
  bmx280.writeOversamplingPressure(BMx280MI::OSRS_P_x16);
  bmx280.writeOversamplingTemperature(BMx280MI::OSRS_T_x16);
}

void loop() {
  delay(1000);

  if (!bmx280.measure()) {
    Serial.println("Could not start measurement, is a measurement already running?");
    return;
  }

  do {
    delay(100);
  } while (!bmx280.hasValue());

  float pressure64 = bmx280.getPressure64();  // Pressure in Pa
  float altitude = 44330 * (1 - pow(pressure64 / seaLevelPressure, 1 / 5.255));

  Serial.print(bmx280.getPressure());
  Serial.print(",");
  Serial.print(pressure64);
  Serial.print(",");
  Serial.print(altitude);
  Serial.print(",");
  Serial.println(bmx280.getTemperature());
}
