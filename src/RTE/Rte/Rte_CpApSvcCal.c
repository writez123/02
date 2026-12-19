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
 * @file              : Rte_CpApSvcCal.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:11
 * @customer          : iSoft
 * @description       : RTE implementation for CpApSvcCal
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
#include "Rte_CpApSvcCal.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApAppIf.h"
#include "Rte_CpApLacState.h"
#include "Rte_CpApSvcState.h"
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
extern boolean Rte_PiSvcStateOutput_SvcState_FunctionRampedIn_flag_0_DEFAULT;
extern uint16 Rte_PiSvcStateOutput_SvcState_SvcAbortFeedback_u16p0_0_DEFAULT;
extern uint8 Rte_PiSvcStateOutput_SvcState_SvcState_u8p0_0_DEFAULT;
extern uint16 Rte_PiSvcStateOutput_SvcState_VibrationElapsedTime_u16p0_0_DEFAULT;
extern uint8 Rte_PiSvcStateOutput_SvcState_VibrationLevel_u8p0_0_DEFAULT;
extern sint16 Rte_PiSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_0_DEFAULT;

extern Rte_PEG_InitRamType_DEFAULT Rte_CalInitRam_DEFAULT;

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/


/* Sender-Receive */
void Rte_SR_CpApSvcCal_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CpApSvcCal_PpLacStateOutput_LacState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CpApSvcCal_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status);
void Rte_SR_CpApSvcCal_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CpApSvcCal_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpApSvcCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApSvcCal_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status;
#define RTE_CpApSvcCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApSvcCal_PpLacStateOutput_LacState_FunctionRampedIn_flag_status;
#define RTE_CpApSvcCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApSvcCal_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
#define RTE_CpApSvcCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApSvcCal_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_status;
#define RTE_CpApSvcCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CpApSvcCal_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_status;
#define RTE_CpApSvcCal_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */





/* Measurement and Calibration */
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtSvcCalCon * Rte_CData_CpApSvcCal_CptSvcCalCon(void)
{
    const IdtSvcCalCon * rtn;
    rtn = (const IdtSvcCalCon *)(&Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCalCon);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint8 * Rte_CData_CpApSvcCal_CptSvcCal_FrequencyTable_Lv1_u8p0(void)
{
    const uint8 * rtn;
    rtn = (const uint8 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_FrequencyTable_Lv1_u8p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint8 * Rte_CData_CpApSvcCal_CptSvcCal_FrequencyTable_Lv2_u8p0(void)
{
    const uint8 * rtn;
    rtn = (const uint8 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_FrequencyTable_Lv2_u8p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint8 * Rte_CData_CpApSvcCal_CptSvcCal_FrequencyTable_Lv3_u8p0(void)
{
    const uint8 * rtn;
    rtn = (const uint8 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_FrequencyTable_Lv3_u8p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_PauseTime_Lv1_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_PauseTime_Lv1_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_PauseTime_Lv2_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_PauseTime_Lv2_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_PauseTime_Lv3_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_PauseTime_Lv3_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_PulseAmpFactor_Lv1_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_PulseAmpFactor_Lv1_u16p10);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_PulseAmpFactor_Lv2_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_PulseAmpFactor_Lv2_u16p10);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_PulseAmpFactor_Lv3_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_PulseAmpFactor_Lv3_u16p10);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_PulseAmpTable_u16p10(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_PulseAmpTable_u16p10);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_PulseDuration_Lv1_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_PulseDuration_Lv1_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_PulseDuration_Lv2_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_PulseDuration_Lv2_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_PulseDuration_Lv3_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_PulseDuration_Lv3_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_RampDownDuration_Lv1_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_RampDownDuration_Lv1_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_RampDownDuration_Lv2_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_RampDownDuration_Lv2_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_RampDownDuration_Lv3_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_RampDownDuration_Lv3_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_RampUpDuration_Lv1_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_RampUpDuration_Lv1_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_RampUpDuration_Lv2_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_RampUpDuration_Lv2_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_RampUpDuration_Lv3_u16p0(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_RampUpDuration_Lv3_u16p0);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const uint16 * Rte_CData_CpApSvcCal_CptSvcCal_VehicleSpeedAxis_u16p6(void)
{
    const uint16 * rtn;
    rtn = (const uint16 *)(Rte_CalInitRam_DEFAULT.PEGs_CpApSvcCal_Default.CptSvcCal_VehicleSpeedAxis_u16p6);
    return rtn;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"








/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_CpApSvcCal(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CpApSvcCal(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_VehicleSpeed_u16p6_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApSvcCal_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag_CpApSvcCal(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_FunctionRampedIn_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApSvcCal_PpLacStateOutput_LacState_FunctionRampedIn_flag_status;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CpApSvcCal(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApSvcCal_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_CpApSvcCal(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSvcStateOutput_SvcState_FunctionRampedIn_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApSvcCal_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_status;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_CpApSvcCal(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSvcStateOutput_SvcState_VibrationLevel_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CpApSvcCal_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_status;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApSvcCal_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status)
{
    Rte_CpApSvcCal_PpStateMachineOutput_StateMachine_AppEnable_flag_status = status;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApSvcCal_PpLacStateOutput_LacState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status)
{
    Rte_CpApSvcCal_PpLacStateOutput_LacState_FunctionRampedIn_flag_status = status;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApSvcCal_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status)
{
    Rte_CpApSvcCal_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status = status;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApSvcCal_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status)
{
    Rte_CpApSvcCal_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_status = status;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSvcCal_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CpApSvcCal_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CpApSvcCal_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_status = status;
}
#define RTE_CpApSvcCal_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

