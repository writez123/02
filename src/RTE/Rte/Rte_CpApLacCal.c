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
 * @file              : Rte_CpApLacCal.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:10
 * @customer          : iSoft
 * @description       : RTE implementation for CpApLacCal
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
#include "Rte_CpApLacCal.h"
#include "Rte_CpApComOutput.h"
#include "Rte_CpApFricComp.h"
#include "Rte_CpApActDmp.h"
#include "Rte_CpApActRet.h"
#include "Rte_CpApAssCtrl.h"
#include "Rte_CpApTqSum.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApLacState.h"
#include "Rte_CpApAppIf.h"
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
extern uint16 Rte_PiLacCalOutput_LacCal_ActiveDampingFactor_u16p10_0_DEFAULT;
extern uint16 Rte_PiLacCalOutput_LacCal_ActiveReturnFactor_u16p10_0_DEFAULT;
extern uint16 Rte_PiLacCalOutput_LacCal_FrictionCompFactor_u16p10_0_DEFAULT;
extern sint16 Rte_PiLacCalOutput_LacCal_HandTorqueOffset_s16p10_0_DEFAULT;
extern sint16 Rte_PiLacCalOutput_LacCal_MotorTorqueOffest_s16p10_0_DEFAULT;
extern uint16 Rte_PiLacCalOutput_LacCal_PowerAssistFactor_u16p10_0_DEFAULT;
extern boolean Rte_PiLacStateOutput_LacState_FunctionActive_flag_0_DEFAULT;
extern boolean Rte_PiLacStateOutput_LacState_FunctionRampedIn_flag_0_DEFAULT;
extern uint8 Rte_PiLacStateOutput_LacState_HandsOnState_u8p0_0_DEFAULT;
extern uint16 Rte_PiLacStateOutput_LacState_LacAbortFeedback_u16p0_0_DEFAULT;
extern uint8 Rte_PiLacStateOutput_LacState_LacState_u8p0_0_DEFAULT;
extern sint16 Rte_PiLacStateOutput_LacState_TargetSteeringAngle_s16p4_0_DEFAULT;
extern uint16 Rte_PiAppIfOutPut_AppIf_BatVolt_u16p10_0_DEFAULT;
extern boolean Rte_PiAppIfOutPut_AppIf_ClearFricStudy_flag_0_DEFAULT;
extern boolean Rte_PiAppIfOutPut_AppIf_ClearLongTermComp_flag_0_DEFAULT;
extern boolean Rte_PiAppIfOutPut_AppIf_ClearSoftEndStudy_flag_0_DEFAULT;
extern uint8 Rte_PiAppIfOutPut_AppIf_DMSRequestSelcet_u8p0_0_DEFAULT;
extern sint16 Rte_PiAppIfOutPut_AppIf_HandTorque_s16p10_0_DEFAULT;
extern sint16 Rte_PiAppIfOutPut_AppIf_McuPmsTemp_s16p3_0_DEFAULT;
extern sint16 Rte_PiAppIfOutPut_AppIf_McuScuTemp_s16p3_0_DEFAULT;
extern sint16 Rte_PiAppIfOutPut_AppIf_Mos1Temp_s16p3_0_DEFAULT;
extern sint16 Rte_PiAppIfOutPut_AppIf_Mos2Temp_s16p3_0_DEFAULT;
extern boolean Rte_PiAppIfOutPut_AppIf_PdcFunctionAllowActive_flag_0_DEFAULT;
extern sint16 Rte_PiAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_0_DEFAULT;
extern uint16 Rte_PiAppIfOutPut_AppIf_SteeringAngleSt_u16p0_0_DEFAULT;
extern sint16 Rte_PiAppIfOutPut_AppIf_SteeringAngle_s16p4_0_DEFAULT;
extern sint16 Rte_PiAppIfOutPut_AppIf_SumMotorTorque_s16p10_0_DEFAULT;
extern uint16 Rte_PiAppIfOutPut_AppIf_VehicleSpeed_u16p6_0_DEFAULT;
extern sint16 Rte_PiAppIfOutPut_AppIf_YawRate_s16p7_0_DEFAULT;

extern Rte_PEG_InitRamType_DEFAULT Rte_CalInitRam_DEFAULT;

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/


/* Sender-Receive */
void Rte_SR_CpApLacCal_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CpApLacCal_PpLacStateOutput_LacState_FunctionActive_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CpApLacCal_PpLacStateOutput_LacState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CpApLacCal_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4_RxHandle(Std_ReturnType status);
void Rte_SR_CpApLacCal_PpAppIfOutPut_AppIf_HandTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CpApLacCal_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_RxHandle(Std_ReturnType status);
void Rte_SR_CpApLacCal_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_RxHandle(Std_ReturnType status);
void Rte_SR_CpApLacCal_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpApLacCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApLacCal_PpAppIfOutPut_AppIf_HandTorque_s16p10_status;
#define RTE_CpApLacCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApLacCal_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_status;
#define RTE_CpApLacCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApLacCal_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_status;
#define RTE_CpApLacCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApLacCal_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status;
#define RTE_CpApLacCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApLacCal_PpLacStateOutput_LacState_FunctionActive_flag_status;
#define RTE_CpApLacCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApLacCal_PpLacStateOutput_LacState_FunctionRampedIn_flag_status;
#define RTE_CpApLacCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApLacCal_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4_status;
#define RTE_CpApLacCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApLacCal_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
#define RTE_CpApLacCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */





/* Measurement and Calibration */
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtLacCalCon * Rte_CData_CpApLacCal_CptLacCalCon(void)
{
    const IdtLacCalCon * rtn;
    rtn = (const IdtLacCalCon *)(&Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCalCon);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_ActiveDampingFactorTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_ActiveDampingFactorTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_ActiveReturnFactorTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_ActiveReturnFactorTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_AdvanceCtrlTorqDFactorTable_u16p16(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_AdvanceCtrlTorqDFactorTable_u16p16);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_AdvanceCtrlTorqPFactorTable_u16p16(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_AdvanceCtrlTorqPFactorTable_u16p16);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_BasicFrictionCompTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_BasicFrictionCompTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqDeadAeraTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_CalCtrlTorqDeadAeraTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqFilterTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_CalCtrlTorqFilterTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqRampOutRateTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_CalCtrlTorqRampOutRateTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_CurrentAngSpdDeadAreaTable_u16p3(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_CurrentAngSpdDeadAreaTable_u16p3);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_CurrentAngSpdFliterTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_CurrentAngSpdFliterTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_FrictionCompFactorTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_FrictionCompFactorTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlFactorDepOnAngDiffAxis_u16p4(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MainCtrlFactorDepOnAngDiffAxis_u16p4);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlIFactorDepOnAngDiffTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MainCtrlIFactorDepOnAngDiffTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlPFactorDepOnAngDiffTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MainCtrlPFactorDepOnAngDiffTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqDFactorTable_u16p16(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MainCtrlTorqDFactorTable_u16p16);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqIFactorTable_u16p16(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MainCtrlTorqIFactorTable_u16p16);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqPFactorTable_u16p16(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MainCtrlTorqPFactorTable_u16p16);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxAdvanceCtrlTorqTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MaxAdvanceCtrlTorqTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxLimitCtrlTorqTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MaxLimitCtrlTorqTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqDPartTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MaxMainCtrlTorqDPartTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqIPartTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MaxMainCtrlTorqIPartTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqPPartTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MaxMainCtrlTorqPPartTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngSpdForwardTable_u16p3(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MaxTargetAngSpdForwardTable_u16p3);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleGradTable_u16p3(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MaxTargetAngleGradTable_u16p3);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleLimitTable_u16p4(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MaxTargetAngleLimitTable_u16p4);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleSpeedTable_u16p3(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_MaxTargetAngleSpeedTable_u16p3);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_PowerAssistFactorTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_PowerAssistFactorTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_SharingDriveHandTorqueAxis_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_SharingDriveHandTorqueAxis_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetCtrlLvlTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_SharingDriveTargetCtrlLvlTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetRedRateTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_SharingDriveTargetRedRateTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetRiseRateTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_SharingDriveTargetRiseRateTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TBTOffestLimitTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_TBTOffestLimitTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TBTOffestRampOutGainDepOnTBTTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_TBTOffestRampOutGainDepOnTBTTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TBTOffestRampOutRateTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_TBTOffestRampOutRateTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdDepOnAngDiffAxis_u16p4(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_TargetAngSpdDepOnAngDiffAxis_u16p4);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdDepOnAngDiffTable_u16p3(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_TargetAngSpdDepOnAngDiffTable_u16p3);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdForwardFilterTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_TargetAngSpdForwardFilterTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdForwardGainTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_TargetAngSpdForwardGainTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngleFliterTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_TargetAngleFliterTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngleSpeedFilterTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_TargetAngleSpeedFilterTable_u16p10);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApLacCal_CptLacCal_VehicleSpeedAxis_u16p6(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApLacCal_Default.CptLacCal_VehicleSpeedAxis_u16p6);
    return rtn;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"








/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_ActiveDampingFactor_u16p10_CpApLacCal(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiLacCalOutput_LacCal_ActiveDampingFactor_u16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiLacCalOutput_LacCal_ActiveDampingFactor_u16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_ActiveReturnFactor_u16p10_CpApLacCal(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiLacCalOutput_LacCal_ActiveReturnFactor_u16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiLacCalOutput_LacCal_ActiveReturnFactor_u16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_FrictionCompFactor_u16p10_CpApLacCal(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiLacCalOutput_LacCal_FrictionCompFactor_u16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiLacCalOutput_LacCal_FrictionCompFactor_u16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10_CpApLacCal(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiLacCalOutput_LacCal_HandTorqueOffset_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiLacCalOutput_LacCal_HandTorqueOffset_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_CpApLacCal(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiLacCalOutput_LacCal_MotorTorqueOffest_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiLacCalOutput_LacCal_MotorTorqueOffest_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10_CpApLacCal(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiLacCalOutput_LacCal_PowerAssistFactor_u16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiLacCalOutput_LacCal_PowerAssistFactor_u16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10_CpApLacCal(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_HandTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApLacCal_PpAppIfOutPut_AppIf_HandTorque_s16p10_status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CpApLacCal(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApLacCal_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CpApLacCal(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_SteeringAngle_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApLacCal_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CpApLacCal(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_VehicleSpeed_u16p6_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApLacCal_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag_CpApLacCal(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_FunctionActive_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApLacCal_PpLacStateOutput_LacState_FunctionActive_flag_status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag_CpApLacCal(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_FunctionRampedIn_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApLacCal_PpLacStateOutput_LacState_FunctionRampedIn_flag_status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4_CpApLacCal(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_TargetSteeringAngle_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApLacCal_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4_status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CpApLacCal(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApLacCal_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApLacCal_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status)
{
    Rte_CpApLacCal_PpStateMachineOutput_StateMachine_AppEnable_flag_status = status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApLacCal_PpLacStateOutput_LacState_FunctionActive_flag_RxHandle(Std_ReturnType status)
{
    Rte_CpApLacCal_PpLacStateOutput_LacState_FunctionActive_flag_status = status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApLacCal_PpLacStateOutput_LacState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status)
{
    Rte_CpApLacCal_PpLacStateOutput_LacState_FunctionRampedIn_flag_status = status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApLacCal_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CpApLacCal_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4_status = status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApLacCal_PpAppIfOutPut_AppIf_HandTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CpApLacCal_PpAppIfOutPut_AppIf_HandTorque_s16p10_status = status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApLacCal_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CpApLacCal_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_status = status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApLacCal_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CpApLacCal_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_status = status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApLacCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApLacCal_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status)
{
    Rte_CpApLacCal_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status = status;
}
#define RTE_CpApLacCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

