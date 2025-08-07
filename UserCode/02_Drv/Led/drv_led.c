/**
@file    Drv_led.c
@brief   This file provides code for Drv of led
@author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "drv_led.h"

/* Private define ---------------------------------------------------------*/
#define TASK_PERIOD					(10  )	// 函数任务周期时间ms

#define FLASH_PERIOD_TICK			(200)	// Tick/10ms
#define FLASH_SLOW_TICK				(FLASH_PERIOD_TICK / 2)
#define FLASH_MIDDLE_TICK			(FLASH_PERIOD_TICK / 4)
#define FLASH_FAST_TICK				(FLASH_PERIOD_TICK / 8)
/* Private variables ---------------------------------------------------------*/
Led_Ctrl_t Led_Ctrl = {.Flash_Tick = FLASH_PERIOD_TICK};
/* Private function prototypes -----------------------------------------------*/
static void Led_1_Ctrl(void);
static void Led_2_Ctrl(void);
static void Led_3_Ctrl(void);
static void Led_4_Ctrl(void);
static void Led_5_Ctrl(void);
static void Led_Error_Ctrl(void);
	

/**
* @brief  Led_Init
* @note   None
* @param  None
* @retval None
*/	
void Led_Init(void)
{	

}

/**
* @brief  Led_AllOff
* @note   None
* @param  None
* @retval None
*/	
void Led_AllOff(void)
{	
	LED1_CTRL_OFF();
	LED2_CTRL_OFF();
	LED3_CTRL_OFF();
	LED4_CTRL_OFF();
	LED5_CTRL_OFF();
	LEDERROR_CTRL_OFF();
}


/**
* @brief  Led_Mode_Get
* @note   None
* @param  None
* @retval None
*/
Led_Mode Led_Mode_Get(Led_Name name)
{
	Led_Mode mode = LED_OFF;
	switch (name)
    {
        case LED_1:
            mode = Led_Ctrl.LED1_Mode;
            break;
		
        case LED_2:
             mode = Led_Ctrl.LED2_Mode;
            break;
		
        case LED_3:
             mode = Led_Ctrl.LED3_Mode;
            break;
		
        case LED_4:
             mode = Led_Ctrl.LED4_Mode;
            break;
		
        case LED_5:
             mode = Led_Ctrl.LED5_Mode;
            break;
		
        case LED_ERROR:
             mode = Led_Ctrl.Error_Mode;
            break;

        default:
            break;
	}
	
	return mode;
}

/**
* @brief  Led_Mode_Set
* @note   None
* @param  None
* @retval None
*/
void Led_Mode_Set(Led_Name name, Led_Mode mode)
{
	switch (name)
    {
        case LED_1:
            Led_Ctrl.LED1_Mode = mode;
            break;
		
        case LED_2:
            Led_Ctrl.LED2_Mode = mode;
            break;
		
        case LED_3:
            Led_Ctrl.LED3_Mode = mode;
            break;
		
        case LED_4:
            Led_Ctrl.LED4_Mode = mode;
            break;
		
        case LED_5:
            Led_Ctrl.LED5_Mode = mode;
            break;
		
        case LED_ERROR:
            Led_Ctrl.Error_Mode = mode;
            break;

        default:
            break;
	}
}

/**
* @brief  Led_Task
* @note   None
* @param  None
* @retval None
*/
void Led_Task(void)
{
	//////// 闪烁 ////////
    Led_Ctrl.Flash_Tick--;
    if (Led_Ctrl.Flash_Tick == 0)
    {
        Led_Ctrl.Flash_Tick = FLASH_PERIOD_TICK;
    }
	
	Led_1_Ctrl();
	Led_2_Ctrl();
	Led_3_Ctrl();
	Led_4_Ctrl();
	Led_5_Ctrl();
	Led_Error_Ctrl();

}

/**
* @brief  Led_1_Ctrl
* @note   None
* @param  None
* @retval None
*/
static void Led_1_Ctrl(void)
{
    switch (Led_Ctrl.LED1_Mode)
    {
        case LED_OFF:
            LED1_CTRL_OFF();
            break;

        case LED_ON:
            LED1_CTRL_ON();
            break;

        case LED_FLASH_SLOW:
			if (Led_Ctrl.Flash_Tick % FLASH_SLOW_TICK == 0)
			{
				LED1_TOGGLE()
			}
            break;

        case LED_FLASH_MIDDLE:
			if (Led_Ctrl.Flash_Tick % FLASH_MIDDLE_TICK == 0)
			{
				LED1_TOGGLE()
			}
            break;

        case LED_FLASH_FAST:
			if (Led_Ctrl.Flash_Tick % FLASH_FAST_TICK == 0)
			{
				LED1_TOGGLE()
			}
            break;

        default:
            break;
    }
}

/**
* @brief  Led_2_Ctrl
* @note   None
* @param  None
* @retval None
*/
static void Led_2_Ctrl(void)
{
    switch (Led_Ctrl.LED2_Mode)
    {
        case LED_OFF:
            LED2_CTRL_OFF();
            break;

        case LED_ON:
            LED2_CTRL_ON();
            break;

        case LED_FLASH_SLOW:
			if (Led_Ctrl.Flash_Tick % FLASH_SLOW_TICK == 0)
			{
				LED2_TOGGLE()
			}
            break;

        case LED_FLASH_MIDDLE:
			if (Led_Ctrl.Flash_Tick % FLASH_MIDDLE_TICK == 0)
			{
				LED2_TOGGLE()
			}
            break;

        case LED_FLASH_FAST:
			if (Led_Ctrl.Flash_Tick % FLASH_FAST_TICK == 0)
			{
				LED2_TOGGLE()
			}
            break;

        default:
            break;
    }
}

/**
* @brief  Led_3_Ctrl
* @note   None
* @param  None
* @retval None
*/
static void Led_3_Ctrl(void)
{
    switch (Led_Ctrl.LED3_Mode)
    {
        case LED_OFF:
            LED3_CTRL_OFF();
            break;

        case LED_ON:
            LED3_CTRL_ON();
            break;

        case LED_FLASH_SLOW:
			if (Led_Ctrl.Flash_Tick % FLASH_SLOW_TICK == 0)
			{
				LED3_TOGGLE()
			}
            break;

        case LED_FLASH_MIDDLE:
			if (Led_Ctrl.Flash_Tick % FLASH_MIDDLE_TICK == 0)
			{
				LED3_TOGGLE()
			}
            break;

        case LED_FLASH_FAST:
			if (Led_Ctrl.Flash_Tick % FLASH_FAST_TICK == 0)
			{
				LED3_TOGGLE()
			}
            break;

        default:
            break;
    }
}

/**
* @brief  Led_4_Ctrl
* @note   None
* @param  None
* @retval None
*/
static void Led_4_Ctrl(void)
{
    switch (Led_Ctrl.LED4_Mode)
    {
        case LED_OFF:
            LED4_CTRL_OFF();
            break;

        case LED_ON:
            LED4_CTRL_ON();
            break;

        case LED_FLASH_SLOW:
			if (Led_Ctrl.Flash_Tick % FLASH_SLOW_TICK == 0)
			{
				LED4_TOGGLE()
			}
            break;

        case LED_FLASH_MIDDLE:
			if (Led_Ctrl.Flash_Tick % FLASH_MIDDLE_TICK == 0)
			{
				LED4_TOGGLE()
			}
            break;

        case LED_FLASH_FAST:
			if (Led_Ctrl.Flash_Tick % FLASH_FAST_TICK == 0)
			{
				LED4_TOGGLE()
			}
            break;

        default:
            break;
    }
}

/**
* @brief  Led_5_Ctrl
* @note   None
* @param  None
* @retval None
*/
static void Led_5_Ctrl(void)
{
    switch (Led_Ctrl.LED5_Mode)
    {
        case LED_OFF:
            LED5_CTRL_OFF();
            break;

        case LED_ON:
            LED5_CTRL_ON();
            break;

        case LED_FLASH_SLOW:
			if (Led_Ctrl.Flash_Tick % FLASH_SLOW_TICK == 0)
			{
				LED5_TOGGLE()
			}
            break;

        case LED_FLASH_MIDDLE:
			if (Led_Ctrl.Flash_Tick % FLASH_MIDDLE_TICK == 0)
			{
				LED5_TOGGLE()
			}
            break;

        case LED_FLASH_FAST:
			if (Led_Ctrl.Flash_Tick % FLASH_FAST_TICK == 0)
			{
				LED5_TOGGLE()
			}
            break;

        default:
            break;
    }
}



/**
* @brief  Led_Error_Ctrl
* @note   None
* @param  None
* @retval None
*/
static void Led_Error_Ctrl(void)
{
    switch (Led_Ctrl.Error_Mode)
    {
        case LED_OFF:
            LEDERROR_CTRL_OFF();
            break;

        case LED_ON:
            LEDERROR_CTRL_ON();
            break;

        case LED_FLASH_SLOW:
			if (Led_Ctrl.Flash_Tick % FLASH_SLOW_TICK == 0)
			{
				LEDERROR_TOGGLE()
			}
            break;

        case LED_FLASH_MIDDLE:
			if (Led_Ctrl.Flash_Tick % FLASH_MIDDLE_TICK == 0)
			{
				LEDERROR_TOGGLE()
			}
            break;

        case LED_FLASH_FAST:
			if (Led_Ctrl.Flash_Tick % FLASH_FAST_TICK == 0)
			{
				LEDERROR_TOGGLE()
			}
            break;

        default:
            break;
    }
}
