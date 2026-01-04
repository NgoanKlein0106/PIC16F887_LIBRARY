/*
 * File:   test.c
 * Author: DELL
 *
 * Created on December 26, 2025, 2:26 PM
 */


#include "Piclb_byNK.h"
#include "MPU6050.h"
#include "myMath.h"
void main(void) {
    ANSEL = 0;
    ANSELH = 0;
    PORTB = 0X00;
    TRISB = 0X00;
    UART_init(129);
    MI2C_init(100000);
    MPU_init();
    unsigned long int time = 0, time1 = 0;
    Millis_init();
    Interrupt_init();
    MPU_check();
    MPU_offset();
    printf("Offset\n\r");
    while (1) {
        if (receive == 'A') {
            if (millis() - time1 >= 10) {
            //float eRROR = AngleY();
            //int ERROR = (int)eRROR;
                time1 = millis();
                printf("%d\n\r", (int)MPU_AGY());
                
//                        if (ERROR >= 90){
//                RD1 = 1;
//            }
//            else{
//                RD1 = 0;
//            }
//            if (ERROR <= -90){
//                RD2 = 1;
//            }
//            else{
//                RD2 = 0;
//            }
//             if (ERROR > -20 && ERROR < 20){
//                RB0 = 1;
//            }
//            else{
//                RB0 = 0;
//            }
            }
        }

    }}