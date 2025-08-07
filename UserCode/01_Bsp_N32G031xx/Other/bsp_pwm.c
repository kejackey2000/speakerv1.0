#include "bsp.h"

/*
    * @brief  初始化PWM1的引脚和参数。
    * @brief  此函数只进行配置，不会启动PWM。
    * @param  cycle: PWM的周期值。
    * @param  initial_duty: 初始的占空比。
    * @retval 无
    */

void BSP_PWM_Init(uint16_t cycle, uint16_t initial_duty)
{
    // 1. 配置物理引脚 P1.1 -> PWM1
    REG_P11_CFG = 0x03;

    // 2. 配置PWM模块的极性
    PWM1CON &= ~(1 << 6); // 有效电平为高

    // 3. 设置周期
    PWM1PL = cycle & 0xFF;
    PWM1PH = (cycle >> 8);

    // 4. 设置初始占空比
    BSP_PWM_SetDuty(initial_duty);

    // 5. 使能PWM1模块（让模块上电，准备好）
    PWM1CON |= (1 << 7);
}

/**
 * @brief  设置占空比（对比值）。
 * @param  duty: 新的占空比数值。
 * @retval 无
 */
void BSP_PWM_SetDuty(uint16_t duty)
{
    PWM1DL = duty & 0xFF;
    PWM1DH = (duty >> 8);
}


void BSP_PWM_Start(void)
{
    PWM1CON |= (1 << 0); 
}


void BSP_PWM_Stop(void)
{
    PWM1CON &= ~(1 << 0);
}