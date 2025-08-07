/**
  @file    bsp_uart.c
  @brief   This file provides code for uart config
  @author  Application-Suzhou Team
  @version 2022-08-22, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_uart.h"
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/




/**
* @brief  BLDC_PrintArray 打印数组
* @param  *pBuf : 要打印数组的地址
* @param  Len   : 要打印数组的长度
* @return None
*/
void BLDC_PrintArray(const uint8_t *pBuf, uint32_t Len)
{
    Bsp_Uart1_PrintArray(pBuf, Len);
}

/**
* @brief  Comm接口 打印数组
* @param  *pBuf : 要打印数组的地址
* @param  Len   : 要打印数组的长度
* @return None
*/
void Dirty_PrintArray(const uint8_t *pBuf, uint32_t Len)
{
    Bsp_Uart1_PrintArray(pBuf, Len);
}


/**
* @brief  串口字节解析回调函数设置
* @param  Analyze_CB : 函数地址
* @return None
*/
void Uart1_Byte_Analyze_SetCB(void (*Analyze_CB)(uint8_t))
{
	//解析字节数据
//	UART1_Rx.Analyze_CB = Analyze_CB;
}

