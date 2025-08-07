/**
  @file    bsp_tim2.h
  @brief   This file contains all the function prototypes for the bsp_tim2.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_TIM2_H_
#define _BSP_TIM2_H_
/* Includes ------------------------------------------------------------------*/
#include "includes.h"
////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
// 接收结构体
typedef struct
{	
	uint16_t Cnt_num;
	uint16_t Full_num;
} Bsp_Tim2_t;
extern Bsp_Tim2_t Bsp_Tim2;
////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 公共函数声明 --------------------------------*/
void Bsp_Tim2_Init(void);
void Bsp_Tim2_Start(void);
void Bsp_Tim2_Stop(void);
void Bsp_Tim2_Test(void);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 提供外部API接口 ------------------------------*/
#define BSP_TIM2_GET_CNT()			(Bsp_Tim2.Cnt_num)
#define BSP_TIM2_GET_FULL()			(Bsp_Tim2.Full_num)
#define BSP_TIM2_CLEAR_FULL()		(Bsp_Tim2.Full_num = 0)
////////////////////////////////////////////////////////////////////////////////

#endif
