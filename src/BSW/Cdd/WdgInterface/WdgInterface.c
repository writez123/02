/*
 * WdgInterface.c
 *
 *  Created on: 2024-12-10
 *      Author: xjh
 *  Ported   : TC333 -> FC7240 (DFGH01)
 *   1. GptConf_GptChannelConfiguration_Wdg_Timer -> GptConf_GptChannelConfiguration_GptChannel_WDG
 *   2. FC7240 无 SMU，Smu_SetAlarmStatus 移除；超时安全动作改为请求 PMIC 进入安全状态
 *      （由 CpApErrorReaction 统一处理），不再直接操作硬件看门狗引脚
 *   3. 硬件喂狗 Refresh_Window_Watchdog_WWD() 已在 1ms OS Task (Rte.c) 中统一调用，
 *      本文件禁止重复调用，否则会破坏 500Hz 窗口时序
 *   4. 看门狗使能与模式通过 PMIC 全局变量 EN_Refresh_Window_Watchdog_u8p0 控制
 */

#include "WdgInterface.h"
#include "pmic.h"
#include "Gpt.h"


static uint16 Wdg_TriggerCunter = WDG_TIMEOUT_MS;
boolean Wdg_Disable = TRUE;
static boolean Wdg_SafetyActionPending = FALSE;   /* 超时安全动作请求标志 */

Std_ReturnType Wdg_SetMode(WdgIf_ModeType Mode)
{
    Std_ReturnType ret = E_OK;

    switch (Mode)
    {
        case WDGIF_OFF_MODE:
            /* 关闭喂狗：PMIC 窗口看门狗不再被服务，超时后由 PMIC 触发复位 */
            EN_Refresh_Window_Watchdog_u8p0 = 0U;
            Wdg_Disable = TRUE;
            break;
        case WDGIF_FAST_MODE:
            /* 快速模式：使能 PMIC 硬件喂狗（1ms Task 中服务），缩短监控窗口 */
            EN_Refresh_Window_Watchdog_u8p0 = 1U;
            Wdg_Disable = FALSE;
            Wdg_TriggerCunter = WDG_TIMEOUT_MS;
            break;
        case WDGIF_SLOW_MODE:
            /* 慢速模式沿用同一硬件喂狗，仅放宽软件触发条件 */
            EN_Refresh_Window_Watchdog_u8p0 = 1U;
            Wdg_Disable = FALSE;
            Wdg_TriggerCunter = WDG_TIMEOUT_MS;
            break;
        default:
            ret = E_NOT_OK;
            break;
    }
    return ret;
}

void Wdg_SetTriggerCondition(uint16 Timeout)
{
    Wdg_TriggerCunter = Timeout;
    if(0u == Timeout)
    {
        Gpt_StopTimer(GptConf_GptChannelConfiguration_GptChannel_WDG);
        /* 请求安全动作：具体下电/复位策略由 CpApErrorReaction 统一处理 */
        Wdg_SafetyActionPending = TRUE;
    }
}

void Wdg_Trigger(void)
{
    if(FALSE == Wdg_Disable)
    {
        if(Wdg_TriggerCunter > 0u)
        {
            Wdg_TriggerCunter--;
        }
    }
    else
    {
        Wdg_TriggerCunter = WDG_TIMEOUT_MS;
    }

    if(0u == Wdg_TriggerCunter)
    {
        Gpt_StopTimer(GptConf_GptChannelConfiguration_GptChannel_WDG);
        /* 超时安全动作请求：FC7240 无 SMU，改为置位请求标志，
           由上层错误处理 SWC 查询并执行安全状态切换 */
        Wdg_SafetyActionPending = TRUE;
    }
    /* 注意：禁止在此调用 Refresh_Window_Watchdog_WWD()，
       硬件喂狗已在 1ms Task (Rte.c:3048) 统一执行 */
}

void Wdg_Notification(void)
{
    Wdg_Trigger();
}

boolean Wdg_GetSafetyActionPending(void)
{
    return Wdg_SafetyActionPending;
}

void Wdg_ClearSafetyActionPending(void)
{
    Wdg_SafetyActionPending = FALSE;
}
