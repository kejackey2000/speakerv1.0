/**
@file    Comm_tx.c
@brief   This file provides the Communication code
@author  Application-Suzhou Team
@version 2022-08-18, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "Comm_tx.h"
#include "Comm.h"

#include "drv_IRReceive.h"
/* Private define    ---------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
Comm_Tx_t Comm_Tx = {0};
/* Private function prototypes -----------------------------------------------*/




/**
* @brief  Comm_Tx_Init
* @note   None
* @param  None
* @retval None
*/	
void Comm_Tx_Init(void)
{
	///// 初始化数据
}


/**
* @brief  Comm_FirmwareInfo
* @note   固件信息
* @param  None
* @retval None
*/
#if 0
static uint16_t Comm_FirmwareInfo(Comm_Tx_Frame_t *pComm_Tx)
{	
	uint16_t Data_Len = COMM_TX_INFO_SIZE;
	uint8_t i;

    ///// 数据域长度 *去掉信息部和CRC
    pComm_Tx->Comm_Tx_Frame.DataLen_H = Data_Len >> 8;
    pComm_Tx->Comm_Tx_Frame.DataLen_L = Data_Len & 0xFF;

	// Firmware_PROJECT_NAME
	for(i = 0; i < FLASH_INFO_DATA_SIZE; i++)
	{
		pComm_Tx->Comm_Tx_Frame.Data.FirmwareInfo.Firmware_PROJECT_NAME[i] = Flash_PROJECT_NAME[i];
	}
	// Firmware_MCU_NAME
	for(i = 0; i < FLASH_INFO_DATA_SIZE; i++)
	{
		pComm_Tx->Comm_Tx_Frame.Data.FirmwareInfo.Firmware_MCU_NAME[i] = Flash_MCU_NAME[i];
	}
	// Firmware_PCB_VERSION
	for(i = 0; i < FLASH_INFO_DATA_SIZE; i++)
	{
		pComm_Tx->Comm_Tx_Frame.Data.FirmwareInfo.Firmware_PCB_VERSION[i] = Flash_PCB_VERSION[i];
	}
	// Firmware_FIRMWARE_VERSION
	for(i = 0; i < FLASH_INFO_DATA_SIZE; i++)
	{
		pComm_Tx->Comm_Tx_Frame.Data.FirmwareInfo.Firmware_FIRMWARE_VERSION[i] = Flash_FIRMWARE_VERSION[i];
	}
	// Firmware_FIRMWARE_BUILD_DATE
	for(i = 0; i < FLASH_INFO_DATA_SIZE; i++)
	{
		pComm_Tx->Comm_Tx_Frame.Data.FirmwareInfo.Firmware_FIRMWARE_BUILD_DATE[i] = Flash_FIRMWARE_BUILD_DATE[i];
	}
		
	return Data_Len;
}
#endif


/**
* @brief  Comm_PrintFrame_Data
* @note   数据发送
* @param  None
* @retval None
*/
void Comm_PrintFrame_Data(void)
{
	uint16_t Temp_checksum = 0;
	uint16_t i = 0;
	//////// 准备要发送的数据
	
    ///// 帧头
    Comm_Tx.Frame.Comm_Tx_Frame.Head0     = 0x42;
    Comm_Tx.Frame.Comm_Tx_Frame.Head1     = 0x4D;

    ///// 地址
    Comm_Tx.Frame.Comm_Tx_Frame.DataLen_H = 0x00;
    Comm_Tx.Frame.Comm_Tx_Frame.DataLen_L = 0x1C;
	
	/*---------------------- 数据域 start -------------------*/
#if 1
	// 更新数据
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.DirtySize_H   = GET_DIRTYNUM_200ms() >> 8;
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.DirtySize_L   = GET_DIRTYNUM_200ms() & 0xFF;
																    
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.AdComp_H      = BSP_RW_ADCCHANNELVALUE(ADC_CH_IRCOMP_CHANNEL) >> 8;
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.AdComp_L      = BSP_RW_ADCCHANNELVALUE(ADC_CH_IRCOMP_CHANNEL) & 0xFF;
	
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.Light_State_H = 0x00;
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.Light_State_L = GET_LIGHTSTATE();
#endif
	/*---------------------- 数据域 end --------------------*/
	
	///// 计算数据sum值
	for (i = 0; i < 30; i++)
	{
		Temp_checksum += Comm_Tx.Frame.Buf[i];
	}
	Comm_Tx.Frame.Comm_Tx_Frame.Sum_H = Temp_checksum >> 8;
	Comm_Tx.Frame.Comm_Tx_Frame.Sum_L = Temp_checksum & 0xFF;
	
    ///// 发送数据
	Comm_PrintArray(Comm_Tx.Frame.Buf, COMM_TX_FRAME_SUM_SIZE);
}


/**
* @brief  Comm_PrintFrame_Reply
* @note   帧数据发送
* @param  None
* @retval None
*/
void Comm_PrintFrame_Reply(void)
{
	uint16_t Temp_checksum = 0;
	uint16_t i = 0;
	//////// 准备要发送的数据
	
    ///// 帧头
    Comm_Tx.Frame.Comm_Tx_Frame.Head0     = 0x42;
    Comm_Tx.Frame.Comm_Tx_Frame.Head1     = 0x4D;

    ///// 地址
    Comm_Tx.Frame.Comm_Tx_Frame.DataLen_H = 0x00;
    Comm_Tx.Frame.Comm_Tx_Frame.DataLen_L = 0x1C;
	
	/*---------------------- 数据域 start -------------------*/
#if 1
	// 更新数据
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.DirtySize_H   = GET_DIRTYNUM_200ms() >> 8;
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.DirtySize_L   = GET_DIRTYNUM_200ms() & 0xFF;
																    
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.AdComp_H      = BSP_RW_ADCCHANNELVALUE(ADC_CH_IRCOMP_CHANNEL) >> 8;
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.AdComp_L      = BSP_RW_ADCCHANNELVALUE(ADC_CH_IRCOMP_CHANNEL) & 0xFF;
	
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.Light_State_H = 0x00;
	Comm_Tx.Frame.Comm_Tx_Frame.Data.Tx_Data.Light_State_L = GET_LIGHTSTATE();
#endif
	/*---------------------- 数据域 end --------------------*/
	
	///// 计算数据sum值
	for (i = 0; i < 30; i++)
	{
		Temp_checksum += Comm_Tx.Frame.Buf[i];
	}
	Comm_Tx.Frame.Comm_Tx_Frame.Sum_H = Temp_checksum >> 8;
	Comm_Tx.Frame.Comm_Tx_Frame.Sum_L = Temp_checksum & 0xFF;
	
    ///// 发送数据
	Comm_PrintArray(Comm_Tx.Frame.Buf, COMM_TX_FRAME_SUM_SIZE);
}


#if 0
/**
* @brief  Comm_PrintFrame_Info
* @note   发送固件信息
* @param  None
* @retval None
*/
void Comm_PrintFrame_Info(void)
{		
	uint16_t index = 0;
	//////// 准备要发送的数据
	
    ///// 帧头
    Comm_Tx.Frame.Comm_Tx_Frame.Head   = COMM_UART_HEAD;

    ///// 地址
    Comm_Tx.Frame.Comm_Tx_Frame.AddrTx = Comm_Rx.Frame.AddrRx;
    Comm_Tx.Frame.Comm_Tx_Frame.AddrRx = Comm_Rx.Frame.AddrTx;

    ///// 指令
    Comm_Tx.Frame.Comm_Tx_Frame.Cmd    = Comm_Rx.Frame.Cmd;

    ///// 数据域长度 *去掉信息部和CRC	
	///// 数据域
//	index = Comm_FirmwareInfo(&Comm_Tx.Frame);
		
	///// 去掉帧头 CRC校验
	Comm_Tx.Frame.Comm_Tx_Frame.Crc = CRC8_Calc(&(Comm_Tx.Frame.Buf[1]), COMM_TX_FRAME_SIZE-2 + index);
	
    ///// 发送数据
	Comm_PrintArray(Comm_Tx.Frame.Buf, COMM_TX_FRAME_SIZE + index);
}
#endif


/**
* @brief  Comm_Task
* @note   None
* @param  None
* @retval None
*/
void Comm_Tx_Task(void)
{
	

}
