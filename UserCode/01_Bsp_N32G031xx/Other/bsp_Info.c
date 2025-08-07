/**
@file    bsp_Info.c
@brief   This file provides code for bsp_Info
@author  Application-Suzhou Team
@version 2022-06-16, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_Flash.h"
/* Private define ------------------------------------------------------------*/    
// 属性命令
#define ABSOLUTE_ADDRESS_SET(addr)	__attribute__((section(".ARM.__at_"#addr)))
#define ADDRESS_SET(addr)			ABSOLUTE_ADDRESS_SET(addr)
/* Private variables ---------------------------------------------------------*/
// 声明绝地地址 变量
const uint8_t Flash_PROJECT_NAME			\
[FLASH_INFO_DATA_SIZE] ADDRESS_SET(FLASH_INFO_ADDR_PROJECT_NAME) = PROJECT_NAME;

const uint8_t Flash_MCU_NAME			\
[FLASH_INFO_DATA_SIZE] ADDRESS_SET(FLASH_INFO_ADDR_MCU_NAME) = MCU_NAME;

const uint8_t Flash_PCB_VERSION			\
[FLASH_INFO_DATA_SIZE] ADDRESS_SET(FLASH_INFO_ADDR_PCB_VERSION) = PCB_VERSION;

const uint8_t Flash_FIRMWARE_VERSION		\
[FLASH_INFO_DATA_SIZE] ADDRESS_SET(FLASH_INFO_ADDR_FIRMWARE_VERSION) = FIRMWARE_VERSION;

const uint8_t Flash_FIRMWARE_BUILD_DATE	\
[FLASH_INFO_DATA_SIZE] ADDRESS_SET(FLASH_INFO_ADDR_FIRMWARE_BUILD_DATE) = FIRMWARE_BUILD_DATE;
/* Private function prototypes -----------------------------------------------*/

