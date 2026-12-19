/**
 * @file        Sent.h
 * @brief       SENT 传感器接口 CDD（SENTRX0_0~3）
 * @version     V1.0.0
 * @date        2026-12-12
 * @note        依据 doc/HSI：4 路 SENT 接口（PTB10/PTB8/PTA1/PTA0），
 *              用于扭矩 T1/T2 与角度信号输入。FC7240 MCAL 无独立 Sent 模块，
 *              本 CDD 基于 Gpt/Icu 实现 SENT 协议解析，需按 SENT 帧格式补齐。
 */

#ifndef SENT_H
#define SENT_H

#include "Std_Types.h"

/* SENT 通道定义（对应 HSI SENTRX0_0~3） */
typedef enum
{
    SENT_CHANNEL_0 = 0U,    /* SENTRX0_0 / PTB10 / SENT_T1_DSP */
    SENT_CHANNEL_1,         /* SENTRX0_1 / PTB8  / SENT_T2_DSP */
    SENT_CHANNEL_2,         /* SENTRX0_2 / PTA1  / SENT_T3_DSP */
    SENT_CHANNEL_3,         /* SENTRX0_3 / PTA0  / SENT_T4_DSP */
    SENT_CHANNEL_MAX
} Sent_ChannelType;

/* SENT 通道状态 */
typedef enum
{
    SENT_STATUS_OK = 0U,
    SENT_STATUS_NO_DATA,
    SENT_STATUS_CRC_ERROR,
    SENT_STATUS_FAST_ERROR
} Sent_StatusType;

/* SENT 解析结果：12 位数据 + 状态 */
typedef struct
{
    uint16 Data;
    Sent_StatusType Status;
} Sent_FrameType;

void    Sent_Init(void);
void    Sent_DeInit(void);
uint8   Sent_ReadChannel(Sent_ChannelType Channel, Sent_FrameType *FramePtr);
void    Sent_MainFunction(void);

#endif /* SENT_H */
