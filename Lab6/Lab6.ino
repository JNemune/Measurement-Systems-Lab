#include <math.h>

float B = 3317.0;
float R0 = 10.0;
float T0 = 25 + 273.15;

void setup() {
  Serial.begin(9600);
  pinMode(A0, INPUT);
}

void loop() {
  float Vo = analogRead(A0) * 5.0 / 1024.0;
  float R = (150.0 - 40.0 * Vo) / (4.0 * Vo + 5.0);
  float T = 1 / (1 / T0 + 1 / B * log(R / R0)) - 273.15;
  Serial.print(0);
  Serial.print(",");
  Serial.println(T);
  delay(100);
}