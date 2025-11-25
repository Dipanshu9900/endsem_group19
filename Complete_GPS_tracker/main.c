#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include "tm4c123gh6pm.h"
#include "uart.h"
#include "gps.h"
#include "gsm.h"
#include "led.h"

extern void UART0_init(void);
extern void UART_write(char c);

float current_lat = 0.0;
float current_long = 0.0;
float current_speed = 0.0;

void UART_write_string(char *str) {
    while (*str) {
        UART_write(*str++);
    }
}

void UART0_log(const char *s){
    while(*s) UART_write(*s++);
}

void UART_write_float(float value) {
    if (value < 0) {
        UART_write('-');
        value = -value;
    }
    int int_part = (int)value;
    char buffer[10];
    int idx = 0;
    int k;

    if (int_part == 0) {
        UART_write('0');
    } else {
        while (int_part > 0) {
            buffer[idx++] = (int_part % 10) + '0';
            int_part /= 10;
        }
        for (k = idx - 1; k >= 0; k--) {
            UART_write(buffer[k]);
        }
    }
    UART_write('.');
    float fraction = value - (int)value;
    for (k = 0; k < 5; k++) {
        fraction *= 10;
        int digit = (int)fraction;
        UART_write(digit + '0');
        fraction -= digit;
    }
}

int main(void)
{
    UART0_init();
    UART7_Init();
    LED_Init();
    UART2_Interrupt_Config();
    _enable_interrupts();

    UART_write_string("GPS Initialized. Waiting for fix...\r\n");
    UART0_log("System 16MHz.\r\n");

    gsm_reset_hw(); // Function from gsm.c

    delay_ms(2000); // Function from gsm.c

    gsmInit(); // Function from gsm.c

    while(1){
            if (sentence_status == 1) {

                current_lat = getLatitude(store);
                current_long = getLongitude(store);
                current_speed = getSpeed(store);


                if (current_lat == 0.0f && current_long == 0.0f) {
                    UART0_log("GPS Valid but No Fix (0.0) - Retrying...\r\n");
                    i = 0;
                    sentence_status = 0;
                    continue;
                }



                UART_write_string("Lat: ");
                UART_write_float(current_lat);
                UART_write_string(" , Lon: ");
                UART_write_float(current_long);
                UART_write_string(" , Spd: ");
                UART_write_float(current_speed);
                UART_write('\r');
                UART_write('\n');


                i = 0;
                sentence_status = 0;


                bool Sendstatus = sendToThingSpeak(current_lat, current_long, current_speed);
                if(Sendstatus)
                {
                    LED_Green_On();
                    delay_ms(700);
                    LED_Green_Off();
                }else{
                    LED_Red_On();
                    delay_ms(700);
                    LED_Red_Off();
                }
                UART0_log("Data Sent. Waiting 45s...\r\n");
                delay_ms(45000);

            } else if (sentence_status == 2) {

                i = 0;
                sentence_status = 0;
            }
        }
}
