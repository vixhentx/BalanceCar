#include "Motor.h"
#include "cmsis_os.h"

extern TIM_HandleTypeDef htim2,htim8,htim9;

#define M1PWM_hTIM  htim9
#define M2PWM_hTIM  htim9   
#define M1ENC_hTIM  htim2
#define M2ENC_hTIM  htim8

#define M1PWM_CHANNEL  TIM_CHANNEL_1
#define M2PWM_CHANNEL  TIM_CHANNEL_2

#define TIM_START(NAME)         HAL_TIM_Base_Start_IT(&(NAME##_hTIM))
#define ENC_START(NAME)      HAL_TIM_Encoder_Start(&NAME##_hTIM,TIM_CHANNEL_ALL)
#define TIM_GETCOUNTER(NAME)    __HAL_TIM_GET_COUNTER(&(NAME##_hTIM))
#define TIM_SETCOUNTER(NAME,COUNTER)    __HAL_TIM_SET_COUNTER(&(NAME##_hTIM),(COUNTER))
#define TIM_ENABLE(NAME)        __HAL_TIM_ENABLE(&(NAME##_hTIM))
#define TIM_DISABLE(NAME)        __HAL_TIM_DISABLE(&(NAME##_hTIM))
#define PWM_START(NAME)         HAL_TIM_PWM_Start(&NAME##_hTIM,NAME##_CHANNEL)
#define PWM_SETPULSE(NAME,PULSE)    __HAL_TIM_SetCompare(&NAME##_hTIM,NAME##_CHANNEL,(PULSE))
#define READPIN(NAME)           HAL_GPIO_ReadPin(NAME##_GPIO_Port,NAME##_Pin)
#define WRITEPIN(NAME,X)           HAL_GPIO_WritePin(NAME##_GPIO_Port,NAME##_Pin,(GPIO_PinState)(X))
#define DELAY_MS(T)             //osDelay((T))

int16_t M1Speed,M2Speed;

void Motor_Init(void)
{
    PWM_START(M1PWM);
    PWM_START(M2PWM);
    ENC_START(M1ENC);
    ENC_START(M2ENC);
}
/*-10000~0~+10000*/
void Motor_SetVoltage_L(int32_t volt)
{
    if (volt>0)
    {
        WRITEPIN(M1I1,0);
        WRITEPIN(M1I2,1);
    }
    else if(volt<0)
    {
        WRITEPIN(M1I1,1);
        WRITEPIN(M1I2,0);
        volt=-volt;
    }
    else
    {
        WRITEPIN(M1I1,0);
        WRITEPIN(M1I2,0);
		PWM_SETPULSE(M1PWM,0);
        return;
    }
    if(volt>10000)volt=10000;
    PWM_SETPULSE(M1PWM,volt);
}
/*-10000~0~+10000*/
void Motor_SetVoltage_R(int32_t volt)
{
    PWM_SETPULSE(M2PWM,0);
    DELAY_MS(1);
    if (volt>0)
    {
        WRITEPIN(M2I1,1);
        WRITEPIN(M2I2,0);
    }
    else if(volt<0)
    {
        WRITEPIN(M2I1,0);
        WRITEPIN(M2I2,1);
        volt=-volt;
    }
    else
    {
        WRITEPIN(M2I1,0);
        WRITEPIN(M2I2,0);
        return;
    }
    if(volt>10000)volt=10000;
    PWM_SETPULSE(M2PWM,volt);
}
/*-43~0~+43*/
int32_t Motor_L_GetSpeed(void)
{
    M1Speed=-TIM_GETCOUNTER(M1ENC);
    TIM_SETCOUNTER(M1ENC,0);
    return M1Speed;
}
/*-43~0~+43*/
int32_t Motor_R_GetSpeed(void)
{
    M2Speed=TIM_GETCOUNTER(M2ENC);
    TIM_SETCOUNTER(M2ENC,0);
    return M2Speed;
}
