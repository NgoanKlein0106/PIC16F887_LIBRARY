/*
 * File:   I2C.c
 * Author: NgoanKlein
 *
 * Created on December 23, 2025, 12:58 AM
 */

#include "Piclb_byNK.h"

void MI2C_init(unsigned long SCL_speed){//100kHz or 400kHz 
    TRISC3 = 1; //SCL pin
    TRISC4 = 1; //SDA pin

    SSPSTAT = 0; //SSP STATUS REGISTER 
    /* bit 7 SMP: 
     * bit 6 CKE:
     * bit 5 D/A:
     * bit 4 P: 
     * bit 3 S:
     * bit 2 R/W = 0: not transmit when initializing
     * bit 1 UA = 0: unused in 7 bits mode 
     * bit 0 BF = 0: blank at the beginning
     */
    SSPCON = 0x28; //SSP CONTROL REGISTER
    /* bit 7 WCOL:
     * bit 6 SSPOV:
     * bit 5 SSPEN = 1: must be 1 to activate I2C
     * bit 4 CKP:
     * bit 3-0 SSPM = 1000: Master mode
     */
    SSPCON2 = 0; //SSP CONTROL REGISTER 2
    /* bit 7 GCEN:
     * bit 6 ACKSTAT:
     * bit 5 ACKDT:
     * bit 4 ACKEN:
     * bit 3 RCEN:
     * bit 2 PEN:
     * bit 1 RSEN:
     * bit 0 SEN:
     */
    SSPADD = ((_XTAL_FREQ / 4) / SCL_speed) - 1; //Master mode: Clock register
}

void MI2C_wait(void) {
    //using SSPSTAT and SSPCON2 register
    //SSPCON2: in transmitting process will using bit 4 -> bit 0, all of them will be set as 1
    //SSPSTAT: using bit 2 R/W
    while (SSPSTAT & 0x04 || SSPCON2 & 0x1F);
    /* SSPSTAT & 0x04: when I2C transmit or receive the result will be 1 
     we need to wait
       SSPCON2 & 0x31: 
        bit 0: start
        bit 1: repeated start
        bit 2: stop
        bit 3: receive 
        bit 4: send ACK*/
}

void MI2C_start(void) {
    MI2C_wait();
    SEN = 1; //SSPCON2 initial Start condition
}

void MI2C_repeat(void){
    MI2C_wait();
    RSEN = 1;
}

void MI2C_stop(void) {
    MI2C_wait();
    PEN = 1; //SSPCON2 initial Stop condition
}

void MI2C_ACK(void) {//use when you want to receive data successively
    ACKDT = 0; //chose ACK -> pulling SDA down
    MI2C_wait();
    ACKEN = 1; //send ACK to start transmitting process
}

void MI2C_NACK(void) {//negative form of ACK, use when you want to stop receive
    ACKDT = 1;//chose NACK -> release SDA
    MI2C_wait();
    ACKEN = 1; //send ACK to start transmitting process
}

unsigned char MI2CRead_8bits(void) {
    MI2C_wait();
    RCEN = 1; // receiving enabled
    //Slave start to push 8 bits into SDA, master initial 8 pulse clock
    while (!SSPIF);
    /*based on interrupt flag of MSSP, SSPIF will be set as 1 
    when transmitting or receiving process are completed*/
    SSPIF = 0;
    //when SDA receive 8 bits enough SSPIF will be set as 1, we need to clear it
    MI2C_wait();
    return SSPBUF; // this register hold the data received or the data we wanna transmit
}

unsigned char MI2CWrite_8bits(unsigned data) {
    MI2C_wait();
    SSPBUF = data;
    //send the data into SSPBUF bit by bit and initial 8 clock pulse
    while (!SSPIF);
    SSPIF = 0;//when
    //SSPIF = 1 when we send 8 bits enough and a ACK bit
    return ACKSTAT; // if = 1 not received and otherwise _ use to detect wrong address
}