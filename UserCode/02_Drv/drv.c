/**
@file    Drv.c
@brief   This file provides code for device init
@author  Application-Suzhou Team
@version 2022-06-17, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "Drv.h"
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/




/**
 * @brief  void Drv_Init(void)
 * @note   device init
 * @param  None
 * @retval None
 */
void Drv_Init(void)
{
	Bsp_Init();	
	
	IRSend_Init();

	IRReceive_Init();
	
	Deerma_Init();

	Led_Init();
}

/**
* @brief  Drv_Task
* @param  None
* @retval None
*/
void Drv_Task(void)
{	
	IRSend_Task();
	
	IRReceive_Task();
	
	Deerma_Task();

	Led_Task();
}



