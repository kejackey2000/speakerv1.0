/**
@file    Debug.c
@brief   This file provides code for Debug
@author  Application-Suzhou Team
@version 2022-06-16, V1.0.0
Copyright (C), 2022-2030, Anker -> Appliances(Suzhou)
**/
#include "Debug.h"

#if __DEBUG
/* Includes ------------------------------------------------------------------*/
#include "Memory.h"
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/


/**
* @brief  Debug_Init
* @param  None
* @retval None
*/
void Debug_Init(void)
{
//	MCU_POWER_CTRL_ON();
//	NTC_POWER_CTRL_ON();
	INHALE_POWER_CTRL_ON();
	
	
//	MCU_POWER_CTRL_OFF();
//	NTC_POWER_CTRL_OFF();
}

/**
* @brief  Debug_Test
* @param  None
* @retval None
*/
uint32_t awe,awr,Test_num;
#define VREF_RATIO		((float)(0.8059))	//  基准电压：(3300mv) / 精度(4095) = 0.8059
#define RESISTOR_RATIO	((float)(7.667))	//  分压电阻：(上电阻200K + 下电阻30K) / 下电阻30K = 7.667
#define SUM_GAIN		((float)(6.1783))	//  计算增益：SUM_GAIN = VREF_RATIO * RESISTOR_RATIO
	

#define BRUSH_RATIO		((float)(80.586))	//  电流增益：(3300mv) / 精度(4095) / 0.01R

#define CHARGEVOLTAGE_RATIO		((float)(16.96))	//  充电电压增益

uint16_t Temp_CHARGECURRENT;
uint16_t Temp_CHARGEVOLTAGE;
uint16_t Temp_DISCHARGEVOLTAGE;
uint16_t Temp_BRUSHCURRENT;

void Debug_Test(void)
{
	awe++;
	if(awe==60000)
	{
		awe = 0;
		awr++;
		Temp_CHARGECURRENT = (uint16_t)((float)Bsp_Adc_Get_ChannelValue(ADC_Ch_CHARGECURRENT) * SUM_GAIN * Bsp_Adc_Get_Gain());
	
		Temp_CHARGEVOLTAGE = (uint16_t)((float)Bsp_Adc_Get_ChannelValue(ADC_Ch_CHARGEVOLTAGE) * CHARGEVOLTAGE_RATIO * Bsp_Adc_Get_Gain());
	
		Temp_DISCHARGEVOLTAGE = (uint16_t)((float)Bsp_Adc_Get_ChannelValue(ADC_Ch_DISCHARGEVOLTAGE) * SUM_GAIN * Bsp_Adc_Get_Gain());
		
		Temp_BRUSHCURRENT = (uint16_t)((float)Bsp_Adc_Get_ChannelValue(ADC_Ch_BRUSHCURRENT) * BRUSH_RATIO * Bsp_Adc_Get_Gain());
	
		if(Temp_CHARGEVOLTAGE > 9000)
		{
			Bsp_Brush_Duty_Set(0,0);
			CHARGE_CTRL_ON();
		}
		else
		{
			CHARGE_CTRL_OFF();
		}
	}
}  


#endif



