int button = 4;
int ledPin = 3;

int lastButtonState = HIGH;
int ledState = LOW;

void setup() {
  pinMode(button,INPUT_PULLUP);
  pinMode(ledPin,OUTPUT);
  Serial.begin(9600);

}

void loop() {
  int currentButtonState = digitalRead(button);
  if (lastButtonState == HIGH && currentButtonState == LOW)
  {
    ledState = !ledState;
    digitalWrite(ledPin,ledState);
    Serial.print("LED: ");
    Serial.println(ledState ? "ON" : "OFF");

  }
  
  lastButtonState = currentButtonState;
  delay(50);

}
