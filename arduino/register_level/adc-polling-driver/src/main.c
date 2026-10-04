#include <avr/io.h> 
#include "uart.h"
#include <util/delay.h>


void adcInit(void) {
    ADMUX = (1 << REFS0);// ADMUX: reference = AVCC, using named bits
    ADCSRA = (1 << ADEN) | (1 << ADPS0) | (1 << ADPS1) | (1 << ADPS2);// ADCSRA: ADEN + prescaler 128, using named bits (ADPS2, ADPS1, ADPS0)
}

uint16_t adcRead(uint8_t channel) {
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);// set the channel
    ADCSRA |= (1 << ADSC);// start a conversion (
    while (ADCSRA & (1 << ADSC)){
        ;
    }// wait until ADSC goes back to 0
    return ADC; 
}


int main (void){
    adcInit();
    uartInit();
    
    while (1){
        uint16_t adcValue = adcRead(1);
        uartSendString("the reading is ");
        uartSendHex(adcValue >> 8);
        uartSendHex(adcValue & 0xFF);
        uartSendString("\r\n");
        _delay_ms(500);
    }

}
