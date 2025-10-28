/* Includes ---------BSP_USART_StatusTypeDef BSP_USART_SendChar(char ch)
{
    if(HAL_UART_Transmit(&huart2, (uint8_t*)&ch, 1, BSP_USART_DEFAULT_TIMEOUT) != HAL_OK)
    {
        return BSP_USART_ERROR;
    }---------------------------------------------------*/
#include "bsp_usart.h"

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  初始化BSP USART
  * @param  None
  * @retval BSP_USART状态
  */
BSP_USART_StatusTypeDef BSP_USART_Init(void)
{
    /* USART已经通过MX_USART2_UART_Init()初始化了 */
    return BSP_USART_OK;
}

/**
  * @brief  发送单个字符
  * @param  ch: 要发送的字符
  * @retval BSP_USART状态
  */
BSP_USART_StatusTypeDef USART_SendChar(char ch)
{
    if(HAL_UART_Transmit(&huart2, (uint8_t*)&ch, 1, USART_TIMEOUT_MS) != HAL_OK)
    {
        return BSP_USART_ERROR;
    }
    return BSP_USART_OK;
}

/**
  * @brief  发送字符串
  * @param  str: 要发送的字符串
  * @retval BSP_USART状态
  */
BSP_USART_StatusTypeDef USART_SendString(const char *str)
{
    if(str == NULL) return BSP_USART_ERROR;
    
    uint16_t len = strlen(str);
        
    if(HAL_UART_Transmit(&huart2, (uint8_t*)str, len, USART_TIMEOUT_MS) != HAL_OK)
    {
        return BSP_USART_ERROR;
    }
    return BSP_USART_OK;
}

/**
  * @brief  格式化输出
  * @param  format: 格式化字符串
  * @param  ...: 可变参数
  * @retval BSP_USART状态
  */
BSP_USART_StatusTypeDef USART_Printf(const char *format, ...)
{
    if(format == NULL) return BSP_USART_ERROR;
    
    char buffer[256];
    va_list args;
    va_start(args, format);
    int len = vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    if(len > 0 && len < sizeof(buffer))
    {
        if(HAL_UART_Transmit(&huart2, (uint8_t*)buffer, len, USART_TIMEOUT_MS) != HAL_OK)
        {
            return BSP_USART_ERROR;
        }
    }
    else
    {
        return BSP_USART_ERROR;
    }
    
    return BSP_USART_OK;
}

/**
  * @brief  打印浮点数（手动格式化，避免printf浮点问题）
  * @param  prefix: 前缀字符串
  * @param  value: 浮点数值
  * @param  suffix: 后缀字符串
  * @retval BSP_USART状态
  */
BSP_USART_StatusTypeDef USART_PrintFloat(const char *prefix, float value, const char *suffix)
{
    if(prefix == NULL || suffix == NULL) return BSP_USART_ERROR;
    
    // 处理负数
    if(value < 0)
    {
        USART_SendChar('-');
        value = -value;
    }
    
    // 分离整数和小数部分
    int integer_part = (int)value;
    int decimal_part = (int)((value - integer_part) * 10 + 0.5f); // 四舍五入到1位小数
    
    // 处理进位（如9.96四舍五入变成10.0）
    if(decimal_part >= 10)
    {
        integer_part++;
        decimal_part = 0;
    }
    
    // 构造输出字符串
    char buffer[64];
    int len = 0;
    
    // 添加前缀
    while(*prefix != '\0' && len < 50)
    {
        buffer[len++] = *prefix++;
    }
    
    // 添加整数部分
    char int_str[16];
    int int_len = 0;
    if(integer_part == 0)
    {
        int_str[int_len++] = '0';
    }
    else
    {
        int temp = integer_part;
        while(temp > 0 && int_len < 15)
        {
            int_str[int_len++] = '0' + (temp % 10);
            temp /= 10;
        }
        // 反转整数字符串
        for(int i = 0; i < int_len / 2; i++)
        {
            char swap = int_str[i];
            int_str[i] = int_str[int_len - 1 - i];
            int_str[int_len - 1 - i] = swap;
        }
    }
    
    for(int i = 0; i < int_len && len < 55; i++)
    {
        buffer[len++] = int_str[i];
    }
    
    // 添加小数点和小数部分
    if(len < 58)
    {
        buffer[len++] = '.';
        buffer[len++] = '0' + decimal_part;
    }
    
    // 添加后缀
    while(*suffix != '\0' && len < 63)
    {
        buffer[len++] = *suffix++;
    }
    
    buffer[len] = '\0';
    
    return USART_SendString(buffer);
}

/**
  * @brief  接收单个字符
  * @param  ch: 接收字符的指针
  * @retval BSP_USART状态
  */
BSP_USART_StatusTypeDef USART_ReceiveChar(char *ch)
{
    if(ch == NULL) return BSP_USART_ERROR;
    
    if(HAL_UART_Receive(&huart2, (uint8_t*)ch, 1, USART_TIMEOUT_MS) != HAL_OK)
    {
        return BSP_USART_TIMEOUT;
    }
    return BSP_USART_OK;
}

/**
  * @brief  接收字符串（直到遇到换行符或达到最大长度）
  * @param  str: 接收字符串的缓冲区
  * @param  max_len: 缓冲区最大长度
  * @retval BSP_USART状态
  */
BSP_USART_StatusTypeDef USART_ReceiveString(char *str, uint16_t max_len)
{
    if(str == NULL || max_len == 0) return BSP_USART_ERROR;
    
    uint16_t index = 0;
    char ch;
    
    while(index < max_len - 1)
    {
        if(HAL_UART_Receive(&huart2, (uint8_t*)&ch, 1, USART_TIMEOUT_MS) != HAL_OK)
        {
            str[index] = '\0';  // 确保字符串结束
            return BSP_USART_TIMEOUT;
        }
        
        // 遇到回车或换行符时结束
        if(ch == '\r' || ch == '\n')
        {
            break;
        }
        
        str[index++] = ch;
    }
    
    str[index] = '\0';  // 字符串结束符
    return BSP_USART_OK;
}

/**
  * @brief  接收指定长度的数据
  * @param  data: 接收数据的缓冲区
  * @param  len: 要接收的数据长度
  * @retval BSP_USART状态
  */
BSP_USART_StatusTypeDef USART_ReceiveBytes(uint8_t *data, uint16_t len)
{
    if(data == NULL || len == 0) return BSP_USART_ERROR;
    
    if(HAL_UART_Receive(&huart2, data, len, USART_TIMEOUT_MS) != HAL_OK)
    {
        return BSP_USART_TIMEOUT;
    }
    return BSP_USART_OK;
}