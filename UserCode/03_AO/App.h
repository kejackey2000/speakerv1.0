/**
  @file    App.h
  @brief   This file contains all the function prototypes for the App.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _APP_H
#define _APP_H
/* Includes ------------------------------------------------------------------*/
#include "App_Event.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/
#define APP_TASK_PERIOD			(10  ) 	// 函数任务周期时间ms

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
////
typedef enum
{
    AppState_Start,             // 刚上电 
    AppState_Standby,           // 待机
    AppState_Run,               // 运行
    AppState_Charge,            // 充电
    AppState_Sleep,				// 休眠

    AppState_IapTester,
    AppState_IapMcuUpdata,
} App_State_t;

////
typedef struct
{
	App_State_t State;
	App_State_t State_Last0;
	App_State_t State_Last1;
} App_t;
//extern App_t App;
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
void App_Init(void);
void App_Task(void);
void AppState_Goto(App_State_t NewState);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 提供外部API接口 ------------------------------*/


////////////////////////////////////////////////////////////////////////////////

#endif

