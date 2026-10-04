#ifndef UART_H
#define UART_H

#include <stdint.h>

/* Override on the command line with -DUART_BAUD=115200UL if wanted. */
#ifndef UART_BAUD
#define UART_BAUD 9600UL
#endif

void uart_init(void);
void uart_send_char(char c);
char uart_receive_char(void);
void uart_send_string(const char *str);
void uart_send_hex(uint8_t value);   /* two uppercase nibbles, no prefix */

#endif /* UART_H */
