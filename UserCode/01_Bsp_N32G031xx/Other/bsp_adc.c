/**
@file    bsp_adc.c
@brief   This file provides code for adc config
@author  Application-Suzhou Team
@version 2022-06-20, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_adc.h"
#include "bsp_gpio.h"
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
sADC_t data sADC;
/* Private function prototypes -----------------------------------------------*/





/**
* @brief  Bsp_Adc_Init
* @param  None
* @retval None
*/
void Bsp_Adc_Init(void)
{
	/* ADC采样速率设置1Msps，ADC采样速率 = f(ADCCLK) / (采样时间+转换时间) = 16MHz/(4clk+12clk) = 1Msps */
	/*时钟源选择系统时钟发生器产生的时钟时，ADCCDR分频无效*/
	adc_clk_config(ADC_CLKSOURCE_DIVCLK, ADC_VREFSOURCE_AVDD33, 2, ADC_ENABLE);	// 1.ADC时钟源选择 2.ADC电压基准源选择(VDDH) 3.ADC内部时钟分频倍数

	adc_sample_clk_config(ADC_SAMPCLK_4);										// 采样时钟脉冲宽度配置	
	
	adc_io_config(ADC_IRCOMP_CHANNEL | ADC_IRRECEIVE_CHANNEL);					// 配置相应IO为ADC输入
	adc_scan_mode_config(ADC_MODE_SINGLE);										// ADC工作模式
	
	adc_power_config(ADC_ENABLE);												// ADC上电
	adc_controller_config(ADC_ENABLE);											// ADC控制器使能
	
	
	adc_priority_level_config(ADC_PRIORITY_LEVEL0);								// ADC中断优先级
	adc_irq_config(NULL, ADC_DISABLE);											// 不使能ADC中断

}



/**
 * @brief  Bsp_Adc_Task
 * @param  None
 * @retval None
 */
void Bsp_Adc_Task(void)
{
	uint8_t i,j;
	uint32_t sum;
	
	/*clear output channel buff*/

	/*Traverse all channels*/
	for (i = 0; i < ADC_CH_SIZE; i++)
	{				
		// 加和通道数据
		sum = 0;
		for(j = 0; j < ADC_BUF_SIZE; j++)
		{
			//sum += sADC.Value_Record[j][i];
		}
		// 数据求平均
		sADC.Value_Filtered_Full[i] = sum / ADC_BUF_SIZE;
	}

	/*clear input channel buff*/
}

/**
 * @name   Bsp_Adc_GetChannelmv
 * @brief  获取n通道的电压值
 * 5000和4095的公约数是5,同时缩小后1000和819
 * @param  ADC_CH_t
 * @retval AD Value
 */
uint16_t Bsp_Adc_GetChannelmv(ADC_CH_t adc_ch, uint16_t rsense)
{
	uint16_t temp_voltage;
	temp_voltage = (uint16_t)(sADC.Value_Filtered_Full[adc_ch] * 1000UL * rsense / 819UL);
	return temp_voltage;
}


/**
* @brief  ADC1中断
* @param  None
* @return None
*/
void HAL_ADC1_IRQHandler_cb(void)
{	
	/* USER CODE BEGIN */

	/* USER CODE END */
}

