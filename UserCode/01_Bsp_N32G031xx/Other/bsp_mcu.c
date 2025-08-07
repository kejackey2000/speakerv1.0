/**
@file    bsp_mcu.c
@brief   This file provides code for systick(delay)
@author  Application-Suzhou Team
@version 2022-06-16, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/

/* Includes ------------------------------------------------------------------*/
#include "bsp_mcu.h"
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
//static volatile uint32_t timing_delay;
//static volatile uint32_t uwTick;
/* Private function prototypes -----------------------------------------------*/





/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
	clock_init();	
}


/**
* @brief  configure systick 1ms
* @param  None
* @retval None
*/
void Bsp_Systick_Config(void)
{

}


/**
 * @brief  SYSTICK_Handler callback 1ms
 * @param  None
 * @retval None
 */
void SysTick_Handler(void)
{	
  /* USER CODE BEGIN SysTick_IRQn 0 */		
	SoftTimer_Update();
  /* USER CODE END SysTick_IRQn 0 */

  /* USER CODE BEGIN SysTick_IRQn 1 */
//	HAL_IncTick();
//	timing_delay_decrement();
  /* USER CODE END SysTick_IRQn 1 */
}


/**
 * @brief  Timer0中断 1ms
 * @param  None
 * @retval None
 */
void LPTIMER_IRQHandler(void) interrupt 12
{	
	if(((REG_LPTIM_LPTIF & 0x02) == 0x02)&&((REG_LPTIM_LPTIE & 0x02) == 0x02))	//溢出中断 
	{
		//清中断标志 
		REG_LPTIM_LPTIF = 0x02;                                                       

	  /* USER CODE BEGIN SysTick_IRQn 0 */		
		SoftTimer_Update();
		
	  /* USER CODE END SysTick_IRQn 0 */

	  /* USER CODE BEGIN SysTick_IRQn 1 */
//		HAL_IncTick();
//		timing_delay_decrement();
		
	  /* USER CODE END SysTick_IRQn 1 */
	}
}


#if 0
/**
 * @fn void delay_1ms(volatile uint32_t value)
 * @brief  Inserts a delay time.
 * @param  nTime: specifies the delay time length, in milliseconds.
 * @return None
 */
void delay_1ms(volatile uint32_t value)
{
	timing_delay = value;

	while (timing_delay != 0)
	{

	}
}

/**
 * @fn void TimingDelay_Decrement(void)
 * @brief  Decrements the timing_delay variable.
 * @param  None
 * @return None
 */
void timing_delay_decrement(void)
{
	if (timing_delay != 0x00)
	{
		timing_delay--;
	}
}

/**
 * @brief This function is called to increment  a global variable "uwTick"
 *        used as application time base.
 * @param  None
 * @retval None.
 */
 void HAL_IncTick(void)
{
	uwTick += 1;
}

/**
 * @brief Provides a tick value in millisecond.
 * @param  None
 * @retval None.
 */
 uint32_t __get_tick(void)
{
	return uwTick;
}

/**
 * @brief  __clear_tick
 * @param  None
 * @retval None.
 */
 void __clear_tick(void)
{
	uwTick = 0;
}
#endif
