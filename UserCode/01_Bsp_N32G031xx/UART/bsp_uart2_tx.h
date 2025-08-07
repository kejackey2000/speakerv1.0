/**
  @file    bsp_uart2_tx.h
  @brief   This file contains all the function prototypes for the bsp_uart2_tx file
  @author  Application-Suzhou Team
  @version 2022-06-20, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_UART2_TX_H_
#define _BSP_UART2_TX_H_
/* Includes ----------------------------------------------------------------------*/
#include "bsp.h"
////////////////////////////////////////////////////////////////////////////////////



/*---------------------------- USART 发送参数配置 --------------------------------*/
#define UART2_TX_BUF_SIZE	((uint16_t)(50)) // 发送缓存区大小
////////////////////////////////////////////////////////////////////////////////////
// 结构体
typedef struct
{
	uint8_t Buf[UART2_TX_BUF_SIZE];
	ListRing_t ListRing;
	uint8_t Is_Transmitting;
} UART2_Tx_t;
extern UART2_Tx_t UART2_Tx;


/*------------------------------- 公共函数声明 -----------------------------------*/
void Bsp_Uart2_Tx_Init(void);
void Bsp_Uart2_PrintArray(const uint8_t *pBuf, uint32_t Len);
void Bsp_Uart2_PrintString(const char *pStr);
void Bsp_Uart2_Send_Byte(uint8_t Byte);
void Bsp_Uart2_Printf(const char *fmt, ...);
void Bsp_Uart2_Tx_Byte_Isr(void);
////////////////////////////////////////////////////////////////////////////////////


#endif
