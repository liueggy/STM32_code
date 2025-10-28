/* Includes ------------------------------------------------------------------*/
#include "bsp_key.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
GPIO_TypeDef* KEY_PORT[KEYn] = {KEY0_GPIO_PORT, KEY1_GPIO_PORT}; // 按键端口数组
const uint16_t KEY_PIN[KEYn] = {KEY0_PIN, KEY1_PIN};             // 按键引脚数组

/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  配置按键GPIO
  * @param  Key: 要配置的按键
  *          此参数可以是以下值之一:
  *            @arg KEY0: 按键0
  *            @arg KEY1: 按键1
  * @retval None
  */
void BSP_KEY_Init(KEY_TypeDef Key)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* 使能按键GPIO时钟 */
    __HAL_RCC_GPIOE_CLK_ENABLE();

    /* 配置GPIO引脚 */
    GPIO_InitStruct.Pin = KEY_PIN[Key];
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;  // 假设按键为低电平有效
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(KEY_PORT[Key], &GPIO_InitStruct);
}

/**
  * @brief  反初始化按键
  * @param  Key: 要反初始化的按键
  *         此参数可以是以下值之一:
  *           @arg KEY0: 按键0
  *           @arg KEY1: 按键1
  * @retval None
  */
void BSP_KEY_DeInit(KEY_TypeDef Key)
{
    /* 反初始化GPIO按键引脚 */
    HAL_GPIO_DeInit(KEY_PORT[Key], KEY_PIN[Key]);
}

/**
  * @brief  获取指定按键的状态
  * @param  Key: 要检查的按键
  *          此参数可以是以下值之一:
  *            @arg KEY0: 按键0
  *            @arg KEY1: 按键1
  * @retval 按键GPIO引脚值(KEY_PRESSED 或 KEY_NOT_PRESSED)
  */
KEY_StateTypeDef BSP_KEY_GetState(KEY_TypeDef Key)
{
    /* 假设按键为低电平有效(按下=0, 未按下=1) */
    return (KEY_StateTypeDef)(!HAL_GPIO_ReadPin(KEY_PORT[Key], KEY_PIN[Key]));
}

/**
  * @brief  等待按键按下(带消抖)
  * @param  Key: 要等待的按键
  *          此参数可以是以下值之一:
  *            @arg KEY0: 按键0
  *            @arg KEY1: 按键1
  * @retval 消抖后的按键状态
  */
KEY_StateTypeDef BSP_KEY_WaitPress(KEY_TypeDef Key)
{
    /* 等待按键按下 */
    while(BSP_KEY_GetState(Key) == KEY_NOT_PRESSED);
    
    /* 简单的消抖延时 */
    HAL_Delay(20);
    
    /* 检查消抖后是否仍然按下 */
    if(BSP_KEY_GetState(Key) == KEY_PRESSED)
    {
        /* 等待按键释放 */
        while(BSP_KEY_GetState(Key) == KEY_PRESSED);
        HAL_Delay(20);  // 释放消抖
        return KEY_PRESSED;
    }
    
    return KEY_NOT_PRESSED;
}