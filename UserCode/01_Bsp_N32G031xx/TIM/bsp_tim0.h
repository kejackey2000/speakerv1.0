/**
  @file    bsp_tim0.h
  @brief   This file contains all the function prototypes for the bsp_tim0.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_TIM0_H_
#define _BSP_TIM0_H_
/* Includes ------------------------------------------------------------------*/
#include "includes.h"
////////////////////////////////////////////////////////////////////////////////




/* define --------------------------------------------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
typedef struct
{	
	uint16_t Period;
} Bsp_Tim0_t;
extern Bsp_Tim0_t Bsp_Tim0;
////////////////////////////////////////////////////////////////////////////////


/*---------------------------- 公共函数声明 ----------------------------------*/
void Bsp_Tim0_Init(void);
void Bsp_Tim0_Percent_Set(uint8_t percent);
void Bsp_Tim0_Test(void);
////////////////////////////////////////////////////////////////////////////////


#endif
