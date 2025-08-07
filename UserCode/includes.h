/**
  @file    include.h
  @brief   This file contains all the base headers
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef INCLUDES_H
#define INCLUDES_H
/* Includes 内核相关头文件 ---------------------------------------------------*/
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "ABSACC.H"
#include "INTRINS.H"
/* Includes 芯片相关头文件 ---------------------------------------------------*/
#include "system_um800y.h"
#include "reg_bit.h"
/* Includes 用户相关头文件 ---------------------------------------------------*/
#include "UserStdint.h"
#include "softtimer.h"
#include "ThirdParty.h"
////////////////////////////////////////////////////////////////////////////////


/*------------------------- MCU BSP_SET 0关闭 1开启 --------------------------*/

#define __WDG_EN			0 // 默认开启

////////////////////////////////////////////////////////////////////////////////


/*----------------------- MCU bsp_test 0关闭 1开启 ---------------------------*/
#define __TIM0_TEST   		0 // 调试 定时器0
#define __TIM1_TEST   		0 // 调试 定时器1
#define __TIM2_TEST   		0 // 调试 定时器2
#define __I2C1_TEST   		0 // 调试 I2C1
#define __I2C2_TEST   		0 // 调试 I2C2
////////////////////////////////////////////////////////////////////////////////


/*----------------------- 测试组件配置 0关闭 1开启 ---------------------------*/
#define __DEBUG_PRINTF		0 // 调试信息打印
#define __AODEBUG_PRINTF	0 // AO层信息打印
#define __FLASH_TEST_EN		0 // Flash 擦除/写入测试
#define __INFO    			0 // 代码信息打印
#define __COMMCRC 			0 // CRC假值调试
#define __CHECKSUM			0 // CHECKSUM假值调试
#define __SOC_READY_TEST   	0 // 调试 SOC已知状态
#define __SOC_VALUE_TEST   	0 // 调试 SOC百分比值
#define __TEMP_VALUE_TEST	0 // 调试 温度值
#define __DEBUGLED_TEST		0 // 调试 调试指示灯
#define __DEBUG_RAWDATA		0 // 调试 串口波形图数据测试
////////////////////////////////////////////////////////////////////////////////


/*----------------------- 模块组件配置 0关闭 1开启 ---------------------------*/
#define __DRV_COMM_DMAANALYZE			1 // Comm通讯带缓存解析

////////////////////////////////////////////////////////////////////////////////



/*---------------------------- 项目信息设置 ----------------------------------*/
//////// 项目
#ifndef DIRTY   
	#define DIRTY
#endif

//////// 项目名
#define PROJECT_NAME		"DIRTY"

//////// 芯片名
#define MCU_NAME			"R8051XC"

//////// PCB版本
#define PCB_VERSION			"0.2.0"

//////// 固件版本
#define FIRMWARE_VERSION	"0.2.1"

//////// 固件编译日期
#define FIRMWARE_BUILD_DATE	"20250804" 

////////////////////////////////////////////////////////////////////////////////











#endif
