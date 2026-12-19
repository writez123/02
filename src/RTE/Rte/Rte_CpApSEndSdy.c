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
 * @file              : Rte_CpApSEndSdy.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:11
 * @customer          : iSoft
 * @description       : RTE implementation for CpApSEndSdy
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
#include "Rte_CpApSEndSdy.h"
#include "Rte_CpApNvmInterface.h"
#include "Rte_CpApUdsServices.h"
#include "Rte_CpApSEndCtrl.h"
#include "Rte_CpApStateMachine.h"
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

extern Rte_PEG_InitRamType_DEFAULT Rte_CalInitRam_DEFAULT;

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/


/* Sender-Receive */
void Rte_SR_CtApSEndSdy_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_HandTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_RxHandle(Std_ReturnType status);
void Rte_SR_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpApSEndSdy_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag_status;
#define RTE_CpApSEndSdy_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_HandTorque_s16p10_status;
#define RTE_CpApSEndSdy_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_status;
#define RTE_CpApSEndSdy_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_status;
#define RTE_CpApSEndSdy_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10_status;
#define RTE_CpApSEndSdy_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status;
#define RTE_CpApSEndSdy_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_status;
#define RTE_CpApSEndSdy_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_status;
#define RTE_CpApSEndSdy_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_status;
#define RTE_CpApSEndSdy_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_status;
#define RTE_CpApSEndSdy_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApSEndSdy_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
#define RTE_CpApSEndSdy_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */





/* Measurement and Calibration */
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtSEndSdy_Con * Rte_CData_CtApSEndSdy_CptSEndSdy_Con(void)
{
    const IdtSEndSdy_Con * rtn;
    rtn = (const IdtSEndSdy_Con *)(&Rte_CalInitRam_DEFAULT.PEGs_CpApSEndSdy_Default.CptSEndSdy_Con);
    return rtn;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"








/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_CtApSEndSdy(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_CtApSEndSdy(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_CtApSEndSdy(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_CtApSEndSdy(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag_CtApSEndSdy(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_ClearSoftEndStudy_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag_status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10_CtApSEndSdy(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_HandTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_HandTorque_s16p10_status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CtApSEndSdy(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CtApSEndSdy(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_SteeringAngle_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10_CtApSEndSdy(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_SumMotorTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10_status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CtApSEndSdy(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiAppIfOutPut_AppIf_VehicleSpeed_u16p6_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_CtApSEndSdy(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_CtApSEndSdy(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_CtApSEndSdy(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_CtApSEndSdy(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApSEndSdy(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApSEndSdy_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSEndSdy_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApSEndSdy_PpStateMachineOutput_StateMachine_AppEnable_flag_status = status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag_status = status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_HandTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_HandTorque_s16p10_status = status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_status = status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_status = status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10_status = status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSEndSdy_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status)
{
    Rte_CtApSEndSdy_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_status = status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_status = status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_status = status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_status = status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApSEndSdy_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApSEndSdy_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_status = status;
}
#define RTE_CpApSEndSdy_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

