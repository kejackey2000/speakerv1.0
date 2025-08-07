/**
  @file    bsp_uart1_rx.h
  @brief   This file contains all the function prototypes for the bsp_uart1_rx.c file
  @author  Application-Suzhou Team
  @version 2022-06-20, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_UART1_RX_H_
#define _BSP_UART1_RX_H_
/* Includes ----------------------------------------------------------------------*/
#include "includes.h"
////////////////////////////////////////////////////////////////////////////////////



/*---------------------------- USART 接收参数配置 --------------------------------*/
#define UART1_RX_BUF_SIZE	((uint16_t)(50)) // 接收缓存区大小
////////////////////////////////////////////////////////////////////////////////////
// 结构体
typedef struct
{	
	uint8_t Buf[UART1_RX_BUF_SIZE];
	ListRing_t ListRing;

} UART1_Rx_t;
extern UART1_Rx_t UART1_Rx;


/*------------------------------- 公共函数声明 -----------------------------------*/
void Bsp_Uart1_Rx_Init(void);
void Bsp_Uart1_Rx_Task(void);
////////////////////////////////////////////////////////////////////////////////////


#endif
