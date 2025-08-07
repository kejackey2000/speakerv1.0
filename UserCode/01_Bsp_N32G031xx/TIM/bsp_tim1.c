/**
@file    bsp_tim1.c
@brief   This file provides code
@author  Application-Suzhou Team
@version 2022-06-16, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_tim1.h"
/* Private define ------------------------------------------------------------*/
#define TIM_FREQ_Hz		((uint16_t)(1000))	// 频率设置hz
#define TIM_PERIOD		((uint16_t)(250 ))	// 重载值设置
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/



/**
* @brief  Bsp_Tim1_Init
* @param  None
* @retval None
*/
void Bsp_Tim1_Init(void)
{	
	/* clock (16MHZ) */
	PCLK0 |=(1<<6);		//开启lpTimer时钟使能 
	
    /* 初始化 */
	PRESET0 |= (1<<6);														// lpTimer复位释放，正常工作
	REG_LPTIM_LPTCFG0 = (REG_LPTIM_LPTCFG0&(~(3<<3)))|(LPTIMER_SYSCLK<<3);	// 时钟源设置：系统时钟
	REG_LPTIM_LPTCFG0 = (REG_LPTIM_LPTCFG0&(~(7<<0)))|(DIV64<<0);			// 时钟分频 64				
	REG_LPTIM_LPTCFG1 = (REG_LPTIM_LPTCFG1&(~(3<<3)))|(TIMER_TMODE<<3);	// 普通定时器模式
	REG_LPTIM_LPTCFG1 &= ~(1<<2);											// 模式清除
	REG_LPTIM_LPTCFG1 |= (CONTINUOUS_MODE<<2);								// 连续计数模式 	
	LPTIMINTEN = 1;															// 使能定时器中断
	REG_LPTIM_LPTIE = 0x02;													// 使能计数器溢出中断使能	
	REG_LPTIM_LPTTARGETL = TIM_PERIOD % 256;								// 定时1ms
	REG_LPTIM_LPTTARGETH = TIM_PERIOD / 256;
	
	/* 定时器测试 */
	#if __TIM1_TEST
		TIM1_Test();
	#endif
}

/**
* @brief  Bsp_Tim1_Start
* @param  None
* @retval None
*/
void Bsp_Tim1_Start(void)
{
	// 打开LPTEN使能位，启动计数器
	REG_LPTIM_LPTCTRL |= (1<<0);
}

/**
* @brief  Bsp_Tim1_Stop
* @param  None
* @retval None
*/
void Bsp_Tim1_Stop(void)
{
	
}

/**
* @brief  Bsp_Tim1_Test
* @param  None
* @retval None
*/
void Bsp_Tim1_Test(void)
{

}


