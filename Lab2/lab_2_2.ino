volatile double NumOfPulses = 0;
double PulsesPerRevolution = 30 , DeltaTete , AngularVelocity , Teta=0;
unsigned long PrevTime = 0;
volatile bool LEDstate = false;

void setup()
{
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(2), count, CHANGE);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop()
{
  unsigned long DeltaT = millis() - PrevTime;
  if(DeltaT > 1000)
  {
    DeltaTete = (0.5*NumOfPulses*360)/(PulsesPerRevolution);
    AngularVelocity = 1000*DeltaTete/DeltaT;
    Teta = Teta + DeltaTete;
    Serial.print("Angular Velocity (deg/s): ");
    Serial.println(AngularVelocity);
    Serial.print("Tete (degree): ");
    Serial.println(Teta);
    PrevTime = millis();
    NumOfPulses = 0;
  }
}

void count()
{
  NumOfPulses++;
  if(LEDstate)
  {
    digitalWrite(LED_BUILTIN, HIGH); // Turn the LED on
  }
  else
  {
    digitalWrite(LED_BUILTIN, LOW); // Turn the LED off
  }
  LEDstate = !LEDstate;
}