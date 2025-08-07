/**
@file    BinarySwitch.c
@brief   This file provides code for Binary Switch function
@author  Application-Suzhou Team
@version 2022-08-18, V1.0.0
Copyright (C), 2022-2030, Anker -> Appliances(Suzhou)
**/
/* Includes ------------------------------------------------------------------*/
#include "BinarySwitch.h"
#include "Number.h"
/* Private define ------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/





/**
 * @brief  Binary Switch
 * @note   Binary Switch Init
 * @param  *pBinarySwitch        : 二进制开关，结构体对象
 * @param  (*pGetNewState)(void) : 获取二进制开关状态，函数指针
 * @param  Elapse                : 二进制开关消抖时间
 * @retval None
 */
void BinarySwitch_Init(BinarySwitch_t *pBinarySwitch, 
                        BinarySwitch_State_t (*pGetNewState)(void),
                        uint16_t Elapse)
{
    pBinarySwitch->Elapse = Elapse;
    pBinarySwitch->pGetNewState = pGetNewState;
}

/**
 * @brief  Binary Switch
 * @note   Binary Switch Task
 * @param  *pBinarySwitch        : 二进制开关，结构体对象
 * @retval None
 */
void BinarySwitch_Task(BinarySwitch_t *pBinarySwitch)
{
	BinarySwitch_State_t newState;

    //////// 获取新状态
    if (0 != pBinarySwitch->pGetNewState)
    {
        newState = (pBinarySwitch->pGetNewState)();
    }

    //////// 切换状态
    switch (newState)
    {
        case BinarySwitchState_Unknow:
            pBinarySwitch->Off_Tick = 0;
            pBinarySwitch->On_Tick = 0;
            pBinarySwitch->State = BinarySwitchState_Unknow;
            break;

        case BinarySwitchState_Off:
            pBinarySwitch->On_Tick = U16_Sub_One(pBinarySwitch->On_Tick);
            if (pBinarySwitch->State != BinarySwitchState_Off)
            {
                pBinarySwitch->Off_Tick = U16_Add_One(pBinarySwitch->Off_Tick);
                if (pBinarySwitch->Off_Tick >= pBinarySwitch->Elapse)
                {
                    pBinarySwitch->Off_Tick   = 0;
                    pBinarySwitch->On_Tick    = 0;
                    pBinarySwitch->State      = BinarySwitchState_Off;
                    pBinarySwitch->Flag.Off = 1;
                }
            }
            break;

        case BinarySwitchState_On:
            pBinarySwitch->Off_Tick = U16_Sub_One(pBinarySwitch->Off_Tick);
            if (pBinarySwitch->State != BinarySwitchState_On)
            {
                pBinarySwitch->On_Tick = U16_Add_One(pBinarySwitch->On_Tick);
                if (pBinarySwitch->On_Tick >= pBinarySwitch->Elapse)
                {
                    pBinarySwitch->Off_Tick  = 0;
                    pBinarySwitch->On_Tick   = 0;
                    pBinarySwitch->State     = BinarySwitchState_On;
                    pBinarySwitch->Flag.On = 1;
                }
            }
            break;

        default:
            break;
    }
}
