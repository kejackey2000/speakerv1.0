/**
@file    ListEvent.c
@brief   This file provides code for device init
@author  Application-Suzhou Team
@version 2022-06-17, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "ListEvent.h"
/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static ListEvent_t ListEvent = {0};
/* Private function prototypes -----------------------------------------------*/



	
/**
* @brief  init   
* @param  None
* @return State
*/
void ListEvent_Init(void)
{

}

/**
* @brief  Event entry queue
* @param  Event : 事件
* @param  Param : 参数
* @return State
*/
bool ListEvent_enQueue(App_Event_t Event, uint16_t Param)
{
	// 存储索引地址循环
	ListEvent.Index_In = ListEvent.Index_In % EVENTPOOL_MAX;
	
    // Index_In 超过 EVENTPOOL_MAX，Index_In = 0开始存储
	// Index_In + 1和 Index_Out 重合，则队列已满
    if ((ListEvent.Index_In + 1) % EVENTPOOL_MAX == ListEvent.Index_Out)
	{
		return false;
	}
	// 赋值数据
    ListEvent.ListData[ListEvent.Index_In % EVENTPOOL_MAX].Event = Event;
    ListEvent.ListData[ListEvent.Index_In % EVENTPOOL_MAX].Param = Param;
	
	// 存储索引地址++
    ListEvent.Index_In++;
	
    return true;
}

/**
* @brief  Event out queue
* @param  None
* @return ListData_t 
*/
ListData_t ListEvent_deQueue(void)
{
	ListData_t ListData = {0};
		
	// 取数据
	ListData.Event = ListEvent.ListData[ListEvent.Index_Out].Event;
	ListData.Param = ListEvent.ListData[ListEvent.Index_Out].Param;
	
    // 输出索引地址++
    ListEvent.Index_Out = (ListEvent.Index_Out + 1) % EVENTPOOL_MAX;
	
    return ListData;
}

/**
* @brief  Whether the queue is empty
* @param  None
* @return bool : false-空 true-非空
*/
bool ListEvent_IsEmpty(void)
{

	if(ListEvent.Index_Out == (ListEvent.Index_In % EVENTPOOL_MAX)) 
	{
        return false;
    }
    return true;
}


