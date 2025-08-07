/**
@file    ButtonSwitchTwo.h
@brief   This file provides code for Button Switch function
@author  Application-Suzhou Team
@version 2022-08-18, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef BUTTON_SWITCH_TWO_H
#define BUTTON_SWITCH_TWO_H

#include <stdint.h>


typedef enum
{
    ButtonSwitchTwo_State_Unknow,
    ButtonSwitchTwo_State_Off,
    ButtonSwitchTwo_State_On,
    ButtonSwitchTwo_State_Long,
    ButtonSwitchTwo_State_Wait,
} ButtonSwitchTwo_State_t;

typedef struct 
{
    uint8_t ShortOn     :1;
    uint8_t ShortOff    :1;
    uint8_t LongOn      :1;
    uint8_t LongOff     :1;
    uint8_t Two         :1;
} ButtonSwitchTwo_Flag_t;


typedef struct 
{
	uint32_t ElapseShort;
	uint32_t ElapseLong;
	uint32_t ElapseTwo;
	uint32_t Off_Tick;
	uint32_t On_Tick;
	ButtonSwitchTwo_State_t (*pGetNewState)(void);
	
	uint8_t  ShortOnNum;
	ButtonSwitchTwo_State_t State;
	ButtonSwitchTwo_Flag_t Flag;
} ButtonSwitchTwo_t;


void ButtonSwitchTwo_Init(ButtonSwitchTwo_t *pButtonSwitchTwo, 
                        ButtonSwitchTwo_State_t (*pGetNewState)(void), 
                        uint32_t ElapseShort,
                        uint32_t ElapseLong,
                        uint32_t ElapseTwo);

void ButtonSwitchTwo_Task(ButtonSwitchTwo_t *pButtonSwitchTwo);



#endif
