/**
  @file    Drv_Display.h
  @brief   This file contains all the function prototypes for the Drv_Display.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef __DISPLAY_H__
#define __DISPLAY_H__
/* Includes ------------------------------------------------------------------*/
#include "bsp.h"
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/

////////////////////////////////////////////////////////////////////////////////


/*------------------------------ 结构体 定义 ---------------------------------*/
/* Display name */
typedef enum
{
	NoError = 0,
} Display_Stata_t;


typedef struct 
{
	uint32_t Flash_Tick;

	uint32_t Display_Tick;
	
	bool IO_Init_Flag;
} drv_Display_t;
extern drv_Display_t drv_Display;
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 公共函数声明 ---------------------------------*/
void Display_AllOff(void);
void Display_Error_Set(bool sw);
void Display_Task(void);
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 静态内联函数 ---------------------------------*/
/**
* @brief  Get_DOC_State
* @note   
* @param  None
* @retval None
*/	
__STATIC_INLINE void Clear_Display_Tick(void)
{
	drv_Display.Display_Tick = 0;
}
////////////////////////////////////////////////////////////////////////////////

#endif

