#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

#define toggle_count 125

static volatile uint8_t timer2_count = 0;
static volatile uint8_t change_led_state = 0;

ISR(TIMER1_COMPA_vect){
    PIND = (1 << PIND4);
}

ISR(TIMER2_COMPA_vect)
{
    timer2_count ++;
    if (timer2_count >= toggle_count){
        timer2_count = 0;
        change_led_state = 1;
    }
}

int main(void)
{
    DDRD |= (1 << DDD4);
    PORTD &= ~(1 << PORTD4);

    DDRD |= (1 << DDD3);
    PORTD &= ~(1 << PORTD3);

    TCCR1A = 0X00;
    TCCR1B = (1 << WGM12) | (1 << CS12);
    OCR1A = 31249;
    TIMSK1 = (1 << OCIE1A);

    TCCR2A = (1 << WGM21);
    TCCR2B = (1 << CS22);
    OCR2A = 249;
    TIMSK2 = (1 << OCIE2A);

    sei();

    while (1)
    {
        if (change_led_state)
        {
            ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
                change_led_state = 0;
            }
            PIND = (1 << PIND3);
        }
    }
}