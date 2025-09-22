#include <TimerOne.h>
#include <math.h>

const unsigned long student_number = 810600129;  // Student number
float frequency_low, frequency_high;             // Frequency values

const int pwm_pin = 11;            // PWM output pin
const int filter_analog_pin = A0;  // Analog input for filtered signal

const float sample_time = 1000.0;  // Sampling time in microseconds

// Variables for sine wave signal generation
volatile float phase_low = 0.0, phase_high = 0.0;
volatile float delta_phase_low = 0.0, delta_phase_high = 0.0;
volatile int pwm_output = 0;
volatile float composite_val = 0.0;  // Composite sinusoidal voltage

void setup() {
  pinMode(pwm_pin, OUTPUT);
  Serial.begin(57600);

  int remainder = student_number % 17;  // Compute remainder when divided by 17

  // Calculate frequencies based on remainder
  frequency_low = (remainder / 3.0) + 1.0;          // for remainder=9, frequency_low = (9/3) + 1 = 4 Hz
  frequency_high = frequency_low * pow(10, 1.146);  // frequency_high = 4 * 14 = 56 Hz

  // Compute phase increments
  delta_phase_low = 2.0 * PI * frequency_low * sample_time * 1e-6;
  delta_phase_high = 2.0 * PI * frequency_high * sample_time * 1e-6;

  Timer1.initialize(sample_time);
  Timer1.attachInterrupt(update_composite_signal);
}

void loop() {
  // Read filtered voltage from analog pin and send via serial communication
  Serial.print(millis());
  Serial.print(",");
  Serial.println(analogRead(filter_analog_pin) / 1023.0 * 5.0);
}

void update_composite_signal() {
  // Generate composite sine wave (4 Hz + 56 Hz)
  phase_low += delta_phase_low;
  phase_high += delta_phase_high;

  composite_val = 2.5 + 1.25 * (sin(phase_low) + sin(phase_high));
  pwm_output = (composite_val / 5.0) * 255;

  analogWrite(pwm_pin, pwm_output);
}
