/**
  @file    bsp_gpio.h
  @brief   This file contains all the function prototypes for the bsp_gpio.c file
  @author  Application-Suzhou Team
  @version 2022-06-16, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _BSP_GPIO_H_
#define _BSP_GPIO_H_
/* Includes ------------------------------------------------------------------*/
#include "includes.h"
////////////////////////////////////////////////////////////////////////////////

/*----------------------------- 平台相关的定义 -------------------------------*/
#define	Bsp_Gpio_PinSet(pin)			(gpio_io_set(pin,1))
#define	Bsp_Gpio_PinReset(pin)			(gpio_io_set(pin,0))
#define	Bsp_Gpio_InputPinGet(pin)		(gpio_io_get(pin))
////////////////////////////////////////////////////////////////////////////////


//------------------ GPIO Output ---------------------------------------------//
/* DUBUG灯控制 */
#define	DUBUG_LED_CTRL_PORT			P0_3
#define	DUBUG_LED_CTRL_PIN			P0_3
#define	DUBUG_LED_CTRL_OFF()		{Bsp_Gpio_PinReset(DUBUG_LED_CTRL_PORT);}   
#define	DUBUG_LED_CTRL_ON()			{Bsp_Gpio_PinSet(DUBUG_LED_CTRL_PORT);}

/* LED灯控制 */
#define	LED_CTRL_PORT				P1_1
#define	LED_CTRL_PIN				P1_1
#define	LED_CTRL_OFF()				{Bsp_Gpio_PinReset(LED_CTRL_PORT);}   
#define	LED_CTRL_ON()				{Bsp_Gpio_PinSet(LED_CTRL_PORT);}

/* POWER控制 */
#define	IRSEND_POWER_CTRL_PORT		P1_3
#define	IRSEND_POWER_CTRL_PIN		P1_3
#define	IRSEND_POWER_CTRL_OFF()		{Bsp_Gpio_PinSet(IRSEND_POWER_CTRL_PORT);}   
#define	IRSEND_POWER_CTRL_ON()		{Bsp_Gpio_PinReset(IRSEND_POWER_CTRL_PORT);}

//------------------ GPIO Input  ---------------------------------------------//
/* 红外接收脉冲检测 */
#define	IRRECEIVE_PULSE_PORT		P0_4
#define	IRRECEIVE_PULSE_PIN			P0_4
#define IRRECEIVE_PULSE_READ()		(Bsp_Gpio_InputPinGet(IRRECEIVE_PULSE_PORT) ? 1 : 0)

//------------------ AFIO USART  ---------------------------------------------//
/* UART1串口TX */
#define UART1_TX_PORT				P1_5
#define UART1_TX_PIN				P1_5
/* UART1串口RX */
#define UART1_RX_PORT				P1_4
#define UART1_RX_PIN				P1_4
//------------------ AFIO I2C    ---------------------------------------------//

//------------------ AFIO ADC    ---------------------------------------------//
/* 红外接收 比较器后端AD采集 */
#define ADC_IRCOMP_PORT				P2_2
#define ADC_IRCOMP_PIN				P2_2
#define ADC_IRCOMP_CHANNEL			ADC_CHANNEL_3

/* 红外接收 AD采集 */
#define ADC_IRRECEIVE_PORT			P2_3
#define ADC_IRRECEIVE_PIN			P2_3
#define ADC_IRRECEIVE_CHANNEL		ADC_CHANNEL_4
//------------------ AFIO PWM    ---------------------------------------------//

/******************************************************************************/



/*------------------------------ 公共函数声明 --------------------------------*/
extern void Bsp_Gpio_Init(void);
////////////////////////////////////////////////////////////////////////////////


#endif
