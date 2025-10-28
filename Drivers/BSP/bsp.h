#ifndef __BSP_H
#define __BSP_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "bsp_config.h"  // 用户配置文件 - User configuration file
#include "bsp_led.h"
#include "bsp_beep.h"
#include "bsp_key.h"
#include "bsp_usart.h"
#include "bsp_ultra.h"
#include "bsp_servo.h"
#include "bsp_hmi.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
void BSP_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_H */