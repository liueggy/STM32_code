/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "bsp_beep.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "bsp.h"
#include "bsp_config.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

// 超声波测距变量
float distance_float = 0.0f;                    // 距离变量(精确到1mm)
uint32_t distance_tick = 0;                     // 距离检测时间戳

// 垃圾分类计数器
uint16_t total_count = 0;                       // 总垃圾数量
uint16_t kitchen_count = 0;                     // 厨余垃圾
uint16_t hazardous_count = 0;                   // 有害垃圾
uint16_t recyclable_count = 0;                  // 可回收垃圾
uint16_t other_count = 0;                       // 其他垃圾

// 判断接收命令后是否执行动作变量
volatile uint8_t servo_command_flag = 0;        // 舵机命令标志
volatile uint8_t servo_area = 0;                // 要投放的区域(1-4)
volatile uint8_t basic_command_flag = 0;        // 基础命令标志(led,蜂鸣器等)
volatile char uart_rx_char = 0;                 // 串口接收字符缓存
volatile char basic_command_char = 0;            // 基础命令字符缓存

// 数据验证状态变量
volatile uint8_t expecting_area_number = 0;     // 期待区域号标志（舵机默认初始位置）

// 时间控制变量
static uint32_t last_servo_action_time = 0;     // 最后一次投放动作时间
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
 * @brief 执行舵机投放动作
 * @param area 投放区域(1-4)
 */
void execute_servo_action(uint8_t area)
{
    // 校验：区域范围检查
    if(area < 1 || area > 4) {
        USART_Printf("[错误] 无效区域: %d，有效范围1-4\r\n", area);
        BSP_BEEP_Beep(ERROR_ALERT_BEEP_DURATION);  //错误蜂鸣器警告
        return;
    }
    
    #if ENABLE_STATUS_PRINTOUT
    USART_Printf("✓ 数据校验通过，开始执行区域%d投放动作...\r\n", area);
    #endif
    
    // 执行优化投放（函数内修改动作间隔延时）
    Area_move_optimized(area);
    
    #if ENABLE_STATUS_PRINTOUT
    USART_Printf("✓ 舵机动作完成，更新统计...\r\n");
    #endif

    // 投放动作完成后根据区域更新计数器（区域对应垃圾类型在bsp_config.h中定义）
    total_count++;
    switch(area) {
        case 1: 
            if(AREA1_GARBAGE_TYPE == GARBAGE_HAZARDOUS) hazardous_count++;
            else if(AREA1_GARBAGE_TYPE == GARBAGE_RECYCLABLE) recyclable_count++;
            else if(AREA1_GARBAGE_TYPE == GARBAGE_KITCHEN) kitchen_count++;
            else other_count++;
            #if ENABLE_STATUS_PRINTOUT
            USART_Printf("→ " AREA1_DESC "计数: %d\r\n", 
                AREA1_GARBAGE_TYPE == GARBAGE_HAZARDOUS ? hazardous_count :
                AREA1_GARBAGE_TYPE == GARBAGE_RECYCLABLE ? recyclable_count :
                AREA1_GARBAGE_TYPE == GARBAGE_KITCHEN ? kitchen_count : other_count);
            #endif
            break;   
        case 2: 
            if(AREA2_GARBAGE_TYPE == GARBAGE_HAZARDOUS) hazardous_count++;
            else if(AREA2_GARBAGE_TYPE == GARBAGE_RECYCLABLE) recyclable_count++;
            else if(AREA2_GARBAGE_TYPE == GARBAGE_KITCHEN) kitchen_count++;
            else other_count++;
            #if ENABLE_STATUS_PRINTOUT
            USART_Printf("→ " AREA2_DESC "计数: %d\r\n", 
                AREA2_GARBAGE_TYPE == GARBAGE_HAZARDOUS ? hazardous_count :
                AREA2_GARBAGE_TYPE == GARBAGE_RECYCLABLE ? recyclable_count :
                AREA2_GARBAGE_TYPE == GARBAGE_KITCHEN ? kitchen_count : other_count);
            #endif
            break;  
        case 3: 
            if(AREA3_GARBAGE_TYPE == GARBAGE_HAZARDOUS) hazardous_count++;
            else if(AREA3_GARBAGE_TYPE == GARBAGE_RECYCLABLE) recyclable_count++;
            else if(AREA3_GARBAGE_TYPE == GARBAGE_KITCHEN) kitchen_count++;
            else other_count++;
            #if ENABLE_STATUS_PRINTOUT
            USART_Printf("→ " AREA3_DESC "计数: %d\r\n", 
                AREA3_GARBAGE_TYPE == GARBAGE_HAZARDOUS ? hazardous_count :
                AREA3_GARBAGE_TYPE == GARBAGE_RECYCLABLE ? recyclable_count :
                AREA3_GARBAGE_TYPE == GARBAGE_KITCHEN ? kitchen_count : other_count);
            #endif
            break;     
        case 4: 
            if(AREA4_GARBAGE_TYPE == GARBAGE_HAZARDOUS) hazardous_count++;
            else if(AREA4_GARBAGE_TYPE == GARBAGE_RECYCLABLE) recyclable_count++;
            else if(AREA4_GARBAGE_TYPE == GARBAGE_KITCHEN) kitchen_count++;
            else other_count++;
            #if ENABLE_STATUS_PRINTOUT
            USART_Printf("→ " AREA4_DESC "计数: %d\r\n", 
                AREA4_GARBAGE_TYPE == GARBAGE_HAZARDOUS ? hazardous_count :
                AREA4_GARBAGE_TYPE == GARBAGE_RECYCLABLE ? recyclable_count :
                AREA4_GARBAGE_TYPE == GARBAGE_KITCHEN ? kitchen_count : other_count);
            #endif
            break;       
    }
    
    // 舵机动作完成后的成功提示：绿灯闪烁 + 蜂鸣器两声
    BSP_LED_On(LED_GREEN);
    BSP_BEEP_Beep(SERVO_ACTION_SUCCESS_BEEP);
    HAL_Delay(200);
    BSP_LED_Off(LED_GREEN);
    HAL_Delay(100);
    BSP_LED_On(LED_GREEN);
    BSP_BEEP_Beep(SERVO_ACTION_SUCCESS_BEEP);
    HAL_Delay(200);
    BSP_LED_Off(LED_GREEN);
    
    // 获取垃圾类型（hmi使用）
    GarbageType_t type;
    switch(area) {
        case 1: type = AREA1_GARBAGE_TYPE; break;
        case 2: type = AREA2_GARBAGE_TYPE; break;
        case 3: type = AREA3_GARBAGE_TYPE; break;
        case 4: type = AREA4_GARBAGE_TYPE; break;
        default: type = GARBAGE_OTHER; break;
    }
    
    // 实时测量被监测垃圾桶的超声波距离（只检测规定的一个垃圾桶）
    float monitored_bin_distance = Ultrasonic_GetDistanceFloat();
    if(monitored_bin_distance == ULTRASONIC_ERROR_TIMEOUT_MEASURING) {
        #if ENABLE_STATUS_PRINTOUT
        USART_SendString("警告：超声波测距超时，使用默认距离值\r\n");
        #endif
        monitored_bin_distance = 40.0f;  // 使用安全的默认距离
    }
    
    // 显示被监测垃圾桶距离信息
    #if ENABLE_DISTANCE_PRINTOUT
    USART_Printf("垃圾桶%d距离: ", MONITORED_BIN_ID);
    USART_PrintFloat("", monitored_bin_distance, " cm\r\n");
    #endif
    
    // 使用基于超声波距离的HMI显示
    HMI_ShowGarbageComplete_WithDistance(type, THROW_SUCCESS, total_count,
                                        kitchen_count, hazardous_count,
                                        recyclable_count, other_count,
                                        monitored_bin_distance);
    
    // 检查被监测垃圾桶的满载状态
    uint8_t bin_status = HMI_CheckBinStatus_ByDistance(monitored_bin_distance);
    switch(bin_status) {
        case 2:
            #if ENABLE_STATUS_PRINTOUT
            USART_Printf("⚠️  垃圾桶%d已满载！请及时清理\r\n", MONITORED_BIN_ID);
            #endif
            BSP_BEEP_Beep(FULL_ALERT_BEEP_DURATION);
            // 立即更新HMI垃圾桶状态为满载
            HMI_UpdateBinStatus(MONITORED_BIN_ID, 1);
            break;
        case 1:
            #if ENABLE_STATUS_PRINTOUT
            USART_Printf("⚠️  垃圾桶%d接近满载，建议清理\r\n", MONITORED_BIN_ID);
            #endif
            // 立即更新HMI垃圾桶状态为警告(显示为满载状态)
            HMI_UpdateBinStatus(MONITORED_BIN_ID, 1);
            break;
        case 0:
        default:
            #if ENABLE_STATUS_PRINTOUT
            USART_Printf("✓ 垃圾桶%d状态正常\r\n", MONITORED_BIN_ID);
            #endif
            // 立即更新HMI垃圾桶状态为正常
            HMI_UpdateBinStatus(MONITORED_BIN_ID, 0);
            break;
    }
    
    // 记录投放动作完成时间，避免主循环立即重复检测
    last_servo_action_time = HAL_GetTick();
    
    #if ENABLE_STATUS_PRINTOUT
    USART_Printf("投放完成！总数: %d\r\n", total_count);
    #endif
}

/**
 * @brief 处理基础命令(灯光和蜂鸣器控制)
 * @param cmd 命令字符
 */
void process_basic_command(char cmd)
{
    switch(cmd)
    {
        case 'R':
        case 'r':
            BSP_LED_Toggle(LED_RED);
            USART_SendString("红灯切换\r\n");
            break;
            
        case 'G':
        case 'g':
            BSP_LED_Toggle(LED_GREEN);
            USART_SendString("绿灯切换\r\n");
            break;
            
        case 'B':
        case 'b':
            BSP_BEEP_Beep(100);
            USART_SendString("蜂鸣器响100ms\r\n");
            break;
            
        case 'D':
        case 'd':
            distance_float = Ultrasonic_GetDistanceFloat();
            if(distance_float == ULTRASONIC_ERROR_TIMEOUT_MEASURING)
            {
                USART_SendString("测距超时错误\r\n");
            }
            else
            {
                USART_PrintFloat("当前距离: ", distance_float, " cm\r\n");
                // 显示当前距离对应的状态
                if(distance_float <= BIN_FULL_THRESHOLD_CM) {
                    USART_SendString("状态: 满载警告！\r\n");
                } else if(distance_float <= BIN_WARNING_THRESHOLD_CM) {
                    USART_SendString("状态: 接近满载\r\n");
                } else {
                    USART_SendString("状态: 正常\r\n");
                }
            }
            break;
            
        case 'H':
        case 'h':
            USART_SendString("=== 智能垃圾分类系统命令列表 ===\r\n");
            USART_SendString("基础控制命令:\r\n");
            USART_SendString("  R/r - 切换红灯\r\n");
            USART_SendString("  G/g - 切换绿灯\r\n");
            USART_SendString("  B/b - 蜂鸣器响\r\n");
            USART_SendString("  D/d - 手动测距\r\n");
            USART_SendString("区域投放命令（须严格按格式）:\r\n");
            USART_SendString("  A1  - 投放到区域1(" AREA1_DESC ")\r\n");
            USART_SendString("  A2  - 投放到区域2(" AREA2_DESC ")\r\n");
            USART_SendString("  A3  - 投放到区域3(" AREA3_DESC ")\r\n");
            USART_SendString("  A4  - 投放到区域4(" AREA4_DESC ")\r\n");
            USART_SendString("满载检测说明:\r\n");
            USART_Printf("  系统实时监测垃圾桶%d(%s)满载状态\r\n", 
                         MONITORED_BIN_ID, 
                         MONITORED_BIN_ID == 1 ? AREA1_DESC :
                         MONITORED_BIN_ID == 2 ? AREA2_DESC :
                         MONITORED_BIN_ID == 3 ? AREA3_DESC : AREA4_DESC);
            USART_Printf("  满载阈值: ≤%.1fcm, 警告阈值: ≤%.1fcm\r\n", 
                         BIN_FULL_THRESHOLD_CM, BIN_WARNING_THRESHOLD_CM);
            USART_Printf("  监测间隔: %dms\r\n", BIN_MONITOR_INTERVAL_MS);
            USART_SendString("注意: 区域命令必须以'A'开头+数字1-4\r\n");
            USART_SendString("  H/h - 显示此帮助\r\n");
            break;
            
        default:
            // 过滤回车、换行符等控制字符
            if(cmd != '\r' && cmd != '\n' && cmd != '\0' && cmd > 32)
            {
                USART_Printf("未知命令: %c (输入H查看帮助)\r\n", cmd);
            }
            break;
            
    }
}

/**
 * @brief 串口接收中断回调函数
 * @param huart 串口句柄
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART2)
    {
        // 设置标志位和缓存数据
        static char prev_char = 0;
        static uint8_t expecting_area_number = 0;  // 标志：是否正在等待区域数字
        static uint32_t last_beep_time = 0;        // 防止蜂鸣器频繁触发
        
        // 只在接收到有效字符时才响蜂鸣器（防止噪声触发）
        if(uart_rx_char >= 32 && uart_rx_char <= 126) {  // 可打印ASCII字符
            uint32_t now = HAL_GetTick();
            if(now - last_beep_time > 300) {  // 间隔至少300ms
                BSP_BEEP_Beep(50);  // 缩短到50ms，避免阻塞
                last_beep_time = now;
            }
        }
        
        // 过滤回车换行符，避免干扰
        if(uart_rx_char == '\r' || uart_rx_char == '\n') {
            prev_char = 0;
            expecting_area_number = 0;  // 重置状态
        }
        // 检查是否收到'A'字符
        else if(uart_rx_char == 'A')
        {
            prev_char = 'A';
            expecting_area_number = 1;  // 设置期待区域数字标志
        }
        // 检查A1-A4命令格式
        else if(expecting_area_number && prev_char == 'A' && 
                (uart_rx_char >= '1' && uart_rx_char <= '4'))
        {
            // 数据校验成功，执行区域控制命令
            servo_area = uart_rx_char - '0';  // 转换为数字1-4
            servo_command_flag = 1;           // 设置标志位
            prev_char = 0;                    // 重置状态
            expecting_area_number = 0;        // 重置期待标志
        }
        // 检查基础命令（单字符命令）
        else if(uart_rx_char == 'R' || uart_rx_char == 'r' ||
                uart_rx_char == 'G' || uart_rx_char == 'g' ||
                uart_rx_char == 'B' || uart_rx_char == 'b' ||
                uart_rx_char == 'D' || uart_rx_char == 'd' ||
                uart_rx_char == 'H' || uart_rx_char == 'h')
        {
            basic_command_char = uart_rx_char;
            basic_command_flag = 1;           // 设置基础命令标志位
            prev_char = 0;                    // 重置状态
            expecting_area_number = 0;        // 重置期待标志
        }
        // 无效字符或序列，重置状态
        else
        {
            prev_char = uart_rx_char;         // 记录字符，可能是下一个有效序列的开始
            if(uart_rx_char != 'A') {
                expecting_area_number = 0;    // 如果不是'A'，取消期待状态
            }
        }
        
        // 重新启动接收中断
        HAL_UART_Receive_IT(&huart2, (uint8_t*)&uart_rx_char, 1);
    }
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_TIM1_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */
  BSP_Init();
  SERVO_Init();
  // 启动串口中断接收
  HAL_UART_Receive_IT(&huart2, (uint8_t*)&uart_rx_char, 1);
  
  // 延时避免上电时串口输出乱码
  HAL_Delay(200);
  
  // 初始化时间戳
  uint32_t distance_tick = HAL_GetTick();
  
  USART_SendString("=== 智能垃圾分类系统启动 ===\r\n");
  USART_Printf("距离监测: ≤%.1fcm 满载, ≤%.1fcm 警告\r\n", 
               BIN_FULL_THRESHOLD_CM, BIN_WARNING_THRESHOLD_CM);
  USART_SendString("投放命令: A1-A4 对应区域1-4\r\n");
  USART_SendString("输入 H 查看完整命令列表\r\n");
  
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    
    // 检查中断标志，执行舵机动作
    if(servo_command_flag)
    {
        servo_command_flag = 0;  // 清除标志
        execute_servo_action(servo_area);
    }
    
    // 检查基础命令标志
    if(basic_command_flag)
    {
        basic_command_flag = 0;  // 清除标志
        process_basic_command(basic_command_char);
    }
    
    // 实时监测垃圾桶满载状态 (可通过配置宏开关)
    #if ENABLE_REALTIME_MONITORING
    uint32_t now = HAL_GetTick();
    // 检查是否到了监测时间，且距离上次投放动作有足够间隔(避免重复检测)
    if((now - distance_tick >= BIN_MONITOR_INTERVAL_MS) && 
       (now - last_servo_action_time >= BIN_MONITOR_INTERVAL_MS))
    {
        distance_tick = now;
        
        // 获取被监测垃圾桶的超声波测距结果
        distance_float = Ultrasonic_GetDistanceFloat();
        
        if(distance_float != ULTRASONIC_ERROR_TIMEOUT_MEASURING)
        {
            // 检查被监测垃圾桶满载状态
            uint8_t bin_status = HMI_CheckBinStatus_ByDistance(distance_float);
            
            switch(bin_status)
            {
                case 2:  // 满载
                    BSP_LED_On(LED_RED);     // 红灯常亮
                    BSP_BEEP_Beep(FULL_ALERT_BEEP_DURATION);  // 使用配置的满载提示音时长
                    #if ENABLE_STATUS_PRINTOUT
                    USART_Printf("⚠️  垃圾桶%d满载！距离: ", MONITORED_BIN_ID);
                    USART_PrintFloat("", distance_float, " cm\r\n");
                    #endif
                    // 更新HMI显示被监测垃圾桶为满载状态
                    HMI_UpdateBinStatus(MONITORED_BIN_ID, 1);
                    break;
                    
                case 1:  // 警告
                    BSP_LED_Toggle(LED_RED); // 红灯闪烁
                    #if ENABLE_STATUS_PRINTOUT
                    USART_Printf("⚠️  垃圾桶%d接近满载，距离: ", MONITORED_BIN_ID);
                    USART_PrintFloat("", distance_float, " cm\r\n");
                    #endif
                    // 更新HMI显示被监测垃圾桶为警告状态
                    HMI_UpdateBinStatus(MONITORED_BIN_ID, 1);
                    break;
                    
                case 0:  // 正常
                default:
                    BSP_LED_Off(LED_RED);    // 关闭红灯
                    // 更新HMI显示被监测垃圾桶为正常状态
                    HMI_UpdateBinStatus(MONITORED_BIN_ID, 0);
                    break;
            }
        }
        else
        {
            // 超声波测距超时，保持之前状态不变
            #if ENABLE_STATUS_PRINTOUT
            USART_Printf("垃圾桶%d检测超时\r\n", MONITORED_BIN_ID);
            #endif
        }
    }
    #endif // ENABLE_REALTIME_MONITORING
    
    // 短暂延时，避免CPU占用过高
    HAL_Delay(10);
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
