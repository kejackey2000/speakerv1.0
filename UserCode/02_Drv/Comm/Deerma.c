/**
@file    Deerma.c
@brief   This file provides the Deermaunication code
@author  Application-Suzhou Team
@version 2022-08-18, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "Deerma.h"

/* Private define    ---------------------------------------------------------*/
#define TASK_PERIOD					(10 )							// 函数任务周期时间ms
#define MS_TO_TICK(t)				(t / TASK_PERIOD )				// 时间ms转TICK

#define COMM_TX_TIME				((uint16_t)(MS_TO_TICK(200  )))	// 通讯周期时间

#define COMM_RX_BYTE_TIME			((uint16_t)(MS_TO_TICK(100  )))	// 单字节间隔时间
#define COMM_RX_BREAK_TIME			((uint16_t)(MS_TO_TICK(3000 )))	// 数据帧间隔时间
/* Private variables ---------------------------------------------------------*/
Drv_Deerma_t Drv_Deerma = {0};
/* Private function prototypes -----------------------------------------------*/





/**
* @brief  Deerma_Init
* @note   None
* @param  None
* @retval None
*/	
void Deerma_Init(void)
{
	Deerma_Rx_Init();
	Deerma_Tx_Init();
	
	Frame_RxOk_Flag = false;
}


/**
* @brief  Deerma_Task
* @note   None
* @param  None
* @retval None
*/

// 与基站通讯的异常检查
void Deerma_Task(void)
{	
	// Rx 通讯字节间隔时间检查
	if (Deerma_Rx.Byte_Tick < COMM_RX_BYTE_TIME)
	{
		Deerma_Rx.Byte_Tick++;
	}
	else
	{
		Deerma_Rx_Clear();
	}
	
	// 通讯异常检查
	if (Deerma_Rx.Error == DeermaRxError_None)
	{
		if (Deerma_Rx.Frame_Tick < COMM_RX_BREAK_TIME)
		{
			Deerma_Rx.Frame_Tick++;
		}
		else
		{
			// 通讯断开
			Deerma_Rx.Frame_Tick = 0;
			Deerma_Rx.Error = DeermaRxError_Break;
		}
	}
	
	///// 成功接收一帧
	if (Frame_RxOk_Flag != false)
    {
        Frame_RxOk_Flag = false;
        // 帧检查
        Deerma_Rx_Frame_Check();
    }
	
}


