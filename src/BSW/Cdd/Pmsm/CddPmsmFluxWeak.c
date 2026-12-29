#include "CddPmsmFluxweak.h"
#include <math.h>
#include <stdlib.h>
#include "Motor_Cfg.h"

/*******************************************************************************
 * 线性查表插值（替代原工程 LUT.h 中的 IntplVarXY_u16_u16Xu16Y_Cnt）
 * TableX 为自变量轴，TableY 为因变量轴，Size 为表长度，input 为查表输入
 *******************************************************************************/
static uint16 IntplVarXY_u16_u16Xu16Y_Cnt(const uint16 *TableX, const uint16 *TableY, uint16 Size, uint16 input)
{
    uint16 output = 0u;
    uint16 index = 0u;
    sint32 diffY = 0;
    sint32 diffX = 0;
    sint32 diffXinput = 0;
    sint32 tmpout1 = 0;
    sint32 tmpout2 = 0;

    if (input <= TableX[0])
    {
        output = TableY[0];
    }
    else if (input >= TableX[Size - 1u])
    {
        output = TableY[Size - 1u];
    }
    else
    {
        while (TableX[index + 1u] < input)
        {
            index++;
        }
        diffY = (sint32)TableY[index + 1u] - (sint32)TableY[index];
        diffX = (sint32)TableX[index + 1u] - (sint32)TableX[index];
        diffXinput = (sint32)input - (sint32)TableX[index];
        tmpout1 = diffY * diffXinput;
        if (diffX == 0)
        {
            tmpout2 = 0;
        }
        else
        {
            tmpout2 = tmpout1 / diffX;
        }
        output = (uint16)(tmpout2 + (sint32)TableY[index]);
    }
    return output;
}

float32 IdMax_abs_f32p0 = MOTOR_IDMAX_CURRENT_ABS; // ID最大电流限制
float32 IqMax_abs_f32p0 = MOTOR_IQMAX_CURRENT_ABS; // IQ最大电流限制
float32 IsMax_abs_f32p0 = MOTOR_ISMAX_CURRENT_ABS; // IS最大电流限制

#pragma section all "GlobeCalData" 
uint16 FluxweakTable_TorqueFactor[SPTABLE_SIZE_MAX] = 
{9376u, 9274u, 9150u, 8971u, 8724u, 8281u, 7679u, 7168u, 6827u, 6543u, 6308u, 6065u, 5770u, 5468u, 5212u, 5002u, 4807u, 4631u, 4482u, 4362u};
#pragma section all restore

/*******************************************************************************
*                   SPTable
*******************************************************************************/

void CddPmsm_FluxweakCompensate
(
	FluxweakTable_PowerFactorDataType* FluxWeakFspTablePowerFactor_ptr,
	FluxweakTable_SpeedDataType* FluxWeakFspTableSpeed_ptr,
	uint16* FluxWeakFspTableVsLimit_u16p6_ptr,
	uint16 VehicleSpeed_u16p6,
	sint16 SpeedRpm_s16p0,
    sint16 RequestTorque_s16p10, 
    sint16 *AimTorque_s16p10_ptr, 
	float32 *IqRefFlux_f32p0_ptr,
	float32 *IdRefFlux_f32p0_ptr
)
{
	uint16 SpeedRpmAbs_u16p0 = 0;
	uint16 VehicleSpeedAbs_u16p6 = 0;
	uint16 SpeedPowerFactor_u16p0 = 0;
	sint16 AimTorque_s16p10 = 0;
	float32 PowerFactor_f32p0 = 0;
	float32 TorqueFactor_f32p0 = 0;
	float32 IsRefAbs_f32p0 = 0;
	float32 IdRefAbs_f32p0 = 0;
	float32 IqRefAbs_f32p0 = 0;
	SpeedRpmAbs_u16p0 = abs(SpeedRpm_s16p0);

	TorqueFactor_f32p0 = (float32)IntplVarXY_u16_u16Xu16Y_Cnt(FluxWeakFspTableSpeed_ptr->Speed1, FluxweakTable_TorqueFactor,
		SPTABLE_SIZE_MAX, SpeedRpmAbs_u16p0);

	if (VehicleSpeed_u16p6 <= FluxWeakFspTableVsLimit_u16p6_ptr[0])
	{
		SpeedPowerFactor_u16p0 = IntplVarXY_u16_u16Xu16Y_Cnt(FluxWeakFspTableSpeed_ptr->Speed1, FluxWeakFspTablePowerFactor_ptr->PowerFactor1,
														SPTABLE_SIZE_MAX, SpeedRpmAbs_u16p0);
	}
	else if (VehicleSpeed_u16p6 <= FluxWeakFspTableVsLimit_u16p6_ptr[1])
	{
		SpeedPowerFactor_u16p0 = IntplVarXY_u16_u16Xu16Y_Cnt(FluxWeakFspTableSpeed_ptr->Speed2, FluxWeakFspTablePowerFactor_ptr->PowerFactor2,
														SPTABLE_SIZE_MAX, SpeedRpmAbs_u16p0);
	}
	else if (VehicleSpeed_u16p6 <= FluxWeakFspTableVsLimit_u16p6_ptr[2])
	{
		SpeedPowerFactor_u16p0 = IntplVarXY_u16_u16Xu16Y_Cnt(FluxWeakFspTableSpeed_ptr->Speed3, FluxWeakFspTablePowerFactor_ptr->PowerFactor3,
														SPTABLE_SIZE_MAX, SpeedRpmAbs_u16p0);
	}
	else
	{
		SpeedPowerFactor_u16p0 = IntplVarXY_u16_u16Xu16Y_Cnt(FluxWeakFspTableSpeed_ptr->Speed3, FluxWeakFspTablePowerFactor_ptr->PowerFactor3,
														SPTABLE_SIZE_MAX, SpeedRpmAbs_u16p0);
	}

	PowerFactor_f32p0 = (float32)SpeedPowerFactor_u16p0 * ONE_OVER_TWO_POWER_TEN;

	if (abs(RequestTorque_s16p10) > TorqueFactor_f32p0)
	{
		IsRefAbs_f32p0 = IsMax_abs_f32p0;
		AimTorque_s16p10 = TorqueFactor_f32p0;
	}
	else
	{
		IsRefAbs_f32p0 = IsMax_abs_f32p0 * (float32)abs(RequestTorque_s16p10) / TorqueFactor_f32p0;
		AimTorque_s16p10 = abs(RequestTorque_s16p10);
	}

	IdRefAbs_f32p0 = IsRefAbs_f32p0 * PowerFactor_f32p0;
	IqRefAbs_f32p0 = sqrtf(IsRefAbs_f32p0 * IsRefAbs_f32p0 - IdRefAbs_f32p0 * IdRefAbs_f32p0);

	if (IdRefAbs_f32p0 > MOTOR_IDMAX_CURRENT_ABS)
	{
		IdRefAbs_f32p0 = MOTOR_IDMAX_CURRENT_ABS;
	}
	if (IqRefAbs_f32p0 > MOTOR_IQMAX_CURRENT_ABS)
	{
		IqRefAbs_f32p0 = MOTOR_IQMAX_CURRENT_ABS;
	}

	if (RequestTorque_s16p10 < 0)
	{
		*IqRefFlux_f32p0_ptr = -IqRefAbs_f32p0;
		*AimTorque_s16p10_ptr = -AimTorque_s16p10;
	}
	else
	{
		*IqRefFlux_f32p0_ptr = IqRefAbs_f32p0;
		*AimTorque_s16p10_ptr = AimTorque_s16p10;
	}
	*IdRefFlux_f32p0_ptr = -IdRefAbs_f32p0;
}