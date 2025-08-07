/**
@file    Drv_IRSend.c
@brief   This file provides code for Drv of IRSend
@author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "drv_IRSend.h"
#include "drv_IRReceive.h"
/* Private define ------------------------------------------------------------*/
#define TASK_PERIOD				(10  )				// 函数任务周期时间ms

#define WAIT_TIME				((uint16_t)(200))	// 等待时间ms
/* Private variables ---------------------------------------------------------*/
drv_IRSend_t drv_IRSend;
/* Private function prototypes -----------------------------------------------*/

	

/**
* @brief  IRSend_Init
* @note   None
* @param  None
* @retval None
*/	
void IRSend_Init(void)
{	
	IRSEND_POWER_CTRL_ON();
	
	drv_IRSend.State = IRSendState_Check;
}


/**
* @brief  IRSend_Task
* @note   None
* @param  None
* @retval None
*/
void IRSend_Task(void)
{
	switch (drv_IRSend.State)
    {
        case IRSendState_Stop:
            break;
		
        case IRSendState_Check:
			drv_IRSend.Tick = U16_Add(drv_IRSend.Tick, TASK_PERIOD, UINT16_MAX);
			if (drv_IRSend.Tick >= WAIT_TIME)
			{
				drv_IRSend.Tick = 0;
				IRReceive_Start();
				drv_IRSend.State = IRSendState_Run;
			}
            break;
		
        case IRSendState_Run:
            break;
		
        case IRSendState_Error:
            break;
		
        default:
            break;
    }
}
