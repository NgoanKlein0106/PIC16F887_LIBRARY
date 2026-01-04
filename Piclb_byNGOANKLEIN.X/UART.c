/*
 * File:   UART.c
 * Author: DELL
 *
 * Created on December 19, 2025, 11:09 PM
 */


#include "Piclb_byNK.h"

void UART_init(int X){//X: according to data sheet 196
    TRISC6 = 0; //TX
    TRISC7 = 1; //RX  
    //Baud setup
    SPBRG = X; //9600
    SPBRGH = 0;       
    BRG16 =0;
  
    SPEN = 1;//Start UART
    
    //Transmit 
    TX9 = 0; //8bits mode
    TXEN = 1;//Transmit enabled
    SYNC = 0;//If you want to communicate with PC, this bit must be 0
    BRGH = 1;//High speed
    
    //Receive
    RX9 = 0;//8 bits mode
    CREN = 1;//Enabled receive
    
}
void UART_write(unsigned char data){
    while(!TXIF);
    TXREG = data;
}
void putch( char data){
    UART_write(data);
}
char UART_available(void){
    return RCIF;
}
char UART_read(void){
    if (OERR){
        CREN = 0;
        CREN = 1;
    }
    if (FERR){
        return 0;
    }
    return RCREG;
}


