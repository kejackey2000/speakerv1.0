/**
  @file    bsp_adc.h
  @brief   This file contains all the function prototypes for the bsp_adc.c file
  @author  Application-Suzhou Team
  @version 2022-06-20, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_ADC_H_
#define _BSP_ADC_H_
/* Includes ------------------------------------------------------------------*/
#include "includes.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/
#define ADC_VREF_MV			(5000)		// ADC硬件参考电压/mv

#define ADC_BUF_SIZE		(4)			// 各通道采样次数

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 枚举体 定义 ---------------------------------*/
// 
typedef enum
{
	ADC_CH_IRCOMP_CHANNEL = 0,	// 比较器后端AD采集
	ADC_CH_IRRECEIVE_CHANNEL,	// 红外接收
    ADC_CH_SIZE,
} ADC_CH_t;
////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
typedef struct
{
	uint16_t	Value_Filtered_Full[ADC_CH_SIZE];		// ADC采样记载值
} sADC_t;
extern sADC_t data sADC;
////////////////////////////////////////////////////////////////////////////////



/*------------------------------ 公共函数声明 --------------------------------*/
void Bsp_Adc_Init(void);
void Bsp_Adc_Task(void);
uint16_t Bsp_Adc_GetChannelmv(ADC_CH_t adc_ch, uint16_t rsense);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 提供外部API接口 ------------------------------*/
#define BSP_GET_IRCOMP_NUM()		( adc_get_ch_value(ADC_IRCOMP_CHANNEL)    )
#define BSP_GET_IRRECEIVEAD_NUM()	( adc_get_ch_value(ADC_IRRECEIVE_CHANNEL) )

#define	BSP_RW_ADCCHANNELVALUE(ch)	( sADC.Value_Filtered_Full[ch] )		// 获取ADC通道值
#define GET_ADCSAMPLING_STATE()		( sADC.ADC_Sampling_State      )		// 获取ADC采样状态 0)进行中 1)完成
////////////////////////////////////////////////////////////////////////////////
	
#endif
