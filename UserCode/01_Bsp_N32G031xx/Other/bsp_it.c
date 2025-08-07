/**
@file    bsp_it.c
@brief   This file provides the hardware interrupt function code
@author  Application-Suzhou Team
@version 2022-06-24, V0.0.1
Copyright (C), 2022-2030, DEM -> Appliances(Suzhou)
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_it.h"

/* Private define -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/



/**
 * @fn     SoftTimer_Update
 * @brief  函数软定时任务更新
 * @param  None
 * @retval None
 */
__weak void SoftTimer_Update(void)
{
    /* NOTE : This function should not be modified, when the callback is needed,
            the function could be implemented in the user file
   */
}



/**
 * @fn     HAL_USART0_IRQHandler_cb
 * @brief  USART0_IRQHandler callback
 * @param  None
 * @retval None
 */
__weak void HAL_USART0_IRQHandler_cb(void)
{
    /* NOTE : This function should not be modified, when the callback is needed,
            the function could be implemented in the user file
   */
}

/**
 * @fn     HAL_USART1_IRQHandler_cb
 * @brief  USART1_IRQHandler callback
 * @param  None
 * @retval None
 */
__weak void HAL_USART1_IRQHandler_cb(void)
{
    /* NOTE : This function should not be modified, when the callback is needed,
            the function could be implemented in the user file
   */
}


