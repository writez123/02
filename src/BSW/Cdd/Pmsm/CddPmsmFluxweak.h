#ifndef CDDPMSMFLUXWEAK_H_
#define CDDPMSMFLUXWEAK_H_

#include "Std_Types.h"
#include "CddPmsmFoc.h"
#include "Rte_Type.h"

#define SPTABLE_SIZE_MAX 20
#define ONE_OVER_TWO_POWER_TEN (float32)(0.0009765625) // 1/1024
#define ASSIST_EFFICIENCY_CONST (float32)(0.85)
#define ASSIST_MOTOR_2_NM_IQ_AMP_CONST (float32)(ASSIST_MOTOR_TORQUE_CONST)
#define ASSIST_NM_2_MOTOR_IQ_AMP_CONST (float32)(1 / ASSIST_MOTOR_2_NM_IQ_AMP_CONST)

typedef struct
{
    uint16 PowerFactor1[SPTABLE_SIZE_MAX];
    uint16 PowerFactor2[SPTABLE_SIZE_MAX];
    uint16 PowerFactor3[SPTABLE_SIZE_MAX];
} FluxweakTable_PowerFactorDataType;

typedef struct
{
    uint16 Speed1[SPTABLE_SIZE_MAX];
    uint16 Speed2[SPTABLE_SIZE_MAX];
    uint16 Speed3[SPTABLE_SIZE_MAX];
} FluxweakTable_SpeedDataType;

extern uint16 FluxweakTable_TorqueFactor[SPTABLE_SIZE_MAX];

// void Fluxweak_Compensate
// (   
//     FluxweakTable_PowerFactorDataType *FluxWeakFspTablePowerFactor,
//     FluxweakTable_SpeedDataType *FluxWeakFspTableSpeed, 
//     uint16* FluxWeakFspTableVsLimit,
//     float32* TorqueFactor_f32p0_ptr,
//     sint16 Speed_s16p0,
//     sint32 Te_s32p0, 
//     float32 *IqrefFlux_f32p0_ptr, 
//     float32 *IdrefFlux_f32p0_ptr, 
//     sint16 Com_Vehicle_s16p0
// );
void CddPmsm_FluxweakCompensate
(
    FluxweakTable_PowerFactorDataType *FluxWeakFspTablePowerFactor_ptr, 
    FluxweakTable_SpeedDataType *FluxWeakFspTableSpeed_ptr, 
    uint16 *FluxWeakFspTableVsLimit_u16p6_ptr, 
    uint16 VehicleSpeed_u16p6, 
    sint16 SpeedRpm_s16p0, 
    sint16 RequestTorque_s16p10, 
    sint16 *AimTorque_s16p10_ptr, 
    float32 *IqRefFlux_f32p0_ptr, 
    float32 *IdRefFlux_f32p0_ptr
);

#endif

