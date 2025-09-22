#include <TimerOne.h>
volatile bool IsRunning = false;
volatile bool ResetFlag = false;
volatile bool LEDstate = false;

unsigned long StartTime = 0;
unsigned long ElapsedTime = 0;

volatile long t=0;

void setup() {
  Serial.begin(9600);

  pinMode(2, INPUT_PULLUP);  // Start/Stop button
  pinMode(3, INPUT_PULLUP);  // Reset button

  attachInterrupt(digitalPinToInterrupt(2), StartStop, FALLING);
  attachInterrupt(digitalPinToInterrupt(3), Reset, FALLING);

  pinMode(LED_BUILTIN, OUTPUT);  // Set pin as output
  Timer1.initialize(1000000);
  Timer1.attachInterrupt(Blink);
}

void loop() {
  if (ResetFlag)
  {
    ElapsedTime = 0;
    StartTime = millis();
    ResetFlag = false;
  }

  if (IsRunning)
  {
    ElapsedTime = millis() - StartTime;
  }
}

void StartStop()
{
  if(millis()-t > 300)
  {
    if (!IsRunning) {
    StartTime = millis() - ElapsedTime;
    }
    if(IsRunning)
    {
      DisplayTime(ElapsedTime);
    }
    IsRunning = !IsRunning;
  }
  t = millis();
}

void Reset() {
  
  ResetFlag = true;
}

void DisplayTime(unsigned long milliseconds) {
  unsigned long seconds = milliseconds / 1000;
  unsigned long minutes = seconds / 60;
  unsigned long hours = minutes / 60;
  seconds = seconds%60;
  minutes = minutes%60;
 milliseconds = milliseconds%1000;

  Serial.print("Time: ");
  if (hours < 10) Serial.print("0");
  Serial.print(hours);
  Serial.print(":");
  if (minutes < 10) Serial.print("0");
  Serial.print(minutes);
  Serial.print(":");
  if (seconds < 10) Serial.print("0");
  Serial.print(seconds);
  Serial.print(".");
  if  (milliseconds < 100) Serial.print("0");
  if  (milliseconds < 10) Serial.print("0");
  Serial.println (milliseconds);
}

void Blink()
{
  if(LEDstate)
  {
    digitalWrite(LED_BUILTIN, HIGH); // Turn the LED on
  }
  else
  {
    digitalWrite(LED_BUILTIN, LOW); // Turn the LED on
  }
  LEDstate = !LEDstate;
}