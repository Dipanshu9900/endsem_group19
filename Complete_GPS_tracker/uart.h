#ifndef UART_H
#define UART_H
#include "tm4c123gh6pm.h"
#include <stdint.h>

void UART0_init(void);
void UART2_init(void);
char UART_read(void);
void UART_write(char c);

#endif
