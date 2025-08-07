/**
  @file    bsp_it.h
  @brief   This file contains all the function prototypes for the bsp_it.c file
  @author  Application-Suzhou Team
  @version 2022-10-09, V0.0.1
  Copyright (C), 2022-2030, DEM -> Appliances(Suzhou)
**/
#ifndef __BSP_IT_H__
#define __BSP_IT_H__

/* Includes ------------------------------------------------------------------*/
#include "bsp.h"


/* Func     ------------------------------------------------------------------*/
void HAL_USART0_IRQHandler_cb(void);
void HAL_USART1_IRQHandler_cb(void);

#endif 
