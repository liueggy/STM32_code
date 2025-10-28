/* Includes ------------------------------------------------------------------*/
#include "bsp_led.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
GPIO_TypeDef* LED_PORT[LEDn] = {LED_RED_GPIO_PORT, LED_GREEN_GPIO_PORT}; // LED端口数组
const uint16_t LED_PIN[LEDn] = {LED_RED_PIN, LED_GREEN_PIN};             // LED引脚数组

/* 非阻塞闪烁控制结构体 */
static LED_BlinkTypeDef led_blink_ctrl[LEDn] = {0};

/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  配置LED的GPIO
  * @param  Led: 要配置的LED
  *          此参数可以是以下值之一:
  *            @arg LED_RED: 红色LED
  *            @arg LED_GREEN: 绿色LED
  * @retval None
  */
void BSP_LED_Init(LED_TypeDef Led)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* 使能LED的GPIO时钟 */
    if(Led == LED_RED)
    {
        __HAL_RCC_GPIOB_CLK_ENABLE();
    }
    else if(Led == LED_GREEN)
    {
        __HAL_RCC_GPIOE_CLK_ENABLE();
    }

    /* 配置GPIO引脚 */
    GPIO_InitStruct.Pin = LED_PIN[Led];
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(LED_PORT[Led], &GPIO_InitStruct);

    /* 默认关闭LED (假设LED为低电平有效) */
    HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_SET);
}

/**
  * @brief  反初始化LED
  * @param  Led: 要反初始化的LED
  *         此参数可以是以下值之一:
  *           @arg LED_RED: 红色LED
  *           @arg LED_GREEN: 绿色LED
  * @retval None
  */
void BSP_LED_DeInit(LED_TypeDef Led)
{
    /* 关闭LED */
    HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_SET);
    /* 反初始化GPIO引脚 */
    HAL_GPIO_DeInit(LED_PORT[Led], LED_PIN[Led]);
}

/**
  * @brief  点亮指定的LED
  * @param  Led: 要点亮的LED
  *          此参数可以是以下值之一:
  *            @arg LED_RED: 红色LED
  *            @arg LED_GREEN: 绿色LED
  * @retval None
  */
void BSP_LED_On(LED_TypeDef Led)
{
    HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_RESET);
}

/**
  * @brief  熄灭指定的LED
  * @param  Led: 要熄灭的LED
  *          此参数可以是以下值之一:
  *            @arg LED_RED: 红色LED
  *            @arg LED_GREEN: 绿色LED
  * @retval None
  */
void BSP_LED_Off(LED_TypeDef Led)
{
    HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_SET);
}

/**
  * @brief  切换指定LED的状态
  * @param  Led: 要切换的LED
  *          此参数可以是以下值之一:
  *            @arg LED_RED: 红色LED
  *            @arg LED_GREEN: 绿色LED
  * @retval None
  */
void BSP_LED_Toggle(LED_TypeDef Led)
{
    HAL_GPIO_TogglePin(LED_PORT[Led], LED_PIN[Led]);
}

/**
  * @brief  获取指定LED的状态
  * @param  Led: 要获取状态的LED
  *          此参数可以是以下值之一:
  *            @arg LED_RED: 红色LED
  *            @arg LED_GREEN: 绿色LED
  * @retval LED状态
  */
LED_StateTypeDef BSP_LED_GetState(LED_TypeDef Led)
{
    return (LED_StateTypeDef)(!HAL_GPIO_ReadPin(LED_PORT[Led], LED_PIN[Led]));
}

/**
  * @brief  启动非阻塞LED闪烁 (中断安全)
  * @param  Led: 要闪烁的LED
  *          此参数可以是以下值之一:
  *            @arg LED_RED: 红色LED
  *            @arg LED_GREEN: 绿色LED
  * @param  on_time_ms: LED点亮时间 (毫秒)
  * @param  off_time_ms: LED熄灭时间 (毫秒)
  * @param  times: 闪烁次数 (0 = 无限闪烁)
  * @retval None
  * @note   非阻塞函数，需要定期调用 BSP_LED_BlinkProcess()
  */
void BSP_LED_StartBlinkNonBlocking(LED_TypeDef Led, uint32_t on_time_ms, uint32_t off_time_ms, uint32_t times)
{
    if(Led < LEDn)
    {
        led_blink_ctrl[Led].led = Led;
        led_blink_ctrl[Led].on_time_ms = on_time_ms;
        led_blink_ctrl[Led].off_time_ms = off_time_ms;
        led_blink_ctrl[Led].max_blinks = times;
        led_blink_ctrl[Led].blink_count = 0;
        led_blink_ctrl[Led].current_state = LED_OFF;
        led_blink_ctrl[Led].blink_active = BLINK_ACTIVE;
        led_blink_ctrl[Led].last_toggle_time = HAL_GetTick();
        
        /* 从LED点亮开始 */
        BSP_LED_On(Led);
        led_blink_ctrl[Led].current_state = LED_ON;
    }
}

/**
  * @brief  停止LED闪烁
  * @param  Led: 要停止闪烁的LED
  *          此参数可以是以下值之一:
  *            @arg LED_RED: 红色LED
  *            @arg LED_GREEN: 绿色LED
  * @retval None
  */
void BSP_LED_StopBlink(LED_TypeDef Led)
{
    if(Led < LEDn)
    {
        led_blink_ctrl[Led].blink_active = BLINK_IDLE;
        BSP_LED_Off(Led);
    }
}

/**
  * @brief  处理LED闪烁 (在主循环或定时器中定期调用)
  * @param  None
  * @retval None
  * @note   此函数应该每1ms或在主循环中调用
  *         中断安全，不使用阻塞延时
  */
void BSP_LED_BlinkProcess(void)
{
    uint32_t current_time = HAL_GetTick();
    
    for(uint8_t i = 0; i < LEDn; i++)
    {
        if(led_blink_ctrl[i].blink_active == BLINK_ACTIVE)
        {
            uint32_t elapsed_time = current_time - led_blink_ctrl[i].last_toggle_time;
            
            /* 检查是否到了切换时间 */
            if(led_blink_ctrl[i].current_state == LED_ON)
            {
                /* LED点亮中，检查点亮时间是否到期 */
                if(elapsed_time >= led_blink_ctrl[i].on_time_ms)
                {
                    BSP_LED_Off((LED_TypeDef)i);
                    led_blink_ctrl[i].current_state = LED_OFF;
                    led_blink_ctrl[i].last_toggle_time = current_time;
                }
            }
            else
            {
                /* LED熄灭中，检查熄灭时间是否到期 */
                if(elapsed_time >= led_blink_ctrl[i].off_time_ms)
                {
                    led_blink_ctrl[i].blink_count++;
                    
                    /* 检查是否达到最大闪烁次数 */
                    if(led_blink_ctrl[i].max_blinks > 0 && 
                       led_blink_ctrl[i].blink_count >= led_blink_ctrl[i].max_blinks)
                    {
                        /* 停止闪烁 */
                        led_blink_ctrl[i].blink_active = BLINK_IDLE;
                        BSP_LED_Off((LED_TypeDef)i);
                    }
                    else
                    {
                        /* 继续闪烁 */
                        BSP_LED_On((LED_TypeDef)i);
                        led_blink_ctrl[i].current_state = LED_ON;
                        led_blink_ctrl[i].last_toggle_time = current_time;
                    }
                }
            }
        }
    }
}