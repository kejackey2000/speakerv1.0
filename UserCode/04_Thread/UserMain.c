/**
 * @file    UserMain.c
 * @brief   Main program body
 * @author  ChipSea MCU Group
 * @version V1.0.0
 * @date   2021.11.01
 * @copyright CHIPSEA TECHNOLOGIES (SHENZHEN) CORP.
 * @note
 *
 */
/* Includes ------------------------------------------------------------------*/
#include "drv.h"
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/




/**
 * @brief  Main
 * @param  None
 * @retval None
 */
void UserMain(void)
{	
	Drv_Init();
	
//	App_Init();

	SoftTimer_Init();

	Bsp_Start();
	
	/* run */
	while(1)
	{
		if (Event_Sig_1ms != false)
		{
			Event_Sig_1ms = false;
			/*----------------- USER CODE BEGIN -----------------*/			
			IRReceive_ADComp_Task();
			/*----------------- USER CODE __END -----------------*/
		}
		if (Event_Sig_10ms != false)
		{
			Event_Sig_10ms = false;
			/*----------------- USER CODE BEGIN -----------------*/
			Bsp_Task();
			Drv_Task();
			//App_Task();
			/*----------------- USER CODE __END -----------------*/
		}
		if (Event_Sig_200ms != false)
		{
			Event_Sig_200ms = false;
			/*----------------- USER CODE BEGIN -----------------*/
//			Deerma_PrintFrame();
            
			/*----------------- USER CODE __END -----------------*/
		}
		if (Event_Sig_500ms != false)
		{
			Event_Sig_500ms = false;
			/*----------------- USER CODE BEGIN -----------------*/
        
			/*----------------- USER CODE __END -----------------*/
		}
		
		//App_Event_Task();
	}
}

/**
* @brief  Q_onAssert
* @note   断言回调函数
* @param  module : 模块名称
* @param  loc    : 断言在模块中的位置，行号或用户指定的id号。
* @retval None
*/
#if 0
Q_NORETURN Q_onAssert(char const * const module, int const loc) {
	/*
	* NOTE: 在这里添加特定于应用程序的错误处理
	*/
	(void)module;
	(void)loc;


	printf(" \r\n *------------ MCU RESET Start ------------* \r\n ");
	printf(" \r\n Module   :< %s > \r\n ",module);
	printf(" \r\n Location :< %d > \r\n ",loc);
	printf(" \r\n *------------ MCU RESET END --------------* \r\n ");

	NVIC_SystemReset();//系统复位请求，复位单片机
}
#endif






	
