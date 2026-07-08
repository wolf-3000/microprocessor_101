#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

volatile uint8_t button[] = {0, 64, 127, 191, 255};
volatile int8_t indexx = 0;
volatile int8_t increment = 1;

volatile uint32_t debounce_counter = 0;
volatile uint8_t debounce_active = 0;

// timer0 init
void timer0_init(void)
{
    OCR0A = 0;
    TCCR0A = (1 << COM0A1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01);
}
// timer2 init
void timer2_init(void)
{
    OCR2B = 64;
    TCCR2A = (1 << COM2B1) | (1 << WGM21) | (1 << WGM20);
    TCCR2B = (1 << CS21);
}

// timer1 init
void timer1_init(void)
{
    OCR1A = 2999;
    TCCR1A = (1 << COM1A0);
    TCCR1B = (1 << CS11) | (1 << WGM12);
    TIMSK1 = (1 << OCIE1A);
}

void int0_init(void)
{
    EICRA |= (1 << ISC01);
    EIMSK |= (1 << INT0);
}

void pin_init(void)
{
    DDRB |= (1 << DDB1);
    DDRD |= (1 << DDD6);
    DDRD |= (1 << DDD3);
    DDRD &= ~(1 << DDD2);
    PORTD |= (1 << PORTD2);
}

ISR(INT0_vect)
{
    if (debounce_active)
        return;
    debounce_active = 1;
    debounce_counter = 0;

    if ((indexx + increment > 4) || (indexx + increment < 0))
        increment = -increment;
    indexx += increment;
    OCR0A = button[indexx];
}

ISR(TIMER1_COMPA_vect)
{
    debounce_counter++;
    if (debounce_counter >= 34)
        debounce_active = 0;
}

int main(void)
{
    timer0_init();
    timer2_init();
    timer1_init();
    pin_init();
    int0_init();

    sei();

    while (1)
    {
    }
}
