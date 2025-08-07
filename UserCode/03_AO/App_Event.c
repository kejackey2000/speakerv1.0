/**
@file    App_Event.c
@brief   This file provides code the event management
@author  Application-Suzhou Team
@version 2022-06-02, V1.0.0
Copyright (C), 2022-2030, Anker -> Appliances(Suzhou)
**/
/* Includes ------------------------------------------------------------------*/
#include "App_Event.h"
#include "App.h"
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/






/**
* @brief  App_Event_Init
* @param  None
* @retval None
*/
void App_Event_Init(void)
{

}

/**
* @brief  App_Event_Task
* @param  None
* @retval None
*/
void App_Event_Task(void)
{
	ListData_t ListData;
	
	if (ListEvent_IsEmpty())
    {
		ListData = ListEvent_deQueue();
        switch (ListData.Event)
        {
			// 通讯异常
            case Comm_OverTime_Sig:
                break;

			// 电源
            case Power_key_Sig:
                break;
			
			// 休眠
            case Sleep_Sig:
				AppState_Goto(AppState_Sleep);
                break;
			
            default:
                break;
        }
    }
}


