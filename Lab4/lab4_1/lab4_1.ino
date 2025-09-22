#include <TimerOne.h>
#include <MsTimer2.h>
#include <math.h>

const int PMWOUT = 5;    // PWM output pin
const int ADC_CHANNEL = A0;

//sine wave generation
const float SIN_FREQ = 23; // frequency of sin wave .Hz
const float GENERATION_FREQ = 500; // frequency og sin generation 
const float AMP = 2.5;
const float OFFSET = 2.5;

const float SAMPLING_FREQ = 12; //12, 20, 26, 46, 92, 120
const float SAMPLE_TIME = 2;
const int NUM_OF_SAMPLES = SAMPLE_TIME*SAMPLING_FREQ;
int SAMPLES[NUM_OF_SAMPLES];
bool isFINISHED = false;

const float SIN_COEFFICIENT = (SIN_FREQ*TWO_PI)/GENERATION_FREQ , SIN_AMP = (AMP/5)*255 , SIN_OFFSET = (OFFSET/5)*255;
float DUTY_CYCLE;
long SIN_GEN_COUNTER = 0 , SAMPLING_COUNTER = 0;

void setup() {

  TCCR0B = TCCR0B & B11111000 | B00000001;  // sets timer0 frequency to 62.5 kHz
  pinMode(PMWOUT , OUTPUT);

  Serial.begin(57600);

  MsTimer2::set(1000/GENERATION_FREQ , generate);
  MsTimer2::start();

  Timer1.initialize(1000000/SAMPLING_FREQ);
  Timer1.attachInterrupt(sampling);
}

void loop() {
  if(isFINISHED) {
    for(int i=0; i<NUM_OF_SAMPLES; i++) {
      Serial.print(SAMPLES[i]*5.0/1023.0);
      if (i < NUM_OF_SAMPLES-1) Serial.print(",");
      else Serial.println();
    }
    isFINISHED = false;
  }
}

void generate() {
  DUTY_CYCLE = SIN_AMP*sin(SIN_COEFFICIENT*SIN_GEN_COUNTER) + SIN_OFFSET;
  analogWrite(PMWOUT , DUTY_CYCLE);
  SIN_GEN_COUNTER++;
}

void sampling() {
  if(SAMPLING_COUNTER == NUM_OF_SAMPLES) {
    MsTimer2::stop();
    Timer1.detachInterrupt();
    isFINISHED=true;
  }
  else {
    SAMPLES[SAMPLING_COUNTER] = analogRead(ADC_CHANNEL);
    SAMPLING_COUNTER++;
  }
}