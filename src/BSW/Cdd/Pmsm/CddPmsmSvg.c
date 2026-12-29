/**
 * @file CddPmsmSvg.c
 * @author lly
 * @brief 
 * @version 1.0
 * @date 2024-12-18
 * 
 * @copyright Copyright (c) 2024
 * 
 */

#include "CddPmsmSvg.h"
#include "Pwm.h"
#include "Pwm_Cfg.h"
#include "string.h"
#include "math.h"

static CddPmsmSvg_ExportedDataType CddPmsmSvg_ExportedData;
boolean CddPmsmSvg_UpdateOutputStatus;
uint16 DeadBandDelay = CDDPMSMSVG_PWM_DEAD_BAND_DELAY;

float32 CddPmsmSvg_PwmCmpaStat(float32 CmpaValue_f32p0);
void CddPmsmSvg_GetMaxMinDuty(CddPmsmSvg_ExportedDataType* CddPmsmSvg_Value_ptr, sint16 *DutyMax_s16_ptr, sint16 *DutyMin_s16_ptr);
void CddPmsmSvg_FixDutyLimits(CddPmsmSvg_ExportedDataType* CddPmsmSvg_Value_ptr);

float32 CddPmsmSvg_PwmCmpaStat(float32 CmpaValue_f32p0)
{
    #if 0
    /** @warning  __saturateX 需要IfxCpu_IntrinsicsTasking.h(尚未生成) */
    return __saturateX(CmpaValue_f32p0, -1.0 , 1.0);
    #else
    if (CmpaValue_f32p0 > 1.0)
    {
        return 1.0;
    }
    else if(CmpaValue_f32p0 < -1.0)
    {
        return -1.0;
    }
    else
    {
        return CmpaValue_f32p0;
    }
    #endif
}

void CddPmsmSvg_InitVals(void)
{
    CddPmsmSvg_UpdateOutputStatus = STD_IDLE;
    memset(&CddPmsmSvg_ExportedData, 0U, sizeof(CddPmsmSvg_ExportedData));
    CddPmsmSvg_TOM_CH7Duty(5160);
}


void CddPmsmSvg_UpdateOutput(CddPmsmFoc_SvgenType *SvgenFocPtr)
{
    CddPmsmSvg_ExportedDataType    CddPmsmSvg_Value;
    float32                        Pwm1Cmpa_f32;
    float32                        Pwm2Cmpa_f32;
    float32                        Pwm3Cmpa_f32;
    sint16                         Pwm1Cmpa_s16;
    sint16                         Pwm2Cmpa_s16;
    sint16                         Pwm3Cmpa_s16;

    if(CddPmsmSvg_UpdateOutputStatus == STD_ACTIVE)
    {
        Pwm1Cmpa_f32 = SvgenFocPtr->Ta * (float32)(CDDPMSMSVG_PWM_PERIOD_VALUE);
        Pwm1Cmpa_s16 = (sint16)(Pwm1Cmpa_f32);
        CddPmsmSvg_Value.Pwm1Cmpa_u16p0 = (uint16)Pwm1Cmpa_s16;

        Pwm2Cmpa_f32 = SvgenFocPtr->Tb * (float32)(CDDPMSMSVG_PWM_PERIOD_VALUE);
        Pwm2Cmpa_s16 = (sint16)(Pwm2Cmpa_f32);
        CddPmsmSvg_Value.Pwm2Cmpa_u16p0 = (uint16)Pwm2Cmpa_s16;

        Pwm3Cmpa_f32 = SvgenFocPtr->Tc * (float32)(CDDPMSMSVG_PWM_PERIOD_VALUE);
        Pwm3Cmpa_s16 = (sint16)(Pwm3Cmpa_f32);
        CddPmsmSvg_Value.Pwm3Cmpa_u16p0 = (uint16)Pwm3Cmpa_s16;
        
        CddPmsmSvg_ExportedData.Pwm1Cmpa_u16p0 = CddPmsmSvg_Value.Pwm1Cmpa_u16p0;
        CddPmsmSvg_ExportedData.Pwm2Cmpa_u16p0 = CddPmsmSvg_Value.Pwm2Cmpa_u16p0; 
        CddPmsmSvg_ExportedData.Pwm3Cmpa_u16p0 = CddPmsmSvg_Value.Pwm3Cmpa_u16p0;
        CddPmsmSvg_ExportedData.VectorSector_u8_p0 = SvgenFocPtr->VectorSector;

        CddPmsm_Gtm_SetDutyCycle_GtmReg(&CddPmsmSvg_Value);

    }
    else
    {
       //do nothing
    }    
}

void CddPmsmSvg_ResetOutput(void)
{
    static CddPmsmSvg_ExportedDataType CddPmsmSvg_Reset_Value;
	CddPmsmSvg_Reset_Value.Pwm1Cmpa_u16p0 = CDDPMSMSVG_HALF_OF_PWM_PERIOD_VALUE;
	CddPmsmSvg_Reset_Value.Pwm2Cmpa_u16p0 = CDDPMSMSVG_HALF_OF_PWM_PERIOD_VALUE;
	CddPmsmSvg_Reset_Value.Pwm3Cmpa_u16p0 = CDDPMSMSVG_HALF_OF_PWM_PERIOD_VALUE;
	CddPmsm_Gtm_SetDutyCycle_GtmReg(&CddPmsmSvg_Reset_Value);
}

void CddPmsmSvg_EnableUpdateOutput(void)
{
    CddPmsmSvg_UpdateOutputStatus = STD_ACTIVE;
}

void CddPmsmSvg_DisableUpdateOutput(void)
{
    CddPmsmSvg_UpdateOutputStatus = STD_IDLE;
}

void CddPmsmSvg_GetExportedData(CddPmsmSvg_ExportedDataType *ExportedDataPtr)
{
    *ExportedDataPtr = CddPmsmSvg_ExportedData;
}

CddPmsmSvg_ExportedDataType CddPmsmSvg_Value_Debug;
void CddPmsm_Gtm_SetDutyCycle_GtmReg(CddPmsmSvg_ExportedDataType *SvgenOutPtr)
{
    sint32  Cmpa1_s32;
    sint32  Cmpa2_s32;
    sint32  Cmpa3_s32;
    uint16  DutyCycle1_u16p0;
    uint16  DutyCycle2_u16p0;
    uint16  DutyCycle3_u16p0;

    /* ------------------------------------------------------------------------
     * PWM 适配说明
     *   输入(SVPWM 输出) : PwmXCmpa_u16p0 = 0 ~ CDDPMSMSVG_PWM_PERIOD_VALUE
     *   输出(PWM)        : Pwm_SetDutyCycle 入参 0 ~ 0x8000 <-> 0% ~ 100%
     *   死区: PWM_Hn_AND_Ln 为硬件互补对, 死区由 PWM 模块统一产生
     * ------------------------------------------------------------------------ */
    Cmpa1_s32 = (sint32)SvgenOutPtr->Pwm1Cmpa_u16p0;
    if (Cmpa1_s32 < 0) { Cmpa1_s32 = 0; }
    if (Cmpa1_s32 > (sint32)CDDPMSMSVG_PWM_PERIOD_VALUE) { Cmpa1_s32 = (sint32)CDDPMSMSVG_PWM_PERIOD_VALUE; }
    DutyCycle1_u16p0 = (uint16)(((uint32)Cmpa1_s32 * 32768U) / (uint32)CDDPMSMSVG_PWM_PERIOD_VALUE);

    Cmpa2_s32 = (sint32)SvgenOutPtr->Pwm2Cmpa_u16p0;
    if (Cmpa2_s32 < 0) { Cmpa2_s32 = 0; }
    if (Cmpa2_s32 > (sint32)CDDPMSMSVG_PWM_PERIOD_VALUE) { Cmpa2_s32 = (sint32)CDDPMSMSVG_PWM_PERIOD_VALUE; }
    DutyCycle2_u16p0 = (uint16)(((uint32)Cmpa2_s32 * 32768U) / (uint32)CDDPMSMSVG_PWM_PERIOD_VALUE);

    Cmpa3_s32 = (sint32)SvgenOutPtr->Pwm3Cmpa_u16p0;
    if (Cmpa3_s32 < 0) { Cmpa3_s32 = 0; }
    if (Cmpa3_s32 > (sint32)CDDPMSMSVG_PWM_PERIOD_VALUE) { Cmpa3_s32 = (sint32)CDDPMSMSVG_PWM_PERIOD_VALUE; }
    DutyCycle3_u16p0 = (uint16)(((uint32)Cmpa3_s32 * 32768U) / (uint32)CDDPMSMSVG_PWM_PERIOD_VALUE);

    Pwm_SetDutyCycle(PWM_H1_AND_L1, DutyCycle1_u16p0);
    Pwm_SetDutyCycle(PWM_H2_AND_L2, DutyCycle2_u16p0);
    Pwm_SetDutyCycle(PWM_H3_AND_L3, DutyCycle3_u16p0);
}

void CddPmsmSvg_TOM_CH7Duty(uint16 Dutyval_u16p0)
{
    /* 本工程无 TOM CH7（DMA/调试通道），保留接口占位 */
    (void)Dutyval_u16p0;
}
