/**
@file    Softtimer.c
@brief   This file provides code for device init
@author  Application-Suzhou Team
@version 2022-06-17, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "Softtimer.h"
/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
SoftTimer_T data SoftTimer;

uint8_t bdata Event_sig;
sbit	Event_Sig_1ms	=	Event_sig^0;
sbit	Event_Sig_10ms	=	Event_sig^1;
sbit	Event_Sig_100ms	=	Event_sig^2;
sbit	Event_Sig_200ms	=	Event_sig^3;
sbit	Event_Sig_500ms	=	Event_sig^4;
/* Private function prototypes -----------------------------------------------*/


	
/**
* @brief  SoftTimer_Init
* @param  None
* @retval None
*/
void SoftTimer_Init(void)
{
	// 计数最大值 uint16_t
	SoftTimer.Counter[ST_ID_10ms]	=	10-1;	// 时间区分开
	SoftTimer.Counter[ST_ID_200ms]	=	200-2;
	SoftTimer.Counter[ST_ID_500ms]	=	500-3;
}

/**
* @brief  SoftTimer_Update
* @note   Update Softtimer,called in timer ISR
* @param  None
* @retval None
*/
void SoftTimer_Update(void)
{
	SoftTimer.Counter[ST_ID_10ms ]--;
	SoftTimer.Counter[ST_ID_200ms]--;
	SoftTimer.Counter[ST_ID_500ms]--;
	
	// 计数值判断
	Event_Sig_1ms = true;
	if (SoftTimer.Counter[ST_ID_10ms] == 0)
	{
		SoftTimer.Counter[ST_ID_10ms] =	10;
		Event_Sig_10ms = true;
	}
	if (SoftTimer.Counter[ST_ID_200ms] == 0)
	{
		SoftTimer.Counter[ST_ID_200ms] = 200;
		Event_Sig_200ms = true;
	}
	if (SoftTimer.Counter[ST_ID_500ms] == 0)
	{
		SoftTimer.Counter[ST_ID_500ms] = 500;
		Event_Sig_500ms = true;
	}
}

/**
* @brief  Softtimer_Task 
* @param  None
* @retval None
*/
void Softtimer_Task(void)
{

}
