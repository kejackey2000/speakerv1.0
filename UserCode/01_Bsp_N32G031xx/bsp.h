/**
  @file    bsp.h
  @brief   This file contains all the function prototypes for the bsp.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_H_
#define _BSP_H_
/* Includes ------------------------------------------------------------------*/
#include "bsp_gpio.h"
#include "bsp_adc.h"
#include "bsp_uart.h"
#include "bsp_mcu.h"
#include "bsp_wdg.h"
#include "bsp_tim.h"
#include "bsp_nvic.h"
#include "bsp_pwm.h"
////////////////////////////////////////////////////////////////////////////////

/* define --------------------------------------------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
void Bsp_Init(void);
void Bsp_Start(void);
void Bsp_Task(void);
////////////////////////////////////////////////////////////////////////////////

#endif
