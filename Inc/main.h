/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define M1PWM_Pin GPIO_PIN_5
#define M1PWM_GPIO_Port GPIOE
#define M2PWM_Pin GPIO_PIN_6
#define M2PWM_GPIO_Port GPIOE
#define TEST_LIGHT_Pin GPIO_PIN_13
#define TEST_LIGHT_GPIO_Port GPIOC
#define MPU6050_SCL_Pin GPIO_PIN_10
#define MPU6050_SCL_GPIO_Port GPIOB
#define MPU6050_SDA_Pin GPIO_PIN_11
#define MPU6050_SDA_GPIO_Port GPIOB
#define M2I2_Pin GPIO_PIN_12
#define M2I2_GPIO_Port GPIOD
#define M2I1_Pin GPIO_PIN_13
#define M2I1_GPIO_Port GPIOD
#define M1I1_Pin GPIO_PIN_14
#define M1I1_GPIO_Port GPIOD
#define M1I2_Pin GPIO_PIN_15
#define M1I2_GPIO_Port GPIOD
#define M2C1_Pin GPIO_PIN_6
#define M2C1_GPIO_Port GPIOC
#define M2C2_Pin GPIO_PIN_7
#define M2C2_GPIO_Port GPIOC
#define M1C1_Pin GPIO_PIN_15
#define M1C1_GPIO_Port GPIOA
#define RGB_L_Pin GPIO_PIN_1
#define RGB_L_GPIO_Port GPIOD
#define RGB_R_Pin GPIO_PIN_3
#define RGB_R_GPIO_Port GPIOD
#define M1C2_Pin GPIO_PIN_3
#define M1C2_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
