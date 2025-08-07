/**
@file    Deerma_tx.c
@brief   This file provides the Deermaunication code
@author  Application-Suzhou Team
@version 2022-08-18, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "Deerma_tx.h"

#include "Deerma.h"
#include "drv_IRReceive.h"
/* Private define    ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
Deerma_Tx_t Deerma_Tx = {0};
/* Private function prototypes -----------------------------------------------*/




/**
* @brief  Deerma_Tx_Init
* @note   None
* @param  None
* @retval None
*/	
void Deerma_Tx_Init(void)
{
	///// 初始化数据
}


/**
* @brief  Deerma_PrintFrame
* @note   帧数据发送
* @param  None
* @retval None
*/
void Deerma_PrintFrame(void)
{
	uint8_t i;
	//////// 准备要发送的数据
	
    ///// 帧头
    Deerma_Tx.Frame.Member.Head   = DEERMA_UART_HEAD;

    ///// 地址
    Deerma_Tx.Frame.Member.AddrTx = UART_ADDR_DIRTY;
    Deerma_Tx.Frame.Member.AddrRx = UART_ADDR_BMS;

    ///// 指令
    Deerma_Tx.Frame.Member.Cmd    = DeermaCmd_Ctrl;

    ///// 数据域长度 *去掉信息部和CRC
    Deerma_Tx.Frame.Member.DataLen_H = DEERMA_TX_DATA_SIZE >> 8;
    Deerma_Tx.Frame.Member.DataLen_L = DEERMA_TX_DATA_SIZE & 0xFF;
	
	/*---------------------- 数据域 start -------------------*/
	// 更新数据
	Deerma_Tx.Frame.Member.Data.Member.Dirty_Value_H = GET_DIRTYNUM_200ms() >> 8;
	Deerma_Tx.Frame.Member.Data.Member.Dirty_Value_L = GET_DIRTYNUM_200ms() & 0xFF;
	Deerma_Tx.Frame.Member.Data.Member.Adc_Value_H   = BSP_RW_ADCCHANNELVALUE(ADC_CH_IRCOMP_CHANNEL) >> 8;
	Deerma_Tx.Frame.Member.Data.Member.Adc_Value_L   = BSP_RW_ADCCHANNELVALUE(ADC_CH_IRCOMP_CHANNEL) & 0xFF;
	Deerma_Tx.Frame.Member.Data.Member.Light_State   = GET_LIGHTSTATE();

	/*---------------------- 数据域 end --------------------*/
	
	///// 去掉帧头 CRC校验
	Deerma_Tx.Frame.Member.Crc = 0;
	for (i = 1; i < DEERMA_TX_FRAME_SUM_SIZE - 1; i++)
	{	
		Deerma_Tx.Frame.Member.Crc += Deerma_Tx.Frame.Buf[i];
	}
	
    ///// 发送数据
	Dirty_PrintArray(Deerma_Tx.Frame.Buf, DEERMA_TX_FRAME_SUM_SIZE);

}


/**
* @brief  Deerma_Task
* @note   None
* @param  None
* @retval None
*/
void Deerma_Tx_Task(void)
{
	

}
