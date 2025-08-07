/**
  @file    Number.h
  @brief   This file contains all the function prototypes for the Number.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _NUMBER_H
#define _NUMBER_H
/* Includes ------------------------------------------------------------------*/
#include "UserStdint.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/
#define RND4(x)     ((((x) + 3) / 4) *4)
#define RND8(x)     ((((x) + 7) / 8) *8)

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
uint16_t U16_Add_One(uint16_t Num);
uint16_t U16_Sub_One(uint16_t Num);

uint32_t U32_Add_One(uint32_t Num);
uint32_t U32_Sub_One(uint32_t Num);

uint16_t U16_Add(uint16_t Num, uint16_t Step, uint16_t Max);
uint16_t U16_Sub(uint16_t Num, uint16_t Step, uint16_t Min);

uint32_t U32_Add(uint32_t Num, uint32_t Step, uint32_t Max);
uint32_t U32_Sub(uint32_t Num, uint32_t Step, uint32_t Min);
uint32_t U32_Move(uint32_t Num, uint32_t Step, uint32_t Target);

uint32_t U32_Exchange_Endian(uint32_t *x);
uint32_t Dec_to_U32(const char *pDec);
uint32_t U32_to_U16(uint32_t Num);
uint16_t U16_SquareAverage(uint16_t *pBuf, uint16_t Size);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 静态内联函数 ---------------------------------*/

////////////////////////////////////////////////////////////////////////////////

#endif
