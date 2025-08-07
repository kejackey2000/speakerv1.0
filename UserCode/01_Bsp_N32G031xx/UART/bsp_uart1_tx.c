/**
  @file    bsp_uart1_tx.c
  @brief   This file provides code for bsp_uart1_tx config
  @author  Application-Suzhou Team
  @version 2022-08-22, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_uart1_tx.h"
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
UART1_Tx_t UART1_Tx = {0};
bool Is_Transmitting;
/* Private function prototypes -----------------------------------------------*/


/**
* @brief  初始化串口 发送环形表缓冲区
* @param  None
* @return None
*/
void Bsp_Uart1_Tx_Init(void)
{
	ListRing_Init(&UART1_Tx.ListRing, UART1_Tx.Buf, UART1_TX_BUF_SIZE);
}


/**
* @brief  串口 打印数组
* @param  *pBuf : 需打印数据地址
* @param  Len   : 需打印数据长度
* @return None
*/
void Bsp_Uart1_PrintArray(const uint8_t *pBuf, uint32_t Len)
{
    ListRing_WriteArray(&UART1_Tx.ListRing, pBuf, Len);
	
    if (false == Is_Transmitting)
    {
		// 在发送完成中断中清该标志
		Is_Transmitting = true;		

		// 发送一个字节
		S1BUF = ListRing_Read(&UART1_Tx.ListRing);
    }
	
}


/**
* @brief  串口 打印字符串
* @param  *pBuf : 需打印数据地址
* @return None
*/
void Bsp_Uart1_PrintString(const char *pStr)
{
	Bsp_Uart1_PrintArray((uint8_t *)pStr, strlen((char *)pStr));
}

/**
* @brief  串口发送单字节： 1Byte
* @param  None
* @return None
*/
void Bsp_Uart1_Send_Byte(uint8_t Byte)
{	
	S1BUF = Byte;	
}

/**
* @brief  串口可变参数打印
* @param  *fmt : 数据地址
* @param  ...  : 可变参数
* @return None
*/
void Bsp_Uart1_Printf(const char *fmt, ...)
{

}

/**
* @brief  串口发送中断： 1Byte
* @param  None
* @return None
*/
void Bsp_Uart1_Tx_Byte_Isr(void)
{
    if (UART1_Tx.ListRing.Index_Out != UART1_Tx.ListRing.Index_In)
	{
		S1BUF = ListRing_Read(&UART1_Tx.ListRing);	
	}
	else
	{
		// 清除标志
		Is_Transmitting = false;
	}
}





