#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "tm4c123gh6pm.h"
#include "uart.h"
#include "gps.h"

extern void UART2_init(void);

volatile char store[100];
volatile int i = 0;
volatile int sentence_status = 0;

void UART2_Interrupt_Config(void) {
    UART2_init();

    UART2_ICR_R &= ~(0x010);
    UART2_IM_R |= 0x10;


    NVIC_PRI8_R = (NVIC_PRI8_R & 0xFFFF1FFF) | 0x00004000;
    NVIC_EN1_R |= (1 << 1);
}

void UART2_Handler(void) {
    if (UART2_RIS_R & 0x10) {
        UART2_ICR_R = 0x10;

        char received_char = UART2_DR_R & 0xFF;


        if (received_char == '$') {
            i = 0;
        }


        if (sentence_status == 0) {


            if (received_char == '\n' || i >= 98) {
                store[i] = '\0';


                if (i > 6 && store[0]=='$' && store[1]=='G' && store[2]=='P' &&
                    store[3]=='R' && store[4]=='M' && store[5]=='C') {


                    int k = 0;
                    int c_count = 0;
                    int isValid = 0;

                    while(store[k] != '\0' && k < 98) {
                        if(store[k] == ',') c_count++;

                        if(c_count == 2) {

                            if(store[k+1] == 'A') {
                                isValid = 1;
                            }
                            break;
                        }
                        k++;
                    }

                    if (isValid) {
                        sentence_status = 1;

                    } else {

                        i = 0;
                    }

                } else {

                    i = 0;
                }

            } else {

                store[i] = received_char;
                i++;
            }
        }
    }
}

float getLatitude(volatile char *str) {
    if (sentence_status != 1) return 0.0;

    int commas = 0;
    int index = 0;
    float raw_val = 0.0;
    int degrees = 0;
    float minutes = 0.0;
    char direction = 'N';

    while (str[index] != '\0') {
        if (str[index] == ',') {
            commas++;
            if (commas == 3) raw_val = atof((char *)&str[index + 1]);
            if (commas == 4) {
                direction = str[index + 1];
                break;
            }
        }
        index++;
    }

    if (raw_val == 0.0) return 0.0;

    degrees = (int)(raw_val / 100);
    minutes = raw_val - (degrees * 100);
    float decimal_lat = degrees + (minutes / 60.0);
    if (direction == 'S') decimal_lat = -decimal_lat;
    return decimal_lat;
}

float getLongitude(volatile char *str) {
    if (sentence_status != 1) return 0.0;

    int commas = 0;
    int index = 0;
    float raw_val = 0.0;
    int degrees = 0;
    float minutes = 0.0;
    char direction = 'E';

    while (str[index] != '\0') {
        if (str[index] == ',') {
            commas++;
            if (commas == 5) raw_val = atof((char *)&str[index + 1]);
            if (commas == 6) {
                direction = str[index + 1];
                break;
            }
        }
        index++;
    }

    if (raw_val == 0.0) return 0.0;

    degrees = (int)(raw_val / 100);
    minutes = raw_val - (degrees * 100);
    float decimal_long = degrees + (minutes / 60.0);
    if (direction == 'W') decimal_long = -decimal_long;
    return decimal_long;
}

float getSpeed(volatile char *str) {
    if (sentence_status != 1) return 0.0;

    int commas = 0;
    int index = 0;
    while (str[index] != '\0') {
        if (str[index] == ',') {
            commas++;
            if (commas == 7) return atof((char *)&str[index + 1]);
        }
        index++;
    }
    return 0.0;
}
