/*
 * File:   MPU6050.c
 * Author: DELL
 *
 * Created on December 29, 2025, 9:46 AM
 */


#include "Piclb_byNK.h"
#include "MPU6050.h"
#include "myMath.h"

void MPU_init(void) {
    MPUWrite(MPU6050_SMPLRT_DIV, 0x00); // collecting sample duration 1:1
    MPUWrite(MPU6050_CONFIG, 0x03); /*
    No sync, Gyro: Bandwidth 256Hz/ Delay: 0.98ms/ Filter: 8Hz
             Accel:Bandwidth 260Hz/ Delay: 0ms*/
    MPUWrite(MPU6050_GYRO_CONFIG, 0x08); /*
    Full scale range: +- 500dps*/
    MPUWrite(MPU6050_ACCEL_CONFIG, 0x00); /*
    Full scale range: +- 2g*/
    MPUWrite(MPU6050_PWR_MGMT_1, 0x01); /*
    PPL with x axis */
}

void MPU_check(void) {
    MI2C_start();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 0);
    MI2C_stop();
    if (ACKSTAT == 0) {
        printf("Correct address\r\n");
        int data;
        MI2C_start();
        MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 0);
        MI2CWrite_8bits(MPU6050_WHO_AM_I);
        MI2C_repeat();
        MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 1);
        data = MI2CRead_8bits();
        MI2C_NACK();
        MI2C_stop();
        if (data == MPU6050_DEVICE_ID) printf("Communication successful!\r\n");
        else printf("Communication fail\r\n");
    } else printf("Wrong address\r\n");
}

void MPUWrite(unsigned int addr, unsigned int data) {
    MI2C_start();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 0);
    MI2CWrite_8bits(addr);
    MI2CWrite_8bits(data);
    MI2C_stop();
}

int MPU_RawGyroX(void) {
    int H, L;
    MI2C_start();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 0);
    MI2CWrite_8bits(MPU6050_GYRO_XOUTH | 0x80);
    MI2C_repeat();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 1);
    H = MI2CRead_8bits();
    MI2C_ACK();
    L = MI2CRead_8bits();
    MI2C_NACK();
    MI2C_stop();
    return (H << 8) | L;
}

int MPU_RawGyroY(void) {
    int H, L;
    MI2C_start();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 0);
    MI2CWrite_8bits(MPU6050_GYRO_YOUTH | 0x80);
    MI2C_repeat();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 1);
    H = MI2CRead_8bits();
    MI2C_ACK();
    L = MI2CRead_8bits();
    MI2C_NACK();
    MI2C_stop();
    return (H << 8) | L;
}

int MPU_RawGyroZ(void) {
    int H, L;
    MI2C_start();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 0);
    MI2CWrite_8bits(MPU6050_GYRO_ZOUTH | 0x80);
    MI2C_repeat();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 1);
    H = MI2CRead_8bits();
    MI2C_ACK();
    L = MI2CRead_8bits();
    MI2C_NACK();
    MI2C_stop();
    return (H << 8) | L;
}

int MPU_RawXO(void){
    unsigned int c = 0;
    long int a = 0;
    while (c<101){
        if(millis() - t5 > 10){
        a += MPU_RawGyroX();
        c++;
        t5 = millis();
        }
    }
    if(c == 0) return 0;
    return a/c;
}
int MPU_RawYO(void){
    unsigned int c = 0;
    long int a = 0;
    while (c<101){
        if(millis() - t4 > 10){
        a += MPU_RawGyroY();
        c++;
        t4 = millis();
        }
    }
    if (c == 0) return 0;
    return a/c;
}
int MPU_RawZO(void){
    unsigned int c = 0;
    long int a = 0;
    while (c<101){
        if(millis() - t6 > 10){
        a += MPU_RawGyroZ();
        c++;
        t6 = millis();
        }
    }
    if(c == 0) return 0;
    return a/c;
}
unsigned char MPU_offset(void){
    //X = MPU_RawXO();
    Y = MPU_RawYO();
   // Z = MPU_RawZO();
    return 1;
}
int MPU_RawAccelX(void) {
    int H, L;
    MI2C_start();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 0);
    MI2CWrite_8bits(MPU6050_ACCEL_XOUTH | 0x80);
    MI2C_repeat();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 1);
    H = MI2CRead_8bits();
    MI2C_ACK();
    L = MI2CRead_8bits();
    MI2C_NACK();
    MI2C_stop();
    return (H << 8) | L;
}

int MPU_RawAccelY(void) {
    int H, L;
    MI2C_start();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 0);
    MI2CWrite_8bits(MPU6050_ACCEL_YOUTH | 0x80);
    MI2C_repeat();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 1);
    H = MI2CRead_8bits();
    MI2C_ACK();
    L = MI2CRead_8bits();
    MI2C_NACK();
    MI2C_stop();
    return (H << 8) | L;
}

int MPU_RawAccelZ(void) {
    int H, L;
    MI2C_start();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 0);
    MI2CWrite_8bits(MPU6050_ACCEL_ZOUTH | 0x80);
    MI2C_repeat();
    MI2CWrite_8bits(MPU6050_I2CADDR_DEFAULT | 1);
    H = MI2CRead_8bits();
    MI2C_ACK();
    L = MI2CRead_8bits();
    MI2C_NACK();
    MI2C_stop();
    return (H << 8) | L;
}

float MPU_AccelX(void) {
    return ((float)MPU_RawAccelX() / 16384);
}

float MPU_AccelY(void) {
    return ((float)MPU_RawAccelY() / 16384);
}

float MPU_AccelZ(void) {
    return ((float)MPU_RawAccelZ() / 16384);
}

float MPU_GyroX(void) {
    return ((float)MPU_RawGyroX()- X)/ 65.5;
}

float MPU_GyroY(void) {
    return ((float)MPU_RawGyroY() - Y) / 65.5;
}

float MPU_GyroZ(void) {
    return ((float)MPU_RawGyroZ() - Z) / 65.5;
}

float MPU_AGX(void) {
    if(millis() - t1 >= T){
        t1 = millis();
        //int d = millis() - t1;
        AGX = AGX + (T * MPU_GyroX())/1000;
    }
    return AGX;
}

float MPU_AGY(void) {
    if(millis() - t2 >= T){
        t2 = millis();
        //int d = millis() - t2;
        AGY = AGY + (T * MPU_GyroY())/1000;
    }
    return AGY;
}

float MPU_AGZ(void) {
    if(millis() - t3 >= T){
        t3 = millis();
        //int d = millis() - t3;
        AGZ = AGZ + (T * MPU_GyroZ())/1000;
    }
    return AGZ;
}

float MPU_AAX(void){
    return myAtan2(MPU_AccelY(), mySqrt(MPU_AccelX()*MPU_AccelX() + MPU_AccelZ()*MPU_AccelZ()))*180/PI;
}
float MPU_AAY(void){
    return myAtan2(MPU_AccelX(), mySqrt(MPU_AccelY()*MPU_AccelY() + MPU_AccelZ()*MPU_AccelZ()))*(-180)/PI;
}
float Interal = 0;
int SUM = 0;
int AngleY(void){
    
    
    if (millis() - tAngleY >= T){
    float d = millis() - tAngleY;
    tAngleY = millis();
    Interal = (Interal + (d* MPU_GyroY()/ 1000));
    SUM = dr1 * Interal  + dr2*MPU_AAY();
    }
    return  SUM;
}