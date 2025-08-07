/**
  @file    ListEvent.h
  @brief   This file contains all the function prototypes for the ListEvent.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _LISTEVENT_H_
#define _LISTEVENT_H_
/* Includes ------------------------------------------------------------------*/
#include "UserStdint.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/
#define EVENTPOOL_MAX	5U	// 数据列表空间大小,其中一个空间用于判断指针是否重合
////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
//// 信号列表
typedef enum
{	
    // 通讯超时
	Comm_OverTime_Sig,
    //
	Power_key_Sig,
    //
	Charge_Key_Sig,
    // 
	Sleep_Sig,
} App_Event_t;

////
typedef struct
{
	uint8_t Param;
	App_Event_t Event;
	
} ListData_t;

////
typedef struct
{	
	ListData_t ListData[EVENTPOOL_MAX];
    uint8_t Index_In;
    uint8_t Index_Out;
	
} ListEvent_t;
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
bool ListEvent_enQueue(App_Event_t Event, uint16_t Param);
ListData_t ListEvent_deQueue(void);
bool ListEvent_IsEmpty(void);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 静态内联函数 ---------------------------------*/

////////////////////////////////////////////////////////////////////////////////


#endif
