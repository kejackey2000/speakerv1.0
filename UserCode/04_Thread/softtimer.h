/**
  @file    Softtimer.h
  @brief   This file contains all the function prototypes for the Softtimer.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _SOFTTIMER_H_
#define _SOFTTIMER_H_
/* Includes ------------------------------------------------------------------*/
#include "ListEvent.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
/*Softtimer index*/
typedef enum
{	
	ST_ID_10ms = 0,
	ST_ID_200ms,
	ST_ID_500ms,
	
	ST_ID_SIZE,
} ST_ID_t;

////
typedef struct
{
	uint16_t Counter[ST_ID_SIZE];
} SoftTimer_T;
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
extern bool Event_Sig_1ms;
extern bool Event_Sig_10ms;
extern bool Event_Sig_100ms;
extern bool Event_Sig_200ms;
extern bool Event_Sig_500ms;
void SoftTimer_Init(void);
void SoftTimer_Update(void);
void Softtimer_Task(void);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 静态内联函数 ---------------------------------*/

////////////////////////////////////////////////////////////////////////////////

#endif
