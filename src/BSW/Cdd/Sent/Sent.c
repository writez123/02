/**
 * @file        Sent.c
 * @brief       SENT 传感器接口 CDD 实现骨架
 * @version     V1.0.0
 * @date        2026-12-12
 * @note        骨架文件：SENT 帧同步/解码/CRC 校验逻辑需按 SAE J2716 与传感器协议补齐。
 *              FC7240 MCAL 无独立 Sent 模块，实际采集需绑定 Gpt/Icu 通道与捕获回调。
 */

#include "Sent.h"

/* ================================================================
 *  内部数据结构
 * ================================================================ */
typedef struct
{
    Sent_FrameType Frame;
    uint16 RawTicks;
    boolean Updated;
} Sent_ChannelStateType;

static Sent_ChannelStateType Sent_Channels[SENT_CHANNEL_MAX];
static boolean Sent_Initialized = FALSE;

/* ================================================================
 *  生命周期
 * ================================================================ */
void Sent_Init(void)
{
    uint8 i;

    for (i = 0U; i < (uint8)SENT_CHANNEL_MAX; i++)
    {
        Sent_Channels[i].Frame.Data = 0U;
        Sent_Channels[i].Frame.Status = SENT_STATUS_NO_DATA;
        Sent_Channels[i].RawTicks = 0U;
        Sent_Channels[i].Updated = FALSE;
    }
    Sent_Initialized = TRUE;

    /* TODO: 初始化 4 路 SENT 对应的 Gpt/Icu 通道并使能捕获中断；
             注册捕获回调，在回调中记录脉冲下降沿时间差 */
}

void Sent_DeInit(void)
{
    Sent_Initialized = FALSE;
    /* TODO: 停止并释放 Gpt/Icu 通道 */
}

/* ================================================================
 *  数据读取
 * ================================================================ */
uint8 Sent_ReadChannel(Sent_ChannelType Channel, Sent_FrameType *FramePtr)
{
    uint8 ret = 1U;

    if ((TRUE == Sent_Initialized) &&
        ((uint8)Channel < (uint8)SENT_CHANNEL_MAX) &&
        (FramePtr != NULL_PTR))
    {
        *FramePtr = Sent_Channels[(uint8)Channel].Frame;
        ret = 0U;
    }
    return ret;
}

/* ================================================================
 *  周期任务：帧解析
 * ================================================================ */
void Sent_MainFunction(void)
{
    uint8 i;
    Sent_ChannelStateType *StatePtr;

    if (TRUE != Sent_Initialized)
    {
        return;
    }

    for (i = 0U; i < (uint8)SENT_CHANNEL_MAX; i++)
    {
        StatePtr = &Sent_Channels[i];

        if (TRUE == StatePtr->Updated)
        {
            StatePtr->Updated = FALSE;

            /* TODO: 按 SENT 帧结构解析 RawTicks：
                     同步/连续脉冲 -> 状态位 -> 12 位数据半字节 -> CRC 校验；
                     校验通过写 Frame.Data 并置 Frame.Status = SENT_STATUS_OK，
                     否则置 SENT_STATUS_CRC_ERROR / FAST_ERROR */
            StatePtr->Frame.Status = SENT_STATUS_NO_DATA;
        }
    }
}
