/**
@file    bsp_tim2.c
@brief   This file provides code
@author  Application-Suzhou Team
@version 2022-06-16, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/

/* Includes ------------------------------------------------------------------*/
#include "bsp_tim2.h"
/* Private define ------------------------------------------------------------*/
#define TIM_FREQ_Hz     (100000)	// 频率设置hz
#define TIM_PERIOD      (50000 )	// 重载值设置
/* Private variables ---------------------------------------------------------*/
Bsp_Tim2_t Bsp_Tim2 = {0};
/* Private function prototypes -----------------------------------------------*/
static void TIM2_Interrupt(void);


/**
* @brief  Bsp_Tim2_Init
* @param  None
* @retval None
*/
void Bsp_Tim2_Init(void)
{		
	uint16_t psc;
	
	
	/* clock (16MHZ) */
	PCLK1 |= (1<<3);
	
	
    /* 初始化 */	
	PRESET1 |= (1<<3);								// GTim0正常工作	
	REG_GTIM0_CR0 |= (1<<6);						// 使能auto-repload 	
	psc = SystemCoreClock / TIM_FREQ_Hz - 1;
	REG_GTIM0_PSC1 = (psc>>8)&0xFF;					// 高8位 FCK_CNT=FCK_PSC/(PSC[15:0]+1);  FCK_PSC = APBCLK 
	REG_GTIM0_PSC0 = psc&0xFF;						// 低8位 FCK_CNT=FCK_PSC/(PSC[15:0]+1);  FCK_PSC = APBCLK 
	
	REG_GTIM0_ARR1 = ((TIM_PERIOD-1)>>8)&0xFF;		// 高8位 自动装载值
	REG_GTIM0_ARR0 = ( TIM_PERIOD-1)&0xFF;			// 低8位 自动装载值
	
	REG_GTIM0_EGR = 0x1;							// 产生UE事件，将PSC的值立即载入shadow寄存器
	REG_GTIM0_SR |= (1<<0);							// 清除UE产生的中断，否则会直接进入中断服务函数
	GTIM0INTEN = 1;									// 使能定时器中断 
	REG_GTIM0_IER |= GTIMER0_UIE;					// 使能UPDATE中断
	
	
	// 启动gtimer0计数 
	//REG_GTIM0_CR0 |= (1<<0); // 使能计数器	

	/* 定时器测试 */
	#if __TIM2_TEST
		TIM2_Test();
	#endif
}


/**
* @brief  Bsp_Tim2_Interrupt
* @note   None
* @param  None
* @retval None
*/	
void GTIM0_IRQHandler(void) interrupt 21
{	
	if((REG_GTIM0_SR & GTIMER0_UIF)  && (REG_GTIM0_IER & GTIMER0_UIE)) // UE中断
	{
		/*清除UE中断标志*/
		REG_GTIM0_SR = GTIMER0_UIF;
		
		Bsp_Tim2.Full_num++;
	}
}


/**
* @brief  Bsp_Tim2_Start
* @note   None
* @param  None
* @retval None
*/	
void Bsp_Tim2_Start(void)
{	
	Bsp_Tim2.Cnt_num = 0;
	
	REG_GTIM0_CNT0 = 0;
	REG_GTIM0_CNT1 = 0;
	REG_GTIM0_CR0 |= (1<<0); // 使能计数器 
}


/**
* @brief  Bsp_Tim2_Stop
* @note   None
* @param  None
* @retval None
*/	
void Bsp_Tim2_Stop(void)
{	
	REG_GTIM0_CR0 &= ~(1<<0); // 不使能计数器
	
	Bsp_Tim2.Cnt_num = REG_GTIM0_CNT1;
	Bsp_Tim2.Cnt_num = Bsp_Tim2.Cnt_num << 8;
	Bsp_Tim2.Cnt_num = Bsp_Tim2.Cnt_num | REG_GTIM0_CNT0;
	
	REG_GTIM0_CNT0 = 0;
	REG_GTIM0_CNT1 = 0;
}


/**
* @brief  Bsp_Tim2_Test
* @param  None
* @retval None
*/
void Bsp_Tim2_Test(void)
{
	REG_GTIM0_CR0 |= (1<<0); // 使能计数器 
}


