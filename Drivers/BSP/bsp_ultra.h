#ifndef BSP_ULTRA_H
#define BSP_ULTRA_H

#include "stm32f1xx_hal.h"
#include "main.h"
#include <stdint.h>

// 函数声明
void BSP_Ultra_Init(void);
void delay_us(uint32_t us);
uint32_t Ultrasonic_GetPulseWidth(void);
uint8_t Ultrasonic_GetDistance(void);
float Ultrasonic_GetDistanceFloat(void);  // 新增：返回浮点距离，精确到0.1cm

// TIM1输入捕获中断回调函数 (在stm32f1xx_it.c中调用)
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim);

// 错误代码定义（使用无符号值）
#define ULTRASONIC_ERROR_TIMEOUT_WAITING_HIGH   255.0f
#define ULTRASONIC_ERROR_TIMEOUT_MEASURING      254.0f

#endif /* BSP_ULTRA_H */