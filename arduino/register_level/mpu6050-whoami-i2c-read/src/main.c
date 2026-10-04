#include "i2c.h"
#include "uart.h"

int main(void) {
    uartInit();
    i2cInit();

    uint8_t who = mpuReadRegister(0x75);
    uartSendString("WHO_AM_I: 0x");
    uartSendHex(who);
    uartSendString("\r\n");

    while (1) { ; }
    return 0;
}