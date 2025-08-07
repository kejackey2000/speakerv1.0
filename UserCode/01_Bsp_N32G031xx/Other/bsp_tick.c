/**
@file    bsp_tick.c
@brief   This file provides the MCU run tick code
@author  Application-Suzhou Team
@version 2022-08-24, V1.0.0
Copyright (C), 2022-2030, Anker -> Appliances(Suzhou)
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_tick.h"
#include "Number.h"
/* Private define -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
Bsp_Tick_t Bsp_Tick = {0};
/* Private function prototypes -----------------------------------------------*/


/**
* @brief  UserTick_TickAdd
* @param  None
* @return None
*/
void Bsp_Tick_Add(void)
{
	Bsp_Tick.Tick_ms++;
}

/**
* @brief  Bsp_Tick_Get
* @param  None
* @return uint32_t
*/
uint32_t Bsp_Tick_Get(void)
{
	return Bsp_Tick.Tick_ms;
}

/**
* @brief  Bsp_Tick_Task
* @param  None
* @return None
*/
void Bsp_Tick_Task(void)
{
	
	// 10ms
	if (Bsp_Tick.Tick_Loop_10ms < 9)
	{
		Bsp_Tick.Tick_Loop_10ms++;
	}
	else
	{
		Bsp_Tick.Tick_Loop_10ms = 0;
	}

	// 100ms
	if (Bsp_Tick.Tick_Loop_100ms < 99)
	{
		Bsp_Tick.Tick_Loop_100ms++;
	}
	else
	{
		Bsp_Tick.Tick_Loop_100ms = 0;
	}

	// 1000ms
	if (Bsp_Tick.Tick_Loop_1000ms < 999)
	{
		Bsp_Tick.Tick_Loop_1000ms++;
	}
	else
	{
		Bsp_Tick.Tick_Loop_1000ms = 0;
		//
		Bsp_Tick.Tick_s = U32_Add_One(Bsp_Tick.Tick_s);
	}
}

