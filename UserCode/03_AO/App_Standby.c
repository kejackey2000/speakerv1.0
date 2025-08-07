/**
@file    App_Standby.c
@brief   This file provides code for device init
@author  App_Standbylication-Suzhou Team
@version 2022-06-17, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "App_Standby.h"
#include "App.h"
/* Private define ------------------------------------------------------------*/
#define STANDBY_TIME		((uint32_t)(30000 )) // 待机时间ms
#define UV_STANDBY_TIME		((uint32_t)(120000)) // 待机时间ms
/* Private variables ---------------------------------------------------------*/
App_Standby_t App_Standby = {0};
/* Private function prototypes -----------------------------------------------*/




/**
* @brief  App_Standby_Init
* @param  None
* @retval None
*/
void App_Standby_Init(void)
{

}


/**
* @brief  App_Standby_Start
* @param  None
* @retval None
*/
void App_Standby_Start(void)
{
	App_Standby.Tick = 0;
}


/**
* @brief  App_Standby_Stop
* @param  None
* @retval None
*/
void App_Standby_Stop(void)
{

}


/**
* @brief  App_Standby_Task
* @param  None
* @retval None
*/
void App_Standby_Task(void)
{		
	App_Standby.Tick = U32_Add(App_Standby.Tick, APP_TASK_PERIOD, UINT32_MAX);
	if (App_Standby.Tick >= STANDBY_TIME)
	{
		App_Standby.Tick = 0;
		ListEvent_enQueue(Sleep_Sig, 0);
	}
}
