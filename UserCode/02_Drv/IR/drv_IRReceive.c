/**
@file    Drv_IRReceive.c
@brief   This file provides code for Drv of IRReceive
@author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "drv_IRReceive.h"

/* Private define ------------------------------------------------------------*/
#define TASK_PERIOD				(10  )				// 函数任务周期时间ms

#define PARTICLE_CNT_TIME		((uint16_t)(200  ))	// 脏污值计算周期ms

#define RECEIVE_AD_NUM			((uint16_t)(1000 ))	// 发射和接收管异常检测AD阈值(无遮挡AD=2939,全遮挡AD=20)

#define DUTY_LEVEL1				((uint16_t)(200  ))	// 红外接收比较器后端 变化斜率
#define DUTY_LEVEL2				((uint16_t)(400  ))	// 红外接收比较器后端 变化斜率
#define DUTY_LEVEL3				((uint16_t)(700  ))	// 红外接收比较器后端 变化斜率

/* Private variables ---------------------------------------------------------*/
drv_IRReceive_t drv_IRReceive = {0};
/* Private function prototypes -----------------------------------------------*/


	

/**
* @brief  IRReceive_Init
* @note   None
* @param  None
* @retval None
*/	
void IRReceive_Init(void)
{	
	drv_IRReceive.State = IRReceiveState_Stop;
}


/**
* @brief  IRReceive_Start
* @note   None
* @param  None
* @retval None
*/	
void IRReceive_Start(void)
{	
	// 初次获取红外接收比较器后端(pin1)adc值，保存为基础数值
	drv_IRReceive.BaseValue_Comp = BSP_GET_IRCOMP_NUM();
	
	drv_IRReceive.State = IRReceiveState_Start;
}


/**
* @brief  IRReceive_Stop
* @note   None
* @param  None
* @retval None
*/	
void IRReceive_Stop(void)
{	
	drv_IRReceive.State = IRReceiveState_Stop;
}


/**
* @brief  IRReceive_Interrupt
* @note   None
* @param  None
* @retval None
*/	
void IRReceive_Interrupt(void)
{	

}


/**
* @brief  IRReceive_Task
* @note   None
* @param  None
* @retval None
*/
void IRReceive_Task(void)
{
	switch (drv_IRReceive.State)
    {
        case IRReceiveState_Stop:
            break;
		
        case IRReceiveState_Start:
			
			drv_IRReceive.State = IRReceiveState_Run;
            break;
		
        case IRReceiveState_Run:
			drv_IRReceive.Tick += TASK_PERIOD;
			if (drv_IRReceive.Tick >= PARTICLE_CNT_TIME)
			{
				drv_IRReceive.Tick = 0;
				// 获取粒子数量
				drv_IRReceive.DirtyNum_200ms = drv_IRReceive.Dirty_num;
				drv_IRReceive.Dirty_num = 0;
				
				// 检测发射和接收管状态
				if (BSP_RW_ADCCHANNELVALUE(ADC_CH_IRRECEIVE_CHANNEL) >= RECEIVE_AD_NUM)
				{
					drv_IRReceive.Light_State = 0;
				}
				else
				{
					drv_IRReceive.Light_State = 1;
				}
			}
            break;
		
        case IRReceiveState_Error:
            break;
		
        default:
            break;
    }
}


/**
* @brief  IRReceive_ADComp_Task
* @note   None
* @param  None
* @retval None
*/	
void IRReceive_ADComp_Task(void)
{	
	uint8_t temp_duty;
	
	/*阻塞获取ADC通道值*/
	BSP_RW_ADCCHANNELVALUE(ADC_CH_IRCOMP_CHANNEL) = BSP_GET_IRCOMP_NUM();
	BSP_RW_ADCCHANNELVALUE(ADC_CH_IRRECEIVE_CHANNEL) = BSP_GET_IRRECEIVEAD_NUM();
	
	// 红外接收比较器后端(pin1)adc值，区域比较
	if (BSP_RW_ADCCHANNELVALUE(ADC_CH_IRCOMP_CHANNEL) >= (drv_IRReceive.BaseValue_Comp + DUTY_LEVEL3))
	{
		temp_duty = 5;
	}
	else if (BSP_RW_ADCCHANNELVALUE(ADC_CH_IRCOMP_CHANNEL) >= (drv_IRReceive.BaseValue_Comp + DUTY_LEVEL2))
	{
		temp_duty = 3;
	}
	else if (BSP_RW_ADCCHANNELVALUE(ADC_CH_IRCOMP_CHANNEL) >= (drv_IRReceive.BaseValue_Comp + DUTY_LEVEL1))
	{
		temp_duty = 1;
	}
	else
	{
		temp_duty = 0;
		return;
	}
	
	drv_IRReceive.Dirty_num = drv_IRReceive.Dirty_num + temp_duty;
	if (drv_IRReceive.Dirty_num > 1000)
	{
		drv_IRReceive.Dirty_num = 1000;
	}
}


