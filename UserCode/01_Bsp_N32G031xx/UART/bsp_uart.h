/**
  @file    bsp_uart.h
  @brief   This file contains all the function prototypes for the bsp_uart.c file
  @author  Application-Suzhou Team
  @version 2022-08-22, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _UART_H
#define _UART_H
/* Includes ------------------------------------------------------------------*/
#include "bsp_uart1.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*--------------------------- 串口 设备地址配置 ------------------------------*/
#define UART_ADDR_BMS       (0x01)
#define UART_ADDR_MAIN		(0x02)
#define UART_ADDR_INHALE	(0x03)
#define UART_ADDR_PC        (0x04)
#define UART_ADDR_SCREEN    (0x05)
#define UART_ADDR_SLAVE  	(0x06)
#define UART_ADDR_DUST  	(0x07)
#define UART_ADDR_NULL  	(0x08)
#define UART_ADDR_BASE  	(0x09)
#define UART_ADDR_RGB	  	(0x10)
#define UART_ADDR_DIRTY	  	(0x11)
////////////////////////////////////////////////////////////////////////////////


/*----------------------- UART 波特率与重定向配置 ---------------------------*/
#define UART0_BAUD			(9600)
#define UART1_BAUD			(9600)
#define UART2_BAUD			(9600)
#define UART3_BAUD			(9600)
#define UART4_BAUD			(9600)

#define UART0_PRINTF_EN 0   // printf 重定向
#define UART1_PRINTF_EN 1   // printf 重定向
#define UART2_PRINTF_EN 0   // printf 重定向
#define UART3_PRINTF_EN 0   // printf 重定向
#define UART4_PRINTF_EN 0   // printf 重定向
////////////////////////////////////////////////////////////////////////////////


/*---------------------------- 公共函数声明 ----------------------------------*/
void BLDC_PrintArray(const uint8_t *pBuf, uint32_t Len);
void Dirty_PrintArray(const uint8_t *pBuf, uint32_t Len);

void Uart0_Byte_Analyze_SetCB(void (*Analyze_CB)(uint8_t));
void Uart1_Byte_Analyze_SetCB(void (*Analyze_CB)(uint8_t));
void Uart2_Byte_Analyze_SetCB(void (*Analyze_CB)(uint8_t));
void Uart3_Byte_Analyze_SetCB(void (*Analyze_CB)(uint8_t));
void Uart4_Byte_Analyze_SetCB(void (*Analyze_CB)(uint8_t));
	
////////////////////////////////////////////////////////////////////////////////

#endif
