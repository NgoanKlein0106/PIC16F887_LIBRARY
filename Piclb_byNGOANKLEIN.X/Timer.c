/*
 * File:   Timer1.c
 * Author: DELL
 *
 * Created on December 27, 2025, 11:29 PM
 */


#include "Piclb_byNK.h"

void Millis_init(void){
    TMR1IF = 0;
    TMR1IE = 1;
    T1CON = 0X00;
    TMR1ON = 1;
    TMR1H = 0XEC;
    TMR1L = 0X78;
}
unsigned long int millis(void){
    return mil;
}