/**
  @file    Deerma_rx.h
  @brief   This file provides the Deerma_rx code
  @author  Application-Suzhou Team
  @version 2022-08-18, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef __DEERMA_RX_H__
#define __DEERMA_RX_H__
/* Includes ------------------------------------------------------------------*/
#include "bsp.h"
////////////////////////////////////////////////////////////////////////////////




/* define --------------------------------------------------------------------*/
#define DEERMA_RX_FRAME_DATA_BUF_SIZE		((uint8_t)(5))

////////////////////////////////////////////////////////////////////////////////


/*-------------------------------- 枚举体 定义 -------------------------------*/
// 接收数据帧 状态
typedef enum
{
    DeermaRxState_Head,
    DeermaRxState_AddrTx,
    DeermaRxState_AddrRx,
    DeermaRxState_Cmd,
    DeermaRxState_DataLenH,
    DeermaRxState_DataLenL,
    DeermaRxState_Data,
    DeermaRxState_Crc8,
} Deerma_Rx_State_t;

// 错误标志
typedef enum
{
    DeermaRxError_None = 0,
    DeermaRxError_Break,
} Deerma_Rx_Error_t;

// 接收管光敏感应状态
typedef enum
{
    LightState_None = 0,
    LightState_Error,
} Light_State_t;

////////////////////////////////////////////////////////////////////////////////


/*-------------------------------- 结构体 定义 -------------------------------*/
//// 接收数据域内容
typedef union
{
    struct
    {
		// [0]
		uint8_t Led_Ctrl;
    }Member;
    uint8_t Buf[DEERMA_RX_FRAME_DATA_BUF_SIZE];
} DirtyRx_Data_t;

// 接收数据帧 信息
typedef struct 
{
    uint8_t   AddrTx;
    uint8_t   AddrRx;
    uint8_t   Cmd;
    uint8_t   DataLenH;
    uint8_t   DataLenL;
    DirtyRx_Data_t Data;
    uint8_t   Crc8;
	uint16_t  DataLen;
} Deerma_Rx_Frame_t;

// 接收结构体
typedef struct
{	
	uint16_t Byte_Tick;			// 字节间隔计数器
	uint16_t Frame_Tick;		// 接受一帧计数器	
    uint16_t Index;				// 数组下标索引
	
    uint8_t Crc8;				// 帧CRC校验值
	
    Deerma_Rx_State_t State;    // 帧接收状态
    Deerma_Rx_Frame_t Frame;    // 帧接收信息
	Deerma_Rx_Error_t Error;    // 错误状态
} Deerma_Rx_t;
extern Deerma_Rx_t Deerma_Rx;
////////////////////////////////////////////////////////////////////////////////


/*------------------------------- 公共函数声明 -------------------------------*/
extern bool Frame_RxOk_Flag;
void Deerma_Rx_Init(void);
void Deerma_Rx_Clear(void);
void Deerma_Rx_Byte_Analyze(uint8_t RxByte);
void Deerma_Rx_Frame_Check(void);
////////////////////////////////////////////////////////////////////////////////

	
/*----------------------------- 提供外部API接口 ------------------------------*/
#define GET_DEERMARX_ERROR()		(Deerma_Rx.Error)
#define CLEAN_DEERMARX_ERROR()		{Deerma_Rx.Error = DeermaRxError_None;Deerma_Rx.Frame_Tick = 0;}

////////////////////////////////////////////////////////////////////////////////
#endif

