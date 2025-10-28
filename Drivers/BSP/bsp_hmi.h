/*
 * bsp_hmi.h
 *
 *  Created on: Oct 4, 2025
 *      Author: STM32 BSP
 *  Description: HMI串口屏通信驱动
 */

#ifndef __BSP_HMI_H
#define __BSP_HMI_H

#include "main.h"
#include "stm32f1xx_hal.h"
#include "usart.h"
#include "bsp_config.h"  // 包含统一配置文件 - Include unified configuration file

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/* 注意：HMI配置参数已移至 bsp_config.h                                        */
/* Note: HMI configuration parameters moved to bsp_config.h                  */
/* ========================================================================== */

// 投放状态枚举
typedef enum {
    THROW_SUCCESS = 0,       // 投放成功
    THROW_FAILED = 1,        // 投放失败
    THROW_BIN_FULL = 2       // 垃圾桶满载
} ThrowStatus_t;

// HMI初始化函数
void BSP_HMI_Init(void);

// HMI基础通信函数
void HMI_SendByte(uint8_t byte);
void HMI_SendString(char *str);
void HMI_SendEndBytes(void);
void HMI_SendCommand(char *cmd);

// HMI显示更新函数
void HMI_UpdateCounter(uint16_t total_count);
void HMI_UpdateGarbageType(GarbageType_t type);
void HMI_UpdateTypeCounter(GarbageType_t type, uint16_t count);

// 投放状态显示函数
void HMI_UpdateCurrentCount(uint8_t count);        // 此次分类垃圾数量
void HMI_UpdateClassifyStatus(uint8_t success);    // 分类是否成功

// 垃圾桶满载状态显示函数
void HMI_UpdateBinStatus(uint8_t bin_id, uint8_t is_full);  // bin_id: 1-4对应b1-b4, is_full: 0=未满载, 1=满载

// 垃圾投放结果显示函数
void HMI_ShowThrowResult(GarbageType_t type, ThrowStatus_t status, uint16_t total_count);

// 更新所有垃圾类型计数器
void HMI_UpdateAllTypeCounters(uint16_t kitchen_count, uint16_t hazardous_count,
                               uint16_t recyclable_count, uint16_t other_count);

// 基于超声波距离的垃圾桶状态检测
uint8_t HMI_CheckBinStatus_ByDistance(float distance);

// 完整显示垃圾分类和投放结果（基于超声波满载检测）
void HMI_ShowGarbageComplete_WithDistance(GarbageType_t type, ThrowStatus_t status, uint16_t total,
                                         uint16_t kitchen_count, uint16_t hazardous_count,
                                         uint16_t recyclable_count, uint16_t other_count,
                                         float current_distance);

// 强制刷新显示
void HMI_ForceRefresh(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_HMI_H */