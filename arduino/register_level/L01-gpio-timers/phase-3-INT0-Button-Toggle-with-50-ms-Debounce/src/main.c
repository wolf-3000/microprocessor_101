#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

volatile uint32_t sys_tick = 0;
volatile uint8_t btn_event = 0;
volatile uint32_t last_read = 0;

ISR(TIMER1_COMPA_vect)
{
    sys_tick++;
}

ISR(INT0_vect)
{
    uint32_t now = sys_tick;
    if (now - last_read >= 100){
        btn_event = 1;
        last_read = now;
    }
}

uint32_t get_tick(void) {
    uint32_t t = 0;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
        t = sys_tick;
    }  
    return t;
}

int main(void)
{
    //PINS CONFIG
    DDRD &= ~(1 << DDD2);
    DDRD |= (1 << DDD3);
    DDRD |= (1 << DDD4);
    PORTD |= (1 << PORTD2);

    //TIMER1 
    TCCR1A = 0x00;
    TCCR1B = (1 << WGM12) | (1 << CS11) |(1 << CS10);
    OCR1A = 249;
    TIMSK1 = (1 << OCIE1A);

    //INT0
    EICRA = (1 << ISC01);
    EIMSK |= (1 << INT0);

    sei();

    uint32_t last_blink = 0;

    while (1)
    {
        uint32_t m = get_tick();
        if (m - last_blink >= 500){
            last_blink = m;
            PIND = (1 << PIND3);
        }

        if (btn_event == 1){
            ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
                btn_event = 0;
            }
            PIND = (1 << PIND4);
        }
    }


}