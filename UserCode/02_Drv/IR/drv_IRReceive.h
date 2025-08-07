/**
  @file    Drv_IRReceive.h
  @brief   This file contains all the function prototypes for the Drv_IRReceive.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef __IRRECEIVE_H__
#define __IRRECEIVE_H__
/* Includes ------------------------------------------------------------------*/
#include "bsp.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
// 状态
typedef enum
{
    IRReceiveState_Stop = 0,
    IRReceiveState_Start,
    IRReceiveState_Run,
    IRReceiveState_Error,
} IRReceive_State_t;
//
typedef struct 
{
	uint32_t Tick;
	
	uint16_t BaseValue_Comp;
	
	uint16_t Dirty_num;
	
	uint16_t DirtyNum_200ms;
	
	uint8_t  Light_State;
	
	IRReceive_State_t State;
} drv_IRReceive_t;
extern drv_IRReceive_t drv_IRReceive;
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
void IRReceive_Init(void);
void IRReceive_Start(void);
void IRReceive_Stop(void);
void IRReceive_Interrupt(void);
void IRReceive_Task(void);
void IRReceive_ADComp_Task(void);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 提供外部API接口 ------------------------------*/
#define GET_DIRTYNUM_200ms()	(drv_IRReceive.DirtyNum_200ms)
#define GET_LIGHTSTATE()		(drv_IRReceive.Light_State)
////////////////////////////////////////////////////////////////////////////////

#endif

