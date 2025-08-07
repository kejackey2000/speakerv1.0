/**
  @file    reg_bit.h
  @brief   This file contains all the function prototypes for the bit file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _REG_BIT_H_
#define _REG_BIT_H_
/* Includes ------------------------------------------------------------------*/
#include "includes.h"
////////////////////////////////////////////////////////////////////////////////

/* define --------------------------------------------------------------------*/
#define BIT(x)                   ((uint8_t)((uint8_t)0x01U << (x)))

#define BITS(start, end)		((0xFFU << (start)) & (0xFFU >> (7U - (uint32_t)(end))))

#define SET_BIT(REG, SETMASK)     ((REG) |= (SETMASK))

#define CLEAR_BIT(REG, SETMASK)   ((REG) &= ~(SETMASK))

#define READ_BIT(REG, SETMASK)    ((REG) & (SETMASK))

#define CLEAR_REG(REG)            ((REG) = (0x0))

#define WRITE_REG(REG, VAL)       ((REG) = (VAL))

#define READ_REG(REG)             ((REG))

#define MODIFY_REG(REG, CLEARMASK, SETMASK)  WRITE_REG((REG), (((READ_REG(REG)) & (~(CLEARMASK))) | (SETMASK)))

#define POSITION_VAL(VAL)         (__CLZ(__RBIT(VAL)))

#define BYTE0(x)                  (uint8_t)(((x)>>0)&0xff)

#define BYTE1(x)                  (uint8_t)(((x)>>8)&0xff)

#define BYTE2(x)                  (uint8_t)(((x)>>16)&0xff)

#define BYTE3(x)                  (uint8_t)(((x)>>24)&0xff)

#define DATA16(d1,d0)             (uint16_t)(((uint16_t)(d1)<<8)|(d0))

#define DATA32(d3,d2,d1,d0)       (uint32_t)(((uint32_t)(d3)<<24)|((uint32_t)(d2)<<16)|((uint32_t)(d1)<<8)|(d0))
////////////////////////////////////////////////////////////////////////////////


/* reg_bit pos ---------------------------------------------------------------*/
#define	IP0_BIT0_POS 0U
#define	IP0_BIT0_MSK BIT(IP0_BIT0_POS)
#define	IP0_BIT0     IP0_BIT0_MSK

#define	IP1_BIT0_POS 0U
#define	IP1_BIT0_MSK BIT(IP1_BIT0_POS)
#define	IP1_BIT0     IP1_BIT0_MSK


#define	RI1_POS 	0U
#define	RI1_MSK 	BIT(RI1_POS)
#define	RI1     	RI1_MSK

#define	TI1_POS 	1U
#define	TI1_MSK 	BIT(TI1_POS)
#define	TI1     	TI1_MSK
////////////////////////////////////////////////////////////////////////////////


/*----------------------------- 静态内联函数 ---------------------------------*/


////////////////////////////////////////////////////////////////////////////////



/*----------------------------- 公共函数声明 ---------------------------------*/

////////////////////////////////////////////////////////////////////////////////

#endif
