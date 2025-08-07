/**
@file    bsp_gpio.c
@brief   This file provides code for gpio init
@author  Application-Suzhou Team
@version 2022-06-16, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_gpio.h"
/* Private define ------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/






/**
 * @brief  void Bsp_Gpio_Init(void)
 * @notes  所有用到的硬件IO资源
 * @param  None
 * @retval None
 */
void Bsp_Gpio_Init(void)
{	
    /* Enable GPIO Clock*/
	
	
	
	// 设置输出电平
	LED_CTRL_OFF();
	DUBUG_LED_CTRL_ON();
	IRSEND_POWER_CTRL_OFF();
	
#if 0

#endif
	
	//////// Output Config ////////
	gpio_init(LED_CTRL_PORT);
	gpio_dir_set(LED_CTRL_PORT, GPIO_DIR_OUT);
	gpio_init(DUBUG_LED_CTRL_PORT);
	gpio_dir_set(DUBUG_LED_CTRL_PORT, GPIO_DIR_OUT);
	gpio_init(IRSEND_POWER_CTRL_PORT);
	gpio_dir_set(IRSEND_POWER_CTRL_PORT, GPIO_DIR_OUT);
	
	//////// Input Config /////////	



	//////// AFIO USART Config /////////
	gpio_init(UART1_TX_PORT);
	gpio_init(UART1_RX_PORT);
	gpio_od_set(UART1_TX_PORT, GPIO_OD_ENABLE);
	gpio_pu_set(UART1_TX_PORT, GPIO_PU_ENABLE);
	gpio_pu_set(UART1_RX_PORT, GPIO_PU_ENABLE);

}


