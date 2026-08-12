int green_led = 3;
int red_led = 2;
int button_pin = 5;
int pot_pin = A0;
int ir_pin = 6;
int prevButtonState = HIGH;
unsigned long lastTime = 0;
unsigned long lastDebounceTime = 0;
int interval = 500;
int buzzer_pin = 7;
String states;//TODO: 

enum SystemStates {
    STATE_OFF,
    STATE_MANUAL,
    STATE_AUTO
  };

SystemStates currentState = STATE_OFF;

void setup() {
  pinMode(button_pin,INPUT_PULLUP);
  pinMode(green_led,OUTPUT);
  pinMode(red_led,OUTPUT); 
  pinMode(buzzer_pin,OUTPUT);
  Serial.begin(9600);  
}

//hardware control
void setLEDs(int green,int red){
  analogWrite(green_led,green);
  digitalWrite(red_led,red);
}

//decision logic
String objectDetection(int ir_value,int pot_value){
  if (ir_value == LOW){
    setLEDs(0,1);
    digitalWrite(buzzer_pin,HIGH);
    return "obstacle";
  } 
  else {
    setLEDs(pot_value / 4,0);
    digitalWrite(buzzer_pin,LOW);
    return "clear";
  } 
}
//button press detection(falling edge)
void buttonPress(){
  unsigned long currentDebounceTime = millis();
  int currentButtonState = digitalRead(button_pin);

  if (currentDebounceTime - lastDebounceTime >= 50){
    lastDebounceTime = currentDebounceTime;
    if ((prevButtonState == HIGH) && (currentButtonState == LOW)){
      currentState = (SystemStates)((currentState + 1) % 3);
   }
   prevButtonState = currentButtonState;
  }
}

void printDashboard(SystemStates state,String ir_value,int brightness){
  if (state == STATE_OFF){
    Serial.print("State: ");
    Serial.println("OFF");
  }
  else if (state == STATE_MANUAL){
    Serial.print("State: ");
    Serial.print("MANUAL");
    Serial.print(" | Brightness: ");
    Serial.println(brightness);
  }
  else{
    Serial.print("State: ");
    Serial.print("AUTO");
    Serial.print("| IR: ");
    Serial.print(ir_value);
  }
}

void loop() {
  int ir_reading = digitalRead(ir_pin);
  int pot_reading = analogRead(pot_pin);
  buttonPress();
  unsigned long currentTime = millis();

  if (currentTime - lastTime >= interval){
    lastTime = currentTime;
    switch (currentState){
      case STATE_OFF:
      setLEDs(0,0);
      break;

      case STATE_MANUAL:
      setLEDs(pot_reading / 4,0);
      break;

      case STATE_AUTO:
      states = objectDetection(ir_reading,pot_reading);//TODO
      break;
    }

    printDashboard(currentState,states,pot_reading / 4);
  }
}
