/**
@file    Number.c
@brief   This file provides data variable manipulation
@author  Application-Suzhou Team
@version 2022-06-17, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "Number.h"
#include <math.h>
#include <stdlib.h>
/* Private define ------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/




/**
* @brief  U16_Add_One
* @note   加 步长1
* @param  Num  : 被操作数
* @retval 被操作数
*/
uint16_t U16_Add_One(uint16_t Num)
{
    if (Num < UINT16_MAX - 1)
    {
        Num++;
    }
    //
    return(Num);
}

/**
* @brief  U16_Sub_One
* @note   减 步长1
* @param  Num  : 被操作数
* @retval 被操作数
*/
uint16_t U16_Sub_One(uint16_t Num)
{
    if (Num > 0)
    {
        Num--;
    }
    //
    return(Num);
}

/**
* @brief  U16_Add
* @note   加减 操作
* @param  Num  : 被操作数
* @param  Step : 增加量
* @param  Max  : 上限
* @retval 被操作数
*/
uint16_t U16_Add(uint16_t Num, uint16_t Step, uint16_t Max)
{
    if (Max - Num <= Step)
    {
        Num = Max;
    }
    else
    {
        Num += Step;
    }
    //
    return Num;
}

/**
* @brief  U16_Sub
* @note   减 操作
* @param  Num  : 被操作数
* @param  Step : 增加量
* @param  Max  : 上限
* @retval 被操作数
*/
uint16_t U16_Sub(uint16_t Num, uint16_t Step, uint16_t Min)
{
    if (Num - Min <= Step)
    {
        Num = Min;
    }
    else
    {
        Num -= Step;
    }
    //
    return Num;
}


/**
* @brief  U32_Add_One
* @note   加 步长1
* @param  Num  : 被操作数
* @retval 被操作数
*/
uint32_t U32_Add_One(uint32_t Num)
{
    if (Num < UINT32_MAX - 1)
    {
        Num++;
    }
    return(Num);
}

/**
* @brief  U32_Sub_One
* @note   减 步长1
* @param  Num  : 被操作数
* @retval 被操作数
*/
uint32_t U32_Sub_One(uint32_t Num)
{
    if (Num > 0)
    {
        Num--;
    }
    return(Num);
}

/**
* @brief  U32_Add
* @note   加 操作
* @param  Num  : 被操作数
* @param  Step : 增加量
* @param  Max  : 上限
* @retval 被操作数
*/
uint32_t U32_Add(uint32_t Num, uint32_t Step, uint32_t Max)
{
    if (Max - Num <= Step)
    {
        Num = Max;
    }
    else
    {
        Num += Step;
    }
    //
    return Num;
}

/**
* @brief  U32_Sub
* @note   减 操作
* @param  Num  : 被操作数
* @param  Step : 增加量
* @param  Max  : 上限
* @retval 被操作数
*/
uint32_t U32_Sub(uint32_t Num, uint32_t Step, uint32_t Min)
{
    if (Num - Min <= Step)
    {
        Num = Min;
    }
    else
    {
        Num -= Step;
    }
    //
    return Num;
}

/**
* @brief  U32_Move
* @note   参数按步数移动至目标值
* @param  Num  : 被操作数
* @param  Step : 增加量
* @param  Target : 目标
* @retval 被操作数
*/
uint32_t U32_Move(uint32_t Num, uint32_t Step, uint32_t Target)
{
    uint32_t new;
    if (Num < Target)
    {
        new = U32_Add(Num, Step, Target);
    }
    else if (Num == Target)
    {
        new = Num;
    }
    else
    {
        new = U32_Sub(Num, Step, Target);
    }
    return(new);
}

/**
* @brief  U32_Exchange_Endian
* @note   32位数据类型 字节存储顺序交换
* @param  x : 待交换变量
* @retval uint32_t : 交换后结果输出
*/
uint32_t U32_Exchange_Endian(uint32_t *x)
{
    union32_t ret;
    ret.u8[0] = ((union32_t *)x)->u8[3];
    ret.u8[1] = ((union32_t *)x)->u8[2];
    ret.u8[2] = ((union32_t *)x)->u8[1];
    ret.u8[3] = ((union32_t *)x)->u8[0];
    return(ret.u32);
}


/**
* @brief  Dec_to_U32
* @note   十进制格式字符串 转 U32
* @param  *pDec : 十进制数据
* @retval uint32_t : 计算结果输出
*/
uint32_t Dec_to_U32(const char *pDec)
{
    char *ptr;
    uint32_t num = strtoul(pDec, &ptr, 10);
    return(num);
}

/**
* @brief  Dec_to_U32
* @note   U32 转 十进制格式字符串
* @param  u32 : 入参
* @retval uint32_t : 计算结果输出
*/
uint32_t U32_to_U16(uint32_t u32)
{
    uint16_t u16;
    if (u32 <= UINT16_MAX)
    {
        u16 = u32;
    }
    else
    {
        u16 = UINT16_MAX;
    }
    return(u16);
}


/**
* @brief  U16_SquareAverage
* @note   平方平均数计算
* @param  *pBuf : 待计算数组指针
* @param  Size  : 数组大小
* @retval uint16_t : 计算结果输出
*/
uint16_t U16_SquareAverage(uint16_t *pBuf, uint16_t Size)
{
	uint32_t i;
    uint32_t sum = 0;
	uint16_t ret = 0;
    for (i=0; i<Size; i++)
    {
        sum += pBuf[i] * pBuf[i];
    }
    ret = sqrt(sum / Size);
    return ret;
}

