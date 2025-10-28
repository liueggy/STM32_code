/*
 * bsp_servo.h
 *
 *  Created on: Oct 4, 2025
 *      Author: STM32 BSP
 */

#ifndef __BSP_SERVO_H
#define __BSP_SERVO_H

#include "main.h"
#include "stm32f1xx_hal.h"
#include "tim.h"

// 投放舵机PWM值定义 (TIM4_CH3, 180°舵机, 50Hz)
// 基于72MHz/(2000×720)=50Hz, 1ms=36, 1.5ms=54, 2ms=72
#define THROW_SERVO_ANGLE_N45       36  // 1.0ms -45° 短端
#define THROW_SERVO_ANGLE_0         54  // 1.5ms 0° 水平位置
#define THROW_SERVO_ANGLE_P45       72  // 2.0ms 45° 长端

// 旋转舵机PWM值定义 (TIM3_CH3, 270°舵机, 50Hz)
// 270°舵机通常需要0.5ms-2.5ms的脉宽范围
#define ROTATE_SERVO_ANGLE_N45      18  // 0.5ms -45° 区域1
#define ROTATE_SERVO_ANGLE_0        54  // 1.5ms 0° 中位
#define ROTATE_SERVO_ANGLE_P45      72  // 2.0ms 45° 区域2
#define ROTATE_SERVO_ANGLE_P135     81  // 2.25ms 135° 区域3
#define ROTATE_SERVO_ANGLE_P225     90  // 2.5ms 225° 区域4

// 舵机初始化
void SERVO_Init(void);

// 投放舵机角度设置
void Servo_SetAngle_Throw(uint16_t angle_val);

// 旋转舵机角度设置
void Servo_SetAngle_Rotate(uint16_t angle_val);

// 区域移动
void Area_move(uint16_t area);

// 投放动作
void Throw(uint16_t long_side);

// 优化投放（1区3区共用旋转位置，2区4区共用旋转位置）
void Area_move_optimized(uint16_t target_area);

#endif /* __BSP_SERVO_H */