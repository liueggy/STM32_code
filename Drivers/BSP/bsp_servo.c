/*
 * bsp_servo.c
 *
 *  Created on: Oct 4, 2025
 *      Author: STM32 BSP
 */

#include "bsp_servo.h"
#include "bsp_beep.h"

extern TIM_HandleTypeDef htim3; // 旋转舵机
extern TIM_HandleTypeDef htim4; // 投放舵机

// 私有函数：设置舵机PWM值
static void Servo_SetRaw(TIM_HandleTypeDef *htim, uint32_t ch, uint16_t val)
{
    __HAL_TIM_SET_COMPARE(htim, ch, val);
}

// 舵机初始化
void SERVO_Init(void)
{
    // 启动PWM输出
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);  // 旋转舵机
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);  // 投放舵机
    
    // 初始化到中位
    Servo_SetAngle_Rotate(ROTATE_SERVO_ANGLE_0);
    HAL_Delay(200);
    Servo_SetAngle_Throw(THROW_SERVO_ANGLE_0);
    HAL_Delay(200);
}

// 投放舵机角度设置
void Servo_SetAngle_Throw(uint16_t angle_val)
{
    if(angle_val < THROW_SERVO_ANGLE_N45 || angle_val > THROW_SERVO_ANGLE_P45)
    {
        BSP_BEEP_On();
        HAL_Delay(100);
        BSP_BEEP_Off();
        return;
    }
    Servo_SetRaw(&htim4, TIM_CHANNEL_3, angle_val);
}

// 旋转舵机角度设置
void Servo_SetAngle_Rotate(uint16_t angle_val)
{
    // 只允许预设的5个位置
    if(!(angle_val == ROTATE_SERVO_ANGLE_N45 || angle_val == ROTATE_SERVO_ANGLE_P45 ||
         angle_val == ROTATE_SERVO_ANGLE_P135 || angle_val == ROTATE_SERVO_ANGLE_P225 || 
         angle_val == ROTATE_SERVO_ANGLE_0))
    {
        BSP_BEEP_On();
        HAL_Delay(100);
        BSP_BEEP_Off();
        return;
    }
    Servo_SetRaw(&htim3, TIM_CHANNEL_3, angle_val);
}

// 区域角度预设数组
static const uint16_t area_angles[4] = {
    ROTATE_SERVO_ANGLE_N45,   // 区域1
    ROTATE_SERVO_ANGLE_P45,   // 区域2
    ROTATE_SERVO_ANGLE_P135,  // 区域3
    ROTATE_SERVO_ANGLE_P225   // 区域4
};

// 区域移动
void Area_move(uint16_t area)
{
    if(area < 1 || area > 4)
    {
        BSP_BEEP_On();
        HAL_Delay(100);
        BSP_BEEP_Off();
        return;
    }
    Servo_SetAngle_Rotate(area_angles[area-1]);
}

// 投放动作
void Throw(uint16_t long_side)
{
    uint16_t target = (long_side) ? THROW_SERVO_ANGLE_P45 : THROW_SERVO_ANGLE_N45;
    Servo_SetAngle_Throw(target);
    HAL_Delay(400);
    Servo_SetAngle_Throw(THROW_SERVO_ANGLE_0); // 复位
    HAL_Delay(300);
}

// 优化投放：1区3区用同一旋转位置，2区4区用同一旋转位置
void Area_move_optimized(uint16_t target_area)
{
    if(target_area < 1 || target_area > 4)
    {
        BSP_BEEP_On();
        HAL_Delay(100);
        BSP_BEEP_Off();
        return;
    }
    
    switch(target_area) 
    {
        case 1:
            Servo_SetAngle_Rotate(ROTATE_SERVO_ANGLE_N45);  // 转到1区
            HAL_Delay(500);
            Servo_SetAngle_Throw(THROW_SERVO_ANGLE_P45);    // 长端投放
            break;
            
        case 2:
            Servo_SetAngle_Rotate(ROTATE_SERVO_ANGLE_P45);  // 转到2区
            HAL_Delay(500);
            Servo_SetAngle_Throw(THROW_SERVO_ANGLE_P45);    // 长端投放
            break;
            
        case 3:
            Servo_SetAngle_Rotate(ROTATE_SERVO_ANGLE_N45);  // 转到1区位置
            HAL_Delay(500);
            Servo_SetAngle_Throw(THROW_SERVO_ANGLE_N45);    // 短端投到3区
            break;
            
        case 4:
            Servo_SetAngle_Rotate(ROTATE_SERVO_ANGLE_P45);  // 转到2区位置
            HAL_Delay(500);
            Servo_SetAngle_Throw(THROW_SERVO_ANGLE_N45);    // 短端投到4区
            break;
            
        default:
            BSP_BEEP_On();
            HAL_Delay(100);
            BSP_BEEP_Off();
            return;
    }
    
    HAL_Delay(400);
    Servo_SetAngle_Throw(THROW_SERVO_ANGLE_0);  // 复位
    HAL_Delay(300);
}
