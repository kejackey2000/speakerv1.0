/**
  @file    bsp_uart2_tx.c
  @brief   This file provides code for bsp_uart2_tx config
  @author  Application-Suzhou Team
  @version 2022-08-22, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_uart2_tx.h"
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
UART2_Tx_t UART2_Tx = {0};
/* Private function prototypes -----------------------------------------------*/


/**
* @brief  初始化串口 发送环形表缓冲区
* @param  None
* @return None
*/
void Bsp_Uart2_Tx_Init(void)
{
	ListRing_Init(&UART2_Tx.ListRing, UART2_Tx.Buf, UART2_TX_BUF_SIZE);
}


/**
* @brief  串口 打印数组
* @param  *pBuf : 需打印数据地址
* @param  Len   : 需打印数据长度
* @return None
*/
void Bsp_Uart2_PrintArray(const uint8_t *pBuf, uint32_t Len)
{
    ListRing_WriteArray(&UART2_Tx.ListRing, pBuf, Len);
	
    if (0 == UART2_Tx.Is_Transmitting)
    {
        // 在发送完成中断中清该标志
        UART2_Tx.Is_Transmitting = 1;		
		
		#if __UART2_DMA_EN & __UART2_DMA_TXEN
			volatile uint32_t DMA_Tx_Len;
		
			// 关闭 UART_DMA访问通道
			USART_EnableDMA(USART2, USART_DMAREQ_TX, DISABLE);
			// 关闭 DMAx通道
			DMA_EnableChannel(UART2_TX_DMA_CHANNEL, DISABLE);			
		
			//
			if (UART2_Tx.ListRing.Index_Out < UART2_Tx.ListRing.Index_In)
			{
				// 根据不同MCU平台需要是否 <-1>
				DMA_Tx_Len = UART2_Tx.ListRing.Index_In - UART2_Tx.ListRing.Index_Out;
				
				UART2_TX_DMA_CHANNEL->MADDR = (uint32_t)(UART2_Tx.ListRing.pBuf) + UART2_Tx.ListRing.Index_Out;
				UART2_TX_DMA_CHANNEL->TXNUM = DMA_Tx_Len;
				
				UART2_Tx.ListRing.Index_Out = UART2_Tx.ListRing.Index_In;
			}
			else
			{
				// 根据不同MCU平台需要是否 <-1>
				DMA_Tx_Len = UART2_TX_BUF_SIZE - UART2_Tx.ListRing.Index_Out;
				
				UART2_TX_DMA_CHANNEL->MADDR = (uint32_t)(UART2_Tx.ListRing.pBuf) + UART2_Tx.ListRing.Index_Out;
				UART2_TX_DMA_CHANNEL->TXNUM = DMA_Tx_Len;
				
				UART2_Tx.ListRing.Index_Out = 0;
			}

			// 开启 DMAx通道
			DMA_EnableChannel(UART2_TX_DMA_CHANNEL, ENABLE);
			// 开启 UART_DMA访问通道
			USART_EnableDMA(USART2, USART_DMAREQ_TX, ENABLE);
			
		#else
			// 发送一个字节
			Bsp_Uart2_Send_Byte(ListRing_Read(&UART2_Tx.ListRing));
			// 使能USART 发送缓存区空中断	
			USART_ConfigInt(USART2, USART_INT_TXDE, ENABLE);
		#endif	
		
    }
	
}


/**
* @brief  串口 打印字符串
* @param  *pBuf : 需打印数据地址
* @return None
*/
void Bsp_Uart2_PrintString(const char *pStr)
{
	Bsp_Uart2_PrintArray((uint8_t *)pStr, strlen((char *)pStr));
}

/**
* @brief  串口发送单字节： 1Byte
* @param  None
* @return None
*/
void Bsp_Uart2_Send_Byte(uint8_t Byte)
{	
	USART2->DAT = Byte;	
}

/**
* @brief  串口可变参数打印
* @param  *fmt : 数据地址
* @param  ...  : 可变参数
* @return None
*/
void Bsp_Uart2_Printf(const char *fmt, ...)
{
	char buf[256];
	va_list args;
	va_start(args, fmt);
	//int size = rt_vsnprintf(buf, sizeof(buf) - 1, fmt, args);
	int size = vsnprintf(buf, sizeof(buf) - 1, fmt, args);
	Bsp_Uart2_PrintArray((uint8_t *)buf, size);
	va_end(args);
}

/**
* @brief  串口发送中断： 1Byte
* @param  None
* @return None
*/
void Bsp_Uart2_Tx_Byte_Isr(void)
{
    if (UART2_Tx.ListRing.Index_Out != UART2_Tx.ListRing.Index_In)
	{
		Bsp_Uart2_Send_Byte(ListRing_Read(&UART2_Tx.ListRing));		
	}
	else
	{
		// 清除标志
		UART2_Tx.Is_Transmitting = 0;
		/* Disable the USARTy Transmit interrupt */
		USART_ConfigInt(USART2, USART_INT_TXDE, DISABLE);
	}
}





