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
 * @file              : Rte_CpApAssCtrl.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:10
 * @customer          : iSoft
 * @description       : RTE implementation for CpApAssCtrl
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
#include "Rte_CpApAssCtrl.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApLacCal.h"
#include "Rte_CpApAppIf.h"
#include "Rte_CpApSteerCtrl.h"
#include "Rte_CpApDms.h"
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
extern sint16 Rte_PiAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10_0_DEFAULT;
extern sint16 Rte_PiAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10_0_DEFAULT;
extern uint8 Rte_PiDMSOutput_DMS_FunctionState_u8p0_0_DEFAULT;
extern uint8 Rte_PiDMSOutput_DMS_StyleSelect_u8p0_0_DEFAULT;

extern Rte_PEG_InitRamType_DEFAULT Rte_CalInitRam_DEFAULT;

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/


/* Sender-Receive */
void Rte_SR_CtApAssCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAssCtrl_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAssCtrl_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAssCtrl_PpAppIfOutPut_AppIf_HandTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAssCtrl_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAssCtrl_PpDMSOutput_DMS_StyleSelect_u8p0_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpApAssCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAssCtrl_PpAppIfOutPut_AppIf_HandTorque_s16p10_status;
#define RTE_CpApAssCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAssCtrl_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status;
#define RTE_CpApAssCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAssCtrl_PpDMSOutput_DMS_StyleSelect_u8p0_status;
#define RTE_CpApAssCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAssCtrl_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10_status;
#define RTE_CpApAssCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAssCtrl_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10_status;
#define RTE_CpApAssCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAssCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
#define RTE_CpApAssCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */





/* Measurement and Calibration */
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtAssCtrl_Con * Rte_CData_CtApAssCtrl_CptAssCtrl_Con(void)
{
    const IdtAssCtrl_Con * rtn;
    rtn = (const IdtAssCtrl_Con *)(&Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_Con);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const sint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_HandTorqueAxis_s16p10(void)
{
    const sint16 * rtn;
    rtn = (const sint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_HandTorqueAxis_s16p10);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_HighFreqAssLimit_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_HighFreqAssLimit_u16p10);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_HighFreqDivideAxis_u16p10_M1(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_HighFreqDivideAxis_u16p10_M1);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_HighFreqDivideAxis_u16p10_M2(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_HighFreqDivideAxis_u16p10_M2);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_HighFreqDivideAxis_u16p10_M3(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_HighFreqDivideAxis_u16p10_M3);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const sint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_HighFreqGainMap_s16p10_M1(void)
{
    const sint16 * rtn;
    rtn = (const sint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_HighFreqGainMap_s16p10_M1);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const sint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_HighFreqGainMap_s16p10_M2(void)
{
    const sint16 * rtn;
    rtn = (const sint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_HighFreqGainMap_s16p10_M2);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const sint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_HighFreqGainMap_s16p10_M3(void)
{
    const sint16 * rtn;
    rtn = (const sint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_HighFreqGainMap_s16p10_M3);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_LowFreqAssLimit_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_LowFreqAssLimit_u16p10);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const sint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_LowFreqAssisMap_s16p10_M1(void)
{
    const sint16 * rtn;
    rtn = (const sint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_LowFreqAssisMap_s16p10_M1);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const sint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_LowFreqAssisMap_s16p10_M2(void)
{
    const sint16 * rtn;
    rtn = (const sint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_LowFreqAssisMap_s16p10_M2);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const sint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_LowFreqAssisMap_s16p10_M3(void)
{
    const sint16 * rtn;
    rtn = (const sint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_LowFreqAssisMap_s16p10_M3);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_LowFreqDivideAxis_u16p10_M1(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_LowFreqDivideAxis_u16p10_M1);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_LowFreqDivideAxis_u16p10_M2(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_LowFreqDivideAxis_u16p10_M2);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_LowFreqDivideAxis_u16p10_M3(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_LowFreqDivideAxis_u16p10_M3);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtApAssCtrl_CptAssCtrl_VehicleSpeedAxis_u16p6(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApAssCtrl_Default.CptAssCtrl_VehicleSpeedAxis_u16p6);
    return rtn;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"








/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10_CtApAssCtrl(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10_CtApAssCtrl(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10_CtApAssCtrl(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_HandTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAssCtrl_PpAppIfOutPut_AppIf_HandTorque_s16p10_status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CtApAssCtrl(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_VehicleSpeed_u16p6_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAssCtrl_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpDMSOutput_DMS_StyleSelect_u8p0_CtApAssCtrl(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiDMSOutput_DMS_StyleSelect_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAssCtrl_PpDMSOutput_DMS_StyleSelect_u8p0_status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10_CtApAssCtrl(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacCalOutput_LacCal_HandTorqueOffset_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAssCtrl_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10_status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10_CtApAssCtrl(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacCalOutput_LacCal_PowerAssistFactor_u16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAssCtrl_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10_status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApAssCtrl(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAssCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAssCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApAssCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_status = status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAssCtrl_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApAssCtrl_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10_status = status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAssCtrl_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApAssCtrl_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10_status = status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAssCtrl_PpAppIfOutPut_AppIf_HandTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApAssCtrl_PpAppIfOutPut_AppIf_HandTorque_s16p10_status = status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAssCtrl_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status)
{
    Rte_CtApAssCtrl_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status = status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAssCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAssCtrl_PpDMSOutput_DMS_StyleSelect_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApAssCtrl_PpDMSOutput_DMS_StyleSelect_u8p0_status = status;
}
#define RTE_CpApAssCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

