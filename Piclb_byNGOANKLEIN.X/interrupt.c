/*
 * File:   interrupt.c
 * Author: DELL
 *
 * Created on December 27, 2025, 11:50 PM
 */


#include "Piclb_byNK.h"
unsigned long int mil = 0;
unsigned unsigned char receive = 0;
void __interrupt() isr(void){
    if (TMR1IF == 1 && TMR1IE == 1)
    {
        TMR1IF = 0;
        mil += 1;
        TMR1H = 0XEC;
        TMR1L = 0X78;
    }
    if (RCIE == 1&& RCIF == 1){
        receive = UART_read();
    }
} 
void Interrupt_init(void){
    GIE = 1;
    PEIE = 1;
    RCIE = 1;
}
