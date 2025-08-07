/**
  @file    Bsp_uart2.h
  @brief   This file contains all the function prototypes for the Bsp_uart2.c file
  @author  Application-Suzhou Team
  @version 2022-06-20, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_UART2_H_
#define _BSP_UART2_H_
/* Includes ----------------------------------------------------------------------*/
#include "bsp_uart2_tx.h"
#include "bsp_uart2_rx.h"
////////////////////////////////////////////////////////////////////////////////////

/*------------------------------ USART 参数配置 ----------------------------------*/
#define UART2_DAT_Base             (USART2_BASE + 0x04)
////////////////////////////////////////////////////////////////////////////////////


/*------------------------------- 公共函数声明 -----------------------------------*/
void Bsp_Uart2_Init(void);
void Bsp_Uart2_Task(void);
////////////////////////////////////////////////////////////////////////////////////

#endif
