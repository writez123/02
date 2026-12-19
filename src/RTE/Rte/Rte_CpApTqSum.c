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
 * @file              : Rte_CpApTqSum.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:12
 * @customer          : iSoft
 * @description       : RTE implementation for CpApTqSum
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
#include "Rte_CpApTqSum.h"
#include "Rte_CpCddMotCtrl.h"
#include "Rte_CpApComOutput.h"
#include "Rte_CpApSysMediation.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApLtcState.h"
#include "Rte_CpApSvcState.h"
#include "Rte_CpApLacState.h"
#include "Rte_CpApFricComp.h"
#include "Rte_CpApLacCal.h"
#include "Rte_CpApPdc.h"
#include "Rte_CpApActDmp.h"
#include "Rte_CpApActRet.h"
#include "Rte_CpApBattVoltCtrl.h"
#include "Rte_CpApPosEndCtrl.h"
#include "Rte_CpApSEndCtrl.h"
#include "Rte_CpApSteerCtrl.h"
#include "Rte_CpApTempCtrl.h"
#include "Rte_CpApLtcCal.h"
#include "Rte_CpApSvcCal.h"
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
extern uint16 Rte_PiLacCalOutput_LacCal_ActiveDampingFactor_u16p10_0_DEFAULT;
extern uint16 Rte_PiLacCalOutput_LacCal_ActiveReturnFactor_u16p10_0_DEFAULT;
extern uint16 Rte_PiLacCalOutput_LacCal_FrictionCompFactor_u16p10_0_DEFAULT;
extern sint16 Rte_PiLacCalOutput_LacCal_HandTorqueOffset_s16p10_0_DEFAULT;
extern sint16 Rte_PiLacCalOutput_LacCal_MotorTorqueOffest_s16p10_0_DEFAULT;
extern uint16 Rte_PiLacCalOutput_LacCal_PowerAssistFactor_u16p10_0_DEFAULT;
extern uint8 Rte_PiTqSumOutput_TqSum_RequestTorqueLevel_u8p0_0_DEFAULT;
extern sint16 Rte_PiTqSumOutput_TqSum_RequestTorque_s16p10_0_DEFAULT;
extern uint16 Rte_PiTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_0_DEFAULT;
extern sint16 Rte_PiPdcOutput_Pdc_CompTorque_s16p10_0_DEFAULT;
extern sint16 Rte_PiPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10_0_DEFAULT;
extern sint16 Rte_PiActDmpOutput_ActDmp_CompTorque_s16p10_0_DEFAULT;
extern sint16 Rte_PiActRetOutput_ActRet_CompTorque_s16p10_0_DEFAULT;
extern uint16 Rte_PiBattVoltCtrlOutput_BattVoltCtrl_AssisTorqueRedFac_u16p10_0_DEFAULT;
extern uint16 Rte_PiPosEndCtrlOutput_PosEndCtrl_AssisTorqueRedFac_u16p10_0_DEFAULT;
extern uint16 Rte_PiSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_0_DEFAULT;
extern sint16 Rte_PiSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_0_DEFAULT;
extern sint16 Rte_PiSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_0_DEFAULT;
extern uint16 Rte_PiTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10_0_DEFAULT;
extern sint16 Rte_PiLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10_0_DEFAULT;
extern sint16 Rte_PiSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_0_DEFAULT;

extern Rte_PEG_InitRamType_DEFAULT Rte_CalInitRam_DEFAULT;

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/


/* Sender-Receive */
void Rte_SR_CtApTqSum_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpStateMachineOutput_StateMachine_UpDown_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpFricCompOutput_FricComp_CompTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpPdcOutput_Pdc_CompTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpActDmpOutput_ActDmp_CompTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpActRetOutput_ActRet_CompTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpBattVoltCtrlOutput_BattVoltCtrl_AssisTorqueRedFac_u16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpPosEndCtrlOutput_PosEndCtrl_AssisTorqueRedFac_u16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApTqSum_PpSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpActDmpOutput_ActDmp_CompTorque_s16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpActRetOutput_ActRet_CompTorque_s16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpBattVoltCtrlOutput_BattVoltCtrl_AssisTorqueRedFac_u16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpFricCompOutput_FricComp_CompTorque_s16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpPdcOutput_Pdc_CompTorque_s16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpPosEndCtrlOutput_PosEndCtrl_AssisTorqueRedFac_u16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpStateMachineOutput_StateMachine_UpDown_flag_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApTqSum_PpTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10_status;
#define RTE_CpApTqSum_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */





/* Measurement and Calibration */
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtTqSum_Con * Rte_CData_CtApTqSum_CptTqSum_Con(void)
{
    const IdtTqSum_Con * rtn;
    rtn = (const IdtTqSum_Con *)(&Rte_CalInitRam_DEFAULT.PEGs_CpApTqSum_Default.CptTqSum_Con);
    return rtn;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"








/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0_CtApTqSum(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiTqSumOutput_TqSum_RequestTorqueLevel_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiTqSumOutput_TqSum_RequestTorqueLevel_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtApTqSum(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiTqSumOutput_TqSum_RequestTorque_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiTqSumOutput_TqSum_RequestTorque_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_CtApTqSum(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpActDmpOutput_ActDmp_CompTorque_s16p10_CtApTqSum(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiActDmpOutput_ActDmp_CompTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpActDmpOutput_ActDmp_CompTorque_s16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpActRetOutput_ActRet_CompTorque_s16p10_CtApTqSum(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiActRetOutput_ActRet_CompTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpActRetOutput_ActRet_CompTorque_s16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpBattVoltCtrlOutput_BattVoltCtrl_AssisTorqueRedFac_u16p10_CtApTqSum(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiBattVoltCtrlOutput_BattVoltCtrl_AssisTorqueRedFac_u16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpBattVoltCtrlOutput_BattVoltCtrl_AssisTorqueRedFac_u16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpFricCompOutput_FricComp_CompTorque_s16p10_CtApTqSum(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiFricCompOutput_FricComp_CompTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpFricCompOutput_FricComp_CompTorque_s16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_CtApTqSum(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacCalOutput_LacCal_MotorTorqueOffest_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10_CtApTqSum(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpPdcOutput_Pdc_CompTorque_s16p10_CtApTqSum(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiPdcOutput_Pdc_CompTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpPdcOutput_Pdc_CompTorque_s16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpPosEndCtrlOutput_PosEndCtrl_AssisTorqueRedFac_u16p10_CtApTqSum(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiPosEndCtrlOutput_PosEndCtrl_AssisTorqueRedFac_u16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpPosEndCtrlOutput_PosEndCtrl_AssisTorqueRedFac_u16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_CtApTqSum(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_CtApTqSum(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApTqSum(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_UpDown_flag_CtApTqSum(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_UpDown_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpStateMachineOutput_StateMachine_UpDown_flag_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_CtApTqSum(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_CtApTqSum(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10_CtApTqSum(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApTqSum_PpTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10_status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpStateMachineOutput_StateMachine_AppEnable_flag_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpStateMachineOutput_StateMachine_UpDown_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpStateMachineOutput_StateMachine_UpDown_flag_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpFricCompOutput_FricComp_CompTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpFricCompOutput_FricComp_CompTorque_s16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpPdcOutput_Pdc_CompTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpPdcOutput_Pdc_CompTorque_s16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpActDmpOutput_ActDmp_CompTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpActDmpOutput_ActDmp_CompTorque_s16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpActRetOutput_ActRet_CompTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpActRetOutput_ActRet_CompTorque_s16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpBattVoltCtrlOutput_BattVoltCtrl_AssisTorqueRedFac_u16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpBattVoltCtrlOutput_BattVoltCtrl_AssisTorqueRedFac_u16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpPosEndCtrlOutput_PosEndCtrl_AssisTorqueRedFac_u16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpPosEndCtrlOutput_PosEndCtrl_AssisTorqueRedFac_u16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApTqSum_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApTqSum_PpSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApTqSum_PpSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_status = status;
}
#define RTE_CpApTqSum_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

