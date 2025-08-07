/**
@file    Deerma_rx.c
@brief   This file provides the Deermaunication code
@author  Application-Suzhou Team
@version 2022-08-18, V1.0.0
Copyright (C), 2022-2030, Allen.Bi
**/
/* Includes ------------------------------------------------------------------*/
#include "Deerma_rx.h"
#include "drv_pwm.h"
#include "Deerma.h"
/* Private define    ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
Deerma_Rx_t Deerma_Rx = {0};
bool Frame_RxOk_Flag;
static uint8_t led_command = 0;
/* Private function prototypes -----------------------------------------------*/
static void Deerma_Rx_Frame_Analyze_Dirty(void);

typedef enum {
    Rx_LED_OFF = 0x00, // 控制命令
    Rx_LED_ON = 0x01,
    Rx_LED_FLASH_SLOW = 0x02,
    Rx_LED_FLASH_MIDDLE = 0x03,
    Rx_LED_FLASH_FAST = 0x04,
    Rx_LED_Breathe = 0x05,
} Rx_Led_state_t;

/**
 * @brief  Deerma_Rx_Init
 * @note   None
 * @param  None
 * @retval None
 */
void Deerma_Rx_Init(void)
{
    ///// 初始化数据
    Deerma_Rx.State = DeermaRxState_Head;
}

/**
 * @brief  Deerma_Rx_Clear
 * @note   状态清除
 * @param  None
 * @retval None
 */
void Deerma_Rx_Clear(void)
{
    Deerma_Rx.State = DeermaRxState_Head;
}

/**
 * @brief  Deerma_Rx_Byte_Analyze
 * @note   字节解析
 * @param  None
 * @retval None
 */
void Deerma_Rx_Byte_Analyze(uint8_t RxByte)
{
    Deerma_Rx.Byte_Tick = 0;

    // 字节解析
    switch (Deerma_Rx.State)
    {
    case DeermaRxState_Head:
        if (RxByte != DEERMA_UART_HEAD)
        {
            Deerma_Rx_Clear();
        }
        else
        {
            Deerma_Rx.State = DeermaRxState_AddrTx;
        }
        break;

    case DeermaRxState_AddrTx:
        Deerma_Rx.Frame.AddrTx = RxByte;
        Deerma_Rx.State = DeermaRxState_AddrRx;
        break;

    case DeermaRxState_AddrRx:
        Deerma_Rx.Frame.AddrRx = RxByte;
        Deerma_Rx.State = DeermaRxState_Cmd;
        break;

    case DeermaRxState_Cmd:
        Deerma_Rx.Frame.Cmd = RxByte;
        Deerma_Rx.State = DeermaRxState_DataLenH;
        break;

    case DeermaRxState_DataLenH:
        Deerma_Rx.Frame.DataLenH = RxByte;
        Deerma_Rx.Frame.DataLen = RxByte * 0x100;
        Deerma_Rx.State = DeermaRxState_DataLenL;
        break;

    case DeermaRxState_DataLenL:
        Deerma_Rx.Frame.DataLenL = RxByte;
        Deerma_Rx.Frame.DataLen += RxByte;
        if (Deerma_Rx.Frame.DataLen == 0)
        { // 长度0
            Deerma_Rx.State = DeermaRxState_Crc8;
        }
        else if (Deerma_Rx.Frame.DataLen <= DEERMA_RX_FRAME_DATA_BUF_SIZE)
        { // 长度合适
            Deerma_Rx.Index = 0;
            Deerma_Rx.State = DeermaRxState_Data;
        }
        else
        { // 长度过大
            Deerma_Rx_Clear();
        }
        break;

    case DeermaRxState_Data:
        Deerma_Rx.Frame.Data.Buf[Deerma_Rx.Index++] = RxByte;
        if (Deerma_Rx.Index == Deerma_Rx.Frame.DataLen)
        {
            Deerma_Rx.State = DeermaRxState_Crc8;
        }
        break;

    case DeermaRxState_Crc8:
        Deerma_Rx.Frame.Crc8 = RxByte;
        Deerma_Rx_Clear();
#if __MODULE_DEERMA_DMAANALYZE
        Deerma_Rx_Frame_Check();
#else
        Frame_RxOk_Flag = true;
#endif
        break;

    default:
        break;
    }
}

/**
 * @brief  Deerma_Rx_Frame_Check
 * @note   帧检查
 * @param  None
 * @retval None
 */
void Deerma_Rx_Frame_Check(void)
{
    uint8_t i;
    //////// 验证 CRC8

    //////// 验证 校验和
    Deerma_Rx.Crc8 = Deerma_Rx.Frame.AddrTx + Deerma_Rx.Frame.AddrRx + Deerma_Rx.Frame.Cmd + Deerma_Rx.Frame.DataLenH + Deerma_Rx.Frame.DataLenL;
    for (i = 0; i < Deerma_Rx.Frame.DataLen; i++)
    {
        Deerma_Rx.Crc8 += Deerma_Rx.Frame.Data.Buf[i];
    }

    if (Deerma_Rx.Frame.Crc8 != Deerma_Rx.Crc8)
    {
#if __DEERMACRC
        if (Deerma_Rx.Frame.Crc8 != 0x00)
#endif
        {
            return;
        }
    }

    //////// 验证地址
    if ((Deerma_Rx.Frame.AddrTx == UART_ADDR_BMS) && (Deerma_Rx.Frame.AddrRx == UART_ADDR_DIRTY))
    {
        Deerma_Rx_Frame_Analyze_Dirty();
    }
    else
    {
        return;
    }
}

/**
 * @brief  Deerma_Rx_Frame_Analyze_Dirty
 * @note   帧解析
 * @param  None
 * @retval None
 */
static void Deerma_Rx_Frame_Analyze_Dirty(void)
{
    // 清除通讯异常信息
    Deerma_Rx.Frame_Tick = 0;
    Deerma_Rx.Error = DeermaRxError_None;
    //////// 获取数据
    switch (Deerma_Rx.Frame.Cmd)
    {
    // 控制
    case DeermaCmd_Ctrl:
        led_command = Deerma_Rx.Frame.Data.Member.Led_Ctrl;
        switch (led_command)
        {
        case Rx_LED_OFF: // 协议 0: 熄灭
            Led_Mode_Set(LED_OFF);
            break;

        case Rx_LED_ON: // 协议 1: 常亮
            Led_Mode_Set(LED_ON);
            break;

        case Rx_LED_FLASH_SLOW: // 协议 2: 慢闪
            Led_Mode_Set(LED_FLASH_SLOW);
            break;

        case Rx_LED_FLASH_MIDDLE: // 协议 3: 中闪
            Led_Mode_Set(LED_FLASH_MIDDLE);
            break;

        case Rx_LED_FLASH_FAST: // 协议 4: 快闪
            Led_Mode_Set(LED_FLASH_FAST);
            break;

        case Rx_LED_Breathe: // 协议 5: 呼吸
            Led_Mode_Set(LED_Breathe);
            break;

        default:
            // 如果收到未知的命令，可以默认设置为关闭，确保安全
            Led_Mode_Set(LED_OFF);
            break;
        }
        break;

    default:
        break;
    }

    Deerma_PrintFrame();
}
