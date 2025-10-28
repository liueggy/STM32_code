#ifndef __BSP_LED_H
#define __BSP_LED_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported types ------------------------------------------------------------*/
typedef enum
{
    LED_RED = 0,    // 红色LED
    LED_GREEN = 1   // 绿色LED
} LED_TypeDef;

typedef enum
{
    LED_OFF = 0,    // LED关闭
    LED_ON = 1      // LED开启
} LED_StateTypeDef;

typedef enum
{
    BLINK_IDLE = 0,     // 闪烁空闲状态
    BLINK_ACTIVE = 1    // 闪烁活动状态
} LED_BlinkStateTypeDef;

typedef struct
{
    LED_TypeDef led;                    // LED类型
    uint32_t on_time_ms;               // LED点亮时间(毫秒)
    uint32_t off_time_ms;              // LED熄灭时间(毫秒)
    uint32_t last_toggle_time;         // 上次切换时间
    uint32_t blink_count;              // 当前闪烁次数
    uint32_t max_blinks;               // 最大闪烁次数
    LED_StateTypeDef current_state;    // 当前LED状态
    LED_BlinkStateTypeDef blink_active; // 闪烁激活状态
} LED_BlinkTypeDef;

/* Exported constants --------------------------------------------------------*/
#define LEDn                            2       // LED总数

#define LED_RED_PIN                     LED_RED_Pin         // 红色LED引脚
#define LED_RED_GPIO_PORT               LED_RED_GPIO_Port   // 红色LED端口

#define LED_GREEN_PIN                   LED_GREEN_Pin       // 绿色LED引脚
#define LED_GREEN_GPIO_PORT             LED_GREEN_GPIO_Port // 绿色LED端口

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
void BSP_LED_Init(LED_TypeDef Led);                                                     // 初始化LED
void BSP_LED_DeInit(LED_TypeDef Led);                                                   // 反初始化LED
void BSP_LED_On(LED_TypeDef Led);                                                       // 点亮LED
void BSP_LED_Off(LED_TypeDef Led);                                                      // 熄灭LED
void BSP_LED_Toggle(LED_TypeDef Led);                                                   // 切换LED状态
void BSP_LED_StartBlinkNonBlocking(LED_TypeDef Led, uint32_t on_time_ms, uint32_t off_time_ms, uint32_t times); // 启动非阻塞闪烁
void BSP_LED_StopBlink(LED_TypeDef Led);                                               // 停止闪烁
void BSP_LED_BlinkProcess(void);                                                        // 处理闪烁逻辑
LED_StateTypeDef BSP_LED_GetState(LED_TypeDef Led);                                    // 获取LED状态

#ifdef __cplusplus
}
#endif

#endif /* __BSP_LED_H */