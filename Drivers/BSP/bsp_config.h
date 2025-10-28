/*
 * bsp_config.h
 *
 *  Created on: Oct 4, 2025
 *      Author: STM32 BSP
 *  Description: BSP简化配置文件 - BSP Simplified Configuration File
 *
 *  说明：本文件包含实际使用的配置宏定义
 *  Note: This file contains actually used configuration macros
 */

#ifndef __BSP_CONFIG_H
#define __BSP_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

// 前置声明 - Forward Declarations
typedef enum {
    GARBAGE_RECYCLABLE = 1,  // 可回收垃圾
    GARBAGE_KITCHEN    = 2,  // 厨余垃圾  
    GARBAGE_OTHER      = 3,  // 其他垃圾
    GARBAGE_HAZARDOUS  = 4   // 有害垃圾
} GarbageType_t;

/* ========================================================================== */
/* 智能垃圾分类系统配置 - SMART GARBAGE CLASSIFICATION SYSTEM CONFIG            */
/* ========================================================================== */

/* -------------------------------------------------------------------------- */
/* 1. 垃圾桶监测配置 - BIN MONITORING CONFIGURATION                            */
/* -------------------------------------------------------------------------- */

// 监测目标配置 - Monitoring Target Configuration
#define MONITORED_BIN_ID            1       // 被监测的垃圾桶编号(1-4) - Monitored bin ID (1-4)
#define ENABLE_REALTIME_MONITORING  1       // 启用实时监测(0/1) - Enable real-time monitoring (0/1)

// 监测间隔配置 - Monitoring Interval Configuration
#define BIN_MONITOR_INTERVAL_MS     1000    // 垃圾桶检测间隔(毫秒) - Bin monitoring interval (ms)

// 距离阈值配置 - Distance Threshold Configuration
#define BIN_FULL_THRESHOLD_CM       10.0f    // 满载距离阈值(cm) - Full threshold distance (cm)
#define BIN_WARNING_THRESHOLD_CM    20.0f   // 警告距离阈值(cm) - Warning threshold distance (cm)

/* -------------------------------------------------------------------------- */
/* 2. 系统响应配置 - SYSTEM RESPONSE CONFIGURATION                             */
/* -------------------------------------------------------------------------- */

// 蜂鸣器配置 - Buzzer Configuration
#define FULL_ALERT_BEEP_DURATION    50     // 满载蜂鸣器持续时间(ms) - Full alert beep duration (ms)
#define SERVO_ACTION_SUCCESS_BEEP   100     // 投放成功蜂鸣器时间(ms) - Success beep duration (ms)
#define ERROR_ALERT_BEEP_DURATION   200     // 错误蜂鸣器时间(ms) - Error beep duration (ms)

/* -------------------------------------------------------------------------- */
/* 3. 调试和输出配置 - DEBUG AND OUTPUT CONFIGURATION                          */
/* -------------------------------------------------------------------------- */

// 串口输出配置 - Serial Output Configuration
#define ENABLE_DISTANCE_PRINTOUT    1       // 启用距离输出(0/1) - Enable distance printout (0/1)
#define ENABLE_STATUS_PRINTOUT      1       // 启用状态输出(0/1) - Enable status printout (0/1)

/* -------------------------------------------------------------------------- */
/* 4. 区域垃圾分类配置 - AREA GARBAGE CLASSIFICATION CONFIG                    */
/* -------------------------------------------------------------------------- */

// 区域垃圾类型映射 - Area to Garbage Type Mapping
#define AREA1_GARBAGE_TYPE          GARBAGE_HAZARDOUS // 区域1垃圾类型 - Area 1 garbage type
#define AREA2_GARBAGE_TYPE          GARBAGE_RECYCLABLE// 区域2垃圾类型 - Area 2 garbage type  
#define AREA3_GARBAGE_TYPE          GARBAGE_KITCHEN        // 区域3垃圾类型 - Area 3 garbage type
#define AREA4_GARBAGE_TYPE          GARBAGE_OTHER          // 区域4垃圾类型 - Area 4 garbage type

// 区域描述文本 - Area Description Text
#define AREA1_DESC                  "有害垃圾"              // 区域1描述 - Area 1 description
#define AREA2_DESC                  "可回收垃圾"                // 区域2描述 - Area 2 description
#define AREA3_DESC                  "厨余垃圾"              // 区域3描述 - Area 3 description
#define AREA4_DESC                  "其他垃圾"              // 区域4描述 - Area 4 description

// 计数器变量映射宏 - Counter Variable Mapping Macros
// 注意：这些宏用于在代码中统一计数器访问方式
#define GET_AREA_COUNT_PTR(area) \
    ((area) == 1 ? (AREA1_GARBAGE_TYPE == GARBAGE_HAZARDOUS ? &hazardous_count : \
                    AREA1_GARBAGE_TYPE == GARBAGE_RECYCLABLE ? &recyclable_count : \
                    AREA1_GARBAGE_TYPE == GARBAGE_KITCHEN ? &kitchen_count : &other_count) : \
     (area) == 2 ? (AREA2_GARBAGE_TYPE == GARBAGE_HAZARDOUS ? &hazardous_count : \
                    AREA2_GARBAGE_TYPE == GARBAGE_RECYCLABLE ? &recyclable_count : \
                    AREA2_GARBAGE_TYPE == GARBAGE_KITCHEN ? &kitchen_count : &other_count) : \
     (area) == 3 ? (AREA3_GARBAGE_TYPE == GARBAGE_HAZARDOUS ? &hazardous_count : \
                    AREA3_GARBAGE_TYPE == GARBAGE_RECYCLABLE ? &recyclable_count : \
                    AREA3_GARBAGE_TYPE == GARBAGE_KITCHEN ? &kitchen_count : &other_count) : \
     (area) == 4 ? (AREA4_GARBAGE_TYPE == GARBAGE_HAZARDOUS ? &hazardous_count : \
                    AREA4_GARBAGE_TYPE == GARBAGE_RECYCLABLE ? &recyclable_count : \
                    AREA4_GARBAGE_TYPE == GARBAGE_KITCHEN ? &kitchen_count : &other_count) : &other_count)

/* -------------------------------------------------------------------------- */
/* 5. HMI显示配置 - HMI DISPLAY CONFIGURATION                                 */
/* -------------------------------------------------------------------------- */

// HMI通信配置 - HMI Communication Configuration
#define HMI_UART_HANDLE     &huart1         // HMI串口句柄 - HMI UART handle
#define HMI_END_BYTE        0xFF            // HMI结束符 - HMI end byte
#define HMI_TIMEOUT         1000            // HMI超时时间(ms) - HMI timeout (ms)

/* -------------------------------------------------------------------------- */
/* 6. 参数验证 - PARAMETER VALIDATION                                          */
/* -------------------------------------------------------------------------- */

// 参数有效性检查 - Parameter validity checks
#if (MONITORED_BIN_ID < 1) || (MONITORED_BIN_ID > 4)
    #error "MONITORED_BIN_ID must be between 1 and 4"
#endif

#if BIN_MONITOR_INTERVAL_MS < 100
    #warning "BIN_MONITOR_INTERVAL_MS is very low, may cause performance issues"
#endif

/* -------------------------------------------------------------------------- */
/* 7. 配置说明 - CONFIGURATION NOTES                                           */
/* -------------------------------------------------------------------------- */

/*
 * 配置使用说明 - Configuration Usage Guide:
 * 
 * 1. 修改监测目标：
 *    - 更改 MONITORED_BIN_ID 来选择要监测的垃圾桶(1-4)
 *    - 设置 ENABLE_REALTIME_MONITORING 为0可禁用实时监测
 * 
 * 2. 调整检测精度：
 *    - 修改 BIN_FULL_THRESHOLD_CM 和 BIN_WARNING_THRESHOLD_CM
 *    - 调整 BIN_MONITOR_INTERVAL_MS 来改变检测频率
 * 
 * 3. 一键修改区域垃圾分类：
 *    - 修改 AREA1_GARBAGE_TYPE ~ AREA4_GARBAGE_TYPE (GARBAGE_HAZARDOUS/RECYCLABLE/KITCHEN/OTHER)
 *    - 修改 AREA1_DESC ~ AREA4_DESC (显示文本)
 *    - 重新编译即可，无需修改其他文件！
 * 
 * 4. 自定义系统响应：
 *    - 修改各种 BEEP_DURATION 来调整蜂鸣器响应时间
 *    - 设置输出开关来控制调试信息显示
 * 
 * 5. 性能优化：
 *    - 关闭不需要的输出功能可提升性能
 *    - 增加监测间隔可降低CPU占用
 * 
 * ============================================================================
 * 区域配置示例 - Area Configuration Examples:
 * 
 * 默认配置：
 *   区域1：有害垃圾    区域2：可回收垃圾    区域3：厨余垃圾    区域4：其他垃圾
 * 
 * 示例配置1（交换1、3区域）：
 *   #define AREA1_GARBAGE_TYPE  GARBAGE_KITCHEN      // 区域1改为厨余
 *   #define AREA1_DESC          "厨余垃圾"
 *   #define AREA3_GARBAGE_TYPE  GARBAGE_HAZARDOUS    // 区域3改为有害
 *   #define AREA3_DESC          "有害垃圾"
 * 
 * 示例配置2（全部重新分配）：
 *   #define AREA1_GARBAGE_TYPE  GARBAGE_OTHER        // 区域1：其他垃圾
 *   #define AREA2_GARBAGE_TYPE  GARBAGE_KITCHEN      // 区域2：厨余垃圾  
 *   #define AREA3_GARBAGE_TYPE  GARBAGE_HAZARDOUS    // 区域3：有害垃圾
 *   #define AREA4_GARBAGE_TYPE  GARBAGE_RECYCLABLE   // 区域4：可回收垃圾
 * ============================================================================
 */

#ifdef __cplusplus
}
#endif

#endif /* __BSP_CONFIG_H */