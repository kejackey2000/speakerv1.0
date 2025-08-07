/**
	@file    Drv_led.h
	@brief   This file contains all the function prototypes for the Drv_led.c file
	@author  Application-Suzhou Team
	@version 2022-06-17, V1.0.0
	Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef __DRV_PWM_H__
#define __DRV_PWM_H__
/* Includes ------------------------------------------------------------------*/
#include "bsp.h"

/* define --------------------------------------------------------------------*/
#define FLASH_TIME (10) // 闪烁最大次数
#define FLASH_TIME_MAX (FLASH_TIME * 2)


/* led Mode */
typedef enum
{
	LED_OFF = 0,
	LED_ON,
	LED_FLASH_SLOW,
	LED_FLASH_MIDDLE,
	LED_FLASH_FAST,
	LED_Breathe,
} Led_Mode;

typedef struct
{
	uint16_t Flash_Tick;
	uint16_t LED_Duty;
	Led_Mode LED_Mode;
    uint8_t  Is_On : 1;
	uint8_t  Flash_Cnt; // 闪烁计时器
} Led_Ctrl_t;

/*----------------------------- 公共函数声明 ---------------------------------*/
void Led_Init(void);
void Led_AllOff(void);
void Led_Mode_Set(Led_Mode mode);
void Led_Task(void);

/*----------------------------- 静态内联函数 ---------------------------------*/

#endif
