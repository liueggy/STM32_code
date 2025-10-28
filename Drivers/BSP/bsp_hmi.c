/*
 * bsp_hmi.c
 *
 *  Created on: Oct 4, 2025
 *      Author: STM32 BSP
 *  Description: HMI串口屏通信驱动实现
 */

#include "bsp_hmi.h"
#include <stdio.h>
#include <string.h>

// 全局变量
static char hmi_buffer[128];

/**
 * @brief 发送单个字节到HMI
 * @param byte 要发送的字节
 */
void HMI_SendByte(uint8_t byte)
{
    HAL_UART_Transmit(HMI_UART_HANDLE, &byte, 1, HMI_TIMEOUT);
}

/**
 * @brief 发送字符串到HMI
 * @param str 要发送的字符串
 */
void HMI_SendString(char *str)
{
    uint16_t len = strlen(str);
    HAL_UART_Transmit(HMI_UART_HANDLE, (uint8_t*)str, len, HMI_TIMEOUT);
}

/**
 * @brief 发送HMI结束符 (3个0xFF)
 */
void HMI_SendEndBytes(void)
{
    for(uint8_t i = 0; i < 3; i++) {
        HMI_SendByte(HMI_END_BYTE);
    }
}

/**
 * @brief 发送HMI命令
 * @param cmd 命令字符串
 */
void HMI_SendCommand(char *cmd)
{
    HMI_SendString(cmd);
    HMI_SendEndBytes();
}

/**
 * @brief HMI初始化
 */
void BSP_HMI_Init(void)
{
    HAL_Delay(200);
    HMI_SendByte(HMI_END_BYTE);
    HAL_Delay(200);
    
    // 初始化显示
    HMI_UpdateCounter(0);
    HAL_Delay(50);
    
    // 清空垃圾类型显示
    HMI_SendCommand("t5.txt=\"\"");
    HAL_Delay(50);
    
    // 初始化所有类型计数器为0
    HMI_UpdateAllTypeCounters(0, 0, 0, 0);
    HAL_Delay(50);
    
    // 初始化此次分类显示
    HMI_UpdateCurrentCount(0);
    HAL_Delay(50);
    
    // 初始化分类状态
    HMI_UpdateClassifyStatus(0);
    HAL_Delay(50);
    
    // 初始化所有垃圾桶状态为正常
    for(uint8_t i = 1; i <= 4; i++) {
        HMI_UpdateBinStatus(i, 0);
        HAL_Delay(20);
    }
}

/**
 * @brief 更新总计数器显示
 * @param total_count 总垃圾数量
 */
void HMI_UpdateCounter(uint16_t total_count)
{
    snprintf(hmi_buffer, sizeof(hmi_buffer), "t3.txt=\"%d\"", total_count);
    HMI_SendCommand(hmi_buffer);
}

/**
 * @brief 更新垃圾类型显示
 * @param type 垃圾类型
 */
void HMI_UpdateGarbageType(GarbageType_t type)
{
    char *type_text;
    
    switch(type) {
        case GARBAGE_RECYCLABLE:
            type_text = "t5.txt=\"\xbf\xc9\xbb\xd8\xca\xd5\xc0\xac\xbb\xf8\""; // 可回收垃圾
            break;
        case GARBAGE_KITCHEN:
            type_text = "t5.txt=\"\xb3\xf8\xd3\xe0\xc0\xac\xbb\xf8\""; // 厨余垃圾
            break;
        case GARBAGE_OTHER:
            type_text = "t5.txt=\"\xc6\xe4\xcb\xfb\xc0\xac\xbb\xf8\""; // 其他垃圾
            break;
        case GARBAGE_HAZARDOUS:
            type_text = "t5.txt=\"\xd3\xd0\xba\xa6\xc0\xac\xbb\xf8\""; // 有害垃圾
            break;
        default:
            type_text = "t5.txt=\"\xce\xb4\xd6\xaa\""; // 未知类型
            break;
    }
    
    HMI_SendCommand(type_text);
}

/**
 * @brief 更新特定类型垃圾计数器
 * @param type 垃圾类型
 * @param count 该类型垃圾数量
 */
void HMI_UpdateTypeCounter(GarbageType_t type, uint16_t count)
{
    char *counter_id;
    
    switch(type) {
        case GARBAGE_KITCHEN:
            counter_id = "t20"; // 厨余垃圾计数
            break;
        case GARBAGE_HAZARDOUS:
            counter_id = "t11"; // 有害垃圾计数
            break;
        case GARBAGE_RECYCLABLE:
            counter_id = "t16"; // 可回收垃圾计数
            break;
        case GARBAGE_OTHER:
            counter_id = "t24"; // 其他垃圾计数
            break;
        default:
            return;
    }
    
    snprintf(hmi_buffer, sizeof(hmi_buffer), "%s.txt=\"%d\"", counter_id, count);
    HMI_SendCommand(hmi_buffer);
}

/**
 * @brief 更新此次分类垃圾数量显示
 * @param count 此次分类的垃圾数量 (1表示有垃圾，0表示清空显示)
 */
void HMI_UpdateCurrentCount(uint8_t count)
{
    if (count > 0) {
        snprintf(hmi_buffer, sizeof(hmi_buffer), "t7.txt=\"%d\"", count);
    } else {
        snprintf(hmi_buffer, sizeof(hmi_buffer), "t7.txt=\"\"");
    }
    HMI_SendCommand(hmi_buffer);
}

/**
 * @brief 更新分类状态显示
 * @param success 分类是否成功 (1表示成功显示Y，0表示失败显示N)
 */
void HMI_UpdateClassifyStatus(uint8_t success)
{
    if (success) {
        HMI_SendCommand("t9.txt=\"Y\"");  // 分类成功
    } else {
        HMI_SendCommand("t9.txt=\"N\"");  // 分类失败
    }
}

/**
 * @brief 更新垃圾桶满载状态显示
 * @param bin_id 垃圾桶ID (1-4对应b1-b4)
 * @param is_full 是否满载 (1表示满载，0表示正常)
 */
void HMI_UpdateBinStatus(uint8_t bin_id, uint8_t is_full)
{
    if(bin_id < 1 || bin_id > 4) return;
    
    // 使用click命令格式: click bx,0 (未满载) 或 click bx,1 (满载)
    snprintf(hmi_buffer, sizeof(hmi_buffer), "click b%d,%d", bin_id, is_full ? 1 : 0);
    HMI_SendCommand(hmi_buffer);
}

/**
 * @brief 更新所有垃圾类型计数器显示
 * @param kitchen_count 厨余垃圾数量
 * @param hazardous_count 有害垃圾数量
 * @param recyclable_count 可回收垃圾数量
 * @param other_count 其他垃圾数量
 */
void HMI_UpdateAllTypeCounters(uint16_t kitchen_count, uint16_t hazardous_count,
                               uint16_t recyclable_count, uint16_t other_count)
{
    // 更新厨余垃圾计数
    snprintf(hmi_buffer, sizeof(hmi_buffer), "t20.txt=\"%d\"", kitchen_count);
    HMI_SendCommand(hmi_buffer);
    HAL_Delay(10);

    // 更新有害垃圾计数
    snprintf(hmi_buffer, sizeof(hmi_buffer), "t11.txt=\"%d\"", hazardous_count);
    HMI_SendCommand(hmi_buffer);
    HAL_Delay(10);

    // 更新可回收垃圾计数
    snprintf(hmi_buffer, sizeof(hmi_buffer), "t16.txt=\"%d\"", recyclable_count);
    HMI_SendCommand(hmi_buffer);
    HAL_Delay(10);

    // 更新其他垃圾计数
    snprintf(hmi_buffer, sizeof(hmi_buffer), "t24.txt=\"%d\"", other_count);
    HMI_SendCommand(hmi_buffer);
    HAL_Delay(10);
}

/**
 * @brief 显示垃圾投放结果
 * @param type 垃圾类型
 * @param status 投放状态
 * @param total_count 总垃圾数量
 */
void HMI_ShowThrowResult(GarbageType_t type, ThrowStatus_t status, uint16_t total_count)
{
    // 更新总计数器
    HMI_UpdateCounter(total_count);
    HAL_Delay(10);
    
    // 更新垃圾类型显示
    HMI_UpdateGarbageType(type);
    HAL_Delay(10);
    
    // 根据投放状态更新显示
    switch(status) {
        case THROW_SUCCESS:
            HMI_UpdateClassifyStatus(1);  // 显示成功
            HMI_UpdateCurrentCount(1);    // 显示本次投放数量
            break;
        case THROW_FAILED:
            HMI_UpdateClassifyStatus(0);  // 显示失败
            HMI_UpdateCurrentCount(0);    // 清空显示
            break;
        case THROW_BIN_FULL:
            HMI_UpdateClassifyStatus(0);  // 显示失败
            HMI_UpdateCurrentCount(0);    // 清空显示
            // 更新对应垃圾桶状态为满载 - 使用配置化映射
            uint8_t bin_id = 0;
            if(type == AREA1_GARBAGE_TYPE) bin_id = 1;
            else if(type == AREA2_GARBAGE_TYPE) bin_id = 2;
            else if(type == AREA3_GARBAGE_TYPE) bin_id = 3;
            else if(type == AREA4_GARBAGE_TYPE) bin_id = 4;
            if(bin_id > 0) {
                HMI_UpdateBinStatus(bin_id, 1);
            }
            break;
    }
}

/**
 * @brief 强制刷新显示函数
 */
void HMI_ForceRefresh(void)
{
    // 发送刷新命令
    HMI_SendCommand("ref");
    HAL_Delay(20);
    
    // 发送额外的刷新信号
    HMI_SendByte(0xFF);
    HMI_SendByte(0xFF);
    HMI_SendByte(0xFF);
    HAL_Delay(10);
}

/**
 * @brief 基于超声波距离检测垃圾桶状态
 * @param distance 超声波测量距离(cm)
 * @retval 垃圾桶状态 (0:正常, 1:警告, 2:满载)
 */
uint8_t HMI_CheckBinStatus_ByDistance(float distance)
{
    if(distance <= BIN_FULL_THRESHOLD_CM) {
        return 2;  // 满载
    } else if(distance <= BIN_WARNING_THRESHOLD_CM) {
        return 1;  // 警告
    } else {
        return 0;  // 正常
    }
}

/**
 * @brief 完整显示垃圾分类和投放结果（基于超声波满载检测）
 * @param type 垃圾类型
 * @param status 投放状态
 * @param total 总垃圾数量
 * @param kitchen_count 厨余垃圾数量
 * @param hazardous_count 有害垃圾数量
 * @param recyclable_count 可回收垃圾数量
 * @param other_count 其他垃圾数量
 * @param current_distance 当前超声波测量距离
 */
void HMI_ShowGarbageComplete_WithDistance(GarbageType_t type, ThrowStatus_t status, uint16_t total,
                                         uint16_t kitchen_count, uint16_t hazardous_count,
                                         uint16_t recyclable_count, uint16_t other_count,
                                         float current_distance)
{
    // 显示投放结果
    HMI_ShowThrowResult(type, status, total);
    HAL_Delay(20);
    
    // 更新所有类型计数器
    HMI_UpdateAllTypeCounters(kitchen_count, hazardous_count, recyclable_count, other_count);
    
    // 基于超声波距离更新垃圾桶状态
    uint8_t bin_status = HMI_CheckBinStatus_ByDistance(current_distance);
    
    // 只更新第一个垃圾桶状态（区域1 - 有害垃圾桶）
    HMI_UpdateBinStatus(1, (bin_status >= 2) ? 1 : 0);  // 满载时显示红色
    HAL_Delay(10);
    
    // 其他垃圾桶显示正常状态（绿色）
    for(uint8_t i = 2; i <= 4; i++) {
        HMI_UpdateBinStatus(i, 0);  // 显示正常状态
        HAL_Delay(10);
    }
}