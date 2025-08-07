/**
@file    ButtonSwitch.c
@brief   This file provides code for Button Switch function
@author  Application-Suzhou Team
@version 2022-06-24, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/

/* Includes ------------------------------------------------------------------*/
#include "ButtonSwitch.h"
#include "Number.h"
/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/


/**
 * @brief  ButtonSwitch_Init
 * @note   
 * @param  *pButtonSwitch        : 按钮开关，对象结构体指针
 * @param  (*pGetNewState)(void) : 获取按钮开关状态，函数指针
 * @param  ElapseShort           : 按钮开关，短按消抖时间
 * @param  ElapseLong            : 按钮开关，长按消抖时间
 * @retval None
 */
void ButtonSwitch_Init(ButtonSwitch_t *pButtonSwitch, 
                        ButtonSwitch_State_t (*pGetNewState)(void),
                        uint16_t ElapseShort,
                        uint16_t ElapseLong)
{
    pButtonSwitch->pGetNewState = pGetNewState;
    pButtonSwitch->ElapseShort = ElapseShort;
    pButtonSwitch->ElapseLong = ElapseLong;
}

/**
 * @brief  ButtonSwitch_Task
 * @note   
 * @param  *pButtonSwitch : 按钮开关对象结构体指针
 * @retval None
 */
void ButtonSwitch_Task(ButtonSwitch_t *pButtonSwitch)
{
    ButtonSwitch_State_t newState;

    //////// 获取新状态
    if (0 != pButtonSwitch->pGetNewState)
    {
        newState = (pButtonSwitch->pGetNewState)();
    }

    //////// 切换状态
    switch (newState)
    {
        case ButtonSwitch_State_Off:
            pButtonSwitch->On_Tick  = U16_Sub_One(pButtonSwitch->On_Tick);
            pButtonSwitch->Off_Tick = U16_Add_One(pButtonSwitch->Off_Tick);
            if (pButtonSwitch->Off_Tick >= pButtonSwitch->ElapseShort)
            {
                switch (pButtonSwitch->State)
                {
                    case ButtonSwitch_State_Unknow:
                        pButtonSwitch->Off_Tick = 0;
                        pButtonSwitch->On_Tick = 0;
                        pButtonSwitch->State = ButtonSwitch_State_Off;
                        break;

                    case ButtonSwitch_State_Off:
                        break;

                    case ButtonSwitch_State_On:
                        pButtonSwitch->Off_Tick = 0;
                        pButtonSwitch->On_Tick = 0;
                        pButtonSwitch->State = ButtonSwitch_State_Off;
                        pButtonSwitch->Flag.ShortOff = 1;
                        break;

                    case ButtonSwitch_State_Long:
                        pButtonSwitch->Off_Tick = 0;
                        pButtonSwitch->On_Tick = 0;
                        pButtonSwitch->State = ButtonSwitch_State_Off;
                        pButtonSwitch->Flag.LongOff = 1;
                        break;

                    default:
                        break;
                }
            }
            break;

        case ButtonSwitch_State_On:
            pButtonSwitch->Off_Tick = U16_Sub_One(pButtonSwitch->Off_Tick);
            pButtonSwitch->On_Tick  = U16_Add_One(pButtonSwitch->On_Tick);
            switch (pButtonSwitch->State)
            {
                case ButtonSwitch_State_Unknow:
                    if (pButtonSwitch->On_Tick >= pButtonSwitch->ElapseShort)
                    {
                        pButtonSwitch->Off_Tick = 0;
                        pButtonSwitch->On_Tick = 0;
                        pButtonSwitch->State = ButtonSwitch_State_On;
                        pButtonSwitch->Flag.ShortOn = 1;
                    }
                    break;

                case ButtonSwitch_State_Off:
                    if (pButtonSwitch->On_Tick >= pButtonSwitch->ElapseShort)
                    {
                        pButtonSwitch->Off_Tick = 0;
                        pButtonSwitch->On_Tick = 0;
                        pButtonSwitch->State = ButtonSwitch_State_On;
                        pButtonSwitch->Flag.ShortOn = 1;
                    }
                    break;

                case ButtonSwitch_State_On:
                    if (pButtonSwitch->On_Tick >= pButtonSwitch->ElapseLong)
                    {
                        pButtonSwitch->Off_Tick = 0;
                        pButtonSwitch->On_Tick = 0;
                        pButtonSwitch->State = ButtonSwitch_State_Long;
                        pButtonSwitch->Flag.LongOn = 1;
                    }
                    break;

                case ButtonSwitch_State_Long:
                    break;

                default:
                    break;
            }
            break;

        case ButtonSwitch_State_Unknow:
        default:
            break;
    }
}
