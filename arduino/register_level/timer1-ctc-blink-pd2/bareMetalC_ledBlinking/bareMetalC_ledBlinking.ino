void setup() {
  DDRD |= (1 << PD2);

  TCCR1A = 0;
  TCCR1B = 0;

  TCCR1B |= (1 << WGM12);
  OCR1A = 31249;

  TIMSK1 |= (1 << OCIE1A);
  TCCR1B |= (1 << CS12);

  sei();
}

ISR (TIMER1_COMPA_vect){
    PORTD ^= (1 << PD2);
  }

void loop() {
  // put your main code here, to run repeatedly:
}
