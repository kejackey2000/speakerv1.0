/**
  @file    base.h
  @brief   This file contains user's basic define .
  @author  Application-Suzhou Team
  @version 2022-07-18, V1.0.0
  Copyright (C), 2022-2030, Anker -> Appliances(Suzhou)
**/
#ifndef _BASE_DEF_H_
#define _BASE_DEF_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#ifndef USERMACRO

#define AK_FALSE 0
#define AK_TRUE 1

#define AK_OFF 0
#define AK_ON 1

#define AK_INVALID 0
#define AK_VALID 1

#define AK_FAILURE 0
#define AK_SUCCESS 1

#define AK_OK      0
#define AK_ERROR   -1

#ifndef bool
//typedef enum
//{
//  false = AK_FALSE,
//  true = AK_TRUE
//} ucBool;
#else
typedef bool ucBool;
#endif

#ifndef NULL
#define NULL 0
#endif

#define delay_ms(x) delay_1ms(x)
#define delay_us(x) delay_1us(x)
#define U16_SIZE (65536)
#endif

#endif
