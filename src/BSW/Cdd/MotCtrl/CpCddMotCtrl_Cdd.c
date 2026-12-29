/*******************************************************************************
**                                                                            **
**  FILENAME    : CpCddMotCtrl_Cdd.c                                          **
**                                                                            **
**  DESCRIPTION : CpCddMotCtrl 具体实现（FOC 主控、标定、诊断与上下行数据）    **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "CpCddMotCtrl.h"
#include "Rte_CpCddMotCtrl.h"
#include "CddPmsmFluxweak.h"
#include "Pwm.h"
#include "Pwm_Cfg.h"
#include "string.h"
#include "math.h"
#include "stdlib.h"

/*******************************************************************************
**                      Global Variable Section                               **
*******************************************************************************/
float32 com_IqRef_f32p0 = 0.0f;
float32 com_IdRef_f32p0 = 0.0f;
float32 com_floatIbusCurr = 0.0f;
sint16  AimTorque_Undeal = 0;
sint16  CpCddMotCtrl_AimTorque_s16p10 = 0;
float32 CpCddMotCtrl_EstimatedTorque_f32p0 = 0.0f;
sint16  CpCddMotCtrl_EstimatedTorque_s16p10 = 0;
CddPmsmFoc_ModeType com_enumFocMode;
CpCddMotCtrl_CaliPosSensorModeEnum CpCddMotCtrl_CaliPosSensorMode;
CpCddMotCtrl_TorqueDiffType CpCddMotCtrl_TorqueDiffPid;
CddPmsmFoc_PidPackageType CpCddMotCtrl_PidPackageIqFoc;
CddPmsmFoc_PidPackageType CpCddMotCtrl_PidPackageIdFoc;
CddPmsmFoc_PidPackageType CpCddMotCtrl_PidPackageSpeedRpm;
CpCddMotCtrl_CalibrationPidType CpCddMotCtrl_CalibrationPid;
CpCddMotCtrl_CalibrationMotorSpeedType CpCddMotCtrl_MotorSpeed;
CddPmsmFoc_FeedbackCurrentType FeedbackCurrentFoc;
CpCddMotCtrl_ErrPackageType CpCddMotCtrl_ErrPackage;
float32 SampledCurrentFoc[CDDPMSMCRNT_NUMBER_OF_CURRENT_CHANNEL];

/*******************************************************************************
**                      Local Variable Section                                **
*******************************************************************************/
static uint8 CpCddMotCtrl_FocStatus = STD_IDLE;
static CpCddMotCtrl_SynchronousDatasType CpCddMotCtrl_SynchronousDatas;
static CddPmsmFoc_ReferenceVoltageType CpCddMotCtrl_ReferenceVoltageFoc;
static CddPmsmFoc_ReferenceCurrentType CpCddMotCtrl_ReferenceCurrentFoc;
static LuenbergerObserverType LuenbergerObserver;
static CddPmsmFoc_SvgenType OutputSvgenFoc;
static float32 ElectricAngle_pu = 0.0f;

/*******************************************************************************
**                      Local Function Prototypes Section                     **
*******************************************************************************/
static void CpCddMotCtrl_InitVals(void);
static void CpCddMotCtrl_EnableFocTask(void);
static void CpCddMotCtrl_DisableFocTask(void);
static void CpCddMotCtrl_PhaseSeqAdapt_Current(float32 *CurrentFocPtr);
static void CpCddMotCtrl_PhaseSeqAdapt_Svgen(CddPmsmFoc_SvgenType *SvgenFocPtr);
static void CpCddMotCtrl_UpdateSynchronousDatas(float32 *CurrentABCPtr);
static void CpCddMotCtrl_GetPidCalibrationData(uint16 VehicleSpeed_u16p0,
                                               const IdtMotCtrl_PidMotorType *PidFactor,
                                               const IdtPidHandTorqueDiff *PidHandTorqueDiff,
                                               const uint16 *PidMotorSpeedAxis,
                                               const uint16 *PidVehicleSpeedAxis);
static void CpCddMotCtrl_UpdatePidParameter(sint16 MotorSpeed_s16p0);
static void CpCddMotCtrl_SetFocReference(float32 IqReference_f32p0, float32 IdReference_f32p0);
static void CpCddMotCtrl_SetFocReference_VoltageOut_OpenMode(float32 VqReference_f32p0, float32 VdReference_f32p0);
static void CpCddMotCtrl_GetSynchronousDatas(CpCddMotCtrl_SynchronousDatasType *SynchronousDatasPtr);
static void LuenbergerObserver_Init(LuenbergerObserverType *ObserverPtr, float32 InitialTheta_f32p0);
static void LuenbergerObserver_Update(LuenbergerObserverType *ObserverPtr, float32 Theta_f32p0, float32 Torque_f32p0);

#if (MOTOR_MODE == MODE_SPEED_DEBUG)
static void CpCddMotCtrl_SpeedCycleInit(void);
static void CpCddMotCtrl_SpeedCycleUpdate(sint16 TargetSpeedRpm, sint16 FbkSpeedRpm, sint16 *AimTorque_s16p10);
#endif

/*******************************************************************************
**                      Local Function Section                                **
*******************************************************************************/
static void CpCddMotCtrl_InitVals(void)
{
    CpCddMotCtrl_FocStatus = STD_IDLE;

    memset(&CpCddMotCtrl_CalibrationPid, 0U, sizeof(CpCddMotCtrl_CalibrationPid));
    memset(&CpCddMotCtrl_ReferenceCurrentFoc, 0U, sizeof(CpCddMotCtrl_ReferenceCurrentFoc));
    memset(&CpCddMotCtrl_PidPackageIqFoc, 0U, sizeof(CpCddMotCtrl_PidPackageIqFoc));
    memset(&CpCddMotCtrl_PidPackageIdFoc, 0U, sizeof(CpCddMotCtrl_PidPackageIdFoc));
    memset(&CpCddMotCtrl_SynchronousDatas, 0U, sizeof(CpCddMotCtrl_SynchronousDatas));
    memset(&CpCddMotCtrl_ErrPackage, 0U, sizeof(CpCddMotCtrl_ErrPackage));
    CpCddMotCtrl_CaliPosSensorMode = AXIS_Q_MODE;

    CddPmsmCrnt_InitVals();
    CddPmsmFoc_InitVals();
    CddPmsmSvg_InitVals();
    LuenbergerObserver_Init(&LuenbergerObserver, (CpCddMotPos_Value.MachineAngle_f32p0 * PI2));
#if (MOTOR_MODE == MODE_SPEED_DEBUG)
    CpCddMotCtrl_SpeedCycleInit();
#endif
}

static void CpCddMotCtrl_EnableFocTask(void)
{
    CpCddMotCtrl_FocStatus = STD_ACTIVE;
}

static void CpCddMotCtrl_DisableFocTask(void)
{
    CpCddMotCtrl_FocStatus = STD_IDLE;
    memset(&CpCddMotCtrl_SynchronousDatas, 0U, sizeof(CpCddMotCtrl_SynchronousDatas));
}

static void CpCddMotCtrl_PhaseSeqAdapt_Current(float32 *CurrentFocPtr)
{
#if (CPCDDMOTCTRL_PHASE_SEQUENCE != CPCDDMOTCTRL_PHASE_SEQUENCE_UVW)
    float32 Temp;
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_UVW)
    /* 123 : 默认相序，无需处理 */
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_UWV)
    /* 132 */
    Temp = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_B];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_B] = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_C];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_C] = Temp;
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_VUW)
    /* 213 */
    Temp = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_A];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_A] = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_B];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_B] = Temp;
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_VWU)
    /* 231 */
    Temp = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_A];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_A] = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_B];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_B] = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_C];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_C] = Temp;
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_WUV)
    /* 312 */
    Temp = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_A];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_A] = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_C];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_C] = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_B];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_B] = Temp;
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_WVU)
    /* 321 */
    Temp = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_A];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_A] = CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_C];
    CurrentFocPtr[CPCDDMOTCTRL_CURRENT_CHANNEL_C] = Temp;
#endif
}

static void CpCddMotCtrl_PhaseSeqAdapt_Svgen(CddPmsmFoc_SvgenType *SvgenFocPtr)
{
#if (CPCDDMOTCTRL_PHASE_SEQUENCE != CPCDDMOTCTRL_PHASE_SEQUENCE_UVW)
    float32 Temp;
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_UVW)
    /* 123 : 默认相序，无需处理 */
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_UWV)
    /* 132 */
    Temp = SvgenFocPtr->Tb;
    SvgenFocPtr->Tb = SvgenFocPtr->Tc;
    SvgenFocPtr->Tc = Temp;
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_VUW)
    /* 213 */
    Temp = SvgenFocPtr->Ta;
    SvgenFocPtr->Ta = SvgenFocPtr->Tb;
    SvgenFocPtr->Tb = Temp;
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_VWU)
    /* 231 */
    Temp = SvgenFocPtr->Ta;
    SvgenFocPtr->Ta = SvgenFocPtr->Tb;
    SvgenFocPtr->Tb = SvgenFocPtr->Tc;
    SvgenFocPtr->Tc = Temp;
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_WUV)
    /* 312 */
    Temp = SvgenFocPtr->Ta;
    SvgenFocPtr->Ta = SvgenFocPtr->Tc;
    SvgenFocPtr->Tc = SvgenFocPtr->Tb;
    SvgenFocPtr->Tb = Temp;
#endif
#if (CPCDDMOTCTRL_PHASE_SEQUENCE == CPCDDMOTCTRL_PHASE_SEQUENCE_WVU)
    /* 321 */
    Temp = SvgenFocPtr->Ta;
    SvgenFocPtr->Ta = SvgenFocPtr->Tc;
    SvgenFocPtr->Tc = Temp;
#endif
}

static void CpCddMotCtrl_UpdateSynchronousDatas(float32 *CurrentABCPtr)
{
    CddPmsmFoc_ExportedDataType ExportedDataFoc;
    CddPmsmSvg_ExportedDataType ExportedDataSvg;

    CddPmsmFoc_GetExportedData(&ExportedDataFoc);
    CddPmsmSvg_GetExportedData(&ExportedDataSvg);

    CpCddMotCtrl_SynchronousDatas.CurrentABC[CDDPMSMCRNT_CURRENT_CHANNEL_A] = CurrentABCPtr[CDDPMSMCRNT_CURRENT_CHANNEL_A];
    CpCddMotCtrl_SynchronousDatas.CurrentABC[CDDPMSMCRNT_CURRENT_CHANNEL_B] = CurrentABCPtr[CDDPMSMCRNT_CURRENT_CHANNEL_B];
    CpCddMotCtrl_SynchronousDatas.CurrentABC[CDDPMSMCRNT_CURRENT_CHANNEL_C] = CurrentABCPtr[CDDPMSMCRNT_CURRENT_CHANNEL_C];
    CpCddMotCtrl_SynchronousDatas.FocPackage = ExportedDataFoc;
    CpCddMotCtrl_SynchronousDatas.SvgenPackage = ExportedDataSvg;
}

static void CpCddMotCtrl_GetPidCalibrationData(uint16 VehicleSpeed_u16p0,
                                               const IdtMotCtrl_PidMotorType *PidFactor,
                                               const IdtPidHandTorqueDiff *PidHandTorqueDiff,
                                               const uint16 *PidMotorSpeedAxis,
                                               const uint16 *PidVehicleSpeedAxis)
{
    const IdtMotCtrl_PidMotorType *SelectedPid;

    if (VehicleSpeed_u16p0 <= PidVehicleSpeedAxis[0])
    {
        SelectedPid = &PidFactor[0];
    }
    else if (VehicleSpeed_u16p0 <= PidVehicleSpeedAxis[1])
    {
        SelectedPid = &PidFactor[1];
    }
    else if (VehicleSpeed_u16p0 <= PidVehicleSpeedAxis[2])
    {
        SelectedPid = &PidFactor[2];
    }
    else
    {
        SelectedPid = &PidFactor[3];
    }

    CpCddMotCtrl_CalibrationPid.Pid_iq_kp1 = SelectedPid->Pid_iq_kp1_f32;
    CpCddMotCtrl_CalibrationPid.Pid_iq_ki1 = SelectedPid->Pid_iq_ki1_f32;
    CpCddMotCtrl_CalibrationPid.Pid_id_kp1 = SelectedPid->Pid_id_kp1_f32;
    CpCddMotCtrl_CalibrationPid.Pid_id_ki1 = SelectedPid->Pid_id_ki1_f32;
    CpCddMotCtrl_CalibrationPid.Pid_iq_kp2 = SelectedPid->Pid_iq_kp2_f32;
    CpCddMotCtrl_CalibrationPid.Pid_iq_ki2 = SelectedPid->Pid_iq_ki2_f32;
    CpCddMotCtrl_CalibrationPid.Pid_id_kp2 = SelectedPid->Pid_id_kp2_f32;
    CpCddMotCtrl_CalibrationPid.Pid_id_ki2 = SelectedPid->Pid_id_ki2_f32;
    CpCddMotCtrl_CalibrationPid.Pid_iq_kp3 = SelectedPid->Pid_iq_kp3_f32;
    CpCddMotCtrl_CalibrationPid.Pid_iq_ki3 = SelectedPid->Pid_iq_ki3_f32;
    CpCddMotCtrl_CalibrationPid.Pid_id_kp3 = SelectedPid->Pid_id_kp3_f32;
    CpCddMotCtrl_CalibrationPid.Pid_id_ki3 = SelectedPid->Pid_id_ki3_f32;
    CpCddMotCtrl_CalibrationPid.Pid_iq_kp4 = SelectedPid->Pid_iq_kp4_f32;
    CpCddMotCtrl_CalibrationPid.Pid_iq_ki4 = SelectedPid->Pid_iq_ki4_f32;
    CpCddMotCtrl_CalibrationPid.Pid_id_kp4 = SelectedPid->Pid_id_kp4_f32;
    CpCddMotCtrl_CalibrationPid.Pid_id_ki4 = SelectedPid->Pid_id_ki4_f32;
    CpCddMotCtrl_CalibrationPid.Pid_iq_max = SelectedPid->Pid_iq_max_f32;
    CpCddMotCtrl_CalibrationPid.Pid_id_max = SelectedPid->Pid_id_max_f32;
    CpCddMotCtrl_CalibrationPid.Iq_DeadZone = SelectedPid->Iq_DeadZone_f32;
    CpCddMotCtrl_CalibrationPid.Id_DeadZone = SelectedPid->Id_DeadZone_f32;

    CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Threshold = PidHandTorqueDiff->TorqueDiff_Threshold_u16p10;
    CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Max = PidHandTorqueDiff->TorqueDiff_Max_f32;
    CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb = PidHandTorqueDiff->TorqueDiff_Kb_f32;

    CpCddMotCtrl_MotorSpeed.MotorSpeed[0] = PidMotorSpeedAxis[0];
    CpCddMotCtrl_MotorSpeed.MotorSpeed[1] = PidMotorSpeedAxis[1];
    CpCddMotCtrl_MotorSpeed.MotorSpeed[2] = PidMotorSpeedAxis[2];
    CpCddMotCtrl_MotorSpeed.MotorSpeed[3] = PidMotorSpeedAxis[3];
}

static void CpCddMotCtrl_UpdatePidParameter(sint16 MotorSpeed_s16p0)
{
    uint16 MotorSpeedabs = 0u;
    float32 com_intTorquePhaseDiff_Ka = 1.0f;

    MotorSpeedabs = (uint16)abs(MotorSpeed_s16p0);

    CpCddMotCtrl_PidPackageIqFoc.Umax = CpCddMotCtrl_CalibrationPid.Pid_iq_max;
    CpCddMotCtrl_PidPackageIqFoc.Umin = -CpCddMotCtrl_CalibrationPid.Pid_iq_max;
    CpCddMotCtrl_PidPackageIqFoc.DeadZone = CpCddMotCtrl_CalibrationPid.Iq_DeadZone;

    CpCddMotCtrl_PidPackageIdFoc.Umax = CpCddMotCtrl_CalibrationPid.Pid_id_max;
    CpCddMotCtrl_PidPackageIdFoc.Umin = -CpCddMotCtrl_CalibrationPid.Pid_id_max;
    CpCddMotCtrl_PidPackageIdFoc.DeadZone = CpCddMotCtrl_CalibrationPid.Id_DeadZone;

    /** 因为扭距差恒等于0, 则 com_intTorquePhaseDiff_Ka 恒等于1 */
    com_intTorquePhaseDiff_Ka = 1.0f;

    if (com_intTorquePhaseDiff_Ka >= CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Max)
    {
        com_intTorquePhaseDiff_Ka = CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Max;
    }

    if (MotorSpeedabs <= CpCddMotCtrl_MotorSpeed.MotorSpeed[0])
    {
        CpCddMotCtrl_PidPackageIqFoc.Kp = CpCddMotCtrl_CalibrationPid.Pid_iq_kp1 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIqFoc.Ki = CpCddMotCtrl_CalibrationPid.Pid_iq_ki1 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIdFoc.Kp = CpCddMotCtrl_CalibrationPid.Pid_id_kp1 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIdFoc.Ki = CpCddMotCtrl_CalibrationPid.Pid_id_ki1 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
    }
    else if (MotorSpeedabs <= CpCddMotCtrl_MotorSpeed.MotorSpeed[1])
    {
        CpCddMotCtrl_PidPackageIqFoc.Kp = CpCddMotCtrl_CalibrationPid.Pid_iq_kp2 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIqFoc.Ki = CpCddMotCtrl_CalibrationPid.Pid_iq_ki2 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIdFoc.Kp = CpCddMotCtrl_CalibrationPid.Pid_id_kp2 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIdFoc.Ki = CpCddMotCtrl_CalibrationPid.Pid_id_ki2 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
    }
    else if (MotorSpeedabs <= CpCddMotCtrl_MotorSpeed.MotorSpeed[2])
    {
        CpCddMotCtrl_PidPackageIqFoc.Kp = CpCddMotCtrl_CalibrationPid.Pid_iq_kp3 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIqFoc.Ki = CpCddMotCtrl_CalibrationPid.Pid_iq_ki3 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIdFoc.Kp = CpCddMotCtrl_CalibrationPid.Pid_id_kp3 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIdFoc.Ki = CpCddMotCtrl_CalibrationPid.Pid_id_ki3 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
    }
    else
    {
        CpCddMotCtrl_PidPackageIqFoc.Kp = CpCddMotCtrl_CalibrationPid.Pid_iq_kp4 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIqFoc.Ki = CpCddMotCtrl_CalibrationPid.Pid_iq_ki4 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIdFoc.Kp = CpCddMotCtrl_CalibrationPid.Pid_id_kp4 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
        CpCddMotCtrl_PidPackageIdFoc.Ki = CpCddMotCtrl_CalibrationPid.Pid_id_ki4 * com_intTorquePhaseDiff_Ka * CpCddMotCtrl_TorqueDiffPid.TorqueDiff_Kb;
    }
}

static void CpCddMotCtrl_SetFocReference(float32 IqReference_f32p0, float32 IdReference_f32p0)
{
    CpCddMotCtrl_ReferenceCurrentFoc.Iq = IqReference_f32p0;
    CpCddMotCtrl_ReferenceCurrentFoc.Id = IdReference_f32p0;
}

static void CpCddMotCtrl_SetFocReference_VoltageOut_OpenMode(float32 VqReference_f32p0, float32 VdReference_f32p0)
{
    CpCddMotCtrl_ReferenceVoltageFoc.Vq = VqReference_f32p0;
    CpCddMotCtrl_ReferenceVoltageFoc.Vd = VdReference_f32p0;
}

static void CpCddMotCtrl_GetSynchronousDatas(CpCddMotCtrl_SynchronousDatasType *SynchronousDatasPtr)
{
    SynchronousDatasPtr->CurrentABC[CDDPMSMCRNT_CURRENT_CHANNEL_A] = CpCddMotCtrl_SynchronousDatas.CurrentABC[CDDPMSMCRNT_CURRENT_CHANNEL_A];
    SynchronousDatasPtr->CurrentABC[CDDPMSMCRNT_CURRENT_CHANNEL_B] = CpCddMotCtrl_SynchronousDatas.CurrentABC[CDDPMSMCRNT_CURRENT_CHANNEL_B];
    SynchronousDatasPtr->CurrentABC[CDDPMSMCRNT_CURRENT_CHANNEL_C] = CpCddMotCtrl_SynchronousDatas.CurrentABC[CDDPMSMCRNT_CURRENT_CHANNEL_C];
    SynchronousDatasPtr->FocPackage = CpCddMotCtrl_SynchronousDatas.FocPackage;
    SynchronousDatasPtr->SvgenPackage = CpCddMotCtrl_SynchronousDatas.SvgenPackage;
}

static void LuenbergerObserver_Init(LuenbergerObserverType *ObserverPtr, float32 InitialTheta_f32p0)
{
    ObserverPtr->A[0][0] = LUENBERGER_A00;
    ObserverPtr->A[0][1] = LUENBERGER_A01;
    ObserverPtr->A[0][2] = LUENBERGER_A02;
    ObserverPtr->A[1][0] = LUENBERGER_A10;
    ObserverPtr->A[1][1] = LUENBERGER_A11;
    ObserverPtr->A[1][2] = LUENBERGER_A12;
    ObserverPtr->A[2][0] = LUENBERGER_A20;
    ObserverPtr->A[2][1] = LUENBERGER_A21;
    ObserverPtr->A[2][2] = LUENBERGER_A22;

    ObserverPtr->B[0] = LUENBERGER_B0;
    ObserverPtr->B[1] = LUENBERGER_B1;
    ObserverPtr->B[2] = LUENBERGER_B2;

    ObserverPtr->C[0] = LUENBERGER_C0;
    ObserverPtr->C[1] = LUENBERGER_C1;
    ObserverPtr->C[2] = LUENBERGER_C2;

    ObserverPtr->L[0] = LUENBERGER_L0;
    ObserverPtr->L[1] = LUENBERGER_L1;
    ObserverPtr->L[2] = LUENBERGER_L2;

    ObserverPtr->Theta_Hat = InitialTheta_f32p0;
    ObserverPtr->Omega_Hat = 0.0f;
    ObserverPtr->TorqueLoad_Hat = 0.0f;

    ObserverPtr->theta_prev = InitialTheta_f32p0;
    ObserverPtr->theta_offset = 0.0;
}

static void LuenbergerObserver_Update(LuenbergerObserverType *ObserverPtr, float32 Theta_f32p0, float32 Torque_f32p0)
{
    float32 ThetaErr = 0.0f;
    float64 ThetaUnwrap = 0.0;
    float64 Y_hat = 0.0;
    float32 Err = 0.0f;
    sint32  Theta_Hat_New_s32 = 0;
    float32 Theta_Hat_New_f32 = 0.0f;
    sint32  Theta_Hat_s32 = 0;
    float32 Theta_Hat_f32 = 0.0f;
    float32 Omega_Hat_New = 0.0f;
    float32 TorqueLoad_Hat_New = 0.0f;

    ThetaErr = Theta_f32p0 - ObserverPtr->theta_prev;
    if (ThetaErr > PI)
    {
        ObserverPtr->theta_offset -= PI2;
    }
    else if (ThetaErr < -PI)
    {
        ObserverPtr->theta_offset += PI2;
    }

    ThetaUnwrap = (float64)Theta_f32p0 + ObserverPtr->theta_offset;
    ObserverPtr->theta_prev = Theta_f32p0;

    Theta_Hat_s32 = (sint32)ObserverPtr->Theta_Hat;
    Theta_Hat_f32 = (float32)(ObserverPtr->Theta_Hat - (float64)Theta_Hat_s32);

    /** 状态更新，C[0] = 1，其余为 0 */
    Y_hat = ObserverPtr->Theta_Hat;

    Err = (float32)(ThetaUnwrap - Y_hat);

    /** A[0][0] = 1 */
    Theta_Hat_New_s32 += Theta_Hat_s32;
    Theta_Hat_New_f32 += Theta_Hat_f32;
    Theta_Hat_New_f32 += ObserverPtr->A[0][1] * ObserverPtr->Omega_Hat;
    Theta_Hat_New_f32 += ObserverPtr->A[0][2] * ObserverPtr->TorqueLoad_Hat;
    Theta_Hat_New_f32 += ObserverPtr->L[0] * Err;

    /** A[1][1] = 1 */
    Omega_Hat_New += ObserverPtr->Omega_Hat;
    Omega_Hat_New += ObserverPtr->A[1][2] * ObserverPtr->TorqueLoad_Hat;
    Omega_Hat_New += ObserverPtr->B[1] * Torque_f32p0;
    Omega_Hat_New += ObserverPtr->L[1] * Err;

    /** A[2][2] = 1 */
    TorqueLoad_Hat_New += ObserverPtr->TorqueLoad_Hat;
    TorqueLoad_Hat_New += ObserverPtr->L[2] * Err;

    ObserverPtr->Theta_Hat = (float64)Theta_Hat_New_s32 + (float64)Theta_Hat_New_f32;
    ObserverPtr->Omega_Hat = Omega_Hat_New;
    ObserverPtr->TorqueLoad_Hat = TorqueLoad_Hat_New;

    if (ObserverPtr->Theta_Hat > PI_1024)
    {
        ObserverPtr->Theta_Hat -= PI_1024;
        ObserverPtr->theta_offset -= PI_1024;
    }
    else if (ObserverPtr->Theta_Hat < -PI_1024)
    {
        ObserverPtr->Theta_Hat += PI_1024;
        ObserverPtr->theta_offset += PI_1024;
    }
}

#if (MOTOR_MODE == MODE_SPEED_DEBUG)
static void CpCddMotCtrl_SpeedCycleInit(void)
{
    memset(&CpCddMotCtrl_PidPackageSpeedRpm, 0, sizeof(CpCddMotCtrl_PidPackageSpeedRpm));
    CpCddMotCtrl_PidPackageSpeedRpm.Kp = SPEED_CONTROL_KP;
    CpCddMotCtrl_PidPackageSpeedRpm.Ki = SPEED_CONTROL_KI;
    CpCddMotCtrl_PidPackageSpeedRpm.Umax = SPEED_CONTROL_MAXOUT;
    CpCddMotCtrl_PidPackageSpeedRpm.Umin = -SPEED_CONTROL_MAXOUT;
}

static void CpCddMotCtrl_SpeedCycleUpdate(sint16 TargetSpeedRpm, sint16 FbkSpeedRpm, sint16 *AimTorque_s16p10)
{
    TargetSpeedRpm = (sint16)(TargetSpeedRpm * RPM_TO_OMEGA);
    FbkSpeedRpm = (sint16)(FbkSpeedRpm * RPM_TO_OMEGA);
    CpCddMotCtrl_PidPackageSpeedRpm.Ref = TargetSpeedRpm;
    CpCddMotCtrl_PidPackageSpeedRpm.Fbk = FbkSpeedRpm;
    CpCddMotCtrl_PidPackageSpeedRpm.Err = CpCddMotCtrl_PidPackageSpeedRpm.Ref - CpCddMotCtrl_PidPackageSpeedRpm.Fbk;
    if (fabsf(CpCddMotCtrl_PidPackageSpeedRpm.Err) < CpCddMotCtrl_PidPackageSpeedRpm.DeadZone)
    {
        CpCddMotCtrl_PidPackageSpeedRpm.Err = 0;
    }
    CpCddMotCtrl_PidPackageSpeedRpm.up = CpCddMotCtrl_PidPackageSpeedRpm.Kp * CpCddMotCtrl_PidPackageSpeedRpm.Err;
    CpCddMotCtrl_PidPackageSpeedRpm.ui += CpCddMotCtrl_PidPackageSpeedRpm.Ki * CpCddMotCtrl_PidPackageSpeedRpm.Err;
    if (CpCddMotCtrl_PidPackageSpeedRpm.Kp != 0)
    {
        CpCddMotCtrl_PidPackageSpeedRpm.ui += CpCddMotCtrl_PidPackageSpeedRpm.ExtAw * (CpCddMotCtrl_PidPackageSpeedRpm.Ki / CpCddMotCtrl_PidPackageSpeedRpm.Kp);
    }
    CpCddMotCtrl_PidPackageSpeedRpm.UnlimitedOut = CpCddMotCtrl_PidPackageSpeedRpm.up + CpCddMotCtrl_PidPackageSpeedRpm.ui;
    if (CpCddMotCtrl_PidPackageSpeedRpm.UnlimitedOut < CpCddMotCtrl_PidPackageSpeedRpm.Umin)
    {
        CpCddMotCtrl_PidPackageSpeedRpm.LimitedOut = CpCddMotCtrl_PidPackageSpeedRpm.Umin;
    }
    else if (CpCddMotCtrl_PidPackageSpeedRpm.UnlimitedOut > CpCddMotCtrl_PidPackageSpeedRpm.Umax)
    {
        CpCddMotCtrl_PidPackageSpeedRpm.LimitedOut = CpCddMotCtrl_PidPackageSpeedRpm.Umax;
    }
    else
    {
        CpCddMotCtrl_PidPackageSpeedRpm.LimitedOut = CpCddMotCtrl_PidPackageSpeedRpm.UnlimitedOut;
    }
    *AimTorque_s16p10 = (sint16)(CpCddMotCtrl_PidPackageSpeedRpm.LimitedOut * 1024);
    CpCddMotCtrl_PidPackageSpeedRpm.ExtAw = CpCddMotCtrl_PidPackageSpeedRpm.LimitedOut - CpCddMotCtrl_PidPackageSpeedRpm.UnlimitedOut;
}
#endif /* MOTOR_MODE == MODE_SPEED_DEBUG */

/*******************************************************************************
**                      Global Function Section                               **
*******************************************************************************/
float32 CpCddMotCtrl_CalculateIbusCurrent(CpCddMotCtrl_SynchronousDatasType *SynchronousDatasPtr)
{
    float32 Power_f32p0 = 1.5f * (SynchronousDatasPtr->FocPackage.VdOut * SynchronousDatasPtr->FocPackage.IdFbk
                                + SynchronousDatasPtr->FocPackage.VqOut * SynchronousDatasPtr->FocPackage.IqFbk);
    return Power_f32p0 * BASE_CURRENT;
}

void CpCddMotCtrl_CaliPosSensorStart(void)
{
    float32 VqOut_f32p0 = 0.00f;
    float32 VdOut_f32p0 = 0.00f;

    if (CpCddMotCtrl_CaliPosSensorMode == AXIS_Q_MODE)
    {
        VdOut_f32p0 = 0.00f;
        VqOut_f32p0 = 0.028f;
    }
    if (CpCddMotCtrl_CaliPosSensorMode == AXIS_D_MODE)
    {
        VdOut_f32p0 = 0.028f;
        VqOut_f32p0 = 0.00f;
    }
    com_enumFocMode = CddPmsmFoc_OpenLoopMode;
    CpCddMotCtrl_SetFocReference_VoltageOut_OpenMode(VqOut_f32p0, VdOut_f32p0);
}

void CpCddMotCtrl_CaliPosSensorEnd(void)
{
    float32 VqOut_f32p0 = 0.00f;
    float32 VdOut_f32p0 = 0.00f;

    CpCddMotCtrl_SetFocReference_VoltageOut_OpenMode(VqOut_f32p0, VdOut_f32p0);
}

void CpCddMotCtrl_CaliPosOffsetStart(void)
{
    float32 VqOut_f32p0 = 0.00f;
    float32 VdOut_f32p0 = 0.015f;

    CpCddMotCtrl_SetFocReference_VoltageOut_OpenMode(VqOut_f32p0, VdOut_f32p0);
}

void CpCddMotCtrl_CaliPosOffsetEnd(void)
{
    float32 VqOut_f32p0 = 0.00f;
    float32 VdOut_f32p0 = 0.00f;

    CpCddMotCtrl_SetFocReference_VoltageOut_OpenMode(VqOut_f32p0, VdOut_f32p0);
}

void CpCddMotCtrl_MotorRunReady(void)
{
    com_IdRef_f32p0 = 0.00f;
    com_IqRef_f32p0 = 0.00f;
    com_enumFocMode = CddPmsmFoc_ClosedLoopMode;
    CpCddMotCtrl_SetFocReference(com_IqRef_f32p0, com_IdRef_f32p0);
}

void CpCddMotCtrl_CurrentMidpointDetection(uint8 CurrentChannel, uint16 *CalibrationStatus, uint16 *CurMid)
{
    *CurMid = CddPmsmCrnt_CalibrateCurrentSensor(CurrentChannel, CalibrationStatus);

    if (*CalibrationStatus != STD_ON)
    {
        *CalibrationStatus = RTE_E_PiMotPosService_MotPos_Pending;
    }
    else
    {
        *CalibrationStatus = RTE_E_PiMotPosService_MotPos_Ok;
    }
}

void CpCddMotCtrl_DisableSvgenUpdateOutput(void)
{
    CddPmsmSvg_DisableUpdateOutput();
}

void CpCddMotCtrl_EnableSvgenUpdateOutput(void)
{
    CddPmsmSvg_EnableUpdateOutput();
}

void CpCddMotCtrl_MainFunction(void)
{
    float32 ElectricAngleSpeed_pu = 0.0f;
    float32 MechineAngle = 0.0f;
    Std_ReturnType Ret = RTE_E_OK;

    /** 位置传感器出现错误，停止电机 */
    if ((CpCddMotPos_Value.AngleFaultFlag == TRUE) && (CpCddMotCtrl_FocStatus == STD_ACTIVE))
    {
        CpCddMotCtrl_MotorOff();
    }
    /** 正常获取角度 */
    if (CpCddMotPos_Value.AngleFaultFlag == FALSE)
    {
        Ret = Rte_Call_PpMotPosService_MotPos_SamplePosition(&ElectricAngle_pu);
        (void)Ret;
    }

    if (CpCddMotCtrl_FocStatus == STD_ACTIVE)
    {
        /** 龙伯格观测器估计速度 */
        MechineAngle = CpCddMotPos_Value.MachineAngle_f32p0 * PI2;
        CpCddMotCtrl_EstimatedTorque_f32p0 = CpCddMotCtrl_SynchronousDatas.FocPackage.IqFbk * BASE_CURRENT * ASSIST_MOTOR_TORQUE_CONST;
        CpCddMotCtrl_EstimatedTorque_s16p10 = (sint16)(CpCddMotCtrl_EstimatedTorque_f32p0 * 1024);
        LuenbergerObserver_Update(&LuenbergerObserver, MechineAngle, CpCddMotCtrl_EstimatedTorque_f32p0);
        ElectricAngleSpeed_pu = LuenbergerObserver.Omega_Hat * BASE_OMEGAM_INV;
        CpCddMotPos_Value.FilterSpeedRpm_s16p0 = (sint16)(ElectricAngleSpeed_pu * BASE_SPEED);

        CddPmsmCrnt_GetSampleCurrentResult(SampledCurrentFoc, OutputSvgenFoc.VectorSector);
        CpCddMotCtrl_PhaseSeqAdapt_Current(SampledCurrentFoc);

        FeedbackCurrentFoc.As = SampledCurrentFoc[CPCDDMOTCTRL_CURRENT_CHANNEL_A];
        FeedbackCurrentFoc.Bs = SampledCurrentFoc[CPCDDMOTCTRL_CURRENT_CHANNEL_B];
        FeedbackCurrentFoc.Cs = SampledCurrentFoc[CPCDDMOTCTRL_CURRENT_CHANNEL_C];

        CddPmsmFoc_FocCalculation(&CpCddMotCtrl_ReferenceCurrentFoc,
                                  &CpCddMotCtrl_ReferenceVoltageFoc,
                                  &FeedbackCurrentFoc,
                                  ElectricAngle_pu,
                                  &CpCddMotCtrl_PidPackageIqFoc,
                                  &CpCddMotCtrl_PidPackageIdFoc,
                                  &OutputSvgenFoc,
                                  com_enumFocMode);

        CpCddMotCtrl_PhaseSeqAdapt_Svgen(&OutputSvgenFoc);
        CddPmsmSvg_UpdateOutput(&OutputSvgenFoc);
        CpCddMotCtrl_UpdateSynchronousDatas(SampledCurrentFoc);
    }
}

void CpCddMotCtrl_MotorOff(void)
{
    CpCddMotCtrl_DisableFocTask();
    Pwm_SetDutyCycle(PWM_H1_AND_L1, 0u);
    Pwm_SetDutyCycle(PWM_H2_AND_L2, 0u);
    Pwm_SetDutyCycle(PWM_H3_AND_L3, 0u);
}

void CpCddMotCtrl_MotorOn(void)
{
    CpCddMotCtrl_InitVals();
    CpCddMotCtrl_SetFocReference(0.0f, 0.0f);
    CpCddMotCtrl_EnableFocTask();
}

void CpCddMotCtrl_ResetSvgenOutput(void)
{
    CddPmsmSvg_ResetOutput();
}

void CpCddMotCtrl_CheckDiag(void)
{
    float32 PhaseCurrentMidAbs = 0.0f;
    boolean OverPhaseCurrentFlag = FALSE;
    float32 PhaseCurrent[3];
    uint8 Cnt;

    /** 判断相电流是否过流 START */
    CddPmsmCrnt_GetPhaseCurrent(PhaseCurrent);
    for (Cnt = 0u; Cnt < 3u; Cnt++)
    {
        if (PhaseCurrent[Cnt] > CPCDDMOTCTRL_OVER_CURRENT_THRESHOLD)
        {
            OverPhaseCurrentFlag = TRUE;
        }
    }

    if (OverPhaseCurrentFlag == TRUE)
    {
        CpCddMotCtrl_ErrPackage.OverCurrentErrCnt++;
    }
    else
    {
        CpCddMotCtrl_ErrPackage.OverCurrentErrCnt = 0u;
    }

    if (CpCddMotCtrl_ErrPackage.OverCurrentErrCnt >= (uint8)CPCDDMOTCTRL_OVER_CURRENT_TIME)
    {
        CpCddMotCtrl_ErrPackage.OverCurrentErrCnt = 0u;
        CpCddMotCtrl_ErrPackage.OverCurrentErrFlag = TRUE;
        (void)Rte_Call_Event_ID_MOTCTRL_OVERCURRENT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
    }
    /** 判断相电流是否过流 END */

    /** 判断三相电流中点是否偏移 START */
    PhaseCurrentMidAbs = fabsf((float32)CddPmsmCrnt_CurrentAdOffset) * CDDPMSMCRNT_FACTOR;

    if (PhaseCurrentMidAbs > CPCDDMOTCTRL_CURRENTMID_OFFSET_THRESHOLD)
    {
        CpCddMotCtrl_ErrPackage.MidCurrentOffsetErrCnt++;
    }
    else
    {
        CpCddMotCtrl_ErrPackage.MidCurrentOffsetErrCnt = 0u;
    }

    if (CpCddMotCtrl_ErrPackage.MidCurrentOffsetErrCnt >= (uint8)CPCDDMOTCTRL_CURRENTMID_OFFSET_TIME)
    {
        CpCddMotCtrl_ErrPackage.MidCurrentOffsetErrCnt = 0u;
        CpCddMotCtrl_ErrPackage.MidCurrentOffsetErrFlag = TRUE;
        (void)Rte_Call_Event_ID_MOTCTRL_CURRENTMID_OFFSET_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
    }
    /** 判断三相电流中点是否偏移 END */

    /** 判断是否出现跟随故障 START（原实现已注释，保持不启用） */
    /** 判断是否出现跟随故障 END */
}

void CpCddMotCtrl_InputUpData(void)
{
    Std_ReturnType resultStatus;
    uint16 VehicleSpeed_u16p6 = 0u;
    sint16 tmp_sint16_RequestTorque = 0;
    const IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 *tmp_FluxWeakFspTablePowerFactor_u16p10_Ptr;
    const IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 *tmp_FluxWeakFspTableSpeed_u16p0_Ptr;
    const uint16 *tmp_FluxWeakFspTableVsLimit_u16p6_Ptr;
    const IdtMotCtrl_PidMotorType *tmp_Pid_Ptr;
    const IdtPidHandTorqueDiff *tmp_IdtPidHandTorqueDiff_Ptr;
    const uint16 *tmp_PidMotorSpeedAxis_u16p0_Ptr;
    const uint16 *tmp_PidVehicleSpeedAxis_u16p6_Ptr;
    Std_ReturnType serverCallRet;
    sint16 SpeedRpm = 0;
    boolean tmpAppEnable_flag = FALSE;
#if (MOTOR_MODE == MODE_SPEED_DEBUG)
    sint16 TargetSpeed = 0;
#endif

    /*  -------------------------------------- Data Read -----------------------------------------  */
    resultStatus = Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6(&VehicleSpeed_u16p6);
    resultStatus = Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10(&tmp_sint16_RequestTorque);
    resultStatus = Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(&tmpAppEnable_flag);
    (void)resultStatus;

    /*  -------------------------------------- Server Call Point  --------------------------------  */
    serverCallRet = Rte_Call_PpMotPosService_MotPos_GetFilteredSpeedRpm(&SpeedRpm);
    (void)serverCallRet;

    /*  -------------------------------------- CDATA ---------------------------------------------  */
    tmp_FluxWeakFspTablePowerFactor_u16p10_Ptr = Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10();
    tmp_FluxWeakFspTableSpeed_u16p0_Ptr = Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0();
    tmp_FluxWeakFspTableVsLimit_u16p6_Ptr = Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6();
    tmp_Pid_Ptr = Rte_CData_CptMotCtrl_PidFactor_f32();
    tmp_IdtPidHandTorqueDiff_Ptr = Rte_CData_CptMotCtrl_PidHandTorqueDiff();
    tmp_PidMotorSpeedAxis_u16p0_Ptr = Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0();
    tmp_PidVehicleSpeedAxis_u16p6_Ptr = Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6();
#if (MOTOR_MODE == MODE_RELEASE)
    AimTorque_Undeal = tmp_sint16_RequestTorque;
#endif

    if (tmpAppEnable_flag == TRUE)
    {
        CpCddMotCtrl_GetPidCalibrationData(VehicleSpeed_u16p6,
                                           tmp_Pid_Ptr,
                                           tmp_IdtPidHandTorqueDiff_Ptr,
                                           tmp_PidMotorSpeedAxis_u16p0_Ptr,
                                           tmp_PidVehicleSpeedAxis_u16p6_Ptr);
        CpCddMotCtrl_UpdatePidParameter(SpeedRpm);
#if (MOTOR_MODE == MODE_SPEED_DEBUG)
        CpCddMotCtrl_SpeedCycleUpdate(TargetSpeed, SpeedRpm, &AimTorque_Undeal);
#endif
        CddPmsm_FluxweakCompensate((FluxweakTable_PowerFactorDataType *)tmp_FluxWeakFspTablePowerFactor_u16p10_Ptr,
                                   (FluxweakTable_SpeedDataType *)tmp_FluxWeakFspTableSpeed_u16p0_Ptr,
                                   (uint16 *)tmp_FluxWeakFspTableVsLimit_u16p6_Ptr,
                                   VehicleSpeed_u16p6,
                                   SpeedRpm,
                                   AimTorque_Undeal,
                                   &CpCddMotCtrl_AimTorque_s16p10,
                                   &com_IqRef_f32p0,
                                   &com_IdRef_f32p0);
        CpCddMotCtrl_SetFocReference(com_IqRef_f32p0, com_IdRef_f32p0);
    }
}

void CpCddMotCtrl_OutputUpData(void)
{
    Std_ReturnType resultStatus;
    sint16 tmp_SteeringAngleSpeed_s16p3;
    sint16 tmp_MotorSpeed = 0;
    float32 tmp_MotCtrl_CurrentABC_ArrayWriteData[3];
    float32 tmp_ElectricAngle = 0.0f;
    const IdtMotCtrl_Con *MotCtrl_Con;
    CddPmsmFoc_ExportedDataType FocExportedData;
    IdtMotCtrl_FocExportedData FocData;

    /*  -------------------------------------- Data Read ----------------------------------------  */
    resultStatus = Rte_Call_PpMotPosService_MotPos_GetFilteredSpeedRpm(&tmp_MotorSpeed);
    resultStatus = Rte_Call_PpMotPosService_MotPos_GetPosition(&tmp_ElectricAngle);
    MotCtrl_Con = Rte_CData_CptMotCtrl_Con();
    (void)resultStatus;

    CpCddMotCtrl_GetSynchronousDatas(&CpCddMotCtrl_SynchronousDatas);
    com_floatIbusCurr = CpCddMotCtrl_CalculateIbusCurrent(&CpCddMotCtrl_SynchronousDatas);
    CddPmsmCrnt_GetPhaseCurrent(tmp_MotCtrl_CurrentABC_ArrayWriteData);

    /** 输出角速度 */
    tmp_SteeringAngleSpeed_s16p3 = (sint16)((tmp_MotorSpeed * 8 * PI2) / 60);
    if (MotCtrl_Con->MotCtrl_MotorSpeedSign_s8p0 == 1)
    {
        tmp_SteeringAngleSpeed_s16p3 = -tmp_SteeringAngleSpeed_s16p3;
    }

    /** FOC 导出数据转换为 RTE 接口类型 */
    FocExportedData = CpCddMotCtrl_SynchronousDatas.FocPackage;
    FocData.IqRef_f32 = FocExportedData.IqRef;
    FocData.IqFbk_f32 = FocExportedData.IqFbk;
    FocData.IqPIOut_f32 = FocExportedData.VqOut;
    FocData.IdRef_f32 = FocExportedData.IdRef;
    FocData.IdFbk_f32 = FocExportedData.IdFbk;
    FocData.IdPIOut_f32 = FocExportedData.VdOut;

    /*  -------------------------------------- Data Write ----------------------------------------  */
    resultStatus = Rte_Write_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0((sint32)tmp_MotorSpeed);
    resultStatus = Rte_Write_PpMotCtrlOutput_MotCtrl_CurrentABC(tmp_MotCtrl_CurrentABC_ArrayWriteData);
    resultStatus = Rte_Write_PpMotCtrlOutput_MotCtrl_FocExportedData(&FocData);
    resultStatus = Rte_Write_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32(tmp_ElectricAngle);
    resultStatus = Rte_Write_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10(CpCddMotCtrl_EstimatedTorque_s16p10);
    resultStatus = Rte_Write_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3(tmp_SteeringAngleSpeed_s16p3);
    (void)resultStatus;
}
