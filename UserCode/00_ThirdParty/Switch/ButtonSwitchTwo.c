/**
@file    ButtonSwitchTwo.c
@brief   This file provides code for Button Switch function
@author  Application-Suzhou Team
@version 2022-06-24, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/

/* Includes ------------------------------------------------------------------*/
#include "ButtonSwitchTwo.h"
#include "Number.h"

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/


/**
 * @brief  Button Switch
 * @note   ButtonSwitchTwo_Init
 * @param  *pButtonSwitchTwo     : 按钮开关，对象结构体指针
 * @param  (*pGetNewState)(void) : 获取按钮开关状态，函数指针
 * @param  ElapseShort           : 按钮开关，短按消抖时间
 * @param  ElapseLong            : 按钮开关，长按消抖时间
 * @param  ElapseTwo             : 按钮开关，计次间隔时间
 * @retval None
 */
void ButtonSwitchTwo_Init(ButtonSwitchTwo_t *pButtonSwitchTwo, 
                        ButtonSwitchTwo_State_t (*pGetNewState)(void),
                        uint32_t ElapseShort,
                        uint32_t ElapseLong,
                        uint32_t ElapseTwo)
{
    pButtonSwitchTwo->pGetNewState = pGetNewState;
    pButtonSwitchTwo->ElapseShort = ElapseShort;
    pButtonSwitchTwo->ElapseLong = ElapseLong;
    pButtonSwitchTwo->ElapseTwo = ElapseTwo;
}

/**
 * @brief	 Button Switch
 * @note 	 Button Switch Task
 * @param  *pButtonSwitchTwo        : 按钮开关，对象结构体指针
 * @retval None
 */
void ButtonSwitchTwo_Task(ButtonSwitchTwo_t *pButtonSwitchTwo)
{
    ButtonSwitchTwo_State_t newState;

    //////// 获取新状态
    if (0 != pButtonSwitchTwo->pGetNewState)
    {
        newState = (pButtonSwitchTwo->pGetNewState)();
    }

    //////// 切换状态
    switch (newState)
    {
        case ButtonSwitchTwo_State_Off:
            pButtonSwitchTwo->On_Tick = U32_Sub_One(pButtonSwitchTwo->On_Tick);
            pButtonSwitchTwo->Off_Tick = U32_Add_One(pButtonSwitchTwo->Off_Tick);
            if (pButtonSwitchTwo->Off_Tick >= pButtonSwitchTwo->ElapseShort)
            {
                switch (pButtonSwitchTwo->State)
                {
                    case ButtonSwitchTwo_State_Unknow:
						pButtonSwitchTwo->Off_Tick = 0;
						pButtonSwitchTwo->On_Tick = 0;
						pButtonSwitchTwo->State = ButtonSwitchTwo_State_Off;
                        break;

                    case ButtonSwitchTwo_State_Off:
                        break;

                    case ButtonSwitchTwo_State_Wait:
						if (pButtonSwitchTwo->Off_Tick >= pButtonSwitchTwo->ElapseTwo)
						{
							pButtonSwitchTwo->Off_Tick = 0;
							pButtonSwitchTwo->On_Tick = 0;
							pButtonSwitchTwo->ShortOnNum = 0;
							pButtonSwitchTwo->Flag.ShortOn = 1;
							pButtonSwitchTwo->State = ButtonSwitchTwo_State_Off;
						}
                        break;

                    case ButtonSwitchTwo_State_On:
						//pButtonSwitchTwo->Off_Tick = 0;
						pButtonSwitchTwo->On_Tick = 0;
						pButtonSwitchTwo->State = ButtonSwitchTwo_State_Wait;
						pButtonSwitchTwo->Flag.ShortOff = 1;
						// 按压次数判断
						if(2 == pButtonSwitchTwo->ShortOnNum)
						{
							pButtonSwitchTwo->ShortOnNum = 0;
							pButtonSwitchTwo->Flag.Two = 1;
							pButtonSwitchTwo->State = ButtonSwitchTwo_State_Off;
						}
                        break;

                    case ButtonSwitchTwo_State_Long:
						pButtonSwitchTwo->Off_Tick = 0;
						pButtonSwitchTwo->On_Tick = 0;
						pButtonSwitchTwo->State = ButtonSwitchTwo_State_Off;
						pButtonSwitchTwo->Flag.LongOff = 1;
                        break;

                    default:
                        break;
                }
            }
            break;

        case ButtonSwitchTwo_State_On:
            pButtonSwitchTwo->Off_Tick = U32_Sub_One(pButtonSwitchTwo->Off_Tick);
            pButtonSwitchTwo->On_Tick = U32_Add_One(pButtonSwitchTwo->On_Tick);
            switch (pButtonSwitchTwo->State)
            {
                case ButtonSwitchTwo_State_Unknow:
                    if (pButtonSwitchTwo->On_Tick >= pButtonSwitchTwo->ElapseShort)
                    {
                        pButtonSwitchTwo->Off_Tick = 0;
                        pButtonSwitchTwo->On_Tick = 0;
                        pButtonSwitchTwo->State = ButtonSwitchTwo_State_On;
                        pButtonSwitchTwo->Flag.ShortOn = 1;
                    }
                    break;

                case ButtonSwitchTwo_State_Off:
                case ButtonSwitchTwo_State_Wait:
                    if (pButtonSwitchTwo->On_Tick >= pButtonSwitchTwo->ElapseShort)
                    {
                        pButtonSwitchTwo->Off_Tick = 0;
                        //pButtonSwitchTwo->On_Tick = 0;
                        pButtonSwitchTwo->State = ButtonSwitchTwo_State_On;
                        //pButtonSwitchTwo->Flag.ShortOn = 1;
						pButtonSwitchTwo->ShortOnNum++;
                    }
                    break;

                case ButtonSwitchTwo_State_On:
                    if (pButtonSwitchTwo->On_Tick >= pButtonSwitchTwo->ElapseLong)
                    {
                        pButtonSwitchTwo->Off_Tick = 0;
                        pButtonSwitchTwo->On_Tick = 0;
                        pButtonSwitchTwo->State = ButtonSwitchTwo_State_Long;
                        pButtonSwitchTwo->Flag.LongOn = 1;
                    }
					else if (pButtonSwitchTwo->On_Tick >= pButtonSwitchTwo->ElapseTwo)
					{
						pButtonSwitchTwo->ShortOnNum = 0;
					}
                    break;

                case ButtonSwitchTwo_State_Long:
                    break;

                default:
                    break;
            }
            break;

        case ButtonSwitchTwo_State_Unknow:
        default:
            break;
    }
}
