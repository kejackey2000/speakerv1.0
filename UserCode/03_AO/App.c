/**
@file    App.c
@brief   This file provides code for device init
@author  Application-Suzhou Team
@version 2022-06-17, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "App.h"
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
App_t App;
/* Private function prototypes -----------------------------------------------*/





/**
* @brief  App_Init
* @param  None
* @retval None
*/
void App_Init(void)
{
	
}


/**
* @brief  App_Task
* @param  None
* @retval None
*/
void App_Task(void)
{

    //////// 
    switch (App.State)
    {
        case AppState_Start:
            break;
		
        case AppState_Standby:
			App_Standby_Task();
            break;
		
        case AppState_Run:
			App_Run_Task();
            break;
		
        case AppState_Charge:
			App_Charge_Task();
            break;
		
        case AppState_Sleep:
			App_Sleep_Task();
            break;
		
        case AppState_IapTester:
            break;
		
        case AppState_IapMcuUpdata:
            break;

        default:
            break;
    }
}

/**
* @brief  AppState_Goto
* @param  None
* @retval None
*/
void AppState_Goto(App_State_t NewState)
{
    if (NewState == App.State)  // 重复的状态，直接返回
    {
        return;
    }   

    //////// 关闭旧状态
    switch (App.State)
    {
        case AppState_Standby:
			App_Standby_Stop();
            break;
		
        case AppState_Run:
			App_Run_Stop();
            break;
		
        case AppState_Charge:
			App_Charge_Stop();
            break;
		
        case AppState_Sleep:
			App_Sleep_Start();
            break;

        default:
            break;
    }



    //////// 开启新状态
    switch (NewState)
    {
        case AppState_Standby:
			App_Standby_Start();
            break;
		
        case AppState_Run:
			App_Run_Start();
            break;
		
        case AppState_Charge:
			App_Charge_Start();
            break;
		
        case AppState_Sleep:
			App_Sleep_Start();
            break;

        default:
            break;
    }


    //////// 切换状态
    App.State_Last1 = App.State_Last0;
    App.State_Last0 = App.State;
    App.State = NewState;
}

