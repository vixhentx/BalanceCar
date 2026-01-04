#ifndef _DMP_PORT_H
#define _DMP_PORT_H

#include "cmsis_os.h"
#include "main.h"





short i2c_read(unsigned char slave_addr, unsigned char reg_addr,
                     unsigned char length, unsigned char *data);
short i2c_write(unsigned char slave_addr, unsigned char reg_addr,
                unsigned char length, unsigned char const *data);


//#define i2c_read(A,B,C,D)   HAL_I2C_Mem_Read(&MPU6050_hI2C,A<<1,B,I2C_MEMADD_SIZE_8BIT,D,C,HAL_MAX_DELAY)
//#define i2c_write(A,B,C,D)  HAL_I2C_Mem_Write(&MPU6050_hI2C,A<<1,B,I2C_MEMADD_SIZE_8BIT,D,C,HAL_MAX_DELAY)
#define delay_ms        osDelay
#define log_i    
#define log_e   
#define min(a,b)        ((a<b)?a:b)

#define get_ms(X)   *(X)=xTaskGetTickCount()

#endif // _DMP_PORT_H
