#include "CddPmsmCrnt.h"
#include "math.h"
#include "string.h"

static sint16 CddPmsmCrnt_CurrentAd[CDDPMSMCRNT_NUMBER_OF_CURRENT_CHANNEL];
static sint16 CddPmsmCrnt_CurrentCorrectedAd[CDDPMSMCRNT_NUMBER_OF_CURRENT_CHANNEL];
static float32 CddPmsmCrnt_CurrentFoc[CDDPMSMCRNT_NUMBER_OF_CURRENT_CHANNEL];
static float32 CddPmsmCrnt_PhaseCurrent[3];
static float32 CddPmsmCrnt_PhaseCurrentRaw[3];

static uint8 CddPmsmCrnt_MiddleCurrentCounter[CDDPMSMCRNT_NUMBER_OF_CURRENT_CHANNEL];
static uint16 CddPmsmCrnt_MiddleCurrentSummaration[CDDPMSMCRNT_NUMBER_OF_CURRENT_CHANNEL];
static uint16 CddPmsmCrnt_CurMidIaAD_u16p0 = 2080u;
static uint16 CddPmsmCrnt_CurMidIbAD_u16p0 = 2080u;
static uint16 CddPmsmCrnt_CurMidIcAD_u16p0 = 2080u;

sint16 CddPmsmCrnt_CurrentAdOffset = 0;

void CddPmsmCrnt_ConvertDataTypeCurrentAdToFoc(float32 *CurrentFoc_f32p0_ptr, uint8 VectorSector_u8_p0);
void CddPmsmCrnt_ConvertDataTypeCurrentAdToFoc(float32 *CurrentFoc_f32p0_ptr, uint8 VectorSector_u8_p0)
{
    uint8 i;
    if (CurrentFoc_f32p0_ptr == NULL)
    {
        return;
    }
    // 获取采样电流值
    CddPmsmCrnt_CurrentAd[0] = (sint16)(CDDPMSMCRNT_CURRENT_IA_ADC_VALUE - CddPmsmCrnt_CurMidIaAD_u16p0);
    CddPmsmCrnt_CurrentAd[1] = (sint16)(CDDPMSMCRNT_CURRENT_IB_ADC_VALUE - CddPmsmCrnt_CurMidIbAD_u16p0);
    CddPmsmCrnt_CurrentAd[2] = (sint16)(CDDPMSMCRNT_CURRENT_IC_ADC_VALUE - CddPmsmCrnt_CurMidIcAD_u16p0);

    CddPmsmCrnt_CurrentAdOffset = CddPmsmCrnt_CurrentAd[0] + CddPmsmCrnt_CurrentAd[1] + CddPmsmCrnt_CurrentAd[2];

    switch (VectorSector_u8_p0)
    {
    case 1:
    case 4:
        CddPmsmCrnt_CurrentCorrectedAd[1] = CddPmsmCrnt_CurrentAd[1];
        CddPmsmCrnt_CurrentCorrectedAd[2] = CddPmsmCrnt_CurrentAd[2];
        CddPmsmCrnt_CurrentCorrectedAd[0] = 0 - CddPmsmCrnt_CurrentCorrectedAd[1] - CddPmsmCrnt_CurrentCorrectedAd[2];
        break;
    case 2:
    case 5:
        CddPmsmCrnt_CurrentCorrectedAd[0] = CddPmsmCrnt_CurrentAd[0];
        CddPmsmCrnt_CurrentCorrectedAd[2] = CddPmsmCrnt_CurrentAd[2];
        CddPmsmCrnt_CurrentCorrectedAd[1] = 0 - CddPmsmCrnt_CurrentCorrectedAd[0] - CddPmsmCrnt_CurrentCorrectedAd[2];
        break;
    case 3:
    case 6:
        CddPmsmCrnt_CurrentCorrectedAd[0] = CddPmsmCrnt_CurrentAd[0];
        CddPmsmCrnt_CurrentCorrectedAd[1] = CddPmsmCrnt_CurrentAd[1];
        CddPmsmCrnt_CurrentCorrectedAd[2] = 0 - CddPmsmCrnt_CurrentCorrectedAd[0] - CddPmsmCrnt_CurrentCorrectedAd[1];
        break;
    default:
        CddPmsmCrnt_CurrentCorrectedAd[0] = CddPmsmCrnt_CurrentAd[0];
        CddPmsmCrnt_CurrentCorrectedAd[1] = CddPmsmCrnt_CurrentAd[1];
        CddPmsmCrnt_CurrentCorrectedAd[2] = CddPmsmCrnt_CurrentAd[2];
        break;
    }

    // 根据极性添加正负号
    #if (CURRENT_SAMPLEING_POLARITY == OPPOSITE_POLARITY)
    {
        CddPmsmCrnt_CurrentCorrectedAd[0] = -CddPmsmCrnt_CurrentCorrectedAd[0];
        CddPmsmCrnt_CurrentCorrectedAd[1] = -CddPmsmCrnt_CurrentCorrectedAd[1];
        CddPmsmCrnt_CurrentCorrectedAd[2] = -CddPmsmCrnt_CurrentCorrectedAd[2];
    }
    #endif

    for (i = 0u; i < CDDPMSMCRNT_NUMBER_OF_CURRENT_CHANNEL; i++)
    {
        CurrentFoc_f32p0_ptr[i] = (float32)(CddPmsmCrnt_CurrentCorrectedAd[i]) * CDDPMSMCRNT_IBUS_SAMPLE_K;
        CddPmsmCrnt_PhaseCurrent[i] = (float32)CddPmsmCrnt_CurrentCorrectedAd[i] * CDDPMSMCRNT_FACTOR;
        CddPmsmCrnt_PhaseCurrentRaw[i] = (float32)CddPmsmCrnt_CurrentAd[i] * CDDPMSMCRNT_FACTOR;
    }
}

void CddPmsmCrnt_InitVals(void)
{
    memset(CddPmsmCrnt_CurrentAd, 0u, sizeof(CddPmsmCrnt_CurrentAd));
    memset(CddPmsmCrnt_CurrentCorrectedAd, 0u, sizeof(CddPmsmCrnt_CurrentCorrectedAd));
    memset(CddPmsmCrnt_CurrentFoc, 0u, sizeof(CddPmsmCrnt_CurrentFoc));
    memset(CddPmsmCrnt_MiddleCurrentSummaration, 0u, sizeof(CddPmsmCrnt_MiddleCurrentSummaration));
    memset(CddPmsmCrnt_MiddleCurrentCounter, 0u, sizeof(CddPmsmCrnt_MiddleCurrentCounter));
}

void CddPmsmCrnt_GetSampleCurrentResult(float32 *Current_f32p0_Ptr, uint8 VectorSector_u8p0)
{
    if (Current_f32p0_Ptr == NULL)
    {
        return;
    }
    CddPmsmCrnt_ConvertDataTypeCurrentAdToFoc(CddPmsmCrnt_CurrentFoc, VectorSector_u8p0);
    memcpy(Current_f32p0_Ptr, CddPmsmCrnt_CurrentFoc, sizeof(CddPmsmCrnt_CurrentFoc));
}

uint16 CddPmsmCrnt_CalibrateCurrentSensor(uint8 CurrentChannelId_u8p0, uint16 *CalibrationStatus_u16p0_Ptr)
{
    uint16 AdcResultAverages = 0u;
    switch (CurrentChannelId_u8p0)
    {
        case CDDPMSMCRNT_CURRENT_CHANNEL_A:
            if (CddPmsmCrnt_MiddleCurrentCounter[CDDPMSMCRNT_CURRENT_CHANNEL_A] < CDDPMSMCRNT_MIDDLE_CURRENT_CALIBRATION_TIMES)
            {
                CddPmsmCrnt_MiddleCurrentSummaration[CDDPMSMCRNT_CURRENT_CHANNEL_A] += CDDPMSMCRNT_CURRENT_IA_ADC_VALUE;
                AdcResultAverages = 0u;
                CddPmsmCrnt_MiddleCurrentCounter[CDDPMSMCRNT_CURRENT_CHANNEL_A]++;
                if (CalibrationStatus_u16p0_Ptr != NULL_PTR)
                {
                    *CalibrationStatus_u16p0_Ptr = STD_OFF;
                }
            }
            else
            {
                CddPmsmCrnt_MiddleCurrentCounter[CDDPMSMCRNT_CURRENT_CHANNEL_A] = 0u;
                if (CalibrationStatus_u16p0_Ptr != NULL_PTR)
                {
                    *CalibrationStatus_u16p0_Ptr = STD_ON;
                }
                AdcResultAverages = (uint16)(((float32)CddPmsmCrnt_MiddleCurrentSummaration[CDDPMSMCRNT_CURRENT_CHANNEL_A] /
                                              (float32)CDDPMSMCRNT_MIDDLE_CURRENT_CALIBRATION_TIMES) +
                                             (float32)0.5f);
                CddPmsmCrnt_CurMidIaAD_u16p0 = AdcResultAverages;
            }
            break;
        case CDDPMSMCRNT_CURRENT_CHANNEL_B:
            if (CddPmsmCrnt_MiddleCurrentCounter[CDDPMSMCRNT_CURRENT_CHANNEL_B] < CDDPMSMCRNT_MIDDLE_CURRENT_CALIBRATION_TIMES)
            {
                CddPmsmCrnt_MiddleCurrentSummaration[CDDPMSMCRNT_CURRENT_CHANNEL_B] += CDDPMSMCRNT_CURRENT_IB_ADC_VALUE;
                AdcResultAverages = 0u;
                CddPmsmCrnt_MiddleCurrentCounter[CDDPMSMCRNT_CURRENT_CHANNEL_B]++;
                if (CalibrationStatus_u16p0_Ptr != NULL_PTR)
                {
                    *CalibrationStatus_u16p0_Ptr = STD_OFF;
                }
            }

            else
            {
                CddPmsmCrnt_MiddleCurrentCounter[CDDPMSMCRNT_CURRENT_CHANNEL_B] = 0u;
                if (CalibrationStatus_u16p0_Ptr != NULL_PTR)
                {
                    *CalibrationStatus_u16p0_Ptr = STD_ON;
                }
                AdcResultAverages = (uint16)(((float32)CddPmsmCrnt_MiddleCurrentSummaration[CDDPMSMCRNT_CURRENT_CHANNEL_B] /
                                              (float32)CDDPMSMCRNT_MIDDLE_CURRENT_CALIBRATION_TIMES) +
                                             (float32)0.5f);
                CddPmsmCrnt_CurMidIbAD_u16p0 = AdcResultAverages;
            }
            break;
        case CDDPMSMCRNT_CURRENT_CHANNEL_C:
            if (CddPmsmCrnt_MiddleCurrentCounter[CDDPMSMCRNT_CURRENT_CHANNEL_C] < CDDPMSMCRNT_MIDDLE_CURRENT_CALIBRATION_TIMES)
            {
                CddPmsmCrnt_MiddleCurrentSummaration[CDDPMSMCRNT_CURRENT_CHANNEL_C] += CDDPMSMCRNT_CURRENT_IC_ADC_VALUE;
                AdcResultAverages = 0u;
                CddPmsmCrnt_MiddleCurrentCounter[CDDPMSMCRNT_CURRENT_CHANNEL_C]++;
                if (CalibrationStatus_u16p0_Ptr != NULL_PTR)
                {
                    *CalibrationStatus_u16p0_Ptr = STD_OFF;
                }
            }
            else
            {
                CddPmsmCrnt_MiddleCurrentCounter[CDDPMSMCRNT_CURRENT_CHANNEL_C] = 0u;
                if (CalibrationStatus_u16p0_Ptr != NULL_PTR)
                {
                    *CalibrationStatus_u16p0_Ptr = STD_ON;
                }
                AdcResultAverages = (uint16)(((float32)CddPmsmCrnt_MiddleCurrentSummaration[CDDPMSMCRNT_CURRENT_CHANNEL_C] /
                                              (float32)CDDPMSMCRNT_MIDDLE_CURRENT_CALIBRATION_TIMES) +
                                             (float32)0.5f);
                CddPmsmCrnt_CurMidIcAD_u16p0 = AdcResultAverages;
            }
            break;
        default:
            break;
    }
    return AdcResultAverages;
}

void CddPmsmCrnt_GetPhaseCurrent(float32 *PhaseCurrent_f32p0_Ptr)
{     
    memcpy(PhaseCurrent_f32p0_Ptr, CddPmsmCrnt_PhaseCurrent, sizeof(CddPmsmCrnt_PhaseCurrent));
}
