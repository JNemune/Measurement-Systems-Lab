#include <TimerOne.h>
#include <MsTimer2.h>
#include <math.h>

// Pins
const int PMWOUT = 5;
const int ADC_CHANNEL = A0;

// Frequencies
const float FREQ_LOW = 4.0;     // Low frequency component
const float FREQ_HIGH = 60.0;   // High frequency component
const float GEN_FREQ = 500.0;   // PWM update rate (Hz)

// Sampling
const int NUM_SAMPLES = 800;    // Reduced to avoid memory overflow
const float SAMPLE_TIME = 4.0;  // Total sampling duration (s)
const float SAMPLE_FREQ = NUM_SAMPLES / SAMPLE_TIME;

// PWM scaling
const float AMP = 2.5, OFFSET = 2.5;
const float SIN_AMP = (AMP / 5.0) * 255.0;
const float SIN_OFFSET = (OFFSET / 5.0) * 255.0;
const float COEFF_LOW = (TWO_PI * FREQ_LOW) / GEN_FREQ;
const float COEFF_HIGH = (TWO_PI * FREQ_HIGH) / GEN_FREQ;

// State
int samples[NUM_SAMPLES];
volatile long genCounter = 0, sampleCounter = 0;
volatile bool isFinished = false;

void setup() {
  Serial.begin(57600);
  pinMode(PMWOUT, OUTPUT);

  // Improve PWM resolution
  TCCR0B = TCCR0B & B11111000 | B00000001;

  // Start signal generation
  MsTimer2::set(1000 / GEN_FREQ, generate);
  MsTimer2::start();

  // Start ADC sampling
  Timer1.initialize(1000000.0 / SAMPLE_FREQ);
  Timer1.attachInterrupt(sample);
}

void loop() {
  if (isFinished) {
    // Convert ADC values to voltage and send once
    for (int i = 0; i < NUM_SAMPLES; i++) {
      Serial.print(samples[i] * 5.0 / 1023.0, 3);
      if (i < NUM_SAMPLES - 1) Serial.print(",");
      else Serial.println();
    }
    isFinished = false; // Reset flag if you want to repeat
  }
}

void generate() {
  float sum = sin(COEFF_LOW * genCounter) + sin(COEFF_HIGH * genCounter);
  float duty = SIN_AMP * sum + SIN_OFFSET;

  // Clamp duty cycle to 0–255
  duty = constrain(duty, 0, 255);
  analogWrite(PMWOUT, duty);
  genCounter++;
}

void sample() {
  if (sampleCounter >= NUM_SAMPLES) {
    Timer1.detachInterrupt();
    MsTimer2::stop();
    isFinished = true;
  } else {
    samples[sampleCounter] = analogRead(ADC_CHANNEL);
    sampleCounter++;
  }
}