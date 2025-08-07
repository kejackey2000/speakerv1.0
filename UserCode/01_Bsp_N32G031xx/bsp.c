/**
@file    bsp.c
@brief   This file provides code for bsp
@author  Application-Suzhou Team
@version 2022-06-16, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp.h"
/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/


/**
* @brief  Bsp_Init
* @param  None
* @retval None
*/
void Bsp_Init(void)
{

	SystemClock_Config();  
	
//	SystemCoreClockUpdate();

	Bsp_Gpio_Init();
	
	Bsp_Adc_Init();
	
	Bsp_Uart1_Init();
	
	Bsp_Tim1_Init();
	
	Nvic_Init();

	BSP_PWM_Init(1000,0);
	
	#if __WDG_EN
		Bsp_WDG_Init();
	#endif
}



/**
* @brief  Bsp_Start
* @param  None
* @retval None
*/
void Bsp_Start(void)
{
	BSP_TIME1_SATRT();
	BSP_PWM_Start();
	#if __WDG_EN
		Bsp_WDG_Start();	
	#endif
	
	// 打开总中断
	EA = 1;
}

/**
* @brief  Bsp_Task
* @param  None
* @retval None
*/
void Bsp_Task(void)
{
	#if __WDG_EN
		Bsp_WDG_Feed();
	#endif
}

