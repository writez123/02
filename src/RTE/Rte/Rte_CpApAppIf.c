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
 * @file              : Rte_CpApAppIf.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-11-02 17:43:52
 * @customer          : iSoft
 * @description       : RTE implementation for CpApAppIf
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
#include "Rte_CpApAppIf.h"
#include "Rte_CpApComInput.h"
#include "Rte_CpCddIoHwAb.h"
#include "Rte_CpCddMotCtrl.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpSaTas.h"
#include "Rte_CpSaTos.h"
#include "Rte_CpApLtcCal.h"
#include "Rte_CpApLtcState.h"
#include "Rte_CpApSvcCal.h"
#include "Rte_CpApSvcState.h"
#include "Rte_CpApFricComp.h"
#include "Rte_CpApLacCal.h"
#include "Rte_CpApLacState.h"
#include "Rte_CpApPdc.h"
#include "Rte_CpApActDmp.h"
#include "Rte_CpApActRet.h"
#include "Rte_CpApAssCtrl.h"
#include "Rte_CpApBattVoltCtrl.h"
#include "Rte_CpApDms.h"
#include "Rte_CpApPosEndCtrl.h"
#include "Rte_CpApSEndCtrl.h"
#include "Rte_CpApSEndSdy.h"
#include "Rte_CpApSteerCtrl.h"
#include "Rte_CpApTempCtrl.h"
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
extern MotCtrl_CurrentABC Rte_PiMotCtrlOutput_MotCtrl_CurrentABC_0_DEFAULT;
extern IdtMotCtrl_FocExportedData Rte_PiMotCtrlOutput_MotCtrl_FocExportedData_0_DEFAULT;
extern float32 Rte_PiMotCtrlOutput_MotCtrl_IbusCurr_f32_0_DEFAULT;
extern float32 Rte_PiMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_0_DEFAULT;
extern sint32 Rte_PiMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_0_DEFAULT;
extern sint16 Rte_PiMotCtrlOutput_MotCtrl_MotorTorque_s16p10_0_DEFAULT;
extern sint16 Rte_PiMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_0_DEFAULT;
extern sint16 Rte_PiMotCtrlOutput_MotCtrl_SteeringAngles_16p4_0_DEFAULT;
extern IdtMotCtrl_SvgExportedData Rte_PiMotCtrlOutput_MotCtrl_SvgExportedData_0_DEFAULT;
extern sint16 Rte_PiTasOutput_Tas_SteeringAngleRate_s16p3_0_DEFAULT;
extern uint16 Rte_PiTasOutput_Tas_SteeringAngleSt_u16p0_0_DEFAULT;
extern sint16 Rte_PiTasOutput_Tas_SteeringAngle_InterCom_s16p4_0_DEFAULT;
extern sint16 Rte_PiTasOutput_Tas_SteeringAngle_s16p4_0_DEFAULT;


/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/


/* Sender-Receive */
void Rte_SR_CtApAppIF_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpTosOutput_Tos_HandTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpComInputOutput_ComInput_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpComInputOutput_ComInput_YawRate_s16p7_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpTasOutput_Tas_SteeringAngleRate_s16p3_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpTasOutput_Tas_SteeringAngleSt_u16p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApAppIF_PpTasOutput_Tas_SteeringAngle_s16p4_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpComInputOutput_ComInput_YawRate_s16p7_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpTasOutput_Tas_SteeringAngleRate_s16p3_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpTasOutput_Tas_SteeringAngleSt_u16p0_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpTasOutput_Tas_SteeringAngle_s16p4_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApAppIF_PpTosOutput_Tos_HandTorque_s16p10_status;
#define RTE_CpApAppIf_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */












/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_BatVolt_u16p10_CtApAppIF(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_BatVolt_u16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_BatVolt_u16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_ClearFricStudy_flag_CtApAppIF(boolean data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_ClearFricStudy_flag_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_ClearFricStudy_flag_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_ClearLongTermComp_flag_CtApAppIF(boolean data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_ClearLongTermComp_flag_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_ClearLongTermComp_flag_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag_CtApAppIF(boolean data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_ClearSoftEndStudy_flag_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_ClearSoftEndStudy_flag_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_DMSRequestSelcet_u8p0_CtApAppIF(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_DMSRequestSelcet_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_DMSRequestSelcet_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_HandTorque_s16p10_CtApAppIF(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_HandTorque_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_HandTorque_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_McuPmsTemp_s16p3_CtApAppIF(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_McuPmsTemp_s16p3_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_McuPmsTemp_s16p3_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_McuScuTemp_s16p3_CtApAppIF(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_McuScuTemp_s16p3_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_McuScuTemp_s16p3_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_Mos1Temp_s16p3_CtApAppIF(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_Mos1Temp_s16p3_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_Mos1Temp_s16p3_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_Mos2Temp_s16p3_CtApAppIF(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_Mos2Temp_s16p3_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_Mos2Temp_s16p3_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_PdcFunctionAllowActive_flag_CtApAppIF(boolean data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_PdcFunctionAllowActive_flag_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_PdcFunctionAllowActive_flag_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CtApAppIF(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SteeringAngleSt_u16p0_CtApAppIF(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_SteeringAngleSt_u16p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_SteeringAngleSt_u16p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CtApAppIF(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_SteeringAngle_s16p4_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_SteeringAngle_s16p4_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10_CtApAppIF(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_SumMotorTorque_s16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_SumMotorTorque_s16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CtApAppIF(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_VehicleSpeed_u16p6_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_VehicleSpeed_u16p6_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_YawRate_s16p7_CtApAppIF(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiAppIfOutPut_AppIf_YawRate_s16p7_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiAppIfOutPut_AppIf_YawRate_s16p7_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_CtApAppIF(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_DMSRequestSelcet_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApAppIF(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_VehicleSpeed_u16p6_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_YawRate_s16p7_CtApAppIF(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_YawRate_s16p7_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpComInputOutput_ComInput_YawRate_s16p7_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtApAppIF(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_BatVolt_u16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_CtApAppIF(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_CtApAppIF(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_CtApAppIF(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_CtApAppIF(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_CtApAppIF(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiMotCtrlOutput_MotCtrl_MotorTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtApAppIF(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApAppIF(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpStateMachineOutput_StateMachine_AppEnable_flag_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngleRate_s16p3_CtApAppIF(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTasOutput_Tas_SteeringAngleRate_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpTasOutput_Tas_SteeringAngleRate_s16p3_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngleSt_u16p0_CtApAppIF(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTasOutput_Tas_SteeringAngleSt_u16p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpTasOutput_Tas_SteeringAngleSt_u16p0_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngle_s16p4_CtApAppIF(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTasOutput_Tas_SteeringAngle_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpTasOutput_Tas_SteeringAngle_s16p4_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtApAppIF(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTosOutput_Tos_HandTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApAppIF_PpTosOutput_Tos_HandTorque_s16p10_status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpTosOutput_Tos_HandTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpTosOutput_Tos_HandTorque_s16p10_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpComInputOutput_ComInput_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpComInputOutput_ComInput_YawRate_s16p7_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpComInputOutput_ComInput_YawRate_s16p7_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpStateMachineOutput_StateMachine_AppEnable_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpStateMachineOutput_StateMachine_AppEnable_flag_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpTasOutput_Tas_SteeringAngleRate_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpTasOutput_Tas_SteeringAngleRate_s16p3_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpTasOutput_Tas_SteeringAngleSt_u16p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpTasOutput_Tas_SteeringAngleSt_u16p0_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApAppIf_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApAppIF_PpTasOutput_Tas_SteeringAngle_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CtApAppIF_PpTasOutput_Tas_SteeringAngle_s16p4_status = status;
}
#define RTE_CpApAppIf_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

