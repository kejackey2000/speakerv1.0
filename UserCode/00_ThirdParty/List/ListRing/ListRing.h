/**
  @file    ListRing.h
  @brief   This file contains all the function prototypes for the ListRing.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _LIST_RING_H
#define _LIST_RING_H
/* Includes ------------------------------------------------------------------*/
#include "UserStdint.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/
#define __WATERMARK_TEST   		0 // 历史内存大小调试
////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
typedef struct
{
    volatile uint8_t *pBuf;
    volatile uint32_t Size;
    volatile uint32_t Index_In;
    volatile uint32_t Index_Out;
#if __WATERMARK_TEST
    volatile uint32_t WaterMark;
#endif
} ListRing_t;
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
void ListRing_Init(ListRing_t *pListRing, uint8_t *pBuf, uint32_t Size);
void ListRing_ReadArray(ListRing_t *pListRing, uint8_t *pBuf, uint32_t Len);
void ListRing_WriteArray(ListRing_t *pListRing, const uint8_t *pBuf, uint32_t Len);
uint8_t ListRing_IsEmpty(ListRing_t *pListRing);
uint8_t ListRing_Read(ListRing_t *pListRing);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 静态内联函数 ---------------------------------*/

////////////////////////////////////////////////////////////////////////////////

#endif
