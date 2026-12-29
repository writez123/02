/**
 * @file    prdrv_sz9310_port.c
 * @brief   SZ9310 预驱平台适配钩子实现（MCU 抽象层）
 *
 * 提供 prdrv_sz9310.h 中声明的 4 个钩子：
 *  - PreDriver_PortDelayUs    : 基于 OS SysTick 计数的微秒级忙等
 *  - PreDriver_PortPwmSafeOff : 封波（FTU1 六路栅极 PWM 置空闲电平）
 *  - PreDriver_PortIsSupplyReady : 母线电压（VBAT）是否在 5.5 ~ 50 V 工作窗口
 *  - PreDriver_PortReadDiagPin   : 读取 DRIVER_FAULTn（PTE14，低有效）
 */
#include "Std_Types.h"
#include "prdrv_sz9310.h"
#include "prdrv_sz9310_cfg.h"

#include "Dio.h"
#include "Pwm.h"
#include "Adc_Api.h"

/* SysTick 当前值寄存器（只读，不改变 OS 的 SysTick 配置） */
#define PREDRV_PORT_SYSTICK_CVR \
    (*((volatile uint32 *)(PREDRV_PORT_SYSTICK_BASE + PREDRV_PORT_SYSTICK_CVR_OFFSET)))

/* -------------------------------------------------------------------------- */
/* 微秒延时                                                                   */
/* -------------------------------------------------------------------------- */

/**
 * @brief  微秒级忙等延时
 * @param  DelayUs 延时时间（us）
 * @note   读取 OS SysTick 当前计数值（向下计数）累计经过的计数，不修改 SysTick 配置。
 *         若被中断/任务抢占，延时只会变长，不会变短。
 */
void PreDriver_PortDelayUs(uint32 DelayUs)
{
    uint32 elapsedTicks = 0u;
    uint32 targetTicks;
    uint32 prevCvr;
    uint32 currCvr;

    if (DelayUs == 0u)
    {
        return;
    }

    targetTicks = DelayUs * PREDRV_PORT_SYSTICK_TICKS_PER_US;
    prevCvr = PREDRV_PORT_SYSTICK_CVR;

    while (elapsedTicks < targetTicks)
    {
        currCvr = PREDRV_PORT_SYSTICK_CVR;
        if (currCvr <= prevCvr)
        {
            elapsedTicks += (prevCvr - currCvr);
        }
        else
        {
            /* 计数到 0 后重装，跨过了一次回绕 */
            elapsedTicks += (prevCvr + PREDRV_PORT_SYSTICK_MODULO) - currCvr;
        }
        prevCvr = currCvr;
    }
}

/* -------------------------------------------------------------------------- */
/* 封波                                                                       */
/* -------------------------------------------------------------------------- */

/**
 * @brief  封锁 MCU 侧的栅极 PWM 输出
 * @note   将 FTU1 已配置的 PWM 通道置为空闲电平。Pwm 配置中实际生效的
 *         栅极通道为 PwmChannel_2/4/6，后续硬件映射确认后在此增补。
 */
void PreDriver_PortPwmSafeOff(void)
{
    Pwm_SetOutputToIdle(PwmConf_PwmChannel_PwmChannel_2);
    Pwm_SetOutputToIdle(PwmConf_PwmChannel_PwmChannel_4);
    Pwm_SetOutputToIdle(PwmConf_PwmChannel_PwmChannel_6);
}

/* -------------------------------------------------------------------------- */
/* 供电就绪                                                                   */
/* -------------------------------------------------------------------------- */

/**
 * @brief  判断 VBAT 是否已进入 SZ9310 工作范围
 * @return 1 = 供电就绪（5.5 ~ 50 V）；0 = 未就绪
 */
uint8 PreDriver_PortIsSupplyReady(void)
{
    uint16 vbatMv = Adc_Api_GetBusVolt_u16p10();
    uint8  ready = 0u;

    if ((vbatMv >= PREDRV_PORT_VBAT_MIN_MV) && (vbatMv <= PREDRV_PORT_VBAT_MAX_MV))
    {
        ready = 1u;
    }
    return ready;
}

/* -------------------------------------------------------------------------- */
/* DIAG 引脚                                                                  */
/* -------------------------------------------------------------------------- */

/**
 * @brief  读取 SZ9310 DIAG 引脚（DRIVER_FAULTn，PTE14）
 * @return 1 = 高电平（无故障）；0 = 低电平（故障）
 */
uint8 PreDriver_PortReadDiagPin(void)
{
    uint8 pinHigh = 0u;

    if (STD_HIGH == Dio_ReadChannel((Dio_ChannelType)DioConf_DioChannel_DRIVER_FAULTn))
    {
        pinHigh = 1u;
    }
    return pinHigh;
}
