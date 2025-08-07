/**
  @file    Comm_rx.h
  @brief   This file provides the Comm_rx code
  @author  Application-Suzhou Team
  @version 2022-08-18, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef __COMM_RX_H__
#define __COMM_RX_H__
/* Includes ------------------------------------------------------------------*/
#include "bsp.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/
#define COMM_RX_FRAME_DATA_BUF_SIZE		((uint8_t)(50))

////////////////////////////////////////////////////////////////////////////////



/*------------------------------ 结构体 定义 ---------------------------------*/
// 接收数据帧 状态
typedef enum
{
    CommRxState_Head,
    CommRxState_AddrTx,
    CommRxState_AddrRx,
    CommRxState_Cmd,
    CommRxState_DataLenH,
    CommRxState_DataLenL,
    CommRxState_Data,
    CommRxState_Crc8,
} Comm_Rx_State_t;

//// 接收数据域内容
typedef union
{
    struct
    {
		// [0]
		uint8_t BldcW_H;
		// [1]
		uint8_t BldcW_L;
		// [2]
		uint8_t BldcV_H;
		// [3]
		uint8_t BldcV_L;
		// [4]
		uint8_t BldcCurrent;
		// [5]
		uint8_t BldcRps_H;
		// [6]
		uint8_t BldcRps_L;
		// [7]
		uint8_t BldcTemp;
		// [8]
		uint8_t BldcError;
    }Rx_Data;
    uint8_t Buf[COMM_RX_FRAME_DATA_BUF_SIZE];
} Rx_Data_t;

// 接收数据帧 信息
typedef struct 
{
    uint8_t   AddrTx;
    uint8_t   AddrRx;
    uint8_t   Cmd;
    uint8_t   DataLenH;
    uint8_t   DataLenL;
    Rx_Data_t Data;
    uint8_t   Crc8;
	uint16_t  DataLen;
} Comm_Rx_Frame_t;

// 错误标志
typedef enum
{
    CommRxError_None = 0,
    CommRxError_Break,
} Comm_Rx_Error_t;

// 接收结构体
typedef struct
{	
	uint16_t Byte_Tick;			// 字节间隔计数器
	uint16_t Frame_Tick;		// 接受一帧计数器
	
    uint16_t Index;				// 数组下标索引
    Comm_Rx_State_t State;		// 帧接收状态
    Comm_Rx_Frame_t Frame;		// 帧接收信息
	Comm_Rx_Error_t Error;		// 错误状态
	
    uint8_t Crc8;				// 帧CRC校验值	
} Comm_Rx_t;
extern Comm_Rx_t Comm_Rx;
////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 公共函数声明 --------------------------------*/
extern bool Frame_RxOk_Flag;

void Comm_Rx_Init(void);
void Comm_Rx_Clear(void);
void Comm_Rx_Byte_Analyze(uint8_t RxByte);
void Comm_Rx_Frame_Check(void);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 提供外部API接口 ------------------------------*/
#define GET_COMMRX_Obj			(Comm_Rx)
////////////////////////////////////////////////////////////////////////////////
	

#endif


