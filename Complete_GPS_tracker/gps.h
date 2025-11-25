#ifndef GPS_H
#define GPS_H

#include <stdint.h>

// Buffer to hold the GPRMC sentence
extern volatile char store[100];
extern volatile int i;
extern volatile int sentence_status;

// Function Prototypes
void UART2_Interrupt_Config(void);
float getLatitude(volatile char *str);
float getLongitude(volatile char *str);
float getSpeed(volatile char *str);

#endif
