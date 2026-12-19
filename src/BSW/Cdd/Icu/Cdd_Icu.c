/**
 * @file        Cdd_Icu.c
 * @brief       传感器 PWM 输入捕获 CDD 实现骨架
 * @version     V1.0.0
 * @date        2026-12-12
 * @note        骨架文件：基于 MCAL Icu 的 Icu_GetDutyCycleValues / Icu_GetTimeElapsed 读取
 *              T1/T2/S/P 四路 PWM 的占空比与频率，需按 Init_Package.c 中已启动的通道绑定结果。
 */

#include "Cdd_Icu.h"
#include "Icu.h"

static Cdd_Icu_DutyType Cdd_Icu_Results[CDD_ICU_SIGNAL_MAX];

void Cdd_Icu_Init(void)
{
    uint8 i;

    for (i = 0U; i < (uint8)CDD_ICU_SIGNAL_MAX; i++)
    {
        Cdd_Icu_Results[i].DutyPermille = 0U;
        Cdd_Icu_Results[i].FrequencyHz = 0U;
    }
    /* 开启输入捕获 */
    Icu_StartSignalMeasurement(IcuConf_IcuChannel_PWM_T1);
    Icu_StartSignalMeasurement(IcuConf_IcuChannel_PWM_T2);
    Icu_StartSignalMeasurement(IcuConf_IcuChannel_PWM_S);
    Icu_StartSignalMeasurement(IcuConf_IcuChannel_PWM_P);
}

uint8 Cdd_Icu_ReadDuty(Cdd_Icu_SignalType Signal, Cdd_Icu_DutyType *ResultPtr)
{
    uint8 ret = 1U;

    if (((uint8)Signal < (uint8)CDD_ICU_SIGNAL_MAX) && (ResultPtr != NULL_PTR))
    {
        *ResultPtr = Cdd_Icu_Results[(uint8)Signal];
        ret = 0U;
    }
    return ret;
}

void Cdd_Icu_MainFunction(void)
{
    /* TODO: 调用 Icu_GetDutyCycleValues() 读取 PWM_T1/PWM_T2/PWM_S/PWM_P 占空比，
             按 ActiveTime/PeriodTime 换算为千分比，并计算频率填入 Cdd_Icu_Results */
}
