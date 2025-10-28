/* Includes ------------------------------------------------------------------*/
#include "bsp_beep.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  配置蜂鸣器GPIO
  * @param  None
  * @retval None
  */
void BSP_BEEP_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* 使能蜂鸣器GPIO时钟 */
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /* 配置GPIO引脚 */
    GPIO_InitStruct.Pin = BEEP_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(BEEP_GPIO_PORT, &GPIO_InitStruct);

    /* 默认关闭蜂鸣器 */
    HAL_GPIO_WritePin(BEEP_GPIO_PORT, BEEP_PIN, GPIO_PIN_RESET);
}

/**
  * @brief  反初始化蜂鸣器
  * @param  None
  * @retval None
  */
void BSP_BEEP_DeInit(void)
{
    /* 关闭蜂鸣器 */
    HAL_GPIO_WritePin(BEEP_GPIO_PORT, BEEP_PIN, GPIO_PIN_RESET);
    /* 反初始化GPIO引脚 */
    HAL_GPIO_DeInit(BEEP_GPIO_PORT, BEEP_PIN);
}

/**
  * @brief  打开蜂鸣器
  * @param  None
  * @retval None
  */
void BSP_BEEP_On(void)
{
    HAL_GPIO_WritePin(BEEP_GPIO_PORT, BEEP_PIN, GPIO_PIN_SET);
}

/**
  * @brief  关闭蜂鸣器
  * @param  None
  * @retval None
  */
void BSP_BEEP_Off(void)
{
    HAL_GPIO_WritePin(BEEP_GPIO_PORT, BEEP_PIN, GPIO_PIN_RESET);
}

/**
  * @brief  切换蜂鸣器状态
  * @param  None
  * @retval None
  */
void BSP_BEEP_Toggle(void)
{
    HAL_GPIO_TogglePin(BEEP_GPIO_PORT, BEEP_PIN);
}

/**
  * @brief  蜂鸣器响指定时长
  * @param  duration_ms: 持续时间(毫秒)
  * @retval None
  */
void BSP_BEEP_Beep(uint32_t duration_ms)
{
    BSP_BEEP_On();
    HAL_Delay(duration_ms);
    BSP_BEEP_Off();
}

/**
  * @brief  蜂鸣器响多次
  * @param  duration_ms: 每次蜂鸣时长(毫秒)
  * @param  interval_ms: 间隔时间(毫秒)
  * @param  times: 蜂鸣次数
  * @retval None
  */
void BSP_BEEP_BeepTimes(uint32_t duration_ms, uint32_t interval_ms, uint32_t times)
{
    for(uint32_t i = 0; i < times; i++)
    {
        BSP_BEEP_On();
        HAL_Delay(duration_ms);
        BSP_BEEP_Off();
        
        if(i < times - 1) // 最后一次不需要间隔
        {
            HAL_Delay(interval_ms);
        }
    }
}

/**
  * @brief  短促蜂鸣声(100ms)
  * @param  None
  * @retval None
  */
void BSP_BEEP_Short(void)
{
    BSP_BEEP_Beep(100);
}

/**
  * @brief  长蜂鸣声(500ms)
  * @param  None
  * @retval None
  */
void BSP_BEEP_Long(void)
{
    BSP_BEEP_Beep(500);
}

/**
  * @brief  警告音(3声短促)
  * @param  None
  * @retval None
  */
void BSP_BEEP_Warning(void)
{
    BSP_BEEP_BeepTimes(100, 100, 3);
}

/**
  * @brief  错误音(1长+2短)
  * @param  None
  * @retval None
  */
void BSP_BEEP_Error(void)
{
    BSP_BEEP_Long();
    HAL_Delay(200);
    BSP_BEEP_BeepTimes(100, 100, 2);
}

/**
  * @brief  获取蜂鸣器状态
  * @param  None
  * @retval 蜂鸣器状态
  */
BEEP_StateTypeDef BSP_BEEP_GetState(void)
{
    return (BEEP_StateTypeDef)HAL_GPIO_ReadPin(BEEP_GPIO_PORT, BEEP_PIN);
}