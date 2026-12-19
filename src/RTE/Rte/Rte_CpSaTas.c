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
 * @file              : Rte_CpSaTas.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-11-02 17:43:56
 * @customer          : iSoft
 * @description       : RTE implementation for CpSaTas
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
#include "Rte_CpSaTas.h"
#include "Rte_Dem.h"
#include "Rte_CpApComInput.h"
#include "Rte_CpApLacState.h"
#include "Rte_CpApNvmInterface.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApComOutput.h"
#include "Rte_CpApAppIf.h"
#include "Rte_CpApUdsServices.h"
#include "Rte_CpApSEndCtrl.h"
#include "Rte_CpCddIoHwAb.h"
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



extern uint16 Rte_PiIoHwAbOutput_IoHwAb_BatVolt_u16p10_0_DEFAULT;
extern uint8 Rte_PiIoHwAbOutput_IoHwAb_IgSt_u8p0_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_0_DEFAULT;
extern uint16 Rte_PiIoHwAbOutput_IoHwAb_SensorVolt_u16p10_0_DEFAULT;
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
extern boolean Rte_PiLacStateOutput_LacState_FunctionActive_flag_0_DEFAULT;
extern boolean Rte_PiLacStateOutput_LacState_FunctionRampedIn_flag_0_DEFAULT;
extern uint8 Rte_PiLacStateOutput_LacState_HandsOnState_u8p0_0_DEFAULT;
extern uint16 Rte_PiLacStateOutput_LacState_LacAbortFeedback_u16p0_0_DEFAULT;
extern uint8 Rte_PiLacStateOutput_LacState_LacState_u8p0_0_DEFAULT;
extern sint16 Rte_PiLacStateOutput_LacState_TargetSteeringAngle_s16p4_0_DEFAULT;
extern uint16 Rte_PiSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_0_DEFAULT;
extern sint16 Rte_PiSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10_0_DEFAULT;
extern IdtMotorPosCalData Rte_PiNvmInterfaceOutput_NvmInterface_MotorPosCalData_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_0_DEFAULT;
extern sint16 Rte_PiTasOutput_Tas_SteeringAngleRate_s16p3_0_DEFAULT;
extern uint16 Rte_PiTasOutput_Tas_SteeringAngleSt_u16p0_0_DEFAULT;
extern sint16 Rte_PiTasOutput_Tas_SteeringAngle_InterCom_s16p4_0_DEFAULT;
extern sint16 Rte_PiTasOutput_Tas_SteeringAngle_s16p4_0_DEFAULT;

extern Rte_PEG_InitRamType_DEFAULT Rte_CalInitRam_DEFAULT;

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
/* Client-Server */
Std_ReturnType Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteSteeringAngle_CtSaTas(sint16 SteeringAngle_s16p4);
Std_ReturnType Rte_Call_Event_ID_TAS_ANGLE_FOLLOW_ANGLE_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_ANGLE_FOLLOW_T1XA_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_ANGLE_FOLLOW_T2XA_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_CUISOR_ANGLE_CALIBRATION_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_MECHANICAL_FAUITDIAG_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_MIDPOINT_CALIBRATION_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLECRCI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEFDI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEFRI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLENNI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLENVI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEWDI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEWSI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALS_SYSTEM_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALVALUE_ANGLE_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALVALUE_T1XA_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALVALUE_T2XA_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SYNCHRONICITY_ERNIER_CHECK_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SYNCHRONIZATION_CURSOR_CHECK_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_TIMEOUT_ANGLE_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_TIMEOUT_T1XA_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_TIMEOUT_T2XA_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_UNKNOWN_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TAS_SENSOR_VOLTAGE_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus);


/* Sender-Receive */
void Rte_SR_CtSaTas_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtSaTas_PpComInputOutput_ComInput_SteeringAngle_s16p4_RxHandle(Std_ReturnType status);
void Rte_SR_CtSaTas_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtSaTas_PpLacStateOutput_LacState_FunctionActive_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtSaTas_PpLacStateOutput_LacState_LacState_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtSaTas_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtSaTas_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpSaTas_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtSaTas_PpComInputOutput_ComInput_SteeringAngle_s16p4_status;
#define RTE_CpSaTas_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtSaTas_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10_status;
#define RTE_CpSaTas_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtSaTas_PpLacStateOutput_LacState_FunctionActive_flag_status;
#define RTE_CpSaTas_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtSaTas_PpLacStateOutput_LacState_LacState_u8p0_status;
#define RTE_CpSaTas_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtSaTas_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_status;
#define RTE_CpSaTas_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtSaTas_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_status;
#define RTE_CpSaTas_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtSaTas_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
#define RTE_CpSaTas_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */
/* Client-Server */
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteSteeringAngle_CtSaTas(sint16 SteeringAngle_s16p4)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpNvmInterfaceServer_NvmInterface_WriteSteeringAngle(SteeringAngle_s16p4); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_ANGLE_FOLLOW_ANGLE_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(238, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_ANGLE_FOLLOW_T1XA_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(236, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_ANGLE_FOLLOW_T2XA_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(237, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_CUISOR_ANGLE_CALIBRATION_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(226, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_MECHANICAL_FAUITDIAG_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(229, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_MIDPOINT_CALIBRATION_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(225, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLECRCI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(243, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEFDI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(240, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEFRI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(239, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLENNI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(241, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLENVI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(242, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEWDI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(245, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEWSI_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(244, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALS_SYSTEM_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(224, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALVALUE_ANGLE_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(235, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALVALUE_T1XA_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(233, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALVALUE_T2XA_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(234, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SYNCHRONICITY_ERNIER_CHECK_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(228, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SYNCHRONIZATION_CURSOR_CHECK_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(227, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_TIMEOUT_ANGLE_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(232, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_TIMEOUT_T1XA_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(230, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_TIMEOUT_T2XA_FAULURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(231, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_UNKNOWN_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(246, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TAS_SENSOR_VOLTAGE_FAILURE_SetEventStatus_CtSaTas(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(223, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"










/* Measurement and Calibration */
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtTas_Con * Rte_CData_CtSaTas_CptTas_Con(void)
{
    const IdtTas_Con * rtn;
    rtn = (const IdtTas_Con *)(&Rte_CalInitRam_DEFAULT.PEGs_CpSaTas_Default.CptTas_Con);
    return rtn;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"








/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpTasOutput_Tas_SteeringAngleRate_s16p3_CtSaTas(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiTasOutput_Tas_SteeringAngleRate_s16p3_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiTasOutput_Tas_SteeringAngleRate_s16p3_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpTasOutput_Tas_SteeringAngleSt_u16p0_CtSaTas(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiTasOutput_Tas_SteeringAngleSt_u16p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiTasOutput_Tas_SteeringAngleSt_u16p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4_CtSaTas(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiTasOutput_Tas_SteeringAngle_InterCom_s16p4_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiTasOutput_Tas_SteeringAngle_InterCom_s16p4_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpTasOutput_Tas_SteeringAngle_s16p4_CtSaTas(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiTasOutput_Tas_SteeringAngle_s16p4_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiTasOutput_Tas_SteeringAngle_s16p4_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_SteeringAngle_s16p4_CtSaTas(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_SteeringAngle_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtSaTas_PpComInputOutput_ComInput_SteeringAngle_s16p4_status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10_CtSaTas(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_SensorVolt_u16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtSaTas_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10_status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag_CtSaTas(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_FunctionActive_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtSaTas_PpLacStateOutput_LacState_FunctionActive_flag_status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacState_u8p0_CtSaTas(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_LacState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtSaTas_PpLacStateOutput_LacState_LacState_u8p0_status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_CtSaTas(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtSaTas_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_CtSaTas(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtSaTas_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtSaTas(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtSaTas_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtSaTas_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtSaTas_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10_status = status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtSaTas_PpComInputOutput_ComInput_SteeringAngle_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CtSaTas_PpComInputOutput_ComInput_SteeringAngle_s16p4_status = status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtSaTas_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtSaTas_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status = status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtSaTas_PpLacStateOutput_LacState_FunctionActive_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtSaTas_PpLacStateOutput_LacState_FunctionActive_flag_status = status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtSaTas_PpLacStateOutput_LacState_LacState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtSaTas_PpLacStateOutput_LacState_LacState_u8p0_status = status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtSaTas_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtSaTas_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_status = status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpSaTas_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtSaTas_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_RxHandle(Std_ReturnType status)
{
    Rte_CtSaTas_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_status = status;
}
#define RTE_CpSaTas_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

