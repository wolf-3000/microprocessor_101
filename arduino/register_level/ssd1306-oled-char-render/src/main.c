#include "i2c.h"
#include "uart.h"
#include "ssd1306.h"

#include <avr/pgmspace.h>

const uint8_t font5x7[][5] PROGMEM = {
    {0x00, 0x00, 0x00, 0x00, 0x00}, // 32: space
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 33: test glyph
};

uint8_t ssd1306WriteChar(char c)
{
    uint8_t index = c - 32;
    // start a data transaction: START, address, control byte 0x40
    if (i2cStart() != I2C_START)
    {
        i2cStop();
        return 1;
    }
    if (i2cSendAddress(SSD1306_ADDR_W) != I2C_SLA_W_ACK)
    {
        i2cStop();
        return 2;
    }
    if (i2cWriteByte(0x40) != I2C_DATA_ACK)
    {
        i2cStop();
        return 3;
    }
    // loop 5 times: send pgm_read_byte(&font5x7[index][i])
    for (int i = 0; i < 5; i++)
    {
        if (i2cWriteByte(pgm_read_byte(&font5x7[index][i])) != I2C_DATA_ACK)
        {
            i2cStop();
            return 4;
        }
    }
    // send one 0x00 for spacing
    if (i2cWriteByte(0x00) != I2C_DATA_ACK)
    {
        i2cStop();
        return 5;
    }
    // STOP, return 0
    i2cStop();
    return 0;
}

const char *ssd1306ErrorString(uint8_t code)
{
    switch (code)
    {
    case 0:
        return "OK";
    case 1:
        return "WriteChar: START failed";
    case 2:
        return "WriteChar: address NACK";
    case 3:
        return "WriteChar: control byte NACK";
    case 4:
        return "WriteChar: font data NACK";
    case 5:
        return "WriteChar: spacing byte NACK";
    default:
        return "Unknown error";
    }
}

int main (void){

    uart_init();
    i2cInit();
    ssd1306_init(SSD1306_ADDR_W);
    ssd1306_fill(0x00, SSD1306_ADDR_W);

    ssd1306_set_column_range(0, 127, SSD1306_ADDR_W);
    ssd1306_set_page_range(0, 0, SSD1306_ADDR_W);

    uint8_t err = ssd1306WriteChar('!');
    uart_send_string(ssd1306ErrorString(err));
    uart_send_string("\r\n");

    while (1){
        ;
    }

}
