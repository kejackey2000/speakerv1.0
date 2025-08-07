/**
  @file    Bsp_uart1.h
  @brief   This file contains all the function prototypes for the Bsp_uart1.c file
  @author  Application-Suzhou Team
  @version 2022-06-20, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_UART1_H_
#define _BSP_UART1_H_
/* Includes ----------------------------------------------------------------------*/
#include "bsp_uart1_tx.h"
#include "bsp_uart1_rx.h"
////////////////////////////////////////////////////////////////////////////////////

/*------------------------------ USART 参数配置 ----------------------------------*/

////////////////////////////////////////////////////////////////////////////////////


/*------------------------------- 公共函数声明 -----------------------------------*/
void Bsp_Uart1_Init(void);
void Bsp_Uart1_Task(void);
////////////////////////////////////////////////////////////////////////////////////

#endif
