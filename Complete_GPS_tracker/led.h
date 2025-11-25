/*
 * led.h
 *
 *  Created on: 25-Nov-2025
 *      Author: Aman Patidar
 */

#ifndef LED_H_
#define LED_H_

// Function Prototypes
void LED_Init(void);

// Red LED (PF1)
void LED_Red_On(void);
void LED_Red_Off(void);
void LED_Red_Toggle(void);

// Blue LED (PF2)
void LED_Blue_On(void);
void LED_Blue_Off(void);
void LED_Blue_Toggle(void);

// Green LED (PF3)
void LED_Green_On(void);
void LED_Green_Off(void);
void LED_Green_Toggle(void);



#endif /* LED_H_ */
