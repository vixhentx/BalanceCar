#include "RGB5050.h"

extern TIM_HandleTypeDef htim3;

#define RGB5050_PULSE_LONG      10
#define RGB5050_PULSE_SHORT     5
#define RGB5050_PULSE_RESET     1500

#define RGB5050_Handler &htim3
//#define RGB5050_WritePin(CHANNEL,LEVEL) HAL_GPIO_WritePin(GPIOD,RGB_L_Pin,(GPIO_PinState)(LEVEL))
#define RGB5050_WritePin(CHANNEL,LEVEL) HAL_GPIO_WritePin(channel_port[CHANNEL],channel_pin[CHANNEL],(GPIO_PinState)(LEVEL))

uint8_t channel_count=2;
GPIO_TypeDef *channel_port[]={RGB_L_GPIO_Port,RGB_R_GPIO_Port};
uint16_t channel_pin []={RGB_L_Pin,RGB_R_Pin};

/// @brief 定时 5/84 us ,使用tim3
/// @param t 多少个5/84us
void RGB5050_Delay(uint32_t t)
{
    __HAL_TIM_SET_COUNTER(RGB5050_Handler,0xfff0-t);
    HAL_TIM_Base_Start(RGB5050_Handler);
    while(__HAL_TIM_GET_COUNTER(RGB5050_Handler)>=0xfff0);
    HAL_TIM_Base_Stop(RGB5050_Handler);
}
void RGB5050_SendByte(uint8_t byte,uint16_t channel)
{
    for(uint8_t i=0;i<8;i++)
    {
        if(byte&(0x80>>i))/*1*/
        {
            RGB5050_WritePin(channel,1);
            RGB5050_Delay(RGB5050_PULSE_LONG);
            RGB5050_WritePin(channel,0);
            RGB5050_Delay(RGB5050_PULSE_SHORT);
        }
        else        /*0*/
        {
            RGB5050_WritePin(channel,1);
            RGB5050_Delay(RGB5050_PULSE_SHORT);
            RGB5050_WritePin(channel,0);
            RGB5050_Delay(RGB5050_PULSE_LONG);
        }
    }
}
void RGB5050_SendData(uint16_t channel,uint8_t r,uint8_t g,uint8_t b)
{
    RGB5050_Reset(channel);
    RGB5050_SendByte(channel,g);
    RGB5050_SendByte(channel,r);
    RGB5050_SendByte(channel,b);
    RGB5050_Reset(channel);
}
void RGB5050_Reset(uint16_t channel)
{
    RGB5050_WritePin(channel,0);
    RGB5050_Delay(RGB5050_PULSE_RESET);
}
