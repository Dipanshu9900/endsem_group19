#include "gsm.h"
#include "tm4c123gh6pm.h"
#include <string.h>
#include <stdio.h>


extern void UART_write(char c);
extern void UART0_log(const char *s);


static volatile char rb_buf[UART7_BUF_SIZE];
static volatile uint16_t rb_head = 0;
static volatile uint16_t rb_tail = 0;



void delay_ms(uint32_t ms){
    volatile uint32_t i;
    while(ms--){

        for(i=0; i<3180; i++);
    }
}

static void RB_Clear(){
    rb_head = rb_tail = 0;
}

static void RB_Put(char c){
    uint16_t next = (rb_head + 1) % UART7_BUF_SIZE;
    if(next != rb_tail){
        rb_buf[rb_head] = c;
        rb_head = next;
    }
}

static int RB_Get(char *c){
    if(rb_head == rb_tail) return 0;
    *c = rb_buf[rb_tail];
    rb_tail = (rb_tail + 1) % UART7_BUF_SIZE;
    return 1;
}

void UART7_TxString(const char *s){
    while(*s){
        while(UART7_FR_R & UART_FR_TXFF);
        UART7_DR_R = *s++;
    }
}


void UART7_Init(void){
    SYSCTL_RCGCUART_R |= (1<<7);
    SYSCTL_RCGCGPIO_R |= (1<<4);
    while(!(SYSCTL_PRUART_R & (1<<7)));

    GPIO_PORTE_AFSEL_R |= (1<<0) | (1<<1);
    GPIO_PORTE_DEN_R   |= (1<<0) | (1<<1);
    GPIO_PORTE_PCTL_R = (GPIO_PORTE_PCTL_R & ~0xFF) | GPIO_PCTL_PE0_U7RX | GPIO_PCTL_PE1_U7TX;

    GPIO_PORTE_AMSEL_R &= ~0x03;
    GPIO_PORTE_PUR_R &= ~0x03;

    UART7_CTL_R &= ~UART_CTL_UARTEN;

    // 16 MHz Clock / (16 * 115200) = 8.6805
    // IBRD = 8, FBRD = 44
    UART7_IBRD_R = 8;
    UART7_FBRD_R = 44;

    UART7_LCRH_R = UART_LCRH_WLEN_8 | UART_LCRH_FEN;
    UART7_IM_R |= UART_IM_RXIM | UART_IM_RTIM;
    NVIC_EN1_R |= (1<<31);
    UART7_CTL_R = UART_CTL_UARTEN | UART_CTL_RXE | UART_CTL_TXE;

    RB_Clear();
    __asm(" CPSIE I");
    UART0_log("UART7 Ready (16MHz)\r\n");
}

void UART7_Handler(void){
    uint32_t st = UART7_MIS_R;
    if(st & (UART_MIS_RXMIS | UART_MIS_RTMIS)){
        while(!(UART7_FR_R & UART_FR_RXFE)){
            char c = UART7_DR_R & 0xFF;

            if(c == '\r' || c == '\n' || (c >= 32 && c <= 126)){
                RB_Put(c);
            }
        }
        UART7_ICR_R = UART_ICR_RXIC | UART_ICR_RTIC;
    }
}

void gsm_reset_hw(void) {
    UART0_log("Initializing GSM Hard Reset on PB5...\r\n");

    SYSCTL_RCGCGPIO_R |= (1 << 1);
    while(!(SYSCTL_PRGPIO_R & (1 << 1)));


    GPIO_PORTB_DIR_R |= (1 << 5);
    GPIO_PORTB_DEN_R |= (1 << 5);
    GPIO_PORTB_AMSEL_R &= ~(1 << 5);
    GPIO_PORTB_AFSEL_R &= ~(1 << 5);


    GPIO_PORTB_DATA_R |= (1 << 5);
    delay_ms(2000);

    UART0_log("Resetting the A7672S module...\r\n");

    GPIO_PORTB_DATA_R &= ~(1 << 5);
    delay_ms(200);

    GPIO_PORTB_DATA_R |= (1 << 5);

    UART0_log("Module reset complete. Waiting 10s for boot...\r\n");
    delay_ms(10000);
}



bool sendAT(const char *cmd, const char *expect, uint32_t timeout)
{
    char resp[UART7_BUF_SIZE];
    uint32_t idx = 0;
    uint32_t elapsed = 0;

    RB_Clear();
    delay_ms(50); // Small delay
    RB_Clear();

    UART0_log("\r\n>> ");
    UART0_log(cmd);
    UART0_log("\r\n");

    UART7_TxString(cmd);
    UART7_TxString("\r\n");

    memset(resp, 0, sizeof(resp));

    while(elapsed < timeout)
    {
        char c;
        while(RB_Get(&c))
        {
            UART_write(c);
            if(idx < UART7_BUF_SIZE - 1) {
                resp[idx++] = c;
                resp[idx] = '\0';
            }
            if(expect != NULL) {
                if(strstr(resp, expect) != NULL) return true;
            }
        }
        delay_ms(1);
        elapsed++;
    }

    if(expect == NULL) return true;
    return false;
}

void gsmInit(void) {
    sendAT("AT", "OK", 1000);
    sendAT("ATE0", "OK", 1000);
    sendAT("AT+CREG?", NULL, 2000);
}

bool sendToThingSpeak(float lat, float lon, float spd) {
    char cmd[256];
    int lat_i = (int)lat; int lat_f = (int)((lat-lat_i)*10000);
    int lon_i = (int)lon; int lon_f = (int)((lon-lon_i)*10000);

    UART0_log("\r\n=== Uploading ===\r\n");

    sendAT("AT+HTTPTERM", NULL, 1000);

    if(!sendAT("AT+HTTPINIT", "OK", 5000)) {
        UART0_log("HTTPINIT Failed\r\n");
        return false;
    }

    sprintf(cmd, "AT+HTTPPARA=\"URL\",\"http://api.thingspeak.com/update?api_key=%s&field1=%d.%04d&field2=%d.%04d\"",
            THINGSPEAK_API_KEY, lat_i, lat_f, lon_i, lon_f);

    if(!sendAT(cmd, "OK", 2000)) {
        UART0_log("HTTPPARA Failed\r\n");
        return false;
    }

    if(sendAT("AT+HTTPACTION=0", "200", 10000)) {
        UART0_log("\r\nSUCCESS\r\n");
    } else {
        UART0_log("\r\nFAILED to get 200 OK\r\n");
    }

    sendAT("AT+HTTPTERM", NULL, 1000);
    return true;
}
