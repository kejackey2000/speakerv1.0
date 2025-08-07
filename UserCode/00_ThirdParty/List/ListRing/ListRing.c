/**
@file    ListRing.c
@brief   This file provides in-memory queue management
@author  Application-Suzhou Team
@version 2022-06-17, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "ListRing.h"
/* Private define ------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/





/**
* @brief  ListRing_Init
* @note   None
* @param  None
* @retval None
*/
void ListRing_Init(ListRing_t *pListRing, uint8_t *pBuf, uint32_t Size)
{
    pListRing->pBuf = pBuf;
    pListRing->Size = Size;
    pListRing->Index_In = 0;
    pListRing->Index_Out = 0;

#if __WATERMARK_TEST
    pListRing->WaterMark = Size;
#endif
}


/**
* @brief  ListRing_ReadArray
* @note   读取一组字节
* @param  None
* @retval None
*/
void ListRing_ReadArray(ListRing_t *pListRing, uint8_t *pBuf, uint32_t Len)
{
	uint32_t i;
    for (i=0; i<Len; i++)
    {
        pBuf[i] = pListRing->pBuf[pListRing->Index_Out];
        if (pListRing->Index_Out < (pListRing->Size - 1))
        {
            pListRing->Index_Out++;
        }
        else
        {
            pListRing->Index_Out = 0;
        }
    }
}


/**
* @brief  ListRing_ReadArray
* @note   写入一组字节
* @param  None
* @retval None
*/
void ListRing_WriteArray(ListRing_t *pListRing, const uint8_t *pBuf, uint32_t Len)
{
	uint32_t i;
    for (i=0; i<Len; i++)
    {
        pListRing->pBuf[pListRing->Index_In] = pBuf[i];
        if (pListRing->Index_In < (pListRing->Size - 1))
        {
            pListRing->Index_In++;
        }
        else
        {
            pListRing->Index_In = 0;
        }
    }

#if __WATERMARK_TEST
    // 当前剩余内存
    uint32_t Size_Used;
    uint32_t Size_Remain;
    if (pListRing->Index_In >= pListRing->Index_Out)
    {
        Size_Used = pListRing->Index_In - pListRing->Index_Out;
    }
    else
    {
        Size_Used = pListRing->Size + pListRing->Index_In - pListRing->Index_Out;
    }
    Size_Remain = pListRing->Size - Size_Used;
    
    if (pListRing->WaterMark > Size_Remain)  // 历史剩余内存比当前剩余内存大
    {
        pListRing->WaterMark = Size_Remain;
    }
#endif
}


/**
* @brief  ListRing_ReadArray
* @note   判断队列是否为空 0(不空 1(空
* @param  None
* @retval None
*/
uint8_t ListRing_IsEmpty(ListRing_t *pListRing)
{
    uint8_t ret;
    if (pListRing->Index_In == pListRing->Index_Out)
    {
        ret = 1;
    }
    else
    {
        ret = 0;
    }
    return(ret);
}


/**
* @brief  ListRing_Read
* @note   读取一个字节
* @param  None
* @retval None
*/
uint8_t ListRing_Read(ListRing_t *pListRing)
{
    uint8_t ret;
    //
    ret = pListRing->pBuf[pListRing->Index_Out];
    //
    if (pListRing->Index_Out < (pListRing->Size - 1))
    {
        pListRing->Index_Out++;
    }
    else
    {
        pListRing->Index_Out = 0;
    }
    //
    return(ret);
}
