/**
  @file    bsp_uart2_rx.c
  @brief   This file provides code for bsp_uart2_rx config
  @author  Application-Suzhou Team
  @version 2022-08-22, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_uart2_rx.h"
#include "bsp_uart.h"
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
#if __UART2_DMA_EN & __UART2_DMA_RXEN
Q_DEFINE_THIS_MODULE("bsp_uart2_rx");
#endif
UART2_Rx_t UART2_Rx = {.Analyze_CB = NULL};
/* Private function prototypes -----------------------------------------------*/


/**
* @brief  初始化串口 接收环形表缓冲区
* @param  None
* @return None
*/
void Bsp_Uart2_Rx_Init(void)
{
#if __UART2_DMA_EN & __UART2_DMA_RXEN
	ListRing_Init(&UART2_Rx.ListRing, UART2_Rx.Buf, UART2_RX_BUF_SIZE);
#endif
}


#if __UART2_DMA_EN & __UART2_DMA_RXEN
/**
* @brief  串口 接收任务
* @param  None
* @return None
*/
void Bsp_Uart2_Rx_Task(void)
{
	uint8_t RxByte;
	// 判断环形表是否为空 0不空
	while (0 == ListRing_IsEmpty(&(UART2_Rx.ListRing)))
	{
		// 读取一个字节uint8_t
		 RxByte = ListRing_Read(&(UART2_Rx.ListRing));
		// 数据解析
		if(UART2_Rx.Analyze_CB != NULL)
		{
			UART2_Rx.Analyze_CB(RxByte);
		}	
		else
		{
			Q_ERROR();
		}
	}
}
#endif

