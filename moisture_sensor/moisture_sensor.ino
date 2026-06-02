int green_led = 3;
int yellow_led = 2;
int red_led = 4;
String state = "";
unsigned long lastTime = 0;
int interval = 1000;

void setup() {
  // put your setup code here, to run once:
  pinMode(green_led,OUTPUT);
  pinMode(yellow_led,OUTPUT);
  pinMode(red_led,OUTPUT);
  Serial.begin(9600);

}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long currentTime = millis();
  int moist_level = analogRead(A0);
  if (currentTime - lastTime >= interval)
  {
    lastTime = currentTime;
    if (moist_level > 700)
  {
    digitalWrite(green_led,HIGH);
    digitalWrite(yellow_led,LOW);
    digitalWrite(red_led,LOW);
    state = "Dry";
    
  }
  else if ((moist_level >= 400) && (moist_level <= 700) )
  {
    digitalWrite(yellow_led,HIGH);
    digitalWrite(green_led,LOW);
    digitalWrite(red_led,LOW);
    state = "Moist";
    
  }
  
  else if (moist_level < 400)
  {
    digitalWrite(red_led,HIGH);
    digitalWrite(green_led,LOW);
    digitalWrite(yellow_led,LOW);
    state = "WET";
    
  }

  Serial.print("Moisture: ");
  Serial.println(moist_level);
  Serial.print("State: ");
  Serial.println(state);
  } 
}
