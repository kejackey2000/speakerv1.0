/**
  @file    Drv_IRSend.h
  @brief   This file contains all the function prototypes for the Drv_IRSend.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef __IRSEND_H__
#define __IRSEND_H__
/* Includes ------------------------------------------------------------------*/
#include "bsp.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
// 状态
typedef enum
{
    IRSendState_Stop = 0,
    IRSendState_Check,
    IRSendState_Run,
    IRSendState_Error,
} IRSend_State_t;
//
typedef struct 
{
	uint16_t Tick;
	
	IRSend_State_t State;
} drv_IRSend_t;
extern drv_IRSend_t drv_IRSend;
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
void IRSend_Init(void);
void IRSend_Error_Set(bool sw);
void IRSend_Task(void);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 提供外部API接口 ------------------------------*/

////////////////////////////////////////////////////////////////////////////////

#endif

