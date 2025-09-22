#include <TimerOne.h>
#include <math.h>

const int pwm_pin = 11;    // PWM output pin
const int button_pin = 2;  // Button input pin
const int pot_pin = A0;    // Potentiometer input pin

volatile float phase = 0.0, delta_phase = 0.0, frequency = 0.0;
const float sample_time = 1000.0;  // Timer sample time
int last_button_state = HIGH;

void setup() {
  pinMode(pwm_pin, OUTPUT);
  pinMode(button_pin, INPUT_PULLUP);
  Serial.begin(57600);  // Serial communication

  Timer1.initialize(sample_time);
  Timer1.attachInterrupt(update_sine);  // Timer interrupt for sine wave update

  frequency = read_frequency();
  update_frequency();  // Calculate phase increment
}

void loop() {
  int button_state = digitalRead(button_pin);

  if (button_state != last_button_state && button_state == LOW) {
    frequency = read_frequency();
    update_frequency();
    while (digitalRead(button_pin) == LOW) {}  // Wait for button release
    last_button_state = button_state;
  }

  Serial.print(millis());  // Time Vector
  Serial.print(",");
  Serial.println(analogRead(A1) / 1023.0 * 5);  // Print voltage reading
}

void update_frequency() {
  delta_phase = 2.0 * PI * frequency * sample_time * 1e-6;  // Compute phase increment
}

float read_frequency() {
  int pot_value = analogRead(pot_pin);
  return pot_value > 10 ? (pot_value / 1023.0) * 175 : 1;  // Map potentiometer to frequency
}

void update_sine() {
  phase += delta_phase;
  analogWrite(pwm_pin, 127.5 + sin(phase) * 127.5);  // Generate PWM sine wave
}
