#ifndef UART_H
#define UART_H

#include "stm32f4xx.h"
#include <stdint.h>

void uart2_init(uint32_t baud);
void uart2_write_char(char c);
void uart2_write_string(char *s);

int uart2_available(void);
char uart2_read(void);

#endif
