/**
@file    bsp_tim0.c
@brief   This file provides code
@author  Application-Suzhou Team
@version 2022-06-16, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_tim0.h"
/* Private define ------------------------------------------------------------*/
#define TIM_FREQ_Hz     (1000)	// 频率设置hz
#define TIM_PERIOD      (1000)	// 重载值设置
/* Private variables ---------------------------------------------------------*/
Bsp_Tim0_t Bsp_Tim0;
/* Private function prototypes -----------------------------------------------*/



/**
* @brief  Bsp_Tim0_Init
* @param  None
* @retval None
*/
void Bsp_Tim0_Init(void)
{		
	/* 配置PWM GPIO初始化 */
	REG_P20_CFG = 0x02;
	
    /* 初始化 */		
#if 0 //  1输出高电平 0输出低电平	
	PWM0CON &= ~(1<<6);									// 占空比期间输出高电平 
#else
	PWM0CON |= (1<<6);									// 占空比期间输出低电平 
#endif
	
	Bsp_Tim0.Period = SystemCoreClock / TIM_FREQ_Hz;
	PWM0PL = Bsp_Tim0.Period & 0xFF;					// 周期低8位
	PWM0PH = (Bsp_Tim0.Period >> 8) & 0xFF;				// 周期高8位
	PWM0DL = 0;   										// 占空比低8位 
	PWM0DH = 0;  										// 占空比高8位
			
	PWM0CON |= (1<<7);									// 使能PWMx模块
				
	PWM0CON &= ~(1<<2);									// 不允许PWMx中断
    PWM0CON |= (1<<0);									// PWMx输出允许 

	/* 定时器测试 */
	#if __TIM0_TEST
		TIM0_Test();
	#endif
}

/**
* @brief  Bsp_Tim0_Percent_Set
* @param  percent:0~100
* @retval None
*/
void Bsp_Tim0_Percent_Set(uint8_t percent)
{
	uint16_t temp;
	
	if(percent >= 100)
	{		
		temp = Bsp_Tim0.Period;
	}
	else
	{
		temp = Bsp_Tim0.Period / 100 * percent;
	}
	
	PWM0DL = temp & 0xFF;			// 占空比低8位 
	PWM0DH = (temp >> 8) & 0xFF;	// 占空比高8位
}

/**
* @brief  Bsp_Tim0_Stop
* @param  None
* @retval None
*/
void Bsp_Tim0_Stop(void)
{
	
}

/**
* @brief  Bsp_Tim0_Test
* @param  None
* @retval None
*/
void Bsp_Tim0_Test(void)
{
	Bsp_Tim0_Percent_Set(100);
}


