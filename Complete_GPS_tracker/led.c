#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "led.h"

// Pin Definitions for Port F
#define RED_PIN   (1U << 1) // PF1
#define BLUE_PIN  (1U << 2) // PF2
#define GREEN_PIN (1U << 3) // PF3

void LED_Init(void) {
            SYSCTL_RCGC2_R = 0x00000020;

            // 2. Unlock Port F
            GPIO_PORTF_LOCK_R = 0x4C4F434B;
            GPIO_PORTF_CR_R = 0x01;

            // 3. Set LED pins as outputs
            GPIO_PORTF_DIR_R = 0x0E;

            // 4. Enable digital functionality
            GPIO_PORTF_DEN_R = 0x1F;

            // 5. Enable pull-up resistors for switches
            GPIO_PORTF_PUR_R = 0x11;
}

// ---------------- RED LED (PF1) ----------------
void LED_Red_On(void) {
    GPIO_PORTF_DATA_R |= RED_PIN;
}

void LED_Red_Off(void) {
    GPIO_PORTF_DATA_R &= ~RED_PIN;
}

void LED_Red_Toggle(void) {
    GPIO_PORTF_DATA_R ^= RED_PIN;
}

// ---------------- BLUE LED (PF2) ----------------
void LED_Blue_On(void) {
    GPIO_PORTF_DATA_R |= BLUE_PIN;
}

void LED_Blue_Off(void) {
    GPIO_PORTF_DATA_R &= ~BLUE_PIN;
}

void LED_Blue_Toggle(void) {
    GPIO_PORTF_DATA_R ^= BLUE_PIN;
}

// ---------------- GREEN LED (PF3) ----------------
void LED_Green_On(void) {
    GPIO_PORTF_DATA_R |= GREEN_PIN;
}

void LED_Green_Off(void) {
    GPIO_PORTF_DATA_R &= ~GREEN_PIN;
}

void LED_Green_Toggle(void) {
    GPIO_PORTF_DATA_R ^= GREEN_PIN;
}
