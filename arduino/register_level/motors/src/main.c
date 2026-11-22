#include <avr/io.h>
#include <util/delay.h> 

#define MOTOR_MAX 181//clamp to protect 6V motor from 8.4V battery 

void motorInit(void) {
    DDRD |= (1 << PD6) | (1 << PD5) | (1 << PD2) | (1 << PD4) | (1 << PD7);// DDRD: PD6, PD5, PD2, PD4, PD7
    DDRB |= (1 << PB0) | (1 << PB1);// DDRB: PB0, PB1
    
    PORTB |= (1 << PB1);//STBY HIGH

    OCR0A = 0;
    OCR0B = 0;

    TCCR0A = (1 << WGM00) | (1 << WGM01) | (1 << COM0A1) | (1 << COM0B1); 
    TCCR0B = (1 << CS00);
}

void motorSetA(int16_t speed) {
    uint16_t duty = 0;
    // 1. speed > 0  → forward pins, duty = speed
    if (speed > 0){
        PORTD |= (1 << PD2); 
        PORTD &= ~(1 << PD4);
        duty = speed;
    }
    //    speed < 0  → reverse pins, duty = -speed
    else if (speed < 0){
        PORTD &= ~(1 << PD2);
        PORTD |= (1 << PD4);
        speed = -speed;//removing -ve
        duty = speed;
    }
    //    speed == 0 → brake pins,   duty = 0
    else if (speed == 0){
        PORTD |= (1 << PD2);
        PORTD |= (1 << PD4);
        duty = 0;
    }
    // 2. if (duty > MOTOR_MAX) duty = MOTOR_MAX;
    if (duty > MOTOR_MAX) duty = MOTOR_MAX;
         
    // 3. OCR0A = duty;
    OCR0A = duty;
}

void motorSetB(int16_t speed){
    uint16_t duty = 0;
     // 1. speed > 0  → forward pins, duty = speed
    if (speed > 0){
        PORTD |= (1 << PD7); 
        PORTB &= ~(1 << PB0);
        duty = speed;
    }
    //    speed < 0  → reverse pins, duty = -speed
    else if (speed < 0){
        PORTD &= ~(1 << PD7);
        PORTB |= (1 << PB0);//
        speed = -speed;//removing the -ve
        duty = speed;
    
    }
    //    speed == 0 → brake pins,   duty = 0
    else if (speed == 0){
        PORTD |= (1 << PD7);
        PORTB |= (1 << PB0);
        duty = 0;
        
    }
    // 2. if (duty > MOTOR_MAX) duty = MOTOR_MAX;
    if (duty > MOTOR_MAX) duty = MOTOR_MAX;

    // 3. OCR0B = duty;
    OCR0B = duty;
}

int main(void) {
    motorInit();
    
    while (1) {
        motorSetA(100);  _delay_ms(1000);   // forward, 100/256 ≈ 39%
        motorSetA(0);    _delay_ms(1000);   // brake
        motorSetA(-100); _delay_ms(1000);   // reverse, 180/256 ≈ 70%
    }
}