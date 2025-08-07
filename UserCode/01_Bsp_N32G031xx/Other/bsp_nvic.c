/**
@file    bsp_nvic.h
@brief   This file provides code for bsp_nvic.c head file
@author  Application-Suzhou Team
@version 2022-07-27, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_nvic.h"
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/



/**
* @brief  Nvic_Init
* @param  None
* @retval None
*/
void Nvic_Init(void)
{
	EA = 0;
	// 抢占优先级等级设置：0(最低)~3(最高)

	// UART等级3、LPTIMER等级0
	IP0 |= (0x1<<2); 
	IP1 |= (0x1<<2); 
}

