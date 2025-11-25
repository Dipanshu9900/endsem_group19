#ifndef GSM_H
#define GSM_H

#include <stdint.h>
#include <stdbool.h>


#define THINGSPEAK_API_KEY "7XHX7R7O436U9K6K"
#define UART7_BUF_SIZE 1024


void UART7_Init(void);
void gsm_reset_hw(void);
void gsmInit(void);


void delay_ms(uint32_t ms);


bool sendAT(const char *cmd, const char *expect, uint32_t timeout);
bool sendToThingSpeak(float lat, float lon, float spd);


void UART7_Handler(void);

#endif
