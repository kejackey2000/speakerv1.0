/**
@file    Comm.c
@brief   This file provides the Communication code
@author  Application-Suzhou Team
@version 2022-08-18, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "Comm.h"
#include "drv_IRReceive.h"
/* Private define    ---------------------------------------------------------*/
#define Comm_TASK_PERIOD			(10)				// 函数任务周期时间ms
#define COMM_RX_BYTE_TIME			((uint16_t)(100  ))	// 字节间隔最大时间ms
#define COMM_RX_BREAK_TIME			((uint16_t)(2000 ))	// 通讯断开时间ms
/* Private variables ---------------------------------------------------------*/
Drv_Comm_t Drv_Comm = {0};
/* Private function prototypes -----------------------------------------------*/

/**
* @brief  Led_Init
* @note   None
* @param  None
* @retval None
*/	
void Comm_Init(void)
{		
	Comm_Rx_Init();
	Comm_Tx_Init();
	
	Frame_RxOk_Flag = false;
}


/**
* @brief  Comm_Task
* @note   None
* @param  None
* @retval None
*/
void Comm_Task(void)
{	
	// 通讯异常检查
	if (Comm_Rx.Error == CommRxError_None)
	{
		///// Rx 通讯字节间隔时间检查
		if (Comm_Rx.Byte_Tick < COMM_RX_BREAK_TIME)
		{
			Comm_Rx.Byte_Tick = U16_Add(Comm_Rx.Byte_Tick, Comm_TASK_PERIOD, UINT16_MAX);
		}
		else
		{
			Comm_Rx_Clear();
		}
		
		///// Rx 通讯中断检查
		if (Comm_Rx.Frame_Tick < COMM_RX_BREAK_TIME)
		{
			Comm_Rx.Frame_Tick = U16_Add(Comm_Rx.Frame_Tick, Comm_TASK_PERIOD, UINT16_MAX);
		}
		else
		{
			// 通讯断开
			Comm_Rx.Error = CommRxError_Break;
		}
	}

	///// 成功接收一帧
	if (Frame_RxOk_Flag != false)
    {
        Frame_RxOk_Flag = false;
        // 帧检查
        Comm_Rx_Frame_Check();
    }

#if __DEBUG_RAWDATA
	Drv_Comm.Tick_ms++;
	if (Drv_Comm.Tick_ms >= 15)
	{
		Drv_Comm.Tick_ms = 0;
		printf("%d,%d\n",drv_IRReceive.DirtyNum_200ms, BSP_RW_ADCCHANNELVALUE(ADC_CH_IRCOMP_CHANNEL));
	}
#endif
	
}


