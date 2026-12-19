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
 * @file              : Rte_CpApComInput.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-11-02 17:43:53
 * @customer          : iSoft
 * @description       : RTE implementation for CpApComInput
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
#include "Rte_CpApComInput.h"
#include "Rte_CpSaTas.h"
#include "Rte_CpSaTos.h"
#include "Rte_CpCddMotCtrl.h"
#include "Rte_CpApUdsServices.h"
#include "Rte_CpApSysMediation.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApLtcState.h"
#include "Rte_CpApSvcState.h"
#include "Rte_CpApLacState.h"
#include "Rte_CpApAppIf.h"
#include "Rte_CpApComOutput.h"
#include "Rte_Dem.h"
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
extern EPS_SG_EPS_Private_EPS2_Private_idt Rte_EPS_SG_EPS_Private_EPS2_Private_SG_EPS_Private_EPS2_Private_0_DEFAULT;
extern EPS_SG_SignalGroup_ACU_YRS_119_idt Rte_EPS_SG_SignalGroup_ACU_YRS_119_SG_SignalGroup_ACU_YRS_119_0_DEFAULT;
extern EPS_SG_SignalGroup_ESC2_idt Rte_EPS_SG_SignalGroup_ESC2_SG_SignalGroup_ESC2_0_DEFAULT;
extern EPS_SG_SignalGroup_ESC_WheelSpd_idt Rte_EPS_SG_SignalGroup_ESC_WheelSpd_SG_SignalGroup_ESC_WheelSpd_0_DEFAULT;
extern EPS_SG_SignalGroup_HAD_EPS1_idt Rte_EPS_SG_SignalGroup_HAD_EPS1_SG_SignalGroup_HAD_EPS1_0_DEFAULT;
extern EPS_SG_SignalGroup_IBCM3_idt Rte_EPS_SG_SignalGroup_IBCM3_SG_SignalGroup_IBCM3_0_DEFAULT;
extern EPS_SG_SignalGroup_IC1_idt Rte_EPS_SG_SignalGroup_IC1_SG_SignalGroup_IC1_0_DEFAULT;


/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
/* Client-Server */
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_LEFT_FRONT_WHEEL_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_RIGHT_FRONT_WHEEL_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_EnableCond_DemCondition_NoBusOff_Internal_SetEnableCondition_CtApComInput(Boolean ConditionFulfilled);
Std_ReturnType Rte_Call_EventInfo_ID_CAN_INTERNAL_BUSOFF_FAILURE_GetEventFailed_CtApComInput(Boolean* EventFailed);
Std_ReturnType Rte_Call_EnableCond_DemCondition_NoBusOff_External_SetEnableCondition_CtApComInput(Boolean ConditionFulfilled);
Std_ReturnType Rte_Call_EventInfo_ID_CAN_EXTERNAL_BUSOFF_FAILURE_GetEventFailed_CtApComInput(Boolean* EventFailed);


/* Sender-Receive */
void Rte_SR_CtApComInput_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComInput_PpLacStateOutput_LacState_LacState_u8p0_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpApComInput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComInput_PpLacStateOutput_LacState_LacState_u8p0_status;
#define RTE_CpApComInput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComInput_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
#define RTE_CpApComInput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */
/* Client-Server */
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(292, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(293, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(290, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(289, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(291, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(297, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(298, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(295, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(294, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(296, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(277, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(278, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(275, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(274, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(276, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(272, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(273, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(271, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_LEFT_FRONT_WHEEL_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(269, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(282, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(283, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(280, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(279, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(281, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(299, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(301, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(300, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_RIGHT_FRONT_WHEEL_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(270, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(267, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(268, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(265, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(264, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(266, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(287, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_CHECKSUM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(288, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_INVALID_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(285, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_SYSTEM_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(284, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_TIMEOUT_FAILURE_SetEventStatus_CtApComInput(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(286, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EnableCond_DemCondition_NoBusOff_Internal_SetEnableCondition_CtApComInput(Boolean ConditionFulfilled)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEnableCondition(6, ConditionFulfilled); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EventInfo_ID_CAN_INTERNAL_BUSOFF_FAILURE_GetEventFailed_CtApComInput(Boolean* EventFailed)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_GetEventFailed(263, EventFailed); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EnableCond_DemCondition_NoBusOff_External_SetEnableCondition_CtApComInput(Boolean ConditionFulfilled)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEnableCondition(5, ConditionFulfilled); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EventInfo_ID_CAN_EXTERNAL_BUSOFF_FAILURE_GetEventFailed_CtApComInput(Boolean* EventFailed)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_GetEventFailed(262, EventFailed); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

















/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_AngleCtrlRequst_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_AngleCtrlRequst_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4_CtApComInput(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_AngleRequst_InterCom_s16p4_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_AngleRequst_InterCom_s16p4_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleRequst_s16p4_CtApComInput(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_AngleRequst_s16p4_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_AngleRequst_s16p4_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_DMSRequestSelcet_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_DMSRequestSelcet_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0_CtApComInput(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_EngSpeed_InterCom_u16p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_EngSpeed_InterCom_u16p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_EngSpeed_u16p0_CtApComInput(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_EngSpeed_u16p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_EngSpeed_u16p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_HandTorque_s16p10_CtApComInput(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_HandTorque_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_HandTorque_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_IGState_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_IGState_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_LacState_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_LacState_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_LacState_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_MSselect_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_MSselect_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_MSselect_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_RequestTorque_s16p10_CtApComInput(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_RequestTorque_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_RequestTorque_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_SteeringAngle_s16p4_CtApComInput(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_SteeringAngle_s16p4_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_SteeringAngle_s16p4_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_SteeringTorqueRequst_s16p10_CtApComInput(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_SteeringTorqueRequst_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_SteeringTorqueRequst_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_SystemMode_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_SystemMode_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_SystemMode_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_TorqueCtrlRequst_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_TorqueCtrlRequst_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_TotalOdmeter_u32p0_CtApComInput(uint32 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_TotalOdmeter_u32p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_CtApComInput(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApComInput(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_VehicleSpeed_u16p6_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_VehicleSpeed_u16p6_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationCtrlRequst_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_VibrationCtrlRequst_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_VibrationCtrlRequst_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationLevelRequst_u8p0_CtApComInput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_VibrationLevelRequst_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_VibrationLevelRequst_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_YawRate_InterCom_s16p7_CtApComInput(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_YawRate_InterCom_s16p7_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_YawRate_InterCom_s16p7_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_YawRate_s16p7_CtApComInput(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComInputOutput_ComInput_YawRate_s16p7_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiComInputOutput_ComInput_YawRate_s16p7_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_EPS_SG_EPS_Private_EPS2_Private_SG_EPS_Private_EPS2_Private_CtApComInput(EPS_SG_EPS_Private_EPS2_Private_idt * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(data,&Rte_EPS_SG_EPS_Private_EPS2_Private_SG_EPS_Private_EPS2_Private_0_DEFAULT,sizeof(EPS_SG_EPS_Private_EPS2_Private_idt));
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_UNCONNECTED;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_ACU_YRS_119_SG_SignalGroup_ACU_YRS_119_CtApComInput(EPS_SG_SignalGroup_ACU_YRS_119_idt * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(data,&Rte_EPS_SG_SignalGroup_ACU_YRS_119_SG_SignalGroup_ACU_YRS_119_0_DEFAULT,sizeof(EPS_SG_SignalGroup_ACU_YRS_119_idt));
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_UNCONNECTED;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_ESC2_SG_SignalGroup_ESC2_CtApComInput(EPS_SG_SignalGroup_ESC2_idt * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(data,&Rte_EPS_SG_SignalGroup_ESC2_SG_SignalGroup_ESC2_0_DEFAULT,sizeof(EPS_SG_SignalGroup_ESC2_idt));
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_UNCONNECTED;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_ESC_WheelSpd_SG_SignalGroup_ESC_WheelSpd_CtApComInput(EPS_SG_SignalGroup_ESC_WheelSpd_idt * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(data,&Rte_EPS_SG_SignalGroup_ESC_WheelSpd_SG_SignalGroup_ESC_WheelSpd_0_DEFAULT,sizeof(EPS_SG_SignalGroup_ESC_WheelSpd_idt));
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_UNCONNECTED;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_HAD_EPS1_SG_SignalGroup_HAD_EPS1_CtApComInput(EPS_SG_SignalGroup_HAD_EPS1_idt * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(data,&Rte_EPS_SG_SignalGroup_HAD_EPS1_SG_SignalGroup_HAD_EPS1_0_DEFAULT,sizeof(EPS_SG_SignalGroup_HAD_EPS1_idt));
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_UNCONNECTED;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_IBCM3_SG_SignalGroup_IBCM3_CtApComInput(EPS_SG_SignalGroup_IBCM3_idt * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(data,&Rte_EPS_SG_SignalGroup_IBCM3_SG_SignalGroup_IBCM3_0_DEFAULT,sizeof(EPS_SG_SignalGroup_IBCM3_idt));
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_UNCONNECTED;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_IC1_SG_SignalGroup_IC1_CtApComInput(EPS_SG_SignalGroup_IC1_idt * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(data,&Rte_EPS_SG_SignalGroup_IC1_SG_SignalGroup_IC1_0_DEFAULT,sizeof(EPS_SG_SignalGroup_IC1_idt));
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_UNCONNECTED;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacState_u8p0_CtApComInput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_LacState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComInput_PpLacStateOutput_LacState_LacState_u8p0_status;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApComInput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComInput_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComInput_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComInput_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status = status;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComInput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComInput_PpLacStateOutput_LacState_LacState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComInput_PpLacStateOutput_LacState_LacState_u8p0_status = status;
}
#define RTE_CpApComInput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

