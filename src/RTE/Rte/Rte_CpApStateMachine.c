/**
 * COPYRIGHT
 * ---------------------------------------------------------------------------------------------------------------------
 * Copyright (c) iSOFT INFRASTRUCTURE SOFTWARE CO., LTD. This software is proprietary to
 * iSOFT INFRASTRUCTURE SOFTWARE CO., LTD., and all rights are reserved by iSOFT INFRASTRUCTURE SOFTWARE CO., LTD.
 * Without the express written permission of the company, no organization or individual may copy, install, trial,
 * distribute, or reverse engineer this software. For terms of use and further details, please refer to the End User
 * License Agreement (EULA) or contact us business@i-soft.com.cn for more assistance.
 *
 * This file contains code from iSoft, which is licensed under the LGPL-2.1. However, due to a special exception,
 * you are not required to comply with the provisions of section 6a of LGPL-2.1. Specifically, you may distribute
 * your software, including this file, under terms of your choice, including proprietary licenses, without needing to
 * provide the source code or object code as specified in section 6a. For more details, please refer to the project's
 * LICENSE and EXCEPTION files and the specific exception statement.
 * ---------------------------------------------------------------------------------------------------------------------
 * FILE DESCRIPTION
 * ---------------------------------------------------------------------------------------------------------------------
 * @MCU               : FC7240F2MDS
 * @file              : Rte_CpApStateMachine.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:11
 * @customer          : iSoft
 * @description       : RTE implementation for CpApStateMachine
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/
 
/* PRQA S 0791, 0779, 0787, 1710, 1712 EOF */ /* VL_Rte_SimilarIdentifier */
/* PRQA S 1505, 1503, 3219, 1514 EOF */ /* VL_QAC_NoUsedApi */
/* PRQA S 3218 EOF */ /* VL_Rte_GlobalVarUsed */
/* PRQA S 2992, 2996 EOF */ /* VL_Rte_AlwaysFalse */
/* PRQA S 2872 EOF */ /* VL_Rte_DeadLoop */
/* PRQA S 1510 EOF */ /* VL_Rte_Redeclaration */
/* PRQA S 1294, 4304 EOF */ /* VL_Rte_VarInitTypeDiff */
#define RTE_CORE
#include "Rte.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpSaTos.h"
#include "Rte_CpCddIoHwAb.h"
#include "Rte_CpSaTas.h"
#include "Rte_CpCddMotCtrl.h"
#include "Rte_CpCddPmic.h"
#include "Rte_CpCddPreDrive.h"
#include "Rte_CpApComInput.h"
#include "Rte_CpApComOutput.h"
#include "Rte_CpApNvmInterface.h"
#include "Rte_CpApLtcCal.h"
#include "Rte_CpApLtcState.h"
#include "Rte_CpApSvcCal.h"
#include "Rte_CpApSvcState.h"
#include "Rte_CpApFricComp.h"
#include "Rte_CpApLacCal.h"
#include "Rte_CpApLacState.h"
#include "Rte_CpApPdc.h"
#include "Rte_CpApActDmp.h"
#include "Rte_CpApActRet.h"
#include "Rte_CpApAppIf.h"
#include "Rte_CpApAssCtrl.h"
#include "Rte_CpApBattVoltCtrl.h"
#include "Rte_CpApDms.h"
#include "Rte_CpApPosEndCtrl.h"
#include "Rte_CpApTqSum.h"
#include "Rte_CpApSEndCtrl.h"
#include "Rte_CpApSEndSdy.h"
#include "Rte_CpApSteerCtrl.h"
#include "Rte_CpApTempCtrl.h"
#include "Rte_CpApSysMediation.h"
#include "Rte_Dem.h"
#include "Rte_CpApErrorReaction.h"
#include "Rte_CpCddMotPos.h"
#include "Rte_EcuM.h"
#include "Rte_WdgM.h"
#include "NvM.h"
#include "Rte_Cbk.h"
#include "Ioc.h"

/*******************************************************************************
**                      External Function                                     **
*******************************************************************************/


/*******************************************************************************
**                      External Variable                                     **
*******************************************************************************/
extern Rte_StateType Rte_State;


extern Rte_ModeType_EcuM_Mode Rte_ModeMachine_currentMode_currentMode_Mode_EcuM [3U];
extern Rte_ModeMachine_Type Rte_ModeMachine_currentMode_currentMode_EcuM;
extern uint16 Rte_PiIoHwAbOutput_IoHwAb_BatVolt_u16p10_0_DEFAULT;
extern uint8 Rte_PiIoHwAbOutput_IoHwAb_IgSt_u8p0_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_0_DEFAULT;
extern uint16 Rte_PiIoHwAbOutput_IoHwAb_SensorVolt_u16p10_0_DEFAULT;
extern sint16 Rte_PiTosOutput_Tos_HandTorqueAngle_s16p4_0_DEFAULT;
extern sint16 Rte_PiTosOutput_Tos_HandTorque_InterCom_s16p10_0_DEFAULT;
extern sint16 Rte_PiTosOutput_Tos_HandTorque_s16p10_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_AngleCtrlRequst_u8p0_0_DEFAULT;
extern sint16 Rte_PiComInputOutput_ComInput_AngleRequst_InterCom_s16p4_0_DEFAULT;
extern sint16 Rte_PiComInputOutput_ComInput_AngleRequst_s16p4_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_DMSRequestSelcet_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_0_DEFAULT;
extern uint16 Rte_PiComInputOutput_ComInput_EngSpeed_InterCom_u16p0_0_DEFAULT;
extern uint16 Rte_PiComInputOutput_ComInput_EngSpeed_u16p0_0_DEFAULT;
extern sint16 Rte_PiComInputOutput_ComInput_HandTorque_s16p10_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_IGState_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_LacState_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_MSselect_u8p0_0_DEFAULT;
extern sint16 Rte_PiComInputOutput_ComInput_RequestTorque_s16p10_0_DEFAULT;
extern sint16 Rte_PiComInputOutput_ComInput_SteeringAngle_s16p4_0_DEFAULT;
extern sint16 Rte_PiComInputOutput_ComInput_SteeringTorqueRequst_InterCom_s16p10_0_DEFAULT;
extern sint16 Rte_PiComInputOutput_ComInput_SteeringTorqueRequst_s16p10_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_SystemMode_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_TorqueCtrlRequst_u8p0_0_DEFAULT;
extern uint32 Rte_PiComInputOutput_ComInput_TotalOdmeter_u32p0_0_DEFAULT;
extern uint16 Rte_PiComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_0_DEFAULT;
extern uint16 Rte_PiComInputOutput_ComInput_VehicleSpeed_u16p6_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_VibrationCtrlRequst_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_0_DEFAULT;
extern uint8 Rte_PiComInputOutput_ComInput_VibrationLevelRequst_u8p0_0_DEFAULT;
extern sint16 Rte_PiComInputOutput_ComInput_YawRate_InterCom_s16p7_0_DEFAULT;
extern sint16 Rte_PiComInputOutput_ComInput_YawRate_s16p7_0_DEFAULT;
extern boolean Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
extern uint8 Rte_PiStateMachineOutput_StateMachine_SystemFault_flag_0_DEFAULT;
extern uint8 Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT;
extern boolean Rte_PiStateMachineOutput_StateMachine_UpDown_flag_0_DEFAULT;
extern uint8 Rte_PiTqSumOutput_TqSum_RequestTorqueLevel_u8p0_0_DEFAULT;
extern sint16 Rte_PiTqSumOutput_TqSum_RequestTorque_s16p10_0_DEFAULT;
extern uint16 Rte_PiTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10_0_DEFAULT;
extern IdtMotorPosCalData Rte_PiNvmInterfaceOutput_NvmInterface_MotorPosCalData_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_0_DEFAULT;
extern MotCtrl_CurrentABC Rte_PiMotCtrlOutput_MotCtrl_CurrentABC_0_DEFAULT;
extern IdtMotCtrl_FocExportedData Rte_PiMotCtrlOutput_MotCtrl_FocExportedData_0_DEFAULT;
extern float32 Rte_PiMotCtrlOutput_MotCtrl_IbusCurr_f32_0_DEFAULT;
extern float32 Rte_PiMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_0_DEFAULT;
extern sint32 Rte_PiMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_0_DEFAULT;
extern sint16 Rte_PiMotCtrlOutput_MotCtrl_MotorTorque_s16p10_0_DEFAULT;
extern sint16 Rte_PiMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_0_DEFAULT;
extern sint16 Rte_PiMotCtrlOutput_MotCtrl_SteeringAngles_16p4_0_DEFAULT;
extern IdtMotCtrl_SvgExportedData Rte_PiMotCtrlOutput_MotCtrl_SvgExportedData_0_DEFAULT;


/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
/* Client-Server */
Std_ReturnType Rte_Call_EcuM_StateRequest_ReleasePOSTRUN_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_EcuM_StateRequest_ReleaseRUN_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_EcuM_StateRequest_RequestPOSTRUN_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_EcuM_StateRequest_RequestRUN_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_EnableCond_DemCondition_KL50_ON_SetEnableCondition_CtApSystemStateMachine(Boolean ConditionFulfilled);
Std_ReturnType Rte_Call_EnableCond_DemCondition_KL50_ON_or_KL15_ON_SetEnableCondition_CtApSystemStateMachine(Boolean ConditionFulfilled);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_EXCEEDED_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_TIMEOUT_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_IGNITION_LOST_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_PMIC_INIT_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_POE_LOW_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_PREDRIVE_INIT_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetAssistStatus_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetPreAlarmStatus_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetWlpStatus_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableDriverOut_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableEmergencyStop_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableMCUnERROR_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableVctrl_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableDriverOut_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableEmergencyStop_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableMCUnERROR_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableVctrl_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_CurrentMidpointDetection_CtApSystemStateMachine(uint8 CurrentChannel, uint16* CalibrationStatus, uint16* CurMid);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_MotorOff_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_MotorOn_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_ResetSvgenOutput_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotPosService_MotPos_CalibrationDataReadFromE2Prom_CtApSystemStateMachine(IdtMotorPosCalData* MotPosCalData);
Std_ReturnType Rte_Call_PpMotPosService_MotPos_CalibrationPositionSensor_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteInitValue_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_CfgInit_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_CheckSelfTest_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_ClearFault_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_InitVal_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_SetFlashMode_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_SetNormalMode_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_CfgInit_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_CheckSelfTest_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_ClearFault_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_InitVal_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpTasService_Tas_CleanAngle_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpTasService_Tas_StudyAngle_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_WdgM_LocalSupervision_CheckpointReached_CtApSystemStateMachine(WdgM_CheckpointIdType CheckpointID);


/* Sender-Receive */
void Rte_SR_CtApSystemStateMachine_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSystemStateMachine_PpIoHwAbOutput_IoHwAb_IgSt_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSystemStateMachine_PpTosOutput_Tos_HandTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSystemStateMachine_PpComInputOutput_ComInput_EngSpeed_u16p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSystemStateMachine_PpComInputOutput_ComInput_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSystemStateMachine_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSystemStateMachine_PpTqSumOutput_TqSum_RequestTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSystemStateMachine_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSystemStateMachine_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSystemStateMachine_PpMotCtrlOutput_MotCtrl_CurrentABC_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSystemStateMachine_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpApStateMachine_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSystemStateMachine_PpComInputOutput_ComInput_EngSpeed_u16p0_status;
#define RTE_CpApStateMachine_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSystemStateMachine_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status;
#define RTE_CpApStateMachine_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSystemStateMachine_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status;
#define RTE_CpApStateMachine_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSystemStateMachine_PpIoHwAbOutput_IoHwAb_IgSt_u8p0_status;
#define RTE_CpApStateMachine_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSystemStateMachine_PpMotCtrlOutput_MotCtrl_CurrentABC_status;
#define RTE_CpApStateMachine_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSystemStateMachine_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_status;
#define RTE_CpApStateMachine_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSystemStateMachine_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_status;
#define RTE_CpApStateMachine_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSystemStateMachine_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData_status;
#define RTE_CpApStateMachine_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSystemStateMachine_PpTosOutput_Tos_HandTorque_s16p10_status;
#define RTE_CpApStateMachine_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSystemStateMachine_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0_status;
#define RTE_CpApStateMachine_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSystemStateMachine_PpTqSumOutput_TqSum_RequestTorque_s16p10_status;
#define RTE_CpApStateMachine_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */
/* Client-Server */
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EcuM_StateRequest_ReleasePOSTRUN_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = EcuM_ReleasePOST_RUN(0); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EcuM_StateRequest_ReleaseRUN_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = EcuM_ReleaseRUN(0); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EcuM_StateRequest_RequestPOSTRUN_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = EcuM_RequestPOST_RUN(0); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EcuM_StateRequest_RequestRUN_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = EcuM_RequestRUN(0); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EnableCond_DemCondition_KL50_ON_SetEnableCondition_CtApSystemStateMachine(Boolean ConditionFulfilled)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEnableCondition(0, ConditionFulfilled); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EnableCond_DemCondition_KL50_ON_or_KL15_ON_SetEnableCondition_CtApSystemStateMachine(Boolean ConditionFulfilled)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEnableCondition(2, ConditionFulfilled); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_EXCEEDED_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(253, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_TIMEOUT_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(254, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_IGNITION_LOST_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(255, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_PMIC_INIT_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(257, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_POE_LOW_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(252, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_PREDRIVE_INIT_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(256, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetAssistStatus_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpErrorReactionService_ErrorReaction_GetAssistStatus(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetPreAlarmStatus_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpErrorReactionService_ErrorReaction_GetPreAlarmStatus(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetWlpStatus_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpErrorReactionService_ErrorReaction_GetWlpStatus(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableDriverOut_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpIoHwAbServer_IoHwAb_DisableDriverOut(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableEmergencyStop_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpIoHwAbServer_IoHwAb_DisableEmergencyStop(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableMCUnERROR_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpIoHwAbServer_IoHwAb_DisableMCUnERROR(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableVctrl_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpIoHwAbServer_IoHwAb_DisableVctrl(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableDriverOut_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpIoHwAbServer_IoHwAb_EnableDriverOut(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableEmergencyStop_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpIoHwAbServer_IoHwAb_EnableEmergencyStop(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableMCUnERROR_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpIoHwAbServer_IoHwAb_EnableMCUnERROR(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableVctrl_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpIoHwAbServer_IoHwAb_EnableVctrl(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpIoHwAbServer_IoHwAb_GetPoeSt(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_CurrentMidpointDetection_CtApSystemStateMachine(uint8 CurrentChannel, uint16* CalibrationStatus, uint16* CurMid)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpMotCtrlService_MotCtrl_CurrentMidpointDetection(CurrentChannel, CalibrationStatus, CurMid); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_MotorOff_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpMotCtrlService_MotCtrl_MotorOff(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_MotorOn_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpMotCtrlService_MotCtrl_MotorOn(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_ResetSvgenOutput_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpMotCtrlService_MotCtrl_ResetSvgenOutput(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotPosService_MotPos_CalibrationDataReadFromE2Prom_CtApSystemStateMachine(IdtMotorPosCalData* MotPosCalData)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpMotPosService_MotPos_CalibrationDataReadFromE2Prom(MotPosCalData); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotPosService_MotPos_CalibrationPositionSensor_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpMotPosService_MotPos_CalibrationPositionSensor(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteInitValue_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpNvmInterfaceServer_NvmInterface_WriteInitValue(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpPmicService_Pmic_CfgInit_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpPmicService_Pmic_CfgInit(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpPmicService_Pmic_CheckSelfTest_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpPmicService_Pmic_CheckSelfTest(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpPmicService_Pmic_ClearFault_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpPmicService_Pmic_ClearFault(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpPmicService_Pmic_InitVal_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpPmicService_Pmic_InitVal(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpPmicService_Pmic_SetFlashMode_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpPmicService_Pmic_SetFlashMode(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpPmicService_Pmic_SetNormalMode_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpPmicService_Pmic_SetNormalMode(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_CfgInit_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpPreDriveService_PreDrive_CfgInit(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_CheckSelfTest_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpPreDriveService_PreDrive_CheckSelfTest(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_ClearFault_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpPreDriveService_PreDrive_ClearFault(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_InitVal_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpPreDriveService_PreDrive_InitVal(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpTasService_Tas_CleanAngle_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpTasService_Tas_CleanAngle(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpTasService_Tas_StudyAngle_CtApSystemStateMachine(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpTasService_Tas_StudyAngle(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_WdgM_LocalSupervision_CheckpointReached_CtApSystemStateMachine(WdgM_CheckpointIdType CheckpointID)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = WdgM_CheckpointReached(1, CheckpointID); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"








/* Mode-Switch */
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
UInt8 Rte_Mode_EcuM_CurrentMode_currentMode_CtApSystemStateMachine(void)
{
    UInt8 rtn;

    if (RTE_STATE_RTE_INIT > Rte_State)
    {
        rtn = RTE_TRANSITION_EcuM_Mode;
    }
    else
    {
        if (Rte_ModeMachine_currentMode_currentMode_EcuM.inTransition == 1U)
        {
            rtn = RTE_TRANSITION_EcuM_Mode;
        }
        else
        {
            rtn = Rte_ModeConvert(UInt8, Rte_ModeMachine_currentMode_currentMode_EcuM.currentMode); /* PRQA S 3432 */ /* VL_Rte_MacroUse */
        }

    }
    
    return rtn;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"










/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApSystemStateMachine(boolean data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_SystemFault_flag_CtApSystemStateMachine(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiStateMachineOutput_StateMachine_SystemFault_flag_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiStateMachineOutput_StateMachine_SystemFault_flag_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApSystemStateMachine(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_UpDown_flag_CtApSystemStateMachine(boolean data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiStateMachineOutput_StateMachine_UpDown_flag_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiStateMachineOutput_StateMachine_UpDown_flag_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EngSpeed_u16p0_CtApSystemStateMachine(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_EngSpeed_u16p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSystemStateMachine_PpComInputOutput_ComInput_EngSpeed_u16p0_status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApSystemStateMachine(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_VehicleSpeed_u16p6_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSystemStateMachine_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtApSystemStateMachine(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_BatVolt_u16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSystemStateMachine_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_IgSt_u8p0_CtApSystemStateMachine(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_IgSt_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSystemStateMachine_PpIoHwAbOutput_IoHwAb_IgSt_u8p0_status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_CurrentABC_CtApSystemStateMachine(MotCtrl_CurrentABC data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(data,Rte_PiMotCtrlOutput_MotCtrl_CurrentABC_0_DEFAULT,sizeof(MotCtrl_CurrentABC));
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSystemStateMachine_PpMotCtrlOutput_MotCtrl_CurrentABC_status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtApSystemStateMachine(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSystemStateMachine_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_CtApSystemStateMachine(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSystemStateMachine_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData_CtApSystemStateMachine(IdtMotorPosCalData * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(data,&Rte_PiNvmInterfaceOutput_NvmInterface_MotorPosCalData_0_DEFAULT,sizeof(IdtMotorPosCalData));
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSystemStateMachine_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData_status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtApSystemStateMachine(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTosOutput_Tos_HandTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSystemStateMachine_PpTosOutput_Tos_HandTorque_s16p10_status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0_CtApSystemStateMachine(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTqSumOutput_TqSum_RequestTorqueLevel_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSystemStateMachine_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0_status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtApSystemStateMachine(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTqSumOutput_TqSum_RequestTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSystemStateMachine_PpTqSumOutput_TqSum_RequestTorque_s16p10_status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSystemStateMachine_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApSystemStateMachine_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status = status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSystemStateMachine_PpIoHwAbOutput_IoHwAb_IgSt_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApSystemStateMachine_PpIoHwAbOutput_IoHwAb_IgSt_u8p0_status = status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSystemStateMachine_PpTosOutput_Tos_HandTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApSystemStateMachine_PpTosOutput_Tos_HandTorque_s16p10_status = status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSystemStateMachine_PpComInputOutput_ComInput_EngSpeed_u16p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApSystemStateMachine_PpComInputOutput_ComInput_EngSpeed_u16p0_status = status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSystemStateMachine_PpComInputOutput_ComInput_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status)
{
    Rte_CtApSystemStateMachine_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status = status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSystemStateMachine_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApSystemStateMachine_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0_status = status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSystemStateMachine_PpTqSumOutput_TqSum_RequestTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApSystemStateMachine_PpTqSumOutput_TqSum_RequestTorque_s16p10_status = status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSystemStateMachine_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_RxHandle(Std_ReturnType status)
{
    Rte_CtApSystemStateMachine_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_status = status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSystemStateMachine_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData_RxHandle(Std_ReturnType status)
{
    Rte_CtApSystemStateMachine_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData_status = status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSystemStateMachine_PpMotCtrlOutput_MotCtrl_CurrentABC_RxHandle(Std_ReturnType status)
{
    Rte_CtApSystemStateMachine_PpMotCtrlOutput_MotCtrl_CurrentABC_status = status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApStateMachine_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSystemStateMachine_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CtApSystemStateMachine_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_status = status;
}
#define RTE_CpApStateMachine_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

