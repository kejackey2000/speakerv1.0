/**
@file    ButtonSwitch.h
@brief   This file provides code for Button Switch function
@author  Application-Suzhou Team
@version 2022-08-18, V1.0.0
Copyright (C), 2022-2030, Anker -> Appliances(Suzhou)
**/
#ifndef BUTTON_SWITCH_H
#define BUTTON_SWITCH_H
/* Includes ------------------------------------------------------------------*/
#include "UserStdint.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
typedef enum
{
    ButtonSwitch_State_Unknow,
    ButtonSwitch_State_Off,
    ButtonSwitch_State_On,
    ButtonSwitch_State_Long,
} ButtonSwitch_State_t;

typedef struct 
{
    uint8_t ShortOn     :1;
    uint8_t ShortOff    :1;
    uint8_t LongOn      :1;
    uint8_t LongOff     :1;
} ButtonSwitch_Flag_t;


typedef struct 
{
	uint16_t ElapseShort;
	uint16_t ElapseLong;
	uint16_t Off_Tick;
	uint16_t On_Tick;
	
	ButtonSwitch_State_t (*pGetNewState)(void);
	ButtonSwitch_State_t State;
	ButtonSwitch_Flag_t  Flag;
} ButtonSwitch_t;
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
void ButtonSwitch_Init(ButtonSwitch_t *pButtonSwitch, 
						ButtonSwitch_State_t (*pGetNewState)(void), 
                        uint16_t ElapseShort,
                        uint16_t ElapseLong);

void ButtonSwitch_Task(ButtonSwitch_t *pButtonSwitch);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 静态内联函数 ---------------------------------*/

////////////////////////////////////////////////////////////////////////////////

#endif
