/**
  @file    bsp_uart2_rx.h
  @brief   This file contains all the function prototypes for the bsp_uart2_rx.c file
  @author  Application-Suzhou Team
  @version 2022-06-20, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_UART2_RX_H_
#define _BSP_UART2_RX_H_
/* Includes ----------------------------------------------------------------------*/
#include "bsp.h"
////////////////////////////////////////////////////////////////////////////////////



/*---------------------------- USART 接收参数配置 --------------------------------*/
#define UART2_RX_BUF_SIZE	((uint16_t)(50)) // 接收缓存区大小
////////////////////////////////////////////////////////////////////////////////////
// 结构体
typedef struct
{	
#if __UART2_DMA_EN & __UART2_DMA_RXEN
	uint8_t Buf[UART2_RX_BUF_SIZE];
	ListRing_t ListRing;
#endif
	
	void (*Analyze_CB)(uint8_t);
	
} UART2_Rx_t;
extern UART2_Rx_t UART2_Rx;


/*------------------------------- 公共函数声明 -----------------------------------*/
void Bsp_Uart2_Rx_Init(void);
void Bsp_Uart2_Rx_Task(void);
////////////////////////////////////////////////////////////////////////////////////


#endif
