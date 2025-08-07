/**
  @file    bsp_tick.h
  @brief   This file contains all the function prototypes for the bsp_tick.c file
  @author  Application-Suzhou Team
  @version 2022-08-24, V1.0.0
  Copyright (C), 2022-2030, Anker -> Appliances(Suzhou)
**/

#ifndef _BSP_TICK_H
#define _BSP_TICK_H

#include <stdint.h>



//////// 系统时钟
#define MCU_FREQ_Hz    ((uint32_t)(48000000))	// 48MHz
#define MCU_FREQ_MHz   ((uint8_t)(MCU_FREQ_Hz / 1000000u))


//////// Delay
#define USER_TICK_PERIOD	((uint8_t)(1))       // 1表示1ms
//
#define ELAPSE_ms(x)        ((x) / USER_TICK_PERIOD)
#define ELAPSE_s(x)         ((x) * 1000 / USER_TICK_PERIOD)
#define ELAPSE_min(x)       ((x) * 1000 * 60 / USER_TICK_PERIOD)
#define ELAPSE_h(x)         ((x) * 1000 * 60 * 60 / USER_TICK_PERIOD)




typedef struct
{
	
    uint32_t Tick_s;			// 1s累加，Top后维持
	
    uint32_t Tick_ms;           // 1ms累加，UINT32_MAX循环
    uint32_t Tick_Loop_10ms;    // 1ms累加，10ms循环，0~9
    uint32_t Tick_Loop_100ms;   // 1ms累加，100ms循环，0~99
    uint32_t Tick_Loop_1000ms;  // 1ms累加，1000ms循环，0~999	

} Bsp_Tick_t;
extern Bsp_Tick_t Bsp_Tick;


void Bsp_Tick_Add(void);
uint32_t Bsp_Tick_Get(void);
void Bsp_Tick_Task(void);



#endif
