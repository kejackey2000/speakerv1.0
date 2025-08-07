/**
  @file    Comm_tx.h
  @brief   This file provides the Comm_tx.c code
  @author  Application-Suzhou Team
  @version 2022-08-18, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef __COMM_TX_H__
#define __COMM_TX_H__
/* Includes ------------------------------------------------------------------*/
#include "bsp.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/
#define COMM_TX_FRAME_SIZE		((uint16_t)(6))

#define COMM_TX_DATA_SIZE		((uint16_t)(26))
#define COMM_TX_INFO_SIZE		((uint16_t)(5))
#define COMM_TX_FRAME_SUM_SIZE	((uint16_t)(COMM_TX_FRAME_SIZE + COMM_TX_DATA_SIZE))

////////////////////////////////////////////////////////////////////////////////



/*------------------------------ 结构体 定义 ---------------------------------*/
// 数据域内容
typedef union
{
    struct
    {
		// [0 ~ 1]
		uint8_t Reserve1[2];
		// [2 ~ 3]
		uint8_t DirtySize_H;
		uint8_t DirtySize_L;
		// [4 ~ 5]
		uint8_t AdComp_H;
		uint8_t AdComp_L;
		// [6 ~ 7]
		uint8_t Light_State_H;
		uint8_t Light_State_L;
		// [8 ~ 9]
		uint8_t Reserve9[2];
		// [10 ~ 11]
		uint8_t Reserve11[2];
		// [12 ~ 13]
		uint8_t Reserve13[2];
		// [14 ~ 15]
		uint8_t Reserve15[2];
		// [16 ~ 17]
		uint8_t Reserve17[2];
		// [18 ~ 19]
		uint8_t Reserve19[2];
		// [20 ~ 21]
		uint8_t Reserve21[2];
		// [22 ~ 23]
		uint8_t Reserve23[2];
		// [24 ~ 25]
		uint8_t Reserve25[2];
    } Tx_Data;
    uint8_t Buf[COMM_TX_DATA_SIZE];
} Tx_Data_t;

// 发送帧结构体
typedef union
{
    struct
    {
		// [0]
		uint8_t   Head0;
		// [1]
		uint8_t   Head1;
		// [2]
		uint8_t   DataLen_H;
		// [3]
		uint8_t   DataLen_L;
		// [n]
		Tx_Data_t Data;
		// [n+1]
		uint8_t   Sum_H;
		// [n+2]
		uint8_t   Sum_L;
	}Comm_Tx_Frame;
	uint8_t Buf[COMM_TX_FRAME_SUM_SIZE];
} Comm_Tx_Frame_t;   

// 结构体
typedef struct 
{
    Comm_Tx_Frame_t Frame;
} Comm_Tx_t;
////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 公共函数声明 --------------------------------*/
void Comm_Tx_Init(void);
void Comm_PrintFrame_Data(void);
void Comm_PrintFrame_Reply(void);
void Comm_PrintFrame_Info(void);
void Comm_Tx_Task(void);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 提供外部API接口 ------------------------------*/


////////////////////////////////////////////////////////////////////////////////

#endif

