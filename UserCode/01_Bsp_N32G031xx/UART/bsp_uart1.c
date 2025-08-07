/**
  @file    bsp_uart1.c
  @brief   This file provides code for uart1 config
  @author  Application-Suzhou Team
  @version 2022-08-22, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_uart1.h"
#include "bsp_uart.h"
/* Private define ------------------------------------------------------------*/
#define	UART1_ANALYZE_CB(byte)	(Deerma_Rx_Byte_Analyze(byte))
/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/
void Deerma_Rx_Byte_Analyze(uint8_t RxByte);




/**
* @brief  Bsp_Uart1_Init(void)
* @param  None
* @retval None
*/
void Bsp_Uart1_Init(void)
{		
	uint32_t temp;
	uint8_t MSbyte, LSbyte;
	
	/* config gpioa pin2 (Tx) */

	/* config gpioa pin3 (Rx) */

	/* 使能对应时钟 */
	PCLK0   |= (1<<1); 
	
	/* UART1配置 */
	PRESET0 |= (1<<1);			// UART1复位释放，正常工作
	EUARTEN |= (1<<1);			// 打开EUART1功能，P1.5作UART1_TX，P1.4作UART1_RX
	S1CON   |= 0x90;			// 选择mode B 8位通信,允许数据接收
	ES1      = 1;				// UART1中断使能 
	
	/* 设置波特率 */
	temp = (SystemCoreClock + (UART1_BAUD * 8UL)) / UART1_BAUD / 16UL;
	temp = 1024 - temp ;
	MSbyte = temp >> 8;
	LSbyte = temp;	
	S1RELH = MSbyte & 0x3;
	S1RELL = LSbyte;
	
	/* 清除中断标志 */
	S1CON &= ~(0x1<<1);			// 发送完成中断状态清除
	S1CON &= ~(0x1<<0);			// 接收完成中断状态清除
	
	// 配置发送与接收缓存区
	Bsp_Uart1_Tx_Init();
//	Bsp_Uart1_Rx_Init();

}


/**
* @brief  串口1中断
* @param  None
* @return None
*/
void UART1_IRQHandler(void) interrupt 2
{	
	uint8_t RxData;
	
	/* USART 接收中断 */
	if (READ_BIT(S1CON, RI1) != 0)
	{
		/* 清除 接收中断标志 */	
		CLEAR_BIT(S1CON, RI1);
		
		// 数据解析
		RxData = S1BUF;
		UART1_ANALYZE_CB(RxData);
	}
	
	/* USART 发送缓存区空中断 */
	if (READ_BIT(S1CON, TI1) != 0)
	{
		/* 清除 发送缓存区空中断标志 */
		CLEAR_BIT(S1CON, TI1);
		Bsp_Uart1_Tx_Byte_Isr();
	}
}


/**
* @brief  Bsp_Uart1_Task 
* @param  None
* @return None
*/
void Bsp_Uart1_Task(void)
{

}


#if UART1_PRINTF_EN
/**
* @brief  putchar 
* @param  None
* @return None
*/
char putchar(char c)
{
	Bsp_Uart1_PrintArray(&c,1); 
	return c;
}

#endif


