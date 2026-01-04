/*
前进方向为typec口方向
电压值范围-1000~0~+1000
*/


#ifndef __MOTOR_H
#define __MOTOR_H

#include "main.h"



void Motor_Init(void);
void Motor_SetVoltage_L(int32_t volt);
void Motor_SetVoltage_R(int32_t volt);
int32_t Motor_L_GetSpeed(void);
int32_t Motor_R_GetSpeed(void);


#endif
