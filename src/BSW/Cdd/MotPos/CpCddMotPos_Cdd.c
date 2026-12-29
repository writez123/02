/*******************************************************************************
**                                                                            **
**  FILENAME    : CpCddMotPos.c                                               **
**                                                                            **
**  DESCRIPTION : CpCddMotPos 具体实现（电机位置采样、标定与诊断判定）        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "CpCddMotPos.h"
#include "Rte_CpCddMotPos.h"
#include "string.h"
#include "math.h"

#if (CPCDDMOTPOS_MOTCTRL_AVAILABLE == 1u)
#include "CpCddMotCtrl.h"
#else
/* CpCddMotCtrl 尚未移植，此处提供占位实现，保证接口可编译 */
#define AXIS_Q_MODE (0u)
#define AXIS_D_MODE (1u)
#define CpCddMotCtrl_MotorRunReady()      ((void)0)
#define CpCddMotCtrl_CaliPosOffsetStart() ((void)0)
#define CpCddMotCtrl_CaliPosOffsetEnd()   ((void)0)
#define CpCddMotCtrl_CaliPosSensorStart() ((void)0)
#define CpCddMotCtrl_CaliPosSensorEnd()   ((void)0)
static uint8 CpCddMotCtrl_CaliPosSensorMode = AXIS_Q_MODE;
#endif

/*******************************************************************************
**                      Global Variable Section                               **
*******************************************************************************/
boolean CpCddMotPos_CalPosStepStartFlag = FALSE;
boolean CpCddMotPos_CalPosParaStartFlag = FALSE;
boolean CpCddMotPos_CalPosParaDoneFlag = FALSE;
boolean CpCddMotPos_CalPosOffsetStartFlag = FALSE;
boolean CpCddMotPos_CalPosOffsetDoneFlag = FALSE;
float32 CpCddMotPos_CalPosOffsetAlignAngle_f32p0 = 0.0f;
CpCddMotPos_ValuePackageType CpCddMotPos_Value;
CpCddMotPos_ErrPackageType CpCddMotPos_ErrPackage;
CpCddMotPos_ChannelParameterPackageType CpCddMotPos_ChannelPara_CosA;
CpCddMotPos_ChannelParameterPackageType CpCddMotPos_ChannelPara_SinA;
CpCddMotPos_ChannelParameterPackageType CpCddMotPos_ChannelPara_CosB;
CpCddMotPos_ChannelParameterPackageType CpCddMotPos_ChannelPara_SinB;
CpCddMotPos_ChannelCalibrationPackageType CpCddMotPos_ChannelCal_CosA;
CpCddMotPos_ChannelCalibrationPackageType CpCddMotPos_ChannelCal_SinA;
CpCddMotPos_ChannelCalibrationPackageType CpCddMotPos_ChannelCal_CosB;
CpCddMotPos_ChannelCalibrationPackageType CpCddMotPos_ChannelCal_SinB;
CpCddMotPos_CalDataInFlashPackageType CpCddMotPos_CalibrationDataInFlashPackage;

/*******************************************************************************
**                      Local Variable Section                                **
*******************************************************************************/
/** 采样节拍计数器：每次 SamplePosition 调用加 1（周期 50us），用于标定计时 */
static uint32 CpCddMotPos_SampleTick_u32p0 = 0u;

/*******************************************************************************
**                      Local Function Prototypes Section                     **
*******************************************************************************/
static Std_ReturnType CpCddMotPos_GetAdcValueWithCheck(void);
static void CpCddMotPos_SimplePeeks(CpCddMotPos_ChannelCalibrationPackageType *ChannelCalibrationPtr);
static void CpCddMotPos_GetChannelParaNormalization(CpCddMotPos_ChannelCalibrationPackageType *ChannelCalibrationPtr);
static float32 CpCddMotPos_GetAngleNormalization(float32 Normalization_Y_f32p0, float32 Normalization_X_f32p0);
static void CpCddMotPos_GetAdcValueNormalization(void);
static Std_ReturnType CpCddMotPos_SamplePositionCalibration(float32 *ElectricAngleFocPtr);
static Std_ReturnType CpCddMotPos_SamplePositionRun(float32 *ElectricAngleFocPtr);
static Std_ReturnType CpCddMotPos_CalibrationDataWriteToE2Prom(boolean Status);
static Std_ReturnType CpCddMotPos_ClearPositionStudyData(void);
static boolean CpCddMotPos_ParameterIsOk(CpCddMotPos_ChannelParameterPackageType *ChannelParameterPtr);

/*******************************************************************************
**                      Global Function Section                               **
*******************************************************************************/
void CpCddMotPos_Init(void)
{
    memset(&CpCddMotPos_ChannelPara_CosA, 0, sizeof(CpCddMotPos_ChannelPara_CosA));
    memset(&CpCddMotPos_ChannelPara_SinA, 0, sizeof(CpCddMotPos_ChannelPara_SinA));
    memset(&CpCddMotPos_ChannelPara_CosB, 0, sizeof(CpCddMotPos_ChannelPara_CosB));
    memset(&CpCddMotPos_ChannelPara_SinB, 0, sizeof(CpCddMotPos_ChannelPara_SinB));
    memset(&CpCddMotPos_ChannelCal_CosA, 0, sizeof(CpCddMotPos_ChannelCal_CosA));
    memset(&CpCddMotPos_ChannelCal_SinA, 0, sizeof(CpCddMotPos_ChannelCal_SinA));
    memset(&CpCddMotPos_ChannelCal_CosB, 0, sizeof(CpCddMotPos_ChannelCal_CosB));
    memset(&CpCddMotPos_ChannelCal_SinB, 0, sizeof(CpCddMotPos_ChannelCal_SinB));
    memset(&CpCddMotPos_CalibrationDataInFlashPackage, 0, sizeof(CpCddMotPos_CalibrationDataInFlashPackage));
    memset(&CpCddMotPos_Value, 0, sizeof(CpCddMotPos_Value));
    memset(&CpCddMotPos_ErrPackage, 0, sizeof(CpCddMotPos_ErrPackage));
    CpCddMotPos_SampleTick_u32p0 = 0u;
    CpCddMotPos_ChannelPara_CosA.Offset_u16p0 = 2048u;
    CpCddMotPos_ChannelPara_CosA.AmpInverse_f32p0 = 1.0f;
    CpCddMotPos_ChannelPara_SinA.Offset_u16p0 = 2048u;
    CpCddMotPos_ChannelPara_SinA.AmpInverse_f32p0 = 1.0f;
    CpCddMotPos_ChannelPara_CosB.Offset_u16p0 = 2048u;
    CpCddMotPos_ChannelPara_CosB.AmpInverse_f32p0 = 1.0f;
    CpCddMotPos_ChannelPara_SinB.Offset_u16p0 = 2048u;
    CpCddMotPos_ChannelPara_SinB.AmpInverse_f32p0 = 1.0f;
    CpCddMotPos_Value.ElectricAngleOffset_f32p0 = 0.0f;
    CpCddMotPos_ChannelCal_CosA.ChannelParaPtr = &CpCddMotPos_ChannelPara_CosA;
    CpCddMotPos_ChannelCal_SinA.ChannelParaPtr = &CpCddMotPos_ChannelPara_SinA;
    CpCddMotPos_ChannelCal_CosB.ChannelParaPtr = &CpCddMotPos_ChannelPara_CosB;
    CpCddMotPos_ChannelCal_SinB.ChannelParaPtr = &CpCddMotPos_ChannelPara_SinB;
}

void CpCddMotPos_CalibrationDataReadFromE2Prom(const IdtMotorPosCalData *MotorPosCalData)
{
    CpCddMotPos_ChannelPara_CosA.Offset_u16p0 = MotorPosCalData->MotPosChannelCosAOffset_u16p0;
    CpCddMotPos_ChannelPara_CosA.AmpInverse_f32p0 = MotorPosCalData->MotPosChannelCosAAmpInverse_f32p0;
    CpCddMotPos_ChannelPara_SinA.Offset_u16p0 = MotorPosCalData->MotPosChannelSinAOffset_u16p0;
    CpCddMotPos_ChannelPara_SinA.AmpInverse_f32p0 = MotorPosCalData->MotPosChannelSinAAmpInverse_f32p0;
    CpCddMotPos_ChannelPara_CosB.Offset_u16p0 = MotorPosCalData->MotPosChannelCosBOffset_u16p0;
    CpCddMotPos_ChannelPara_CosB.AmpInverse_f32p0 = MotorPosCalData->MotPosChannelCosBAmpInverse_f32p0;
    CpCddMotPos_ChannelPara_SinB.Offset_u16p0 = MotorPosCalData->MotPosChannelSinBOffset_u16p0;
    CpCddMotPos_ChannelPara_SinB.AmpInverse_f32p0 = MotorPosCalData->MotPosChannelSinBAmpInverse_f32p0;
    CpCddMotPos_Value.ElectricAngleOffset_f32p0 = MotorPosCalData->MotPosElectricAngleOffset_f32p0;
    CpCddMotPos_CalPosParaDoneFlag = TRUE;
    CpCddMotPos_CalPosOffsetDoneFlag = TRUE;
    CpCddMotCtrl_MotorRunReady();
}

Std_ReturnType CpCddMotPos_CalibrationPositionOffset(void)
{
    static uint32 CalibrationPositionOffsetCntBegin = 0u;
    static boolean CalibrationPositionOffsetStatus = FALSE;
    static float32 CalibrationPositionOffsetList[3] = {0.0f, 0.0f, 0.0f};
    uint32 CalibrationPositionOffsetCntErr = 0u;
    float32 CalibrationPositionOffsetMid = 0.0f;
    float32 CalibrationPositionOffsetStep = 0.0f;
    float32 CalibrationPositionOffsetErr = 0.0f;

    if (CpCddMotPos_CalPosOffsetStartFlag == FALSE && CpCddMotPos_CalPosOffsetDoneFlag == FALSE)
    {
        CalibrationPositionOffsetCntBegin = CpCddMotPos_SampleTick_u32p0;
        CpCddMotCtrl_CaliPosOffsetStart();
        CpCddMotPos_CalPosOffsetStartFlag = TRUE;
        return RTE_E_PiMotPosService_MotPos_Pending;
    }
    else if (CpCddMotPos_CalPosOffsetStartFlag == TRUE && CpCddMotPos_CalPosOffsetDoneFlag == FALSE)
    {
        CalibrationPositionOffsetCntErr = CpCddMotPos_SampleTick_u32p0 - CalibrationPositionOffsetCntBegin;
        if (CalibrationPositionOffsetCntErr <= CPCDDMOTPOS_CALIBRATION_OFFSET_STEP1)
        {
            CpCddMotPos_CalPosOffsetAlignAngle_f32p0 = CPCDDMOTPOS_CALIBRATION_OFFSET_DEGREE_300;
            CalibrationPositionOffsetList[0] = CpCddMotPos_Value.EletricAngle_f32p0;
            return RTE_E_PiMotPosService_MotPos_Pending;
        }
        else if (CalibrationPositionOffsetCntErr <= CPCDDMOTPOS_CALIBRATION_OFFSET_STEP2)
        {
            CpCddMotPos_CalPosOffsetAlignAngle_f32p0 = CPCDDMOTPOS_CALIBRATION_OFFSET_DEGREE_0;
            CalibrationPositionOffsetList[1] = CpCddMotPos_Value.EletricAngle_f32p0;
            return RTE_E_PiMotPosService_MotPos_Pending;
        }
        else if (CalibrationPositionOffsetCntErr <= CPCDDMOTPOS_CALIBRATION_OFFSET_STEP3)
        {
            CpCddMotPos_CalPosOffsetAlignAngle_f32p0 = CPCDDMOTPOS_CALIBRATION_OFFSET_DEGREE_60;
            CalibrationPositionOffsetList[2] = CpCddMotPos_Value.EletricAngle_f32p0;
            return RTE_E_PiMotPosService_MotPos_Pending;
        }
        else
        {
            CalibrationPositionOffsetCntErr = 0u;
            CalibrationPositionOffsetList[2] = CpCddMotPos_Value.EletricAngle_f32p0;
            CpCddMotCtrl_CaliPosOffsetEnd();
            CpCddMotPos_CalPosOffsetStartFlag = FALSE;
            CpCddMotPos_CalPosOffsetDoneFlag = TRUE;
            CalibrationPositionOffsetStep = CalibrationPositionOffsetList[2] - CalibrationPositionOffsetList[0];
            if (CalibrationPositionOffsetStep < 0.0f)
            {
                CalibrationPositionOffsetStep += 1.0f;
            }

            CalibrationPositionOffsetMid = CalibrationPositionOffsetList[0] + CalibrationPositionOffsetStep / 2.0f;
            if (CalibrationPositionOffsetMid >= 1.0f)
            {
                CalibrationPositionOffsetMid -= 1.0f;
            }

            CalibrationPositionOffsetErr = fabsf(CalibrationPositionOffsetMid - CalibrationPositionOffsetList[1]);
            if (CalibrationPositionOffsetErr > 0.5f)
            {
                CalibrationPositionOffsetErr = 1.0f - CalibrationPositionOffsetErr;
            }

            if ((CalibrationPositionOffsetErr < CPCDDMOTPOS_CALIBRATION_OFFSET_DEGREE_ERR) &&
                (CpCddMotPos_ParameterIsOk(&CpCddMotPos_ChannelPara_CosA) == TRUE) &&
                (CpCddMotPos_ParameterIsOk(&CpCddMotPos_ChannelPara_SinA) == TRUE) &&
                (CpCddMotPos_ParameterIsOk(&CpCddMotPos_ChannelPara_CosB) == TRUE) &&
                (CpCddMotPos_ParameterIsOk(&CpCddMotPos_ChannelPara_SinB) == TRUE))
            {
                CpCddMotPos_Value.ElectricAngleOffset_f32p0 = CalibrationPositionOffsetMid;
                CalibrationPositionOffsetStatus = TRUE;
                (void)Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_NOT_OK_FAILURE_SetEventStatus(DEM_EVENT_STATUS_PASSED);
                return RTE_E_PiMotPosService_MotPos_Pending;
            }
            else
            {
                CalibrationPositionOffsetStatus = FALSE;
                /** 位置学习错误 */
                (void)Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_NOT_OK_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
                return RTE_E_PiMotPosService_MotPos_Pending;
            }
        }
    }
    else
    {
        return CpCddMotPos_CalibrationDataWriteToE2Prom(CalibrationPositionOffsetStatus);
    }
}

Std_ReturnType CpCddMotPos_CalibrationPositionSensor(void)
{
    Std_ReturnType Ret;
    static uint32 CalibrationSensor_Start = 0u;
    static uint32 CalibrationSensor_Time = 0u;
    static boolean CalibrationPostionSensorStatus = TRUE;
    static boolean CalibrationPositionClearFlag = FALSE;

    if (CpCddMotPos_CalPosStepStartFlag == FALSE)
    {
        if (CalibrationPositionClearFlag == FALSE)
        {
            Ret = CpCddMotPos_ClearPositionStudyData();
            if (Ret == RTE_E_PiNvmInterfaceServer_NVM_IS_OK)
            {
                CalibrationPositionClearFlag = TRUE;
                return RTE_E_PiMotPosService_MotPos_Pending;
            }
            else if (Ret == RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK)
            {
                return RTE_E_PiMotPosService_MotPos_Failure;
            }
            else
            {
                return RTE_E_PiMotPosService_MotPos_Pending;
            }
        }
        else
        {
            if (CalibrationPostionSensorStatus == FALSE)
            {
                Ret = CpCddMotPos_CalibrationDataWriteToE2Prom(FALSE);
                if (Ret != RTE_E_PiMotPosService_MotPos_Pending)
                {
                    CalibrationPostionSensorStatus = TRUE;
                }
                return Ret;
            }
            else
            {
                CpCddMotPos_CalPosParaStartFlag = FALSE;
                CpCddMotPos_CalPosParaDoneFlag = FALSE;
                CpCddMotPos_CalPosOffsetStartFlag = FALSE;
                CpCddMotPos_CalPosOffsetDoneFlag = FALSE;
                CpCddMotPos_ChannelCal_CosA.SimpleHighPeekDoneFlag = FALSE;
                CpCddMotPos_ChannelCal_CosA.SimpleLowPeekDoneFlag = FALSE;
                CpCddMotPos_ChannelCal_SinA.SimpleHighPeekDoneFlag = FALSE;
                CpCddMotPos_ChannelCal_SinA.SimpleLowPeekDoneFlag = FALSE;
                CpCddMotPos_ChannelCal_CosB.SimpleHighPeekDoneFlag = FALSE;
                CpCddMotPos_ChannelCal_CosB.SimpleLowPeekDoneFlag = FALSE;
                CpCddMotPos_ChannelCal_SinB.SimpleHighPeekDoneFlag = FALSE;
                CpCddMotPos_ChannelCal_SinB.SimpleLowPeekDoneFlag = FALSE;
                CpCddMotPos_ChannelPara_CosA.Offset_u16p0 = 2048u;
                CpCddMotPos_ChannelPara_CosA.AmpInverse_f32p0 = 1.0f;
                CpCddMotPos_ChannelPara_SinA.Offset_u16p0 = 2048u;
                CpCddMotPos_ChannelPara_SinA.AmpInverse_f32p0 = 1.0f;
                CpCddMotPos_ChannelPara_CosB.Offset_u16p0 = 2048u;
                CpCddMotPos_ChannelPara_CosB.AmpInverse_f32p0 = 1.0f;
                CpCddMotPos_ChannelPara_SinB.Offset_u16p0 = 2048u;
                CpCddMotPos_ChannelPara_SinB.AmpInverse_f32p0 = 1.0f;
                CpCddMotPos_Value.ElectricAngleOffset_f32p0 = 0.0f;
                CpCddMotPos_CalPosStepStartFlag = TRUE;
                return RTE_E_PiMotPosService_MotPos_Pending;
            }
        }
    }

    if (CpCddMotPos_CalPosParaDoneFlag == FALSE)
    {
        if (CpCddMotPos_CalPosParaStartFlag == FALSE)
        {
            CpCddMotCtrl_CaliPosSensorStart();
            CalibrationSensor_Start = CpCddMotPos_SampleTick_u32p0;
            CpCddMotPos_CalPosParaStartFlag = TRUE;
            return RTE_E_PiMotPosService_MotPos_Pending;
        }
        else
        {
            CalibrationSensor_Time = CpCddMotPos_SampleTick_u32p0 - CalibrationSensor_Start;
            if (CalibrationSensor_Time > CPCDDMOTPOS_CALIBRATION_SENSOR_TIMEOUT)
            {
                if (CpCddMotCtrl_CaliPosSensorMode == AXIS_Q_MODE)
                {
                    CalibrationSensor_Start = CpCddMotPos_SampleTick_u32p0;
                    CpCddMotCtrl_CaliPosSensorMode = AXIS_D_MODE;
                    CpCddMotCtrl_CaliPosSensorStart();
                    return RTE_E_PiMotPosService_MotPos_Pending;
                }
                else
                {
                    CpCddMotPos_CalPosStepStartFlag = FALSE;
                    CpCddMotPos_CalPosParaStartFlag = FALSE;
                    CpCddMotCtrl_CaliPosSensorMode = AXIS_Q_MODE;
                    CpCddMotCtrl_CaliPosSensorEnd();
                    CalibrationPostionSensorStatus = FALSE;
                    (void)Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
                    return RTE_E_PiMotPosService_MotPos_Pending;
                }
            }
            if (CpCddMotPos_GetAdcValueWithCheck() != E_OK)
            {
                return RTE_E_PiMotPosService_MotPos_Failure;
            }
            if ((CpCddMotPos_ChannelCal_CosA.SimpleHighPeekDoneFlag == TRUE) &&
                (CpCddMotPos_ChannelCal_CosA.SimpleLowPeekDoneFlag == TRUE) &&
                (CpCddMotPos_ChannelCal_SinA.SimpleHighPeekDoneFlag == TRUE) &&
                (CpCddMotPos_ChannelCal_SinA.SimpleLowPeekDoneFlag == TRUE) &&
                (CpCddMotPos_ChannelCal_CosB.SimpleHighPeekDoneFlag == TRUE) &&
                (CpCddMotPos_ChannelCal_CosB.SimpleLowPeekDoneFlag == TRUE) &&
                (CpCddMotPos_ChannelCal_SinB.SimpleHighPeekDoneFlag == TRUE) &&
                (CpCddMotPos_ChannelCal_SinB.SimpleLowPeekDoneFlag == TRUE))
            {
                CpCddMotPos_GetChannelParaNormalization(&CpCddMotPos_ChannelCal_CosA);
                CpCddMotPos_GetChannelParaNormalization(&CpCddMotPos_ChannelCal_SinA);
                CpCddMotPos_GetChannelParaNormalization(&CpCddMotPos_ChannelCal_CosB);
                CpCddMotPos_GetChannelParaNormalization(&CpCddMotPos_ChannelCal_SinB);
                CpCddMotCtrl_CaliPosSensorEnd();
                CpCddMotPos_CalPosParaStartFlag = FALSE;
                CpCddMotPos_CalPosParaDoneFlag = TRUE;
                (void)Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_PASSED);
                return RTE_E_PiMotPosService_MotPos_Pending;
            }
            else
            {
                CpCddMotPos_SimplePeeks(&CpCddMotPos_ChannelCal_CosA);
                CpCddMotPos_SimplePeeks(&CpCddMotPos_ChannelCal_SinA);
                CpCddMotPos_SimplePeeks(&CpCddMotPos_ChannelCal_CosB);
                CpCddMotPos_SimplePeeks(&CpCddMotPos_ChannelCal_SinB);
                return RTE_E_PiMotPosService_MotPos_Pending;
            }
        }
    }
    else
    {
        Ret = CpCddMotPos_CalibrationPositionOffset();
        if (RTE_E_PiMotPosService_MotPos_Ok == Ret)
        {
            CpCddMotCtrl_MotorRunReady();
            CpCddMotPos_CalPosStepStartFlag = FALSE;
            CalibrationPositionClearFlag = FALSE;
            return RTE_E_PiMotPosService_MotPos_Ok;
        }
        else if (RTE_E_PiMotPosService_MotPos_Pending == Ret)
        {
            return RTE_E_PiMotPosService_MotPos_Pending;
        }
        else
        {
            return RTE_E_PiMotPosService_MotPos_Failure;
        }
    }
}

void CpCddMotPos_GetFilteredSpeedRpm(sint16 *SpeedRpm)
{
    *SpeedRpm = CpCddMotPos_Value.FilterSpeedRpm_s16p0;
}

void CpCddMotPos_GetPosition(float32 *ElectricAngle)
{
    *ElectricAngle = CpCddMotPos_Value.EletricAngle_f32p0 * 360.0f;
}

void CpCddMotPos_SamplePosition(float32 *ElectricAngleFocPtr)
{
    Std_ReturnType Ret;

    CpCddMotPos_SampleTick_u32p0++;
    if (ElectricAngleFocPtr == NULL_PTR)
    {
        return;
    }
    if (CpCddMotPos_CalPosParaStartFlag == TRUE && CpCddMotPos_CalPosParaDoneFlag == FALSE)
    {
        (void)CpCddMotPos_SamplePositionCalibration(ElectricAngleFocPtr);
        (void)CpCddMotPos_SamplePositionRun(NULL_PTR);
    }
    else if (CpCddMotPos_CalPosOffsetStartFlag == TRUE && CpCddMotPos_CalPosOffsetDoneFlag == FALSE)
    {
        *ElectricAngleFocPtr = CpCddMotPos_CalPosOffsetAlignAngle_f32p0;
        (void)CpCddMotPos_SamplePositionRun(NULL_PTR);
    }
    else
    {
        Ret = CpCddMotPos_SamplePositionRun(ElectricAngleFocPtr);

        if (Ret == E_OK)
        {
            CpCddMotPos_Value.AngleFaultFlag = FALSE;
        }
        else
        {
            CpCddMotPos_Value.AngleFaultFlag = TRUE;
        }
    }
}

void CpCddMotPos_CheckDiag(void)
{
    static uint8 ChannelA_TimeOutPassedFlag = 1u;
    static uint8 ChannelB_TimeOutPassedFlag = 1u;
    static uint8 ChannelA_FailurePassedFlag = 1u;
    static uint8 ChannelB_FailurePassedFlag = 1u;

    if (CpCddMotPos_ErrPackage.ChannelA_TimeOutFailure == TRUE)
    {
        (void)Rte_Call_Event_ID_MOTPOS_CHANNEL_A_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
        ChannelA_TimeOutPassedFlag = 0u;
    }
    else
    {
        if (ChannelA_TimeOutPassedFlag == 0u)
        {
            (void)Rte_Call_Event_ID_MOTPOS_CHANNEL_A_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_PASSED);
            ChannelA_TimeOutPassedFlag = 1u;
        }
    }

    if (CpCddMotPos_ErrPackage.ChannelB_TimeOutFailure == TRUE)
    {
        (void)Rte_Call_Event_ID_MOTPOS_CHANNEL_B_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
        ChannelB_TimeOutPassedFlag = 0u;
    }
    else
    {
        if (ChannelB_TimeOutPassedFlag == 0u)
        {
            (void)Rte_Call_Event_ID_MOTPOS_CHANNEL_B_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_PASSED);
            ChannelB_TimeOutPassedFlag = 1u;
        }
    }

    if (CpCddMotPos_ErrPackage.ChannelAll_TimeOutFailure == TRUE)
    {
        (void)Rte_Call_Event_ID_MOTPOS_CHANNEL_ALL_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
    }

    if (CpCddMotPos_ErrPackage.ChannelA_Failure == TRUE)
    {
        (void)Rte_Call_Event_ID_MOTPOS_CHANNEL_A_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
        ChannelA_FailurePassedFlag = 0u;
    }
    else
    {
        if (ChannelA_FailurePassedFlag == 0u)
        {
            (void)Rte_Call_Event_ID_MOTPOS_CHANNEL_A_FAILURE_SetEventStatus(DEM_EVENT_STATUS_PASSED);
            ChannelA_FailurePassedFlag = 1u;
        }
    }

    if (CpCddMotPos_ErrPackage.ChannelB_Failure == TRUE)
    {
        (void)Rte_Call_Event_ID_MOTPOS_CHANNEL_B_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
        ChannelB_FailurePassedFlag = 0u;
    }
    else
    {
        if (ChannelB_FailurePassedFlag == 0u)
        {
            (void)Rte_Call_Event_ID_MOTPOS_CHANNEL_B_FAILURE_SetEventStatus(DEM_EVENT_STATUS_PASSED);
            ChannelB_FailurePassedFlag = 1u;
        }
    }

    if (CpCddMotPos_ErrPackage.ChannelAll_Failure == TRUE)
    {
        (void)Rte_Call_Event_ID_MOTPOS_CHANNEL_ALL_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
    }

    if (CpCddMotPos_ErrPackage.TimeOutSyncFailure == TRUE)
    {
        (void)Rte_Call_Event_ID_MOTPOS_TIMEOUT_SYNC_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
    }
}

/*******************************************************************************
**                      Local Function Section                                **
*******************************************************************************/
static Std_ReturnType CpCddMotPos_GetAdcValueWithCheck(void)
{
    boolean ChannelALostFlag = FALSE;
    boolean ChannelBLostFlag = FALSE;

    CpCddMotPos_ChannelPara_CosA.AdcValue_u16p0 = CPCDDMOTPOS_ADC_CHANNEL_COSA;
    if ((CpCddMotPos_ChannelPara_CosA.AdcValue_u16p0 < CPCDDMOTPOS_DETECT_EDGE_ADC_LOW_ERROR) ||
        (CpCddMotPos_ChannelPara_CosA.AdcValue_u16p0 > CPCDDMOTPOS_DETECT_EDGE_ADC_HIGH_ERROR))
    {
        ChannelALostFlag = TRUE;
        CpCddMotPos_ErrPackage.ChannelA_TimeOutFailure = TRUE;
    }
    CpCddMotPos_ChannelPara_SinA.AdcValue_u16p0 = CPCDDMOTPOS_ADC_CHANNEL_SINA;
    if ((CpCddMotPos_ChannelPara_SinA.AdcValue_u16p0 < CPCDDMOTPOS_DETECT_EDGE_ADC_LOW_ERROR) ||
        (CpCddMotPos_ChannelPara_SinA.AdcValue_u16p0 > CPCDDMOTPOS_DETECT_EDGE_ADC_HIGH_ERROR))
    {
        ChannelALostFlag = TRUE;
        CpCddMotPos_ErrPackage.ChannelA_TimeOutFailure = TRUE;
    }
    CpCddMotPos_ChannelPara_CosB.AdcValue_u16p0 = CPCDDMOTPOS_ADC_CHANNEL_COSB;
    if ((CpCddMotPos_ChannelPara_CosB.AdcValue_u16p0 < CPCDDMOTPOS_DETECT_EDGE_ADC_LOW_ERROR) ||
        (CpCddMotPos_ChannelPara_CosB.AdcValue_u16p0 > CPCDDMOTPOS_DETECT_EDGE_ADC_HIGH_ERROR))
    {
        ChannelBLostFlag = TRUE;
        CpCddMotPos_ErrPackage.ChannelB_TimeOutFailure = TRUE;
    }
    CpCddMotPos_ChannelPara_SinB.AdcValue_u16p0 = CPCDDMOTPOS_ADC_CHANNEL_SINB;
    if ((CpCddMotPos_ChannelPara_SinB.AdcValue_u16p0 < CPCDDMOTPOS_DETECT_EDGE_ADC_LOW_ERROR) ||
        (CpCddMotPos_ChannelPara_SinB.AdcValue_u16p0 > CPCDDMOTPOS_DETECT_EDGE_ADC_HIGH_ERROR))
    {
        ChannelBLostFlag = TRUE;
        CpCddMotPos_ErrPackage.ChannelB_TimeOutFailure = TRUE;
    }

    if (ChannelALostFlag == FALSE && ChannelBLostFlag == FALSE)
    {
        CpCddMotPos_ErrPackage.ChannelAll_TimeOutFailureCnt = 0u;
        CpCddMotPos_ErrPackage.ChannelA_TimeOutFailure = FALSE;
        CpCddMotPos_ErrPackage.ChannelB_TimeOutFailure = FALSE;
        CpCddMotPos_ErrPackage.ChannelAll_TimeOutFailure = FALSE;
        return E_OK;
    }
    else if (ChannelALostFlag == TRUE && ChannelBLostFlag == TRUE)
    {
        CpCddMotPos_ErrPackage.ChannelAll_TimeOutFailureCnt++;
        if (CpCddMotPos_ErrPackage.ChannelAll_TimeOutFailureCnt > CPCDDMOTPOS_CHANNEL_ALL_TIMEOUT_FAILURE_CNT_LIMIT)
        {
            CpCddMotPos_ErrPackage.ChannelAll_TimeOutFailureCnt = 0u;
            CpCddMotPos_ErrPackage.ChannelAll_TimeOutFailure = TRUE;
            return E_NOT_OK;
        }
        else
        {
            return E_OK;
        }
    }
    else if (ChannelALostFlag == FALSE)
    {
        CpCddMotPos_ErrPackage.ChannelA_TimeOutFailure = FALSE;
        return E_OK;
    }
    else
    {
        CpCddMotPos_ErrPackage.ChannelB_TimeOutFailure = FALSE;
        return E_OK;
    }
}

static void CpCddMotPos_SimplePeeks(CpCddMotPos_ChannelCalibrationPackageType *ChannelCalibrationPtr)
{
    if (ChannelCalibrationPtr == NULL_PTR)
    {
        return;
    }
    switch (ChannelCalibrationPtr->SingalState_u8p0)
    {
        case CPCDDMOTPOS_SIGNAL_STATE_IDLE:
            if (ChannelCalibrationPtr->ChannelParaPtr->AdcValue_u16p0 > CPCDDMOTPOS_DETECT_EDGE_HIGH_PEEK)
            {
                ChannelCalibrationPtr->SingalState_u8p0 = CPCDDMOTPOS_SIGNAL_STATE_HIGH;
                ChannelCalibrationPtr->MaxPeekTemp_u16p0 = ChannelCalibrationPtr->ChannelParaPtr->AdcValue_u16p0;
            }
            else if (ChannelCalibrationPtr->ChannelParaPtr->AdcValue_u16p0 < CPCDDMOTPOS_DETECT_EDGE_LOW_PEEK)
            {
                ChannelCalibrationPtr->SingalState_u8p0 = CPCDDMOTPOS_SIGNAL_STATE_LOW;
                ChannelCalibrationPtr->MinPeekTemp_u16p0 = ChannelCalibrationPtr->ChannelParaPtr->AdcValue_u16p0;
            }
        break;
        case CPCDDMOTPOS_SIGNAL_STATE_HIGH:
            if (ChannelCalibrationPtr->ChannelParaPtr->AdcValue_u16p0 > ChannelCalibrationPtr->MaxPeekTemp_u16p0)
            {
                ChannelCalibrationPtr->MaxPeekTemp_u16p0 = ChannelCalibrationPtr->ChannelParaPtr->AdcValue_u16p0;
            }
            else if (ChannelCalibrationPtr->ChannelParaPtr->AdcValue_u16p0 < CPCDDMOTPOS_DETECT_EDGE_IDLE_HIGH_LIMIT)
            {
                ChannelCalibrationPtr->SingalState_u8p0 = CPCDDMOTPOS_SIGNAL_STATE_IDLE;
                if (ChannelCalibrationPtr->SimpleHighPeekDoneFlag == FALSE)
                {
                    ChannelCalibrationPtr->HighPeeksList[ChannelCalibrationPtr->HighPeekCnt_u8p0] = ChannelCalibrationPtr->MaxPeekTemp_u16p0;
                    ChannelCalibrationPtr->HighPeekCnt_u8p0++;
                    if (ChannelCalibrationPtr->HighPeekCnt_u8p0 >= CPCDDMOTPOS_CALIBRATION_TIMES)
                    {
                        ChannelCalibrationPtr->HighPeekCnt_u8p0 = 0u;
                        ChannelCalibrationPtr->SimpleHighPeekDoneFlag = TRUE;
                    }
                }
            }
        break;
        case CPCDDMOTPOS_SIGNAL_STATE_LOW:
            if (ChannelCalibrationPtr->ChannelParaPtr->AdcValue_u16p0 < ChannelCalibrationPtr->MinPeekTemp_u16p0)
            {
                ChannelCalibrationPtr->MinPeekTemp_u16p0 = ChannelCalibrationPtr->ChannelParaPtr->AdcValue_u16p0;
            }
            else if (ChannelCalibrationPtr->ChannelParaPtr->AdcValue_u16p0 > CPCDDMOTPOS_DETECT_EDGE_IDLE_LOW_LIMIT)
            {
                ChannelCalibrationPtr->SingalState_u8p0 = CPCDDMOTPOS_SIGNAL_STATE_IDLE;
                if (ChannelCalibrationPtr->SimpleLowPeekDoneFlag == FALSE)
                {
                    ChannelCalibrationPtr->LowPeeksList[ChannelCalibrationPtr->LowPeekCnt_u8p0] = ChannelCalibrationPtr->MinPeekTemp_u16p0;
                    ChannelCalibrationPtr->LowPeekCnt_u8p0++;
                    if (ChannelCalibrationPtr->LowPeekCnt_u8p0 >= CPCDDMOTPOS_CALIBRATION_TIMES)
                    {
                        ChannelCalibrationPtr->LowPeekCnt_u8p0 = 0u;
                        ChannelCalibrationPtr->SimpleLowPeekDoneFlag = TRUE;
                    }
                }
            }
        break;
        default:
            ChannelCalibrationPtr->SingalState_u8p0 = CPCDDMOTPOS_SIGNAL_STATE_IDLE;
        break;
    }
}

static void CpCddMotPos_GetChannelParaNormalization(CpCddMotPos_ChannelCalibrationPackageType *ChannelCalibrationPtr)
{
    uint32 SumHignPeek = 0u;
    uint32 SumLowPeek = 0u;
    uint32 AverageHignPeek = 0u;
    uint32 AverageLowPeek = 0u;
    uint32 HignPeek_Max = 0u;
    uint32 HignPeek_Min = 0u;
    uint32 LowPeek_Max = 0u;
    uint32 LowPeek_Min = 0u;
    uint8 Cnt;

    if (ChannelCalibrationPtr == NULL_PTR)
    {
        return;
    }

    HignPeek_Max = ChannelCalibrationPtr->HighPeeksList[1];
    HignPeek_Min = ChannelCalibrationPtr->HighPeeksList[1];
    LowPeek_Max = ChannelCalibrationPtr->LowPeeksList[1];
    LowPeek_Min = ChannelCalibrationPtr->LowPeeksList[1];

    for (Cnt = 1u; Cnt < (CPCDDMOTPOS_CALIBRATION_TIMES - 1u); Cnt++)
    {
        SumHignPeek += ChannelCalibrationPtr->HighPeeksList[Cnt];
        SumLowPeek += ChannelCalibrationPtr->LowPeeksList[Cnt];
        if (ChannelCalibrationPtr->HighPeeksList[Cnt] > HignPeek_Max)
        {
            HignPeek_Max = ChannelCalibrationPtr->HighPeeksList[Cnt];
        }
        if (ChannelCalibrationPtr->HighPeeksList[Cnt] < HignPeek_Min)
        {
            HignPeek_Min = ChannelCalibrationPtr->HighPeeksList[Cnt];
        }
        if (ChannelCalibrationPtr->LowPeeksList[Cnt] > LowPeek_Max)
        {
            LowPeek_Max = ChannelCalibrationPtr->LowPeeksList[Cnt];
        }
        if (ChannelCalibrationPtr->LowPeeksList[Cnt] < LowPeek_Min)
        {
            LowPeek_Min = ChannelCalibrationPtr->LowPeeksList[Cnt];
        }
    }

    SumHignPeek = SumHignPeek - HignPeek_Max - HignPeek_Min;
    SumLowPeek = SumLowPeek - LowPeek_Max - LowPeek_Min;

    AverageHignPeek = SumHignPeek / (CPCDDMOTPOS_CALIBRATION_TIMES - 4u);
    AverageLowPeek = SumLowPeek / (CPCDDMOTPOS_CALIBRATION_TIMES - 4u);

    ChannelCalibrationPtr->ChannelParaPtr->AmpInverse_f32p0 =
        (2.0f / (float32)(AverageHignPeek - AverageLowPeek));
    ChannelCalibrationPtr->ChannelParaPtr->Offset_u16p0 =
        ((uint16)(AverageHignPeek + AverageLowPeek) / 2u);
}

static float32 CpCddMotPos_GetAngleNormalization(float32 Normalization_Y_f32p0, float32 Normalization_X_f32p0)
{
    float32 Normalization_Angle_f32p0 = 0.0f;

    Normalization_Angle_f32p0 = atan2f(Normalization_Y_f32p0, Normalization_X_f32p0) * PI2_INVERSE;
    if (Normalization_Angle_f32p0 < 0.0f)
    {
        Normalization_Angle_f32p0 += 1.0f;
    }
    return Normalization_Angle_f32p0;
}

static void CpCddMotPos_GetAdcValueNormalization(void)
{
    CpCddMotPos_ChannelPara_CosA.NormalizedValue_f32p0 =
        CpCddMotPos_ChannelPara_CosA.AmpInverse_f32p0 *
        (float32)(CpCddMotPos_ChannelPara_CosA.AdcValue_u16p0 -
        CpCddMotPos_ChannelPara_CosA.Offset_u16p0);
    CpCddMotPos_ChannelPara_SinA.NormalizedValue_f32p0 =
        CpCddMotPos_ChannelPara_SinA.AmpInverse_f32p0 *
        (float32)(CpCddMotPos_ChannelPara_SinA.AdcValue_u16p0 -
        CpCddMotPos_ChannelPara_SinA.Offset_u16p0);
    CpCddMotPos_ChannelPara_CosB.NormalizedValue_f32p0 =
        CpCddMotPos_ChannelPara_CosB.AmpInverse_f32p0 *
        (float32)(CpCddMotPos_ChannelPara_CosB.AdcValue_u16p0 -
        CpCddMotPos_ChannelPara_CosB.Offset_u16p0);
    CpCddMotPos_ChannelPara_SinB.NormalizedValue_f32p0 =
        CpCddMotPos_ChannelPara_SinB.AmpInverse_f32p0 *
        (float32)(CpCddMotPos_ChannelPara_SinB.AdcValue_u16p0 -
        CpCddMotPos_ChannelPara_SinB.Offset_u16p0);
}

static Std_ReturnType CpCddMotPos_SamplePositionCalibration(float32 *ElectricAngleFocPtr)
{
    float32 MachineAngle_f32p0;
    float32 ElectricAngle_f32p0;

    if (CpCddMotPos_GetAdcValueWithCheck() != E_OK)
    {
        return E_NOT_OK;
    }
    CpCddMotPos_GetAdcValueNormalization();
    MachineAngle_f32p0 = CpCddMotPos_GetAngleNormalization(CpCddMotPos_ChannelPara_SinA.NormalizedValue_f32p0,
                                                           CpCddMotPos_ChannelPara_CosA.NormalizedValue_f32p0);
    ElectricAngle_f32p0 = MachineAngle_f32p0 * CPCDDMOTPOS_NUMBER_OF_MAGNET_POLES_PAIRS;
    ElectricAngle_f32p0 -= (uint32)(ElectricAngle_f32p0); /** 类型转换趋零截断，减去整数部分，保留小数部分 */
    if (ElectricAngleFocPtr != NULL_PTR)
    {
        *ElectricAngleFocPtr = ElectricAngle_f32p0;
    }
    return E_OK;
}

static Std_ReturnType CpCddMotPos_SamplePositionRun(float32 *ElectricAngleFocPtr)
{
    boolean ChannelAValid = TRUE;
    boolean ChannelBValid = TRUE;
    float32 AngleA_f32p0 = 0.0f;
    float32 AngleB_f32p0 = 0.0f;
    float32 AngleSyncDiff = 0.0f;
    float32 LasA_f32p0 = 0.0f;
    float32 LasB_f32p0 = 0.0f;

    if (CpCddMotPos_GetAdcValueWithCheck() != E_OK)
    {
        return E_NOT_OK;
    }
    CpCddMotPos_GetAdcValueNormalization();
    LasA_f32p0 = CpCddMotPos_ChannelPara_CosA.NormalizedValue_f32p0 * CpCddMotPos_ChannelPara_CosA.NormalizedValue_f32p0
                + CpCddMotPos_ChannelPara_SinA.NormalizedValue_f32p0 * CpCddMotPos_ChannelPara_SinA.NormalizedValue_f32p0;
    LasB_f32p0 = CpCddMotPos_ChannelPara_CosB.NormalizedValue_f32p0 * CpCddMotPos_ChannelPara_CosB.NormalizedValue_f32p0
                + CpCddMotPos_ChannelPara_SinB.NormalizedValue_f32p0 * CpCddMotPos_ChannelPara_SinB.NormalizedValue_f32p0;
    if (((LasA_f32p0 < CPCDDMOTPOS_LAS_LIMIT_LOW) || (LasA_f32p0 > CPCDDMOTPOS_LAS_LIMIT_HIGH))
    && (CpCddMotPos_CalPosParaDoneFlag == TRUE))
    {
        ChannelAValid = FALSE;
        CpCddMotPos_ErrPackage.ChannelA_Failure = TRUE;
    }
    else
    {
        ChannelAValid = TRUE;
        CpCddMotPos_ErrPackage.ChannelA_Failure = FALSE;
    }
    if (((LasB_f32p0 < CPCDDMOTPOS_LAS_LIMIT_LOW) || (LasB_f32p0 > CPCDDMOTPOS_LAS_LIMIT_HIGH))
    && (CpCddMotPos_CalPosParaDoneFlag == TRUE))
    {
        ChannelBValid = FALSE;
        CpCddMotPos_ErrPackage.ChannelB_Failure = TRUE;
    }
    else
    {
        ChannelBValid = TRUE;
        CpCddMotPos_ErrPackage.ChannelB_Failure = FALSE;
    }
    AngleA_f32p0 = CpCddMotPos_GetAngleNormalization(CpCddMotPos_ChannelPara_SinA.NormalizedValue_f32p0,
                                                     CpCddMotPos_ChannelPara_CosA.NormalizedValue_f32p0);
    AngleB_f32p0 = CpCddMotPos_GetAngleNormalization(CpCddMotPos_ChannelPara_SinB.NormalizedValue_f32p0,
                                                     CpCddMotPos_ChannelPara_CosB.NormalizedValue_f32p0);
    if ((ChannelAValid == FALSE) && (ChannelBValid == FALSE))
    {
        CpCddMotPos_ErrPackage.ChannelAll_FailureCnt++;
        if (CpCddMotPos_ErrPackage.ChannelAll_FailureCnt > CPCDDMOTPOS_CHANNEL_ALL_FAILURE_CNT_LIMIT)
        {
            CpCddMotPos_ErrPackage.ChannelAll_Failure = TRUE;
            CpCddMotPos_ErrPackage.ChannelAll_FailureCnt = 0u;
            return E_NOT_OK;
        }
        else
        {
            /** 估算角度 */
            CpCddMotPos_Value.MachineAngleOld_f32p0 = CpCddMotPos_Value.MachineAngle_f32p0;
            CpCddMotPos_Value.MachineAngle_f32p0 = CpCddMotPos_Value.MachineAngleOld_f32p0 + CpCddMotPos_Value.MachineAngleErrOld_f32p0;
            if (CpCddMotPos_Value.MachineAngle_f32p0 < 0.0f)
            {
                CpCddMotPos_Value.MachineAngle_f32p0 += 1.0f;
            }
            else if (CpCddMotPos_Value.MachineAngle_f32p0 > 1.0f)
            {
                CpCddMotPos_Value.MachineAngle_f32p0 -= 1.0f;
            }
        }
    }
    else if ((ChannelAValid == TRUE) && (ChannelBValid == TRUE))
    {
        CpCddMotPos_ErrPackage.ChannelAll_Failure = FALSE;
        CpCddMotPos_ErrPackage.ChannelAll_FailureCnt = 0u;
        AngleSyncDiff = (float32)fabsf(AngleA_f32p0 - AngleB_f32p0);
        if (AngleSyncDiff > 0.5f)
        {
            AngleSyncDiff = 1.0f - AngleSyncDiff;
        }
        if (AngleSyncDiff > CPCDDMOTPOS_THETA_ERROR)
        {
            CpCddMotPos_ErrPackage.TimeOutSyncFailureCnt++;
            if ((CpCddMotPos_ErrPackage.TimeOutSyncFailureCnt > CPCDDMOTPOS_TIMEOUT_SYNC_FAILURE_CNT_LIMIT))
            {
                CpCddMotPos_ErrPackage.TimeOutSyncFailure = TRUE;
                CpCddMotPos_ErrPackage.TimeOutSyncFailureCnt = 0u;
                return E_NOT_OK;
            }
            else
            {
                ;/** 什么都不做，默认使用通道A */
            }
        }
        else
        {
            CpCddMotPos_ErrPackage.TimeOutSyncFailure = FALSE;
            CpCddMotPos_ErrPackage.TimeOutSyncFailureCnt = 0u;
        }
        CpCddMotPos_Value.MachineAngleOld_f32p0 = CpCddMotPos_Value.MachineAngle_f32p0;
        CpCddMotPos_Value.MachineAngle_f32p0 = AngleA_f32p0;
    }
    /* ChannelBValid == FALSE */
    else if (ChannelAValid == TRUE)
    {
        CpCddMotPos_Value.MachineAngleOld_f32p0 = CpCddMotPos_Value.MachineAngle_f32p0;
        CpCddMotPos_Value.MachineAngle_f32p0 = AngleA_f32p0;
    }
    /* ChannelAValid == FALSE */
    else
    {
        CpCddMotPos_Value.MachineAngleOld_f32p0 = CpCddMotPos_Value.MachineAngle_f32p0;
        CpCddMotPos_Value.MachineAngle_f32p0 = AngleB_f32p0;
    }
    CpCddMotPos_Value.EletricAngle_f32p0 = CpCddMotPos_Value.MachineAngle_f32p0 * CPCDDMOTPOS_NUMBER_OF_MAGNET_POLES_PAIRS;
    CpCddMotPos_Value.EletricAngle_f32p0 -= (uint32)(CpCddMotPos_Value.EletricAngle_f32p0);
    CpCddMotPos_Value.EletricAngle_f32p0 -= CpCddMotPos_Value.ElectricAngleOffset_f32p0;
    if (CpCddMotPos_Value.EletricAngle_f32p0 < 0.0f)
    {
        CpCddMotPos_Value.EletricAngle_f32p0 += 1.0f;
    }
    if (ElectricAngleFocPtr != NULL_PTR)
    {
        *ElectricAngleFocPtr = CpCddMotPos_Value.EletricAngle_f32p0;
    }
    return E_OK;
}

static Std_ReturnType CpCddMotPos_CalibrationDataWriteToE2Prom(boolean Status)
{
    static boolean NvmServiceStartFlag = FALSE;
    static IdtMotorPosCalData MotorPosCalData;
    Std_ReturnType Ret = E_OK;

    if (NvmServiceStartFlag == FALSE)
    {
        NvmServiceStartFlag = TRUE;
        if (Status == TRUE)
        {
            MotorPosCalData.MotPosChannelCosAOffset_u16p0 = CpCddMotPos_ChannelPara_CosA.Offset_u16p0;
            MotorPosCalData.MotPosChannelCosAAmpInverse_f32p0 = CpCddMotPos_ChannelPara_CosA.AmpInverse_f32p0;
            MotorPosCalData.MotPosChannelSinAOffset_u16p0 = CpCddMotPos_ChannelPara_SinA.Offset_u16p0;
            MotorPosCalData.MotPosChannelSinAAmpInverse_f32p0 = CpCddMotPos_ChannelPara_SinA.AmpInverse_f32p0;
            MotorPosCalData.MotPosChannelCosBOffset_u16p0 = CpCddMotPos_ChannelPara_CosB.Offset_u16p0;
            MotorPosCalData.MotPosChannelCosBAmpInverse_f32p0 = CpCddMotPos_ChannelPara_CosB.AmpInverse_f32p0;
            MotorPosCalData.MotPosChannelSinBOffset_u16p0 = CpCddMotPos_ChannelPara_SinB.Offset_u16p0;
            MotorPosCalData.MotPosChannelSinBAmpInverse_f32p0 = CpCddMotPos_ChannelPara_SinB.AmpInverse_f32p0;
            MotorPosCalData.MotPosElectricAngleOffset_f32p0 = CpCddMotPos_Value.ElectricAngleOffset_f32p0;
            MotorPosCalData.MotPosCalibrationDoneFlag_u8p0 = TRUE;
        }
        else
        {
            MotorPosCalData.MotPosChannelCosAOffset_u16p0 = 0x00u;
            MotorPosCalData.MotPosChannelCosAAmpInverse_f32p0 = 0.0f;
            MotorPosCalData.MotPosChannelSinAOffset_u16p0 = 0x00u;
            MotorPosCalData.MotPosChannelSinAAmpInverse_f32p0 = 0.0f;
            MotorPosCalData.MotPosChannelCosBOffset_u16p0 = 0x00u;
            MotorPosCalData.MotPosChannelCosBAmpInverse_f32p0 = 0.0f;
            MotorPosCalData.MotPosChannelSinBOffset_u16p0 = 0x00u;
            MotorPosCalData.MotPosChannelSinBAmpInverse_f32p0 = 0.0f;
            MotorPosCalData.MotPosElectricAngleOffset_f32p0 = 0.0f;
            MotorPosCalData.MotPosCalibrationDoneFlag_u8p0 = FALSE;
        }

        (void)Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteMotorPosition(&MotorPosCalData);
        return RTE_E_PiMotPosService_MotPos_Pending;
    }
    else
    {
        Ret = Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteMotorPosition(&MotorPosCalData);
        if (Ret == RTE_E_PiNvmInterfaceServer_NVM_IS_OK)
        {
            NvmServiceStartFlag = FALSE;
            return RTE_E_PiMotPosService_MotPos_Ok;
        }
        else if (Ret == RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK)
        {
            NvmServiceStartFlag = FALSE;
            return RTE_E_PiMotPosService_MotPos_Failure;
        }
        else
        {
            return RTE_E_PiMotPosService_MotPos_Pending;
        }
    }
}

static Std_ReturnType CpCddMotPos_ClearPositionStudyData(void)
{
    IdtMotorPosCalData MotorPosCalData;

    memset(&MotorPosCalData, 0, sizeof(IdtMotorPosCalData));
    return Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteMotorPosition(&MotorPosCalData);
}

static boolean CpCddMotPos_ParameterIsOk(CpCddMotPos_ChannelParameterPackageType *ChannelParameterPtr)
{
    if (ChannelParameterPtr->Offset_u16p0 < CPCDDMOTPOS_OFFSET_LOW_LIMIT ||
        ChannelParameterPtr->Offset_u16p0 > CPCDDMOTPOS_OFFSET_HIGH_LIMIT)
    {
        return FALSE;
    }
    else if (ChannelParameterPtr->AmpInverse_f32p0 < CPCDDMOTPOS_AMP_INVERSE_LOW_LIMIT ||
             ChannelParameterPtr->AmpInverse_f32p0 > CPCDDMOTPOS_AMP_INVERSE_HIGH_LIMIT)
    {
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}
