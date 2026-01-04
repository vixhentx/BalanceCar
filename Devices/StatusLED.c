#include "StatusLED.h"
#include "main.h"
void StatusLED_ON(void)
{
    HAL_GPIO_WritePin(TEST_LIGHT_GPIO_Port,TEST_LIGHT_Pin,GPIO_PIN_SET);
}
void StatusLED_OFF(void)
{
    HAL_GPIO_WritePin(TEST_LIGHT_GPIO_Port,TEST_LIGHT_Pin,GPIO_PIN_RESET);
}
