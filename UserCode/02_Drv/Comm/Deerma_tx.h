/**
  @file    Deerma_tx.h
  @brief   This file provides the Deerma_tx.c code
  @author  Application-Suzhou Team
  @version 2022-08-18, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef __DEERMA_TX_H__
#define __DEERMA_TX_H__
/* Includes ------------------------------------------------------------------*/
#include "bsp.h"
////////////////////////////////////////////////////////////////////////////////




/* define --------------------------------------------------------------------*/
#define DEERMA_TX_FRAME_SIZE		((uint16_t)(7))

#define DEERMA_TX_DATA_SIZE			((uint16_t)(5))
#define DEERMA_TX_FRAME_SUM_SIZE	((uint16_t)(DEERMA_TX_FRAME_SIZE + DEERMA_TX_DATA_SIZE))

////////////////////////////////////////////////////////////////////////////////


/*-------------------------------- 枚举体 定义 -------------------------------*/
// 数据域内容
typedef union
{
    struct
    {
		// [0]
		uint8_t Dirty_Value_H;
		// [1]
		uint8_t Dirty_Value_L;
		// [2]
		uint8_t Adc_Value_H;
		// [3]
		uint8_t Adc_Value_L;
		// [4]
		uint8_t Light_State;
    }Member;
    uint8_t Buf[DEERMA_TX_DATA_SIZE];
} DirtyTx_Data_t;
////////////////////////////////////////////////////////////////////////////////


/*-------------------------------- 结构体 定义 -------------------------------*/
// 发送帧结构体
typedef union
{
    struct
    {
		// [0]
		uint8_t   Head;
		// [1]
		uint8_t   AddrTx;
		// [2]
		uint8_t   AddrRx;
		// [3]
		uint8_t   Cmd;
		// [4]
		uint8_t   DataLen_H;
		// [5]
		uint8_t   DataLen_L;
		// [n]
		DirtyTx_Data_t Data;
		// [n+1]
		uint8_t   Crc;
	}Member;
	uint8_t Buf[DEERMA_TX_FRAME_SUM_SIZE];
} Deerma_Tx_Frame_t;   

// 结构体
typedef struct 
{
    Deerma_Tx_Frame_t Frame;
} Deerma_Tx_t;
////////////////////////////////////////////////////////////////////////////////


/*------------------------------- 公共函数声明 -------------------------------*/
void Deerma_Tx_Init(void);
void Deerma_PrintFrame(void);
////////////////////////////////////////////////////////////////////////////////

	
/*------------------------------- 静态内联函数 -------------------------------*/
#define API_SET_LED_ON()		(Deerma_Tx.Frame.Data.Tx_Data.Led_Ctrl = 1)
#define API_SET_LED_OFF()		(Deerma_Tx.Frame.Data.Tx_Data.Led_Ctrl = 0)

////////////////////////////////////////////////////////////////////////////////
#endif

