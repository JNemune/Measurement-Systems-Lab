const int Blink_Pin = 2;
const int LightControl_Pin = A0;
const int PWM_Pin = 3;
float R[] = {15000000 , 1000000 , 75000 , 30000 , 17000 , 15000 , 3800 , 2800 , 1400 , 47 , 10};
float L[] = {0.001 , 0.1 , 35 , 72 , 157 , 200 , 1380 , 3700 , 7300 , 23000 , 100000};

void setup()
{
  Serial.begin(9600);
  pinMode(Blink_Pin , OUTPUT);
  pinMode(LightControl_Pin , INPUT);
  pinMode(PWM_Pin , OUTPUT);
}

void blink(int duration)
{
  digitalWrite(Blink_Pin, HIGH); // 5(v) voltage coming from blink pin to turn the LED on
  Serial.println("On"); // printing the condition of LED
  delay(duration); // CPU sleeps for a specific duration
  digitalWrite(Blink_Pin, LOW); // 0(v) voltage coming from blink pin to turn the LED off
  Serial.println("Off");
  delay(duration);
}

float interpolation(float R2) // a function for doing interpollation
{
  float Lout; // calculated illumination
  for (int i=0 ; i<10 ; i++)
  {
    if(R2 <= R[i] && R2 >= R[i+1])
    {
      float a = (L[i] - L[i+1])/(R[i] - R[i+1]) , b = L[i+1];  // calculating the slope and initial value of interpolation line
      Lout = b + a*(R2 - R[i+1]); // calculating the illumination 
    }
    else if(R2 > R[0]) 
    {
      Lout = L[0]; // saturation at the lowest illumination
    }
    else if(R2 < R[10])
    {
      Lout = L[10];  // saturation at the highest illumination
    }
  }
  return Lout;
}

void illumination()
{
  float R1 = 220 , Vs = 5 , R2 , Lout , k = (float) 5/1024; // k is a corfficient for mapping the output of LightControl_Pin to (0-5) volt 
  float Vout = analogRead(LightControl_Pin)*k; // reading the voltage of the Photoresistor
  R2 = R1*(Vout/(Vs-Vout)); // calculating the resistance of the Photoresistor
  Lout = interpolation(R2);
  int voltage = 255 - map(Lout , 30 , 20000 , 0 , 255); // calculating the voltage of the LED
  analogWrite(PWM_Pin , voltage); // setting the voltage of the LED
  Serial.println(Lout); // print the calculated illumination
}

void loop() // we can run either blink function or illumination function by uncomment it
{
  //blink(500);
  //illumination();
}
