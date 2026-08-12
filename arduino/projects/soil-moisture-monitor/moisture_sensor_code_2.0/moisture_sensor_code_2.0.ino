void setLEDs(int green, int yellow, int red);
String getMoistureState(int level);
void printDashboard(int level, String state);


int green_led = 3;
int yellow_led = 2;
int red_led = 4;
String state = "";
unsigned long lastTime = 0;
int interval = 1000;

const int numReadings = 10;
int readings[numReadings];
int readIndex = 0;
int total = 0;


int smoothRead(int pin)
{
  total -= readings[readIndex];
  readings[readIndex] = analogRead(pin);
  total += readings[readIndex];
  readIndex = (readIndex + 1) % numReadings;
  return total/numReadings;
}

void setup() {
  pinMode(green_led,OUTPUT);
  pinMode(yellow_led,OUTPUT);
  pinMode(red_led,OUTPUT);
  Serial.begin(9600);

}


//setting leds
void setLEDs(int green,int yellow,int red)
{
  digitalWrite(green_led,green);
  digitalWrite(red_led,red);
  digitalWrite(yellow_led,yellow);
}

//determine states
String getMoistureState(int moist_level)
{
  if (moist_level > 700) return "Dry";
  else if (moist_level >= 400 && moist_level <= 700)
  return "Moist";
  else return "Wet";
}

//display - serial monitor
void printDashboard(int moist_level, String state)
{
  Serial.print("Moisture: ");
  Serial.print(moist_level);
  Serial.print("|State: ");
  Serial.println(state);
}


void loop() {
  unsigned long currentTime = millis();
  int moist_level = smoothRead(A0);
  if (currentTime - lastTime >= interval)
  {
    lastTime = currentTime;

    state = getMoistureState(moist_level);
    if (state == "Dry") setLEDs(HIGH,LOW,LOW);
    else if (state == "Moist") setLEDs(LOW,HIGH,LOW);
    else setLEDs(LOW,LOW,HIGH);

    printDashboard(moist_level, state);
  }  
}
