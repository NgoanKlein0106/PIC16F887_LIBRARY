/*
 * File:   L3G4200D.c
 * Author: DELL
 *
 * Created on December 26, 2025, 9:51 PM
 */

//dps = degrees per second
//mdps = milli-degrees per second
#include "L3G4200D.h"
#include "Piclb_byNK.h"

void L3G4_check(void){// check for connection between PIC and L3G4200D
    MI2C_start();
    MI2CWrite_8bits(L3G4_ADDR | 0);
    MI2C_stop();
    if(ACKSTAT == 0){
        printf("Correct address!\r\n");
        int data;
        MI2C_start();
        MI2CWrite_8bits(L3G4_ADDR | 0);
        MI2CWrite_8bits(WHO_AM_I);
        MI2C_repeat();
        MI2CWrite_8bits(L3G4_ADDR | 1);
        data = MI2CRead_8bits();
        MI2C_NACK();
        MI2C_stop();
        if(data == 0xD3){
            printf("Communication OK!\r\n");
        }else{
            printf("Communication Wrong!\r\n");
        }
    }else if(ACKSTAT == 1){
        printf("Wrong address!\r\n");
    }// when slave send ack this mean it was connected otherwise it will send nack
    
}
void L3G4Write(unsigned int addr, unsigned int data){
    MI2C_start();
    MI2CWrite_8bits(L3G4_ADDR | 0);
    MI2CWrite_8bits(addr);
    MI2CWrite_8bits(data);
    MI2C_stop();
}
void L3G4_init(void){
    L3G4Write(CTRL_REG1, 0XAF); 
    /*collect sample 400Hz, low pass filter 50Hz, power on, xen, yen, zen*/
    L3G4Write(CTRL_REG4, 0xB0);
    /*2000dps*/
}
int RawY(void){
    int L, H;
    MI2C_start();
    MI2CWrite_8bits(L3G4_ADDR | 0);
    MI2CWrite_8bits(OUT_Y_L | 0x80);
    MI2C_repeat();
    MI2CWrite_8bits(L3G4_ADDR | 1);
    L = MI2CRead_8bits();
    MI2C_ACK();
    H = MI2CRead_8bits();
    MI2C_NACK();
    MI2C_stop();
    return ((H << 8) | L);
}

