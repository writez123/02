/**
 * @file        Cdd_Icu.h
 * @brief       传感器 PWM 输入捕获 CDD（T1/T2/S/P 四路）
 * @version     V1.0.0
 * @date        2026-12-12
 * @note        依据 doc/HSI：
 *              T1 = FTU5_CH4 (2kHz, 12.5%~87.5%)，T2 = FTU5_CH5 (2kHz)
 *              S  = FTU7_CH0 (200Hz)，P = FTU0_CH5 (1kHz)
 */

#ifndef CDD_ICU_H
#define CDD_ICU_H

#include "Std_Types.h"

/* PWM 输入信号索引 */
typedef enum
{
    CDD_ICU_TORQUE_T1 = 0U,
    CDD_ICU_TORQUE_T2,
    CDD_ICU_ANGLE_S,
    CDD_ICU_ANGLE_P,
    CDD_ICU_SIGNAL_MAX
} Cdd_Icu_SignalType;

/* 占空比结果：千分比（0~1000 对应 0.0%~100.0%） */
typedef struct
{
    uint16 DutyPermille;
    uint32 FrequencyHz;
} Cdd_Icu_DutyType;

void    Cdd_Icu_Init(void);
uint8   Cdd_Icu_ReadDuty(Cdd_Icu_SignalType Signal, Cdd_Icu_DutyType *ResultPtr);
void    Cdd_Icu_MainFunction(void);

#endif /* CDD_ICU_H */
