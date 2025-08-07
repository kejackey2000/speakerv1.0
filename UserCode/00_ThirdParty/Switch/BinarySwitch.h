/**
@file    BinarySwitch.h
@brief   This file provides code for Binary Switch function
@author  Application-Suzhou Team
@version 2022-08-18, V1.0.0
Copyright (C), 2022-2030, Anker -> Appliances(Suzhou)
**/
#ifndef _BINARY_SWITCH_H
#define _BINARY_SWITCH_H
/* Includes ------------------------------------------------------------------*/
#include "UserStdint.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
typedef enum
{
    BinarySwitchState_Unknow = 0,
    BinarySwitchState_Off,
    BinarySwitchState_On,
} BinarySwitch_State_t;

typedef struct 
{
    uint8_t Off    :1;
    uint8_t On     :1;
} BinarySwitch_Flag_t;


typedef struct 
{
	uint16_t Elapse;
    uint16_t Off_Tick;
    uint16_t On_Tick;
	
    BinarySwitch_State_t (*pGetNewState)(void);
    BinarySwitch_State_t State;
    BinarySwitch_Flag_t  Flag;
	
} BinarySwitch_t;
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
void BinarySwitch_Init(BinarySwitch_t *pBinarySwitch, 
						BinarySwitch_State_t (*pGetNewState)(void), 
						uint16_t Elapse);

void BinarySwitch_Task(BinarySwitch_t *pBinarySwitch);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 静态内联函数 ---------------------------------*/

////////////////////////////////////////////////////////////////////////////////

#endif
