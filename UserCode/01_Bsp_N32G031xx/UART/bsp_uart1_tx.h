/**
  @file    bsp_uart1_tx.h
  @brief   This file contains all the function prototypes for the bsp_uart1_tx file
  @author  Application-Suzhou Team
  @version 2022-06-20, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_UART1_TX_H_
#define _BSP_UART1_TX_H_
/* Includes ----------------------------------------------------------------------*/
#include "includes.h"
////////////////////////////////////////////////////////////////////////////////////



/*---------------------------- USART 发送参数配置 --------------------------------*/
#define UART1_TX_BUF_SIZE	((uint8_t)(100)) // 发送缓存区大小
////////////////////////////////////////////////////////////////////////////////////
// 结构体
typedef struct
{
	uint8_t Buf[UART1_TX_BUF_SIZE];
	ListRing_t ListRing;
} UART1_Tx_t;
extern UART1_Tx_t UART1_Tx;


/*------------------------------- 公共函数声明 -----------------------------------*/
void Bsp_Uart1_Tx_Init(void);
void Bsp_Uart1_PrintArray(const uint8_t *pBuf, uint32_t Len);
void Bsp_Uart1_PrintString(const char *pStr);
void Bsp_Uart1_Send_Byte(uint8_t Byte);
void Bsp_Uart1_Printf(const char *fmt, ...);
void Bsp_Uart1_Tx_Byte_Isr(void);
////////////////////////////////////////////////////////////////////////////////////


#endif
