/**
  @file    Drv_led.h
  @brief   This file contains all the function prototypes for the Drv_led.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef __LED_H__
#define __LED_H__
/* Includes ------------------------------------------------------------------*/
#include "bsp.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
/* led name */
typedef enum
{
	LED_1 = 0,
	LED_2,
	LED_3,
	LED_4,
	LED_5,
	LED_ERROR,
	LED_NUM_MAX
} Led_Name;

/* led Mode */
typedef enum
{
	LED_OFF = 0,
	LED_ON,
	LED_FLASH_SLOW,
	LED_FLASH_MIDDLE,
	LED_FLASH_FAST,
} Led_Mode;

typedef struct 
{
	uint32_t Flash_Tick;
	
    Led_Mode LED1_Mode;
    Led_Mode LED2_Mode;
    Led_Mode LED3_Mode;
    Led_Mode LED4_Mode;
    Led_Mode LED5_Mode;
    Led_Mode Error_Mode;

} Led_Ctrl_t;
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
void Led_Init(void);
void Led_AllOff(void);
Led_Mode Led_Mode_Get(Led_Name name);
void Led_Mode_Set(Led_Name name, Led_Mode mode);
void Led_Task(void);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 静态内联函数 ---------------------------------*/

////////////////////////////////////////////////////////////////////////////////

#endif

