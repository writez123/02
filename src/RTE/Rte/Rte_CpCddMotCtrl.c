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
 * @file              : Rte_CpCddMotCtrl.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:12
 * @customer          : iSoft
 * @description       : RTE implementation for CpCddMotCtrl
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
#include "Rte_CpCddMotCtrl.h"
#include "Rte_Dem.h"
#include "Rte_CpApComInput.h"
#include "Rte_CpApLacState.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApSysMediation.h"
#include "Rte_CpApTqSum.h"
#include "Rte_CpApComOutput.h"
#include "Rte_CpApAppIf.h"
#include "Rte_CpApUdsServices.h"
#include "Rte_CpCddIoHwAb.h"
#include "Rte_CpCddMotPos.h"
#include "Rte_CpSaTos.h"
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
extern boolean Rte_PiLacStateOutput_LacState_FunctionActive_flag_0_DEFAULT;
extern boolean Rte_PiLacStateOutput_LacState_FunctionRampedIn_flag_0_DEFAULT;
extern uint8 Rte_PiLacStateOutput_LacState_HandsOnState_u8p0_0_DEFAULT;
extern uint16 Rte_PiLacStateOutput_LacState_LacAbortFeedback_u16p0_0_DEFAULT;
extern uint8 Rte_PiLacStateOutput_LacState_LacState_u8p0_0_DEFAULT;
extern sint16 Rte_PiLacStateOutput_LacState_TargetSteeringAngle_s16p4_0_DEFAULT;
extern uint8 Rte_PiTqSumOutput_TqSum_RequestTorqueLevel_u8p0_0_DEFAULT;
extern sint16 Rte_PiTqSumOutput_TqSum_RequestTorque_s16p10_0_DEFAULT;
extern uint16 Rte_PiTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_0_DEFAULT;
extern sint16 Rte_PiSysMediationOutput_SysRequestTorque_s16p10_0_DEFAULT;
extern MotCtrl_CurrentABC Rte_PiMotCtrlOutput_MotCtrl_CurrentABC_0_DEFAULT;
extern IdtMotCtrl_FocExportedData Rte_PiMotCtrlOutput_MotCtrl_FocExportedData_0_DEFAULT;
extern float32 Rte_PiMotCtrlOutput_MotCtrl_IbusCurr_f32_0_DEFAULT;
extern float32 Rte_PiMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_0_DEFAULT;
extern sint32 Rte_PiMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_0_DEFAULT;
extern sint16 Rte_PiMotCtrlOutput_MotCtrl_MotorTorque_s16p10_0_DEFAULT;
extern sint16 Rte_PiMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_0_DEFAULT;
extern sint16 Rte_PiMotCtrlOutput_MotCtrl_SteeringAngles_16p4_0_DEFAULT;
extern IdtMotCtrl_SvgExportedData Rte_PiMotCtrlOutput_MotCtrl_SvgExportedData_0_DEFAULT;

extern Rte_PEG_InitRamType_DEFAULT Rte_CalInitRam_DEFAULT;

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
/* Client-Server */
Std_ReturnType Rte_Call_PpMotPosService_MotPos_GetPosition_CtCddMotCtrl(float32* ElectricAngle);
Std_ReturnType Rte_Call_PpMotPosService_MotPos_SamplePosition_CtCddMotCtrl(float32* ElectricAngleFocPtr);
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_CURRENTMID_OFFSET_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_CURRENT_LOST_FOLLOW_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_INVERSE_OUTPUT_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_OVERCURRENT_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_UNINTEDED_OUTPUT_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PpMotPosService_MotPos_GetFilteredSpeedRpm_CtCddMotCtrl(sint16* SpeedRpm);


/* Sender-Receive */
void Rte_SR_CtCddMotCtrl_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtCddMotCtrl_PpTosOutput_Tos_HandTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtCddMotCtrl_PpComInputOutput_ComInput_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status);
void Rte_SR_CtCddMotCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtCddMotCtrl_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtCddMotCtrl_PpLacStateOutput_LacState_FunctionActive_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtCddMotCtrl_PpLacStateOutput_LacState_LacState_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtCddMotCtrl_PpTqSumOutput_TqSum_RequestTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtCddMotCtrl_PpSysMediationOutput_SysRequestTorque_s16p10_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpCddMotCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtCddMotCtrl_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status;
#define RTE_CpCddMotCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtCddMotCtrl_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status;
#define RTE_CpCddMotCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtCddMotCtrl_PpLacStateOutput_LacState_FunctionActive_flag_status;
#define RTE_CpCddMotCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtCddMotCtrl_PpLacStateOutput_LacState_LacState_u8p0_status;
#define RTE_CpCddMotCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtCddMotCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
#define RTE_CpCddMotCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtCddMotCtrl_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
#define RTE_CpCddMotCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtCddMotCtrl_PpSysMediationOutput_SysRequestTorque_s16p10_status;
#define RTE_CpCddMotCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtCddMotCtrl_PpTosOutput_Tos_HandTorque_s16p10_status;
#define RTE_CpCddMotCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtCddMotCtrl_PpTqSumOutput_TqSum_RequestTorque_s16p10_status;
#define RTE_CpCddMotCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/






/* IRV */
void Rte_IrvWrite_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32_CtCddMotCtrl(float32 data);
void Rte_IrvWrite_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10_CtCddMotCtrl(sint16 data);

sint16 Rte_IrvRead_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10_CtCddMotCtrl(void);
float32 Rte_IrvRead_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32_CtCddMotCtrl(void);


#define RTE_CpCddMotCtrl_START_SEC_VAR_INIT_32_DEFAULT
#include "Rte_MemMap.h" 
static float32 Rte_CtCddMotCtrl_IrvCtCddMotCtrl_MotorElectricAngle_f32_IRV = 0.0F;
#define RTE_CpCddMotCtrl_STOP_SEC_VAR_INIT_32_DEFAULT
#include "Rte_MemMap.h"

#define RTE_CpCddMotCtrl_START_SEC_VAR_INIT_16_DEFAULT
#include "Rte_MemMap.h" 
static sint16 Rte_CtCddMotCtrl_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10_IRV = 0;
#define RTE_CpCddMotCtrl_STOP_SEC_VAR_INIT_16_DEFAULT
#include "Rte_MemMap.h"







/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */
/* Client-Server */
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotPosService_MotPos_GetPosition_CtCddMotCtrl(float32* ElectricAngle)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpMotPosService_MotPos_GetPosition(ElectricAngle); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotPosService_MotPos_SamplePosition_CtCddMotCtrl(float32* ElectricAngleFocPtr)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpMotPosService_MotPos_SamplePosition(ElectricAngleFocPtr); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_CURRENTMID_OFFSET_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(248, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_CURRENT_LOST_FOLLOW_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(251, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_INVERSE_OUTPUT_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(250, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_OVERCURRENT_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(247, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_UNINTEDED_OUTPUT_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(249, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotPosService_MotPos_GetFilteredSpeedRpm_CtCddMotCtrl(sint16* SpeedRpm)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpMotPosService_MotPos_GetFilteredSpeedRpm(SpeedRpm); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"










/* Measurement and Calibration */
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtMotCtrl_Con * Rte_CData_CtCddMotCtrl_CptMotCtrl_Con(void)
{
    const IdtMotCtrl_Con * rtn;
    rtn = (const IdtMotCtrl_Con *)(&Rte_CalInitRam_DEFAULT.PEGs_CpCddMotCtrl_Default.CptMotCtrl_Con);
    return rtn;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 * Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10(void)
{
    const IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 * rtn;
    rtn = (const IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 *)(&Rte_CalInitRam_DEFAULT.PEGs_CpCddMotCtrl_Default.CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10);
    return rtn;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 * Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakFspTableSpeed_u16p0(void)
{
    const IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 * rtn;
    rtn = (const IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 *)(&Rte_CalInitRam_DEFAULT.PEGs_CpCddMotCtrl_Default.CptMotCtrl_FluxWeakFspTableSpeed_u16p0);
    return rtn;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpCddMotCtrl_Default.CptMotCtrl_FluxWeakFspTableVsLimit_u16p6);
    return rtn;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakRIQTableIq_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpCddMotCtrl_Default.CptMotCtrl_FluxWeakRIQTableIq_u16p10);
    return rtn;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpCddMotCtrl_Default.CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10);
    return rtn;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtMotCtrl_PidMotorType * Rte_CData_CtCddMotCtrl_CptMotCtrl_PidFactor_A_f32(void)
{
    const IdtMotCtrl_PidMotorType * rtn;
    rtn = (const IdtMotCtrl_PidMotorType *)(Rte_CalInitRam_DEFAULT.PEGs_CpCddMotCtrl_Default.CptMotCtrl_PidFactor_A_f32);
    return rtn;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtMotCtrl_PidMotorType * Rte_CData_CtCddMotCtrl_CptMotCtrl_PidFactor_f32(void)
{
    const IdtMotCtrl_PidMotorType * rtn;
    rtn = (const IdtMotCtrl_PidMotorType *)(Rte_CalInitRam_DEFAULT.PEGs_CpCddMotCtrl_Default.CptMotCtrl_PidFactor_f32);
    return rtn;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtPidHandTorqueDiff * Rte_CData_CtCddMotCtrl_CptMotCtrl_PidHandTorqueDiff(void)
{
    const IdtPidHandTorqueDiff * rtn;
    rtn = (const IdtPidHandTorqueDiff *)(&Rte_CalInitRam_DEFAULT.PEGs_CpCddMotCtrl_Default.CptMotCtrl_PidHandTorqueDiff);
    return rtn;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtCddMotCtrl_CptMotCtrl_PidMotorSpeedAxis_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpCddMotCtrl_Default.CptMotCtrl_PidMotorSpeedAxis_u16p0);
    return rtn;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtCddMotCtrl_CptMotCtrl_PidVehicleSpeedAxis_u16p6(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpCddMotCtrl_Default.CptMotCtrl_PidVehicleSpeedAxis_u16p6);
    return rtn;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"







/* IRV */
 

#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
void Rte_IrvWrite_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32_CtCddMotCtrl(float32 data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_CtCddMotCtrl_IrvCtCddMotCtrl_MotorElectricAngle_f32_IRV = data;
    RTE_EXIT_INTERNAL_INTRACORE;
}

#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
void Rte_IrvWrite_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10_CtCddMotCtrl(sint16 data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_CtCddMotCtrl_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10_IRV = data;
    RTE_EXIT_INTERNAL_INTRACORE;
}

#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint16 Rte_IrvRead_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10_CtCddMotCtrl(void)
{
    return Rte_CtCddMotCtrl_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10_IRV;
}

#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
float32 Rte_IrvRead_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32_CtCddMotCtrl(void)
{
    return Rte_CtCddMotCtrl_IrvCtCddMotCtrl_MotorElectricAngle_f32_IRV;
}

#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"




/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_CurrentABC_CtCddMotCtrl(const MotCtrl_CurrentABC data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(Rte_PiMotCtrlOutput_MotCtrl_CurrentABC_0_DEFAULT,data,sizeof(MotCtrl_CurrentABC));
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiMotCtrlOutput_MotCtrl_CurrentABC_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_FocExportedData_CtCddMotCtrl(const IdtMotCtrl_FocExportedData * data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(&Rte_PiMotCtrlOutput_MotCtrl_FocExportedData_0_DEFAULT,data,sizeof(IdtMotCtrl_FocExportedData));
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiMotCtrlOutput_MotCtrl_FocExportedData_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_IbusCurr_f32_CtCddMotCtrl(float32 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiMotCtrlOutput_MotCtrl_IbusCurr_f32_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiMotCtrlOutput_MotCtrl_IbusCurr_f32_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_CtCddMotCtrl(float32 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_CtCddMotCtrl(sint32 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_CtCddMotCtrl(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiMotCtrlOutput_MotCtrl_MotorTorque_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiMotCtrlOutput_MotCtrl_MotorTorque_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtCddMotCtrl(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_SteeringAngles_16p4_CtCddMotCtrl(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiMotCtrlOutput_MotCtrl_SteeringAngles_16p4_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_OK;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_SvgExportedData_CtCddMotCtrl(const IdtMotCtrl_SvgExportedData * data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(&Rte_PiMotCtrlOutput_MotCtrl_SvgExportedData_0_DEFAULT,data,sizeof(IdtMotCtrl_SvgExportedData));
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_OK;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtCddMotCtrl(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_VehicleSpeed_u16p6_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtCddMotCtrl_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtCddMotCtrl(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_BatVolt_u16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtCddMotCtrl_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag_CtCddMotCtrl(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_FunctionActive_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtCddMotCtrl_PpLacStateOutput_LacState_FunctionActive_flag_status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacState_u8p0_CtCddMotCtrl(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_LacState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtCddMotCtrl_PpLacStateOutput_LacState_LacState_u8p0_status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtCddMotCtrl(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtCddMotCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtCddMotCtrl(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtCddMotCtrl_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSysMediationOutput_SysRequestTorque_s16p10_CtCddMotCtrl(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSysMediationOutput_SysRequestTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtCddMotCtrl_PpSysMediationOutput_SysRequestTorque_s16p10_status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtCddMotCtrl(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTosOutput_Tos_HandTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtCddMotCtrl_PpTosOutput_Tos_HandTorque_s16p10_status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtCddMotCtrl(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTqSumOutput_TqSum_RequestTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtCddMotCtrl_PpTqSumOutput_TqSum_RequestTorque_s16p10_status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtCddMotCtrl_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtCddMotCtrl_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status = status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtCddMotCtrl_PpTosOutput_Tos_HandTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtCddMotCtrl_PpTosOutput_Tos_HandTorque_s16p10_status = status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtCddMotCtrl_PpComInputOutput_ComInput_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status)
{
    Rte_CtCddMotCtrl_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status = status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtCddMotCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtCddMotCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_status = status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtCddMotCtrl_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtCddMotCtrl_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status = status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtCddMotCtrl_PpLacStateOutput_LacState_FunctionActive_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtCddMotCtrl_PpLacStateOutput_LacState_FunctionActive_flag_status = status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtCddMotCtrl_PpLacStateOutput_LacState_LacState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtCddMotCtrl_PpLacStateOutput_LacState_LacState_u8p0_status = status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtCddMotCtrl_PpTqSumOutput_TqSum_RequestTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtCddMotCtrl_PpTqSumOutput_TqSum_RequestTorque_s16p10_status = status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddMotCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtCddMotCtrl_PpSysMediationOutput_SysRequestTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtCddMotCtrl_PpSysMediationOutput_SysRequestTorque_s16p10_status = status;
}
#define RTE_CpCddMotCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

