#include "uart.h"

#define uart_en (1)
#define uart_rx (1<<9)
#define uart_tx (1<<8)


void UART0_init(){
    SYSCTL_RCGC2_R |= (1);  // clk enabled to port a for uart 0
    SYSCTL_RCGCUART_R |= (1);
    GPIO_PORTA_AFSEL_R |= (1<<1) | (1);  // PA 1 TRANSMITS
    GPIO_PORTA_DEN_R |= (1<<1) |(1);
    GPIO_PORTA_PCTL_R &= ~(0xFF);
    GPIO_PORTA_PCTL_R |= (0x11);

    UART0_CTL_R &= ~uart_en;
    UART0_IBRD_R = 104 ;
    UART0_FBRD_R = 11;
    UART0_LCRH_R = 0x60;
    UART0_CTL_R |= uart_en | uart_rx | uart_tx ;


}


void UART2_init(){
    SYSCTL_RCGC2_R |= (1<<3);  // clk enabled to port d for uart 2
    SYSCTL_RCGCUART_R |= (1<<2);
    GPIO_PORTD_LOCK_R = 0x4C4F434B;
    GPIO_PORTD_CR_R |= (1<<6);
    GPIO_PORTD_AFSEL_R |= (1<<6);
    GPIO_PORTD_DEN_R |= (1<<6);
    GPIO_PORTD_PCTL_R &= ~(0xF << 24);
    GPIO_PORTD_PCTL_R |= (1<<24);

    UART2_CTL_R &= ~uart_en;
    UART2_IBRD_R = 104 ;
    UART2_FBRD_R = 11;
    UART2_LCRH_R = 0x60;
    UART2_CTL_R |= uart_en | uart_rx ;

}

char UART_read (void){
    while(UART2_FR_R & (1<<4));
    return UART2_DR_R & (0xFF);
}

void UART_write (char c){
    while(UART0_FR_R & (1<<5));
    UART0_DR_R = c;
}
