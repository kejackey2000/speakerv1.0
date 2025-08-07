/**
@file    Drv_led.c
@brief   This file provides code for Drv of led
@author  Application-Suzhou Team
    @version 2022-06-17, V1.0.0
    Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "drv_pwm.h"

/* Private define ------------------------------------------------------------*/
#define TASK_PERIOD (10)                // 函数任务周期时间ms
#define MS_TO_TICK(t) (t / TASK_PERIOD) // 时间ms转TICK

#define FLASH_PERIOD_TICK ((uint16_t)(MS_TO_TICK(1000))) // ms
#define FLASH_BREATHE_TICK (FLASH_PERIOD_TICK / 100)
#define FLASH_SLOW_TICK (FLASH_PERIOD_TICK / 2)
#define FLASH_MIDDLE_TICK (FLASH_PERIOD_TICK / 4)
#define FLASH_FAST_TICK (FLASH_PERIOD_TICK / 8)

#define LED_DUTY_MAX (1000)
#define LED_DUTY_EACH (5) // 10ms变化一次，2秒变化到上限

#define LEDW_CTRLPWM_OFF() (BSP_PWM_SetDuty(0))
#define LEDW_CTRLPWM_ON() (BSP_PWM_SetDuty(LED_DUTY_MAX))

/* Private variables ---------------------------------------------------------*/
Led_Ctrl_t Led_Ctrl = {0};

bool LedR_OnOff_State;

/* Private function prototypes -----------------------------------------------*/
static void Led_Dirty_Ctrl(void);

/**
 * @brief  Led_Init
 * @note   None
 * @param  None
 * @retval None
 */
void Led_Init(void)
{
    Led_Ctrl.LED_Mode = LED_OFF;
    Led_Ctrl.Flash_Cnt = 0;
    LEDW_CTRLPWM_OFF();
}

/**
 * @brief  Led_AllOff
 * @note   None
 * @param  None
 * @retval None
 */
void Led_AllOff(void)
{
    LEDW_CTRLPWM_OFF();
}

/**
 * @brief  Led_Mode_Set
 * @note   None
 * @param  None
 * @retval None
 */
void Led_Mode_Set(Led_Mode mode)
{
    if (Led_Ctrl.LED_Mode != mode)
    {
        Led_Ctrl.LED_Mode = mode;
        Led_Ctrl.Is_On = true;   // 重置逻辑状态
        Led_Ctrl.LED_Duty = 0;   // 重置占空比
        Led_Ctrl.Flash_Tick = 0; // 重置闪烁计时器
        Led_Ctrl.Flash_Cnt = 0;  // 重置闪烁计数器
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
    Led_Ctrl.Flash_Tick++;
    if (Led_Ctrl.Flash_Tick == FLASH_PERIOD_TICK)
    {
        Led_Ctrl.Flash_Tick = 0;
    }

    Led_Dirty_Ctrl();
}

/**
 * @brief  Led_R_Ctrl
 * @note   None
 * @param  None
 * @retval None
 */
static void Led_Dirty_Ctrl(void)
{

    switch (Led_Ctrl.LED_Mode)
    {
    case LED_OFF:
        LEDW_CTRLPWM_OFF();
        break;

    case LED_ON:
        LEDW_CTRLPWM_ON();
        break;

    case LED_FLASH_SLOW:
        if (Led_Ctrl.Flash_Tick % FLASH_SLOW_TICK == 0)
        {
            if (Led_Ctrl.Flash_Cnt >= FLASH_TIME)
            {
                LEDW_CTRLPWM_OFF();
            }
            else
            {
                Led_Ctrl.Flash_Cnt++;
                Led_Ctrl.Is_On = !Led_Ctrl.Is_On;
                if (Led_Ctrl.Is_On)
                {
                    LEDW_CTRLPWM_ON();
                }
                else
                {
                    LEDW_CTRLPWM_OFF();
                }
            }
        }
        break;

    case LED_FLASH_MIDDLE:
        if (Led_Ctrl.Flash_Tick % FLASH_MIDDLE_TICK == 0)
        {
            if (Led_Ctrl.Flash_Cnt >= FLASH_TIME)
            {
                LEDW_CTRLPWM_OFF();
            }
            else
            {
                Led_Ctrl.Flash_Cnt++;
                Led_Ctrl.Is_On = !Led_Ctrl.Is_On;
                if (Led_Ctrl.Is_On)
                {
                    LEDW_CTRLPWM_ON();
                }
                else
                {
                    LEDW_CTRLPWM_OFF();
                }
            }
        }
        break;

    case LED_FLASH_FAST:
        if (Led_Ctrl.Flash_Tick % FLASH_FAST_TICK == 0)
        {
            if (Led_Ctrl.Flash_Cnt >= FLASH_TIME)
            {
                LEDW_CTRLPWM_OFF();
            }
            else
            {
                Led_Ctrl.Flash_Cnt++;
                Led_Ctrl.Is_On = !Led_Ctrl.Is_On;
                if (Led_Ctrl.Is_On)
                {
                    LEDW_CTRLPWM_ON();
                }
                else
                {
                    LEDW_CTRLPWM_OFF();
                }
            }
        }
        break;

    case LED_Breathe:
        if (Led_Ctrl.Flash_Tick % FLASH_BREATHE_TICK == 0)
        {
            if (Led_Ctrl.Flash_Cnt < FLASH_TIME / 2)
            {
                if (Led_Ctrl.Is_On)
                {
                    Led_Ctrl.LED_Duty += LED_DUTY_EACH;
                    if (Led_Ctrl.LED_Duty >= LED_DUTY_MAX)
                    {
                        Led_Ctrl.Is_On = false;
                        Led_Ctrl.LED_Duty = LED_DUTY_MAX;
                    }
                }
                else
                {
                    Led_Ctrl.LED_Duty -= LED_DUTY_EACH;
                    if (Led_Ctrl.LED_Duty <= 0)
                    {
                        Led_Ctrl.Is_On = true;
                        Led_Ctrl.LED_Duty = 0;
                        Led_Ctrl.Flash_Cnt++;
                    }
                }
                BSP_PWM_SetDuty(Led_Ctrl.LED_Duty);
            }
            else
            {
                LEDW_CTRLPWM_OFF(); // 闪烁次数超过最大值，关闭LED
            }
        }
        break;
    default:
        break;
    }
}
