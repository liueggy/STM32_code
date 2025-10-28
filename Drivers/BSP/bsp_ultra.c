#include "bsp_ultra.h"
#include "core_cm3.h"
#include "main.h"
#include "tim.h"

// 全局变量用于存储捕获值
static uint32_t capture_start = 0;
static uint32_t capture_end = 0;
static uint8_t capture_flag = 0;
static uint8_t edge_state = 0; // 0=等待上升沿, 1=等待下降沿

//精确微秒级延时函数 (基于72MHz系统时钟)
void delay_us(uint32_t us)
{
    // 72MHz = 72个时钟周期/微秒
    // 考虑函数调用开销，使用72作为倍数
    uint32_t cycles = us * 72;
    for(uint32_t i = 0; i < cycles; i++)
    {
        __NOP();  // 每个NOP约1个时钟周期
    }
}

//初始化超声波传感器
void BSP_Ultra_Init(void)
{
    HAL_GPIO_WritePin(Trig_GPIO_Port, Trig_Pin, GPIO_PIN_RESET);
    
    // 启动TIM1输入捕获
    HAL_TIM_IC_Start_IT(&htim1, TIM_CHANNEL_3); // 上升沿捕获
    HAL_TIM_IC_Start_IT(&htim1, TIM_CHANNEL_4); // 下降沿捕获
}

//使用TIM1输入捕获获取精确脉冲宽度
uint32_t Ultrasonic_GetPulseWidth(void)
{
    uint32_t timeout = 0;
    
    // 重置捕获标志
    capture_flag = 0;
    edge_state = 0;
    
    // 发送10us触发脉冲
    HAL_GPIO_WritePin(Trig_GPIO_Port, Trig_Pin, GPIO_PIN_SET);
    delay_us(12);  // 确保至少10us
    HAL_GPIO_WritePin(Trig_GPIO_Port, Trig_Pin, GPIO_PIN_RESET);
    
    // 等待捕获完成，最大等待50ms
    while(capture_flag == 0 && timeout < 50000)
    {
        delay_us(1);
        timeout++;
    }
    
    if(timeout >= 50000)
        return 0;  // 超时
    
    // 计算脉冲宽度 (定时器计数值)
    // TIM1预分频器为72-1，所以1个计数 = 1us
    if(capture_end > capture_start)
        return (capture_end - capture_start);
    else
        return (0xFFFF - capture_start + capture_end + 1);  // 处理溢出
}

//获取距离 (厘米) - 整数版本，保持兼容性
uint8_t Ultrasonic_GetDistance(void)
{
    uint32_t pulse_width_us = Ultrasonic_GetPulseWidth();

    if(pulse_width_us == 0)
        return ULTRASONIC_ERROR_TIMEOUT_MEASURING;

    // 精确计算距离
    // 声速 = 340m/s = 0.034cm/us
    // 距离 = (脉冲时间 * 声速) / 2 (往返)
    // 距离(cm) = (pulse_width_us * 0.034) / 2 = pulse_width_us * 0.017
    uint32_t distance = (pulse_width_us * 17) / 1000;  // 0.017 = 17/1000
    
    if(distance > 250)  // 限制最大距离
        return 250;
        
    return (uint8_t)distance;
}

//获取高精度距离 (厘米，精确到0.1cm)
float Ultrasonic_GetDistanceFloat(void)
{
    uint32_t pulse_width_us = Ultrasonic_GetPulseWidth();

    if(pulse_width_us == 0)
        return ULTRASONIC_ERROR_TIMEOUT_MEASURING;

    // 高精度计算距离
    // 声速 = 340m/s = 0.034cm/us
    // 距离 = (脉冲时间 * 声速) / 2 (往返)
    // 距离(cm) = pulse_width_us * 0.017
    float distance = (float)pulse_width_us * 0.017f;
    
    if(distance > 250.0f)  // 限制最大距离
        return 250.0f;
        
    return distance;
}

// TIM1输入捕获中断回调函数
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM1)
    {
        if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3)  // 上升沿捕获
        {
            if(edge_state == 0)
            {
                capture_start = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_3);
                edge_state = 1;
            }
        }
        else if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_4)  // 下降沿捕获
        {
            if(edge_state == 1)
            {
                capture_end = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_4);
                capture_flag = 1;  // 捕获完成
                edge_state = 0;
            }
        }
    }
}
