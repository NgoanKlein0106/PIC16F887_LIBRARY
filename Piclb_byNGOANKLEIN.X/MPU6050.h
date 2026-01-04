/* Microchip Technology Inc. and its subsidiaries.  You may use this software 
 * and any derivatives exclusively with Microchip products. 
 * 
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER 
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED 
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A 
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION 
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION. 
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS 
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE 
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS 
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF 
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE 
 * TERMS. 
 */

/* 
 * File:   
 * Author: 
 * Comments:
 * Revision history: 
 */

// This is a guard condition so that contents of this file are not included
// more than once.  
#ifndef MPU6050_H
#define	MPU6050_H
#include "Piclb_byNK.h"
#define dr1 0.80
#define dr2 (1 - dr1)

#define MPU6050_I2CADDR_DEFAULT                                                \
  0x68<<1                         ///< MPU6050 default i2c address w/ AD0 high
#define MPU6050_DEVICE_ID 0x68 ///< The correct MPU6050_WHO_AM_I value

#define MPU6050_SELF_TEST_X                                                    \
  0x0D ///< Self test factory calibrated values register
#define MPU6050_SELF_TEST_Y                                                    \
  0x0E ///< Self test factory calibrated values register
#define MPU6050_SELF_TEST_Z                                                    \
  0x0F ///< Self test factory calibrated values register
#define MPU6050_SELF_TEST_A                                                    \
  0x10 ///< Self test factory calibrated values register
#define MPU6050_SMPLRT_DIV 0x19  ///< sample rate divisor register
#define MPU6050_CONFIG 0x1A      ///< General configuration register
#define MPU6050_GYRO_CONFIG 0x1B ///< Gyro specfic configuration register
#define MPU6050_ACCEL_CONFIG                                                   \
  0x1C ///< Accelerometer specific configration register
#define MPU6050_INT_PIN_CONFIG 0x37 ///< Interrupt pin configuration register
#define MPU6050_INT_ENABLE 0x38     ///< Interrupt enable configuration register
#define MPU6050_INT_STATUS 0x3A     ///< Interrupt status register
#define MPU6050_WHO_AM_I 0x75       ///< Divice ID register
#define MPU6050_SIGNAL_PATH_RESET 0x68 ///< Signal path reset register
#define MPU6050_USER_CTRL 0x6A         ///< FIFO and I2C Master control register
#define MPU6050_PWR_MGMT_1 0x6B        ///< Primary power/sleep control register
#define MPU6050_PWR_MGMT_2 0x6C ///< Secondary power/sleep control register
#define MPU6050_TEMP_H 0x41     ///< Temperature data high byte register
#define MPU6050_TEMP_L 0x42     ///< Temperature data low byte register
#define MPU6050_ACCEL_OUT 0x3B  ///< base address for sensor data reads
#define MPU6050_MOT_THR 0x1F    ///< Motion detection threshold bits [7:0]
#define MPU6050_MOT_DUR 0x20 ///< Duration counter threshold for motion int. 1 kHz rate, LSB = 1 ms   
#define MPU6050_ACCEL_XOUTH 0X3B
#define MPU6050_ACCEL_XOUTL 0X3C
#define MPU6050_ACCEL_YOUTH 0X3D
#define MPU6050_ACCEL_YOUTL 0X3E
#define MPU6050_ACCEL_ZOUTH 0X3F
#define MPU6050_ACCEL_ZOUTL 0X40
#define MPU6050_GYRO_XOUTH 0X43
#define MPU6050_GYRO_XOUTL 0X44
#define MPU6050_GYRO_YOUTH 0X45
#define MPU6050_GYRO_YOUTL 0X46
#define MPU6050_GYRO_ZOUTH 0X47
#define MPU6050_GYRO_ZOUTL 0X48                                                   \
  

void MPUWrite(unsigned int addr, unsigned int data);
void MPU_init(void);
void MPU_check(void);
//int MPU_RawGyroX(void);

//int MPU_RawAccelX(void);
//int MPU_RawAccelY(void);
//int MPU_RawAccelZ(void);
//int MPU_AccelX(void);
//int MPU_AccelY(void);
//int MPU_AccelZ(void);
//int MPU_GyroX(void);
//int MPU_GyroY(void);
//int MPU_GyroZ(void);
//int MPU_AGX(void);
//int MPU_AGY(void);
//int MPU_AGZ(void);

int MPU_RawGyroX(void);
int MPU_RawGyroY(void);
int MPU_RawGyroZ(void);

int MPU_RawAccelX(void);
int MPU_RawAccelY(void);
int MPU_RawAccelZ(void);


float MPU_AccelX(void);
float MPU_AccelY(void);
float MPU_AccelZ(void);

float MPU_GyroX(void);
float MPU_GyroY(void);
float MPU_GyroZ(void);

float MPU_AGX(void);
float MPU_AGY(void);
float MPU_AGZ(void);

float MPU_AAX(void);
float MPU_AAY(void);

int AngleY(void);
unsigned long int t1 = 1100,
                  t2 = 1100,
                  t3 = 1100,
                  t4 = 0,
                  t5 = 0,
                  t6 = 0,
                  toffset = 1000,
                  tAngleY = 1500,
                  T = 5;
               

float AGX = 0;
float AGY = 0;
float AGZ = 0;

int X=0, Y=0, Z=0;

unsigned char MPU_offset(void);
int MPU_RawZO(void);
int MPU_RawYO(void);
int MPU_RawXO(void);
#endif	/* XC_HEADER_TEMPLATE_H */

