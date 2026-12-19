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
 * @file              : Rte_CpApNvmInterface.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:11
 * @customer          : iSoft
 * @description       : RTE implementation for CpApNvmInterface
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
#include "Rte_CpApNvmInterface.h"
#include "Rte_CpCddMotPos.h"
#include "Rte_CpSaTas.h"
#include "Rte_CpApComOutput.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApFricComp.h"
#include "Rte_CpApPdc.h"
#include "Rte_CpApDms.h"
#include "Rte_CpApSEndSdy.h"
#include "Rte_CpApUdsServices.h"
#include "Rte_Dem.h"
#include "Rte_NvM.h"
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



extern boolean Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
extern uint8 Rte_PiStateMachineOutput_StateMachine_SystemFault_flag_0_DEFAULT;
extern uint8 Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT;
extern boolean Rte_PiStateMachineOutput_StateMachine_UpDown_flag_0_DEFAULT;
extern sint16 Rte_PiFricCompOutput_FricComp_CompTorque_s16p10_0_DEFAULT;
extern sint16 Rte_PiFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10_0_DEFAULT;
extern sint16 Rte_PiPdcOutput_Pdc_CompTorque_s16p10_0_DEFAULT;
extern sint16 Rte_PiPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10_0_DEFAULT;
extern uint8 Rte_PiDMSOutput_DMS_FunctionState_u8p0_0_DEFAULT;
extern uint8 Rte_PiDMSOutput_DMS_StyleSelect_u8p0_0_DEFAULT;
extern sint16 Rte_PiSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_0_DEFAULT;
extern uint8 Rte_PiSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_0_DEFAULT;
extern sint16 Rte_PiSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_0_DEFAULT;
extern uint8 Rte_PiSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10_0_DEFAULT;
extern IdtMotorPosCalData Rte_PiNvmInterfaceOutput_NvmInterface_MotorPosCalData_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_0_DEFAULT;


/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
/* Client-Server */
Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_GetErrorStatus_CtApNvmInterface(NvM_RequestResultType* RequestResultPtr);
Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_ReadPRAMBlock_CtApNvmInterface(void);
Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_GetErrorStatus_CtApNvmInterface(NvM_RequestResultType* RequestResultPtr);
Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_WritePRAMBlock_CtApNvmInterface(void);
Std_ReturnType Rte_Call_Event_ID_NVM_REQ_PENDING_MOTPOS_WRITE_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_GetErrorStatus_CtApNvmInterface(NvM_RequestResultType* RequestResultPtr);
Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_RestorePRAMBlockDefaults_CtApNvmInterface(void);
Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_WritePRAMBlock_CtApNvmInterface(void);
Std_ReturnType Rte_Call_Event_ID_NVM_REQ_PENDING_ANGLEOFFSET_WRITE_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_GetErrorStatus_CtApNvmInterface(NvM_RequestResultType* RequestResultPtr);
Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_RestorePRAMBlockDefaults_CtApNvmInterface(void);
Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_WritePRAMBlock_CtApNvmInterface(void);
Std_ReturnType Rte_Call_Event_ID_NVM_READALL_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface(Dem_EventStatusType EventStatus);


/* Sender-Receive */
void Rte_SR_CtApNvmInterface_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApNvmInterface_PpFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApNvmInterface_PpPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApNvmInterface_PpDMSOutput_DMS_FunctionState_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApNvmInterface_PpDMSOutput_DMS_StyleSelect_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_RxHandle(Std_ReturnType status);
void Rte_SR_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_RxHandle(Std_ReturnType status);
void Rte_SR_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpApNvmInterface_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApNvmInterface_PpDMSOutput_DMS_FunctionState_u8p0_status;
#define RTE_CpApNvmInterface_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApNvmInterface_PpDMSOutput_DMS_StyleSelect_u8p0_status;
#define RTE_CpApNvmInterface_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApNvmInterface_PpFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10_status;
#define RTE_CpApNvmInterface_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApNvmInterface_PpPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10_status;
#define RTE_CpApNvmInterface_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_status;
#define RTE_CpApNvmInterface_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_status;
#define RTE_CpApNvmInterface_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_status;
#define RTE_CpApNvmInterface_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_status;
#define RTE_CpApNvmInterface_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApNvmInterface_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
#define RTE_CpApNvmInterface_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/










/* NvM */
extern boolean Rte_NvMWritePending_NvMBlock_AngleOffset;
extern boolean Rte_NvMWritePending_NvMBlock_AngleOffset;
extern boolean Rte_NvMWritePending_NvMBlock_AngleOffset;
extern boolean Rte_NvMWritePending_NvMBlock_CtCddMotPos;
extern boolean Rte_NvMWritePending_NvMBlock_CtCddMotPos;
extern boolean Rte_NvMWritePending_NvMBlock_CtCddMotPos;
extern boolean Rte_NvMWritePending_NvMBlock_DID_0xF190_VIN;
extern boolean Rte_NvMWritePending_NvMBlock_DID_0xF190_VIN;
extern boolean Rte_NvMWritePending_NvMBlock_DID_0xF190_VIN;
/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */
/* Client-Server */
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_GetErrorStatus_CtApNvmInterface(NvM_RequestResultType* RequestResultPtr)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = NvM_GetErrorStatus(11, RequestResultPtr); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_ReadPRAMBlock_CtApNvmInterface(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = NvM_ReadPRAMBlock(11); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_WritePRAMBlock_CtApNvmInterface(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = NvM_WritePRAMBlock(11); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_NVM_REQ_PENDING_MOTPOS_WRITE_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(259, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_GetErrorStatus_CtApNvmInterface(NvM_RequestResultType* RequestResultPtr)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = NvM_GetErrorStatus(5, RequestResultPtr); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_RestorePRAMBlockDefaults_CtApNvmInterface(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = NvM_RestorePRAMBlockDefaults(5); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_WritePRAMBlock_CtApNvmInterface(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = NvM_WritePRAMBlock(5); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_NVM_REQ_PENDING_ANGLEOFFSET_WRITE_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(260, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_GetErrorStatus_CtApNvmInterface(NvM_RequestResultType* RequestResultPtr)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = NvM_GetErrorStatus(6, RequestResultPtr); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_RestorePRAMBlockDefaults_CtApNvmInterface(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = NvM_RestorePRAMBlockDefaults(6); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_WritePRAMBlock_CtApNvmInterface(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = NvM_WritePRAMBlock(6); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_NVM_READALL_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(261, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

















/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_CtApNvmInterface(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10_CtApNvmInterface(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData_CtApNvmInterface(const IdtMotorPosCalData * data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(&Rte_PiNvmInterfaceOutput_NvmInterface_MotorPosCalData_0_DEFAULT,data,sizeof(IdtMotorPosCalData));
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiNvmInterfaceOutput_NvmInterface_MotorPosCalData_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_CtApNvmInterface(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_CtApNvmInterface(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10_CtApNvmInterface(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_CtApNvmInterface(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_CtApNvmInterface(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_CtApNvmInterface(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpDMSOutput_DMS_FunctionState_u8p0_CtApNvmInterface(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiDMSOutput_DMS_FunctionState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApNvmInterface_PpDMSOutput_DMS_FunctionState_u8p0_status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpDMSOutput_DMS_StyleSelect_u8p0_CtApNvmInterface(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiDMSOutput_DMS_StyleSelect_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApNvmInterface_PpDMSOutput_DMS_StyleSelect_u8p0_status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10_CtApNvmInterface(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApNvmInterface_PpFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10_status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10_CtApNvmInterface(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApNvmInterface_PpPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10_status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_CtApNvmInterface(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_CtApNvmInterface(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_CtApNvmInterface(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_CtApNvmInterface(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApNvmInterface(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApNvmInterface_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApNvmInterface_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApNvmInterface_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status = status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApNvmInterface_PpFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApNvmInterface_PpFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10_status = status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApNvmInterface_PpPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApNvmInterface_PpPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10_status = status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApNvmInterface_PpDMSOutput_DMS_FunctionState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApNvmInterface_PpDMSOutput_DMS_FunctionState_u8p0_status = status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApNvmInterface_PpDMSOutput_DMS_StyleSelect_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApNvmInterface_PpDMSOutput_DMS_StyleSelect_u8p0_status = status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_status = status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_status = status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_status = status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApNvmInterface_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApNvmInterface_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_status = status;
}
#define RTE_CpApNvmInterface_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

