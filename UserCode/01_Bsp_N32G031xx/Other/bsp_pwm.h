/***********************************************************************
 * Filename    : bsp_pwm.h
 * Description : 标准的PWM驱动，用于P1.1引脚。分离了init和start。
 ***********************************************************************/
#ifndef __BSP_PWM_H__
#define __BSP_PWM_H__

#include "includes.h"

/**
 * @brief  初始化PWM1的引脚和参数。
 * @brief  此函数只进行配置，不会启动PWM。
 * @param  cycle: PWM的周期值。
 * @param  initial_duty: 初始的占空比。
 * @retval 无
 */
void BSP_PWM_Init(uint16_t cycle, uint16_t initial_duty);

/**
 * @brief  启动P1.1上的PWM波形输出。
 * @retval 无
 */
void BSP_PWM_Start(void);

/**
 * @brief  停止P1.1上的PWM波形输出。
 * @retval 无
 */
void BSP_PWM_Stop(void);

void BSP_PWM_Task(void);

/**
 * @brief  设置PWM的占空比。
 * @param  duty: 新的占空比数值。
 * @retval 无
 */
void BSP_PWM_SetDuty(uint16_t duty);

#endif