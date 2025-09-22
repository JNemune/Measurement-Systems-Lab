#include <TimerOne.h>  // Timer for waveform generation

#define PWM_PIN 11          // PWM output
#define ADC_PIN A0          // Analog input
#define NUM_FREQ 10         // Test frequencies
#define TEST_DURATION 1000  // Measurement time (ms)
#define ISR_PERIOD 1000     // Interrupt period (us)

volatile float phase = 0.0, phase_increment = 0.0;
float frequencies[NUM_FREQ] = { 1, 5, 10, 20, 30, 50, 80, 120, 180, 250 };  // Frequencies in Hz

void setup() {
  TCCR2B = TCCR2B & B11111000 | B00000001;  // Configure timer
  Serial.begin(57600);
  pinMode(PWM_PIN, OUTPUT);
  pinMode(ADC_PIN, INPUT);

  Timer1.initialize(ISR_PERIOD);
  Timer1.attachInterrupt(updateSineWave);  // Generate sine wave

  delay(2000);  // Wait before testing
}

void loop() {
  for (int i = 0; i < NUM_FREQ; i++) {
    phase_increment = TWO_PI * frequencies[i] * ISR_PERIOD * 1e-6;  // Update phase step

    unsigned long startTime = millis();
    int sensorMin = 1023, sensorMax = 0;

    while (millis() - startTime < TEST_DURATION) {
      int sensorVal = analogRead(ADC_PIN);
      sensorMin = min(sensorMin, sensorVal);
      sensorMax = max(sensorMax, sensorVal);
    }

    float amplitude = (sensorMax - sensorMin) / 1023.0;  // Compute amplitude
    float attenuation = 20.0 * log10(amplitude);         // Compute attenuation (dB)

    Serial.print(frequencies[i]);
    Serial.print(",");
    Serial.println(attenuation);

    delay(500);
  }

  while (true) {}  // Stop after all tests
}

void updateSineWave() {
  phase += phase_increment;                                    // Update phase
  analogWrite(PWM_PIN, (2.5 * sin(phase) + 2.5) / 5 * 255.0);  // Generate PWM sine wave
}
