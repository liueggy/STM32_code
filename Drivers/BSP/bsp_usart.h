#ifndef __BSP_USART_H
#define __BSP_USART_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usart.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

/* Exported types ------------------------------------------------------------*/
typedef enum
{
    BSP_USART_OK = 0,        // USART操作成功
    BSP_USART_ERROR = 1,     // USART操作失败
    BSP_USART_TIMEOUT = 3    // USART超时
} BSP_USART_StatusTypeDef;

/* Exported constants --------------------------------------------------------*/
#define USART_TIMEOUT_MS            1000    // 默认超时时间(ms)
#define BSP_USART_RX_BUFFER_SIZE    128     // 接收缓冲区大小

/* Exported functions prototypes ---------------------------------------------*/
// 基础初始化函数
BSP_USART_StatusTypeDef BSP_USART_Init(void);                  // 初始化USART

// 发送函数（使用USART2）
BSP_USART_StatusTypeDef USART_SendChar(char ch);               // 发送单个字符
BSP_USART_StatusTypeDef USART_SendString(const char *str);     // 发送字符串
BSP_USART_StatusTypeDef USART_Printf(const char *format, ...); // 格式化输出
BSP_USART_StatusTypeDef USART_PrintFloat(const char *prefix, float value, const char *suffix); // 浮点数打印

// 接收函数
BSP_USART_StatusTypeDef USART_ReceiveChar(char *ch);           // 接收单个字符
BSP_USART_StatusTypeDef USART_ReceiveString(char *str, uint16_t max_len); // 接收字符串
BSP_USART_StatusTypeDef USART_ReceiveBytes(uint8_t *data, uint16_t len);  // 接收指定长度数据

#ifdef __cplusplus
}
#endif

#endif /* __BSP_USART_H */