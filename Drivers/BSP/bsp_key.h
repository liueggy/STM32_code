#ifndef __BSP_KEY_H
#define __BSP_KEY_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported types ------------------------------------------------------------*/
typedef enum
{
    KEY0 = 0,    // 按键0
    KEY1 = 1     // 按键1
} KEY_TypeDef;

typedef enum
{
    KEY_NOT_PRESSED = 0,    // 按键未按下
    KEY_PRESSED = 1         // 按键按下
} KEY_StateTypeDef;

/* Exported constants --------------------------------------------------------*/
#define KEYn                            2        // 按键总数

#define KEY0_PIN                        KEY0_Pin        // 按键0引脚
#define KEY0_GPIO_PORT                  KEY0_GPIO_Port  // 按键0端口

#define KEY1_PIN                        KEY1_Pin        // 按键1引脚
#define KEY1_GPIO_PORT                  KEY1_GPIO_Port  // 按键1端口

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
void BSP_KEY_Init(KEY_TypeDef Key);                    // 初始化按键
void BSP_KEY_DeInit(KEY_TypeDef Key);                  // 反初始化按键
KEY_StateTypeDef BSP_KEY_GetState(KEY_TypeDef Key);    // 获取按键状态
KEY_StateTypeDef BSP_KEY_WaitPress(KEY_TypeDef Key);   // 等待按键按下

#ifdef __cplusplus
}
#endif

#endif /* __BSP_KEY_H */