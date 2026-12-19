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
 * @file              : Rte_CpApSteerCtrl.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:11
 * @customer          : iSoft
 * @description       : RTE implementation for CpApSteerCtrl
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
#include "Rte_CpApSteerCtrl.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApAppIf.h"
#include "Rte_CpApAssCtrl.h"
#include "Rte_CpApTqSum.h"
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
extern sint16 Rte_PiSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_0_DEFAULT;

extern Rte_PEG_InitRamType_DEFAULT Rte_CalInitRam_DEFAULT;

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/


/* Sender-Receive */
void Rte_SR_CtApSteerCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSteerCtrl_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSteerCtrl_PpAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSteerCtrl_PpAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpApSteerCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSteerCtrl_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status;
#define RTE_CpApSteerCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSteerCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSteerCtrl_PpAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10_status;
#define RTE_CpApSteerCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSteerCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSteerCtrl_PpAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10_status;
#define RTE_CpApSteerCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSteerCtrl_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSteerCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
#define RTE_CpApSteerCtrl_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */





/* Measurement and Calibration */
#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtSteerCtrlCon * Rte_CData_CtApSteerCtrl_CptSteerCtrl_Con(void)
{
    const IdtSteerCtrlCon * rtn;
    rtn = (const IdtSteerCtrlCon *)(&Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_Con);
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const sint16 * Rte_CData_CtApSteerCtrl_CptSteerCtrl_LimitSteerTorqueTable_s16p10(void)
{
    const sint16 * rtn;
    rtn = (const sint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_LimitSteerTorqueTable_s16p10);
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseLFDen1_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseLFDen1_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseLFDen2_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseLFDen2_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseLFNum1_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseLFNum1_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseLFNum2_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseLFNum2_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseLeadDen1_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseLeadDen1_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseLeadDen2_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseLeadDen2_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseLeadDen3_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseLeadDen3_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseLeadNum1_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseLeadNum1_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseLeadNum2_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseLeadNum2_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseLeadNum3_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseLeadNum3_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseNotchDen1_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseNotchDen1_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseNotchDen2_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseNotchDen2_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseNotchDen3_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseNotchDen3_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseNotchNum1_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseNotchNum1_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseNotchNum2_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseNotchNum2_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
sint32 Rte_CData_CtApSteerCtrl_CptSteerCtrl_PhaseNotchNum3_s32p16(void)
{
    sint32 rtn;
    rtn = Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_PhaseNotchNum3_s32p16;
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CtApSteerCtrl_CptSteerCtrl_VehicleSpeedAxis_u16p6(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSteerCtrl_Default.CptSteerCtrl_VehicleSpeedAxis_u16p6);
    return rtn;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"








/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_CtApSteerCtrl(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CtApSteerCtrl(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_VehicleSpeed_u16p6_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSteerCtrl_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10_CtApSteerCtrl(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSteerCtrl_PpAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10_status;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10_CtApSteerCtrl(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSteerCtrl_PpAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10_status;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApSteerCtrl(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSteerCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSteerCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApSteerCtrl_PpStateMachineOutput_StateMachine_AppEnable_flag_status = status;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSteerCtrl_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status)
{
    Rte_CtApSteerCtrl_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status = status;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSteerCtrl_PpAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApSteerCtrl_PpAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10_status = status;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSteerCtrl_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSteerCtrl_PpAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApSteerCtrl_PpAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10_status = status;
}
#define RTE_CpApSteerCtrl_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

