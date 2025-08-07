/**
@file    bsp_wdg.c
@brief   This file provides the MCU watchdog code
@author  Application-Suzhou Team
@version 2022-08-18, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes -----------------------------------------------------------------*/
#include "bsp_wdg.h"
#if __WDG_EN
/* Private define -----------------------------------------------------------*/
#define  WDT_ARR_4096_MS  				0
#define  WDT_ARR_1024_MS  				1
#define  WDT_ARR_256_MS   				2
#define  WDT_ARR_128_MS   				3
#define  WDT_ARR_64_MS    				4
#define  WDT_ARR_16_MS    				5
#define  WDT_ARR_4_MS     				6
#define  WDT_ARR_1_MS     				7

/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/





/**
* @brief  Bsp_WDG_Init
* @param  None
* @retval None
*/	
void Bsp_WDG_Init(void)
{			
	PCLK0 |= (1<<2);		// 开启WDT时钟 
	PRESET0 |= (1<<2);		// WDT正常工作 
	WDEN = 1;				// WDT使能 
}


/**
* @brief  Bsp_WDG_Start
* @param  None
* @retval None
*/	
void Bsp_WDG_Start(void)
{
	RSTSTAT &= ~(7<<0);  
	RSTSTAT |= (WDT_ARR_1024_MS<<0);
}


/**
* @brief  Bsp_WDG_Feed
* @param  None
* @retval None
*/
void Bsp_WDG_Feed(void)
{
	RSTSTAT &= ~(7<<0); 
	RSTSTAT |= (WDT_ARR_1024_MS<<0);
}

#endif

