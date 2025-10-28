#ifndef __BSP_BEEP_H
#define __BSP_BEEP_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported types ------------------------------------------------------------*/
typedef enum
{
    BEEP_OFF = 0,    // 蜂鸣器关闭
    BEEP_ON = 1      // 蜂鸣器开启
} BEEP_StateTypeDef;

/* Exported constants --------------------------------------------------------*/
#define BEEP_PIN                        BEEP_Pin         // 蜂鸣器引脚
#define BEEP_GPIO_PORT                  BEEP_GPIO_Port   // 蜂鸣器端口

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
void BSP_BEEP_Init(void);                                                        // 初始化蜂鸣器
void BSP_BEEP_DeInit(void);                                                      // 反初始化蜂鸣器
void BSP_BEEP_On(void);                                                          // 打开蜂鸣器
void BSP_BEEP_Off(void);                                                         // 关闭蜂鸣器
void BSP_BEEP_Toggle(void);                                                      // 切换蜂鸣器状态
void BSP_BEEP_Beep(uint32_t duration_ms);                                       // 蜂鸣指定时长
void BSP_BEEP_BeepTimes(uint32_t duration_ms, uint32_t interval_ms, uint32_t times); // 蜂鸣多次
void BSP_BEEP_Short(void);                                                       // 短促蜂鸣
void BSP_BEEP_Long(void);                                                        // 长蜂鸣
void BSP_BEEP_Warning(void);                                                     // 警告音
void BSP_BEEP_Error(void);                                                       // 错误音
BEEP_StateTypeDef BSP_BEEP_GetState(void);                                      // 获取蜂鸣器状态

#ifdef __cplusplus
}
#endif

#endif /* __BSP_BEEP_H */