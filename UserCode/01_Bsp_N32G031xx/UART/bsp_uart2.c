/**
  @file    bsp_uart2.c
  @brief   This file provides code for uart2 config
  @author  Application-Suzhou Team
  @version 2022-08-22, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "bsp_uart2.h"
#include "bsp_uart.h"
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
#if __UART2_DMA_EN & __UART2_DMA_RXEN
#else
Q_DEFINE_THIS_MODULE("bsp_uart2");
#endif
/* Private function prototypes -----------------------------------------------*/


#if __UART2_DMA_EN
/**
* @brief  Bsp_Uart2_DMA_Init
* @param  None
* @retval None
*/
static void Bsp_Uart2_DMA_Init(void)
{	
    DMA_InitType DMA_InitStructure;
	memset(&DMA_InitStructure, 0, sizeof(DMA_InitStructure));	

	/* 使能对应时钟 */
    RCC_EnableAHBPeriphClk(RCC_AHB_PERIPH_DMA, ENABLE);
	
	// DMA Configuration
    DMA_InitStructure.PeriphDataSize = DMA_PERIPH_DATA_SIZE_BYTE;
    DMA_InitStructure.MemDataSize    = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.Priority       = DMA_PRIORITY_VERY_HIGH;
    DMA_InitStructure.Mem2Mem        = DMA_M2M_DISABLE;
	
#if __UART2_DMA_RXEN
    DMA_DeInit(UART2_RX_DMA_CHANNEL);
    DMA_InitStructure.PeriphAddr     = UART2_DAT_Base;
    DMA_InitStructure.MemAddr        = (uint32_t)(UART2_Rx.Buf);		// 目标基地址
    DMA_InitStructure.Direction      = DMA_DIR_PERIPH_SRC;				// 从外设到存储器的数据传输
    DMA_InitStructure.BufSize    	 = UART2_RX_BUF_SIZE;				// 接收数据大小
    DMA_InitStructure.PeriphInc      = DMA_PERIPH_INC_DISABLE;			// 指定外设地址寄存器是否递增
    DMA_InitStructure.DMA_MemoryInc  = DMA_MEM_INC_ENABLE;	
    DMA_InitStructure.CircularMode   = DMA_MODE_CIRCULAR;				//指定DMAy通道循环工作模式。
    DMA_RequestRemap(DMA_REMAP_USART2_RX, DMA, UART2_RX_DMA_CHANNEL, ENABLE);
    DMA_Init(UART2_RX_DMA_CHANNEL, &DMA_InitStructure);					// 配置	
    DMA_EnableChannel(UART2_RX_DMA_CHANNEL, ENABLE);					// 通道使能
    USART_EnableDMA(USART2, USART_DMAREQ_RX, ENABLE);					// 接收器DMA通信开始
#endif

#if __UART2_DMA_TXEN
    DMA_DeInit(UART2_TX_DMA_CHANNEL);
    DMA_InitStructure.PeriphAddr     = UART2_DAT_Base;
    DMA_InitStructure.MemAddr        = (uint32_t)(UART2_Tx.Buf);
    DMA_InitStructure.Direction      = DMA_DIR_PERIPH_DST;				// 从存储器到外设的数据传输
    DMA_InitStructure.BufSize        = 0;
    DMA_InitStructure.PeriphInc      = DMA_PERIPH_INC_DISABLE;			// 指定外设地址寄存器是否递增
    DMA_InitStructure.DMA_MemoryInc  = DMA_MEM_INC_ENABLE;
    DMA_InitStructure.CircularMode   = DMA_MODE_NORMAL;					//指定DMAy通道标准工作模式。
    DMA_RequestRemap(DMA_REMAP_USART2_TX, DMA, UART2_TX_DMA_CHANNEL, ENABLE);
    DMA_Init(UART2_TX_DMA_CHANNEL, &DMA_InitStructure);					// 配置
    DMA_EnableChannel(UART2_TX_DMA_CHANNEL, DISABLE);
	USART_EnableDMA(USART2, USART_DMAREQ_TX, DISABLE);					// 发送器DMA通信关闭	
    DMA_ConfigInt(UART2_TX_DMA_CHANNEL, DMA_INT_TXC, ENABLE);
	
	// 清除传送通道完成标志
	DMA_ClrIntPendingBit(DMA_INT_TXC5, DMA); 
	// 配置中断优先级
    HAL_NVIC_Enable(DMA_Channel5_IRQn);
#endif	
}
#endif


/**
* @brief  Bsp_Uart2_Init(void)
* @param  None
* @retval None
*/
void Bsp_Uart2_Init(void)
{	
	USART_InitType USART_InitStructure; 
	GPIO_InitType  gpiox;
	GPIO_InitStruct(&gpiox);	
	
	/* config gpioa pin2 (Tx) */
	gpiox.GPIO_Mode = GPIO_MODE_AF_PP;
	gpiox.GPIO_Pull = GPIO_NO_PULL;
	gpiox.GPIO_Speed = GPIO_SPEED_HIGH;
	gpiox.GPIO_Current = GPIO_DC_HIGH;
	gpiox.GPIO_Alternate = GPIO_AF4_USART2;
	gpiox.Pin = UART2_TX_PIN;
    GPIO_InitPeripheral(UART2_TX_PORT, &gpiox);

	/* config gpioa pin3 (Rx) */
	gpiox.GPIO_Mode = GPIO_MODE_AF_PP;
	gpiox.GPIO_Pull = GPIO_PULL_UP;
	gpiox.GPIO_Speed = GPIO_SPEED_HIGH;
	gpiox.GPIO_Current = GPIO_DC_HIGH;
	gpiox.GPIO_Alternate = GPIO_AF4_USART2;
	gpiox.Pin = UART2_RX_PIN;
    GPIO_InitPeripheral(UART2_RX_PORT, &gpiox);

	/* 使能对应时钟 */
	RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_USART2, ENABLE);

	/* UART2配置 */	
	USART_InitStructure.BaudRate            = UART2_BAUD;
    USART_InitStructure.WordLength          = USART_WL_8B;
    USART_InitStructure.StopBits            = USART_STPB_1;
    USART_InitStructure.Parity              = USART_PE_NO;
    USART_InitStructure.HardwareFlowControl = USART_HFCTRL_NONE;
    USART_InitStructure.Mode                = USART_MODE_RX | USART_MODE_TX;
    USART_Init(USART2, &USART_InitStructure);	
    USART_Enable(USART2, ENABLE);

// Rx DMA
#if __UART2_DMA_EN & __UART2_DMA_RXEN
	// 清除Rx超时标志
	
	// 使能Rx超时中断	
	 USART_ConfigInt(USART2, USART_INT_IDLEF, ENABLE);
#else
	// 清除 接收缓存区非空标志
	 USART_ClrFlag(USART2, USART_FLAG_RXDNE);
	// 使能USART 接收缓存区非空中断	
	 USART_ConfigInt(USART2, USART_INT_RXDNE, ENABLE);
#endif

// Tx DMA
#if __UART2_DMA_EN & __UART2_DMA_TXEN
#else
	// 清除 发送缓存区空标志
	
	// 使能USART 发送缓存区空中断<发送数据时再开启>	
//	 USART_ConfigInt(USART2, USART_INT_TXDE, ENABLE);
#endif

// DMA
#if __UART2_DMA_EN
	// DMA
	Bsp_Uart2_DMA_Init();
#endif		
	
	// 配置中断优先级
    HAL_NVIC_Enable(USART2_IRQn);	
	
	// 配置发送与接收缓存区
	Bsp_Uart2_Tx_Init();
	Bsp_Uart2_Rx_Init();

}


#if __UART2_DMA_EN & __UART2_DMA_TXEN
/**
* @brief  这个函数处理DMA通道中断请求.
* @param  None
* @return None
*/
void DMA1_Channel5_IRQHandler_cb(void)
{	
		
	// 查看缓存区是否还有数据
	if (UART2_Tx.ListRing.Index_Out == UART2_Tx.ListRing.Index_In)
	{
		UART2_Tx.Is_Transmitting = 0;
	}
	else 
	{
		volatile uint32_t DMA_Tx_Len; 
				
		// 关闭 UART_DMA访问通道
		USART_EnableDMA(USART2, USART_DMAREQ_TX, DISABLE);					// 发送器DMA通信关闭	
		// 关闭 DMAx通道
		DMA_EnableChannel(UART2_TX_DMA_CHANNEL, DISABLE);
		
		//
		if (UART2_Tx.ListRing.Index_Out < UART2_Tx.ListRing.Index_In)
		{
			// 根据不同MCU平台需要是否 <-1>
			DMA_Tx_Len = UART2_Tx.ListRing.Index_In - UART2_Tx.ListRing.Index_Out;
			
			UART2_TX_DMA_CHANNEL->MADDR = (uint32_t)(UART2_Tx.ListRing.pBuf) + UART2_Tx.ListRing.Index_Out;
			UART2_TX_DMA_CHANNEL->TXNUM = DMA_Tx_Len;
			
			UART2_Tx.ListRing.Index_Out = UART2_Tx.ListRing.Index_In;
		}
		else
		{
			// 根据不同MCU平台需要是否 <-1>
			DMA_Tx_Len = UART2_TX_BUF_SIZE - UART2_Tx.ListRing.Index_Out;
			
			UART2_TX_DMA_CHANNEL->MADDR = (uint32_t)(UART2_Tx.ListRing.pBuf) + UART2_Tx.ListRing.Index_Out;
			UART2_TX_DMA_CHANNEL->TXNUM = DMA_Tx_Len;
			
			UART2_Tx.ListRing.Index_Out = 0;
		}

		// 开启 DMAx通道
		DMA_EnableChannel(UART2_TX_DMA_CHANNEL, ENABLE);
		// 开启 UART_DMA访问通道
		USART_EnableDMA(USART2, USART_DMAREQ_TX, ENABLE);
	}
}
#endif

#if __UART2_DMA_EN & __UART2_DMA_RXEN

#endif


/**
* @brief  串口1中断
* @param  None
* @return None
*/
void HAL_UART2_IRQHandler_cb(void)
{	
#if __UART2_DMA_EN & __UART2_DMA_TXEN
#else	
	/* USART 发送缓存区空中断 */
	if (USART_GetIntStatus(USART2, USART_INT_TXDE) != RESET)
	{
		/* 清除 发送缓存区空中断标志 */
		// 将队列所有数据发出
		Bsp_Uart2_Tx_Byte_Isr();
	}	
#endif
	
#if __UART2_DMA_EN & __UART2_DMA_RXEN	
	/* USART 空闲中断 */
	if (USART_GetIntStatus(USART2, USART_INT_IDLEF) != RESET)
	{
		/* 清除 超时中断标志 <软件先读 USART_STS，再读 USART_DAT 可清除该位>*/
		uint8_t byte = USART2->DAT;		
		
		// 接收缓存区环形表更新索引值 *此处减一需要根据每家MCU DMA不同针对处理
		UART2_Rx.ListRing.Index_In = UART2_RX_BUF_SIZE - DMA_GetCurrDataCounter(UART2_RX_DMA_CHANNEL);
	}
#else	
	/* USART 接收中断 */
	if (USART_GetIntStatus(USART2, USART_INT_RXDNE) != RESET)
	{
		/* 清除 接收中断标志 <软件可以通过对该位写 0 或读 USART_DAT 寄存器来将该位清 0>*/
		USART_ClrIntPendingBit(USART2, USART_INT_RXDNE);	
		
		uint8_t byte = USART2->DAT;
		// 数据解析
		if(UART2_Rx.Analyze_CB != NULL)
		{
			UART2_Rx.Analyze_CB(byte);
		}	
		else
		{
			Q_ERROR();
		}
	}
#endif
}


/**
* @brief  Bsp_Uart2_Task 
* @param  None
* @return None
*/
void Bsp_Uart2_Task(void)
{

}







#if UART2_PRINTF_EN == 1

	/**
	* @brief  Retargets the C library printf function to the USART.
	* @param  None
	* @retval None
	*/
	int fputc(int ch, FILE *f)
	{	
	  /* Place your implementation of fputc here */
	  /* e.g. write a character to the EVAL_COM1 and Loop until the end of transmission */
		while (!(UART2->STAT & (UART_STAT_TFEMPTY)))	// Tx FIFO empty
		{
			
		}
		UART2->TXDATA = ch;					
		return ch;
	}

	/**
	* @brief  Retargets the C library scanf,getchar function to the USART.
	* @param  None
	* @retval None
	*/
	int fgetc(FILE *f)
	{
		/*wait uart input data*/
		while (!(UART2->STAT & (UART_STAT_RFNEMPTY)))
		{
			
		}
		return (uint8_t)(UART2->RXDATA & 0xFF);
	}

#endif
