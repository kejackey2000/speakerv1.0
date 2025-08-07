/**
@file    Comm_rx.c
@brief   This file provides the Communication code
@author  Application-Suzhou Team
@version 2022-08-18, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "Comm_rx.h"
#include "Comm.h"
/* Private define    ---------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
Comm_Rx_t Comm_Rx;
bool Frame_RxOk_Flag;
/* Private function prototypes -----------------------------------------------*/
static void Comm_Rx_Frame_Analyze_Main(void);



/**
* @brief  Comm_Rx_Init
* @note   None
* @param  None
* @retval None
*/	
void Comm_Rx_Init(void)
{
	///// 初始化数据
	Comm_Rx.State = CommRxState_Head;
}

/**
* @brief  Comm_Rx_Clear
* @note   状态清除
* @param  None
* @retval None
*/
void Comm_Rx_Clear(void)
{
    Comm_Rx.State = CommRxState_Head;
}

/**
* @brief  Comm_Rx_Byte_Analyze
* @note   字节解析
* @param  None
* @retval None
*/
void Comm_Rx_Byte_Analyze(uint8_t RxByte)
{
	Comm_Rx.Byte_Tick = 0;
	
	// 字节解析
    switch (Comm_Rx.State)
    {
        case CommRxState_Head:
            if (RxByte != COMM_UART_HEAD)
            {
                Comm_Rx_Clear();
            }
            else
            {
                Comm_Rx.State = CommRxState_AddrTx;
            }
            break;

        case CommRxState_AddrTx:
            Comm_Rx.Frame.AddrTx = RxByte;
            Comm_Rx.State = CommRxState_AddrRx;
            break;

        case CommRxState_AddrRx:
            Comm_Rx.Frame.AddrRx = RxByte;
            Comm_Rx.State = CommRxState_Cmd;
            break;

        case CommRxState_Cmd:
            Comm_Rx.Frame.Cmd = RxByte;
            Comm_Rx.State = CommRxState_DataLenH;
            break;


        case CommRxState_DataLenH:
            Comm_Rx.Frame.DataLenH = RxByte;
            Comm_Rx.Frame.DataLen  = RxByte * 0x100;
            Comm_Rx.State = CommRxState_DataLenL;
            break;

        case CommRxState_DataLenL:
            Comm_Rx.Frame.DataLenL = RxByte;
            Comm_Rx.Frame.DataLen += RxByte; 
            if (Comm_Rx.Frame.DataLen == 0)	                               
            {// 长度0
                Comm_Rx.State = CommRxState_Crc8;
            }
            else if (Comm_Rx.Frame.DataLen <= COMM_RX_FRAME_DATA_BUF_SIZE)  
            {// 长度合适
                Comm_Rx.Index = 0;
                Comm_Rx.State = CommRxState_Data;
            }
            else                                                           
            {// 长度过大
                Comm_Rx_Clear();
            }
            break;

        case CommRxState_Data:
            Comm_Rx.Frame.Data.Buf[Comm_Rx.Index++] = RxByte;
            if (Comm_Rx.Index == Comm_Rx.Frame.DataLen)
            {
                Comm_Rx.State = CommRxState_Crc8;
            }
            break;

        case CommRxState_Crc8:
            Comm_Rx.Frame.Crc8 = RxByte;
            Comm_Rx_Clear();
			Frame_RxOk_Flag = true;	
            break;

        default:
            break;
    }
}

/**
* @brief  Comm_Rx_Frame_Check
* @note   帧检查
* @param  None
* @retval None
*/
void Comm_Rx_Frame_Check(void)
{
    //////// 验证 CRC8
	Comm_Rx.Crc8 = CRC8_Calc(&Comm_Rx.Frame.AddrTx, (Comm_Rx.Frame.DataLen + 5));
    if (Comm_Rx.Frame.Crc8 != Comm_Rx.Crc8)
	{
		#if __COMMCRC
        if (Comm_Rx.Frame.Crc8 != 0x00)
		#endif
		{
			return;
		}
    }


    //////// 验证地址 IR
    if ((Comm_Rx.Frame.AddrTx == UART_ADDR_MAIN) && (Comm_Rx.Frame.AddrRx == UART_ADDR_IR))
    {
		Comm_Rx_Frame_Analyze_Main();
	}
    else
    {
        return;
    }

}

/**
* @brief  Comm_Rx_Frame_Analyze_Main
* @note   帧解析
* @param  None
* @retval None
*/
static void Comm_Rx_Frame_Analyze_Main(void)
{
	// 清除通讯异常信息
	Comm_Rx.Frame_Tick = 0;
	Comm_Rx.Error = CommRxError_None;

    //////// 获取数据
    switch (Comm_Rx.Frame.Cmd)
    {
		// 请求版本
        case CommCmd_Versions:  
			
			// 应答
//			Comm_PrintFrame_Info();			
            break;
		
		// 请求数据
        case CommCmd_Data:  
			
			// 应答
			Comm_PrintFrame_Reply();			
            break;
		
        default:
            break;
    }
}







