/**
  @file    bsp_tim1.h
  @brief   This file contains all the function prototypes for the bsp_tim1.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_TIM1_H_
#define _BSP_TIM1_H_
/* Includes ------------------------------------------------------------------*/
#include "includes.h"
////////////////////////////////////////////////////////////////////////////////




/* define --------------------------------------------------------------------*/
// 打开LPTEN使能位，启动计数器
#define BSP_TIME1_SATRT()	{REG_LPTIM_LPTCTRL |= (1<<0);}
////////////////////////////////////////////////////////////////////////////////


/*---------------------------- 公共函数声明 ----------------------------------*/
void Bsp_Tim1_Init(void);
void Bsp_Tim1_Test(void);
////////////////////////////////////////////////////////////////////////////////


#endif
