/**
@file    Drv_Display.c
@brief   This file provides code for Drv of Display
@author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "drv_Display.h"
#include "drv_led.h"

#include "drv_Power.h"
/* Private define ---------------------------------------------------------*/
#define TASK_PERIOD						(10  )	// 函数任务周期时间ms

#define DISPLAY_TIME		((uint32_t)(5000))	// 函数任务周期时间ms

/* Private variables ---------------------------------------------------------*/
drv_Display_t drv_Display = {.IO_Init_Flag = false};
/* Private function prototypes -----------------------------------------------*/

	

/**
* @brief  Display_Init
* @note   None
* @param  None
* @retval None
*/	
void Display_Init(void)
{	
	
}

/**
* @brief  Display_Error_Set
* @note   None
* @param  None
* @retval None
*/	
void Display_Error_Set(bool sw)
{	
	if(sw)
	{		
		
		Led_Mode_Set(LED_ERROR, LED_ON);
	}
	else
	{
		Led_Mode_Set(LED_ERROR, LED_OFF);
	}
}

/**
* @brief  Display_Task
* @note   None
* @param  None
* @retval None
*/
void Display_Task(void)
{
	if(drv_Display.Display_Tick >= DISPLAY_TIME)
	{
		Led_Mode_Set(LED_1, LED_OFF);
		Led_Mode_Set(LED_2, LED_OFF);
		Led_Mode_Set(LED_3, LED_OFF);
		Led_Mode_Set(LED_4, LED_OFF);
		Led_Mode_Set(LED_5, LED_OFF);
		return;
	}
	
	drv_Display.Display_Tick = U32_Add(drv_Display.Display_Tick, TASK_PERIOD, UINT32_MAX);
	
    switch (GET_POWER_MODE())
    {
        case AFEPower_Mode_Standby:
        case AFEPower_Mode_Discharge:
			if (PowerSoc_Get_PercentValue() > 80)
			{
				Led_Mode_Set(LED_1, LED_ON);
				Led_Mode_Set(LED_2, LED_ON);
				Led_Mode_Set(LED_3, LED_ON);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else if (PowerSoc_Get_PercentValue() > 60)
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_ON);
				Led_Mode_Set(LED_3, LED_ON);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else if (PowerSoc_Get_PercentValue() > 40)
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_OFF);
				Led_Mode_Set(LED_3, LED_ON);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else if (PowerSoc_Get_PercentValue() > 20)
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_OFF);
				Led_Mode_Set(LED_3, LED_OFF);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else if (PowerSoc_Get_PercentValue() > 10)
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_OFF);
				Led_Mode_Set(LED_3, LED_OFF);
				Led_Mode_Set(LED_4, LED_OFF);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_OFF);
				Led_Mode_Set(LED_3, LED_OFF);
				Led_Mode_Set(LED_4, LED_OFF);
				Led_Mode_Set(LED_5, LED_ON);
//				Led_Mode_Set(LED_5, LED_FLASH_FAST);
				if (LED_ON != Led_Mode_Get(LED_ERROR))
				{
					Led_Mode_Set(LED_ERROR, LED_FLASH_FAST);
				}
			}
            break;

        case AFEPower_Mode_Charge:
			if (PowerSoc_Get_PercentValue() > 80)
			{
				Led_Mode_Set(LED_1, LED_ON);
				Led_Mode_Set(LED_2, LED_ON);
				Led_Mode_Set(LED_3, LED_ON);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else if (PowerSoc_Get_PercentValue() > 60)
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_ON);
				Led_Mode_Set(LED_3, LED_ON);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else if (PowerSoc_Get_PercentValue() > 40)
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_OFF);
				Led_Mode_Set(LED_3, LED_ON);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else if (PowerSoc_Get_PercentValue() > 20)
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_OFF);
				Led_Mode_Set(LED_3, LED_OFF);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_OFF);
				Led_Mode_Set(LED_3, LED_OFF);
				Led_Mode_Set(LED_4, LED_OFF);
				Led_Mode_Set(LED_5, LED_ON);
			}
            break;

        default:
            break;
#if 0
        case AFEPower_Mode_Charge:
			if (PowerSoc_Get_PercentValue() > 99)
			{
				Led_Mode_Set(LED_1, LED_ON);
				Led_Mode_Set(LED_2, LED_ON);
				Led_Mode_Set(LED_3, LED_ON);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else if (PowerSoc_Get_PercentValue() > 80)
			{
				Led_Mode_Set(LED_1, LED_FLASH_MIDDLE);
				Led_Mode_Set(LED_2, LED_ON);
				Led_Mode_Set(LED_3, LED_ON);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else if (PowerSoc_Get_PercentValue() > 60)
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_FLASH_MIDDLE);
				Led_Mode_Set(LED_3, LED_ON);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else if (PowerSoc_Get_PercentValue() > 40)
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_OFF);
				Led_Mode_Set(LED_3, LED_FLASH_MIDDLE);
				Led_Mode_Set(LED_4, LED_ON);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else if (PowerSoc_Get_PercentValue() > 5)
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_OFF);
				Led_Mode_Set(LED_3, LED_OFF);
				Led_Mode_Set(LED_4, LED_FLASH_MIDDLE);
				Led_Mode_Set(LED_5, LED_ON);
			}
			else
			{
				Led_Mode_Set(LED_1, LED_OFF);
				Led_Mode_Set(LED_2, LED_OFF);
				Led_Mode_Set(LED_3, LED_OFF);
				Led_Mode_Set(LED_4, LED_OFF);
				Led_Mode_Set(LED_5, LED_FLASH_MIDDLE);
			}
            break;

        default:
            break;
#endif
    }
	
//	// 便于下载器下载程序
//	if (drv_Display.IO_Init_Flag == false)
//	{
//		drv_Display.IO_Init_Flag = true;
//		GPIO_InitType  gpiox;
//		gpiox.GPIO_Mode = GPIO_MODE_OUTPUT_PP;
//		gpiox.GPIO_Pull = GPIO_NO_PULL;
//		gpiox.GPIO_Speed = GPIO_SPEED_HIGH;
//		gpiox.GPIO_Current = GPIO_DC_HIGH;
//		gpiox.GPIO_Alternate = GPIO_AF0;
//		gpiox.Pin = LEDERROR_CTRL_PIN;
//		GPIO_InitPeripheral(LEDERROR_CTRL_PORT, &gpiox);
//	}
}
