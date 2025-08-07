/**
  @file    bsp_mcu.h
  @brief   This file contains all the function prototypes for the bsp_mcu.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_MCU_H_
#define _BSP_MCU_H_
/* Includes ------------------------------------------------------------------*/
#include "includes.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*---------------------------- 公共函数声明 ----------------------------------*/
extern void SystemClock_Config(void);
extern void Bsp_Systick_Config(void);
extern void delay_1us(volatile uint32_t nus);
extern void delay_1ms(volatile uint32_t value);
extern void timing_delay_decrement(void);
extern void HAL_IncTick(void);
////////////////////////////////////////////////////////////////////////////////

#endif
