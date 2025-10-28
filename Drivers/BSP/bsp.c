/* Includes ------------------------------------------------------------------*/
#include "bsp.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Initialize all BSP components.
  * @param  None
  * @retval None
  */
void BSP_Init(void)
{
    /* Initialize LEDs */
    BSP_LED_Init(LED_RED);
    BSP_LED_Init(LED_GREEN);
    
    /* Initialize BEEP */
    BSP_BEEP_Init();
    
    /* Initialize KEYs */
    BSP_KEY_Init(KEY0);
    BSP_KEY_Init(KEY1);
    
    /* Initialize USART */
    BSP_USART_Init();
    
    /* Initialize HMI Display */
    BSP_HMI_Init();
    /* Initialize Ultrasonic Sensor */
    BSP_Ultra_Init();
    
    /* Note: SERVO_Init() moved to main.c after timer initialization */
    
    /* Turn off all outputs by default */
    BSP_LED_Off(LED_RED);
    BSP_LED_Off(LED_GREEN);
    BSP_BEEP_Off();
}