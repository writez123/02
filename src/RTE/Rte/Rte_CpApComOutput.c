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
 * @file              : Rte_CpApComOutput.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-11-02 17:43:53
 * @customer          : iSoft
 * @description       : RTE implementation for CpApComOutput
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
#include "Rte_CpApComOutput.h"
#include "Rte_Dem.h"
#include "Rte_CpApUdsServices.h"
#include "Rte_CpCddIoHwAb.h"
#include "Rte_CpApLacState.h"
#include "Rte_CpApLtcState.h"
#include "Rte_CpCddMotCtrl.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApSvcState.h"
#include "Rte_CpSaTas.h"
#include "Rte_CpSaTos.h"
#include "Rte_CpApTqSum.h"
#include "Rte_CpApNvmInterface.h"
#include "Rte_CpApLacCal.h"
#include "Rte_CpApComInput.h"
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
extern boolean Rte_PiLtcStateOutput_LtcState_FunctionActive_flag_0_DEFAULT;
extern boolean Rte_PiLtcStateOutput_LtcState_FunctionRampedIn_flag_0_DEFAULT;
extern uint16 Rte_PiLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_0_DEFAULT;
extern uint8 Rte_PiLtcStateOutput_LtcState_LtcState_u8p0_0_DEFAULT;
extern sint16 Rte_PiLtcStateOutput_LtcState_TargetSteeringTorque_s16p10_0_DEFAULT;
extern uint8 Rte_PiTqSumOutput_TqSum_RequestTorqueLevel_u8p0_0_DEFAULT;
extern sint16 Rte_PiTqSumOutput_TqSum_RequestTorque_s16p10_0_DEFAULT;
extern uint16 Rte_PiTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_0_DEFAULT;
extern boolean Rte_PiSvcStateOutput_SvcState_FunctionRampedIn_flag_0_DEFAULT;
extern uint16 Rte_PiSvcStateOutput_SvcState_SvcAbortFeedback_u16p0_0_DEFAULT;
extern uint8 Rte_PiSvcStateOutput_SvcState_SvcState_u8p0_0_DEFAULT;
extern uint16 Rte_PiSvcStateOutput_SvcState_VibrationElapsedTime_u16p0_0_DEFAULT;
extern uint8 Rte_PiSvcStateOutput_SvcState_VibrationLevel_u8p0_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10_0_DEFAULT;
extern IdtMotorPosCalData Rte_PiNvmInterfaceOutput_NvmInterface_MotorPosCalData_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10_0_DEFAULT;
extern sint16 Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_0_DEFAULT;
extern uint8 Rte_PiNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_0_DEFAULT;
extern uint8 Rte_PiComOutputOutput_EPS_AgCtrlSts_u8p0_0_DEFAULT;
extern uint8 Rte_PiComOutputOutput_EPS_TqCtrlSts_u8p0_0_DEFAULT;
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
/* Client-Server */
Std_ReturnType Rte_Call_EventInfo_ID_TAS_MIDPOINT_CALIBRATION_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte);
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte);
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_CHECKSUM_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte);
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte);
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_CHECKSUM_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte);


/* Sender-Receive */
void Rte_SR_CtApComOutput_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpTosOutput_Tos_HandTorque_InterCom_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpTosOutput_Tos_HandTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleRequst_s16p4_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_EngSpeed_u16p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_LacState_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_MSselect_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_SystemMode_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_YawRate_InterCom_s16p7_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_YawRate_s16p7_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpStateMachineOutput_StateMachine_SystemFault_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpLacStateOutput_LacState_FunctionActive_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpLacStateOutput_LacState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpLacStateOutput_LacState_HandsOnState_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpLacStateOutput_LacState_LacAbortFeedback_u16p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpLacStateOutput_LacState_LacState_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpLtcStateOutput_LtcState_FunctionActive_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpLtcStateOutput_LtcState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpLtcStateOutput_LtcState_LtcState_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpTqSumOutput_TqSum_RequestTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpSvcStateOutput_SvcState_SvcState_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_CurrentABC_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_FocExportedData_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_IbusCurr_f32_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4_RxHandle(Std_ReturnType status);
void Rte_SR_CtApComOutput_PpTasOutput_Tas_SteeringAngle_s16p4_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_AngleRequst_s16p4_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_EngSpeed_u16p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_LacState_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_MSselect_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_SteeringTorqueRequst_InterCom_s16p10_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_SystemMode_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_YawRate_InterCom_s16p7_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpComInputOutput_ComInput_YawRate_s16p7_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpLacStateOutput_LacState_FunctionActive_flag_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpLacStateOutput_LacState_FunctionRampedIn_flag_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpLacStateOutput_LacState_HandsOnState_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpLacStateOutput_LacState_LacAbortFeedback_u16p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpLacStateOutput_LacState_LacState_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpLtcStateOutput_LtcState_FunctionActive_flag_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpLtcStateOutput_LtcState_FunctionRampedIn_flag_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpLtcStateOutput_LtcState_LtcState_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_CurrentABC_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_FocExportedData_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_IbusCurr_f32_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpStateMachineOutput_StateMachine_SystemFault_flag_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpSvcStateOutput_SvcState_SvcState_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpTasOutput_Tas_SteeringAngle_s16p4_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpTosOutput_Tos_HandTorque_InterCom_s16p10_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpTosOutput_Tos_HandTorque_s16p10_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtApComOutput_PpTqSumOutput_TqSum_RequestTorque_s16p10_status;
#define RTE_CpApComOutput_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */
/* Client-Server */
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EventInfo_ID_TAS_MIDPOINT_CALIBRATION_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_GetEventStatus(225, EventStatusByte); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_GetEventStatus(292, EventStatusByte); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_CHECKSUM_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_GetEventStatus(293, EventStatusByte); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_GetEventStatus(297, EventStatusByte); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_CHECKSUM_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_GetEventStatus(298, EventStatusByte); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

















/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_EPS_SG_EPS_Private_EPS1_Private_SG_EPS_Private_EPS1_Private_CtApComOutput(const EPS_SG_EPS_Private_EPS1_Private_idt * data)
/* PRQA S 3673 -- */
{
    (void)data;
    return RTE_E_OK;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_APA_SG_SignalGroup_EPS1_APA_CtApComOutput(const EPS_SG_SignalGroup_EPS1_APA_idt * data)
/* PRQA S 3673 -- */
{
    (void)data;
    return RTE_E_OK;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_HAD_SG_SignalGroup_EPS1_HAD_CtApComOutput(const EPS_SG_SignalGroup_EPS1_HAD_idt * data)
/* PRQA S 3673 -- */
{
    (void)data;
    return RTE_E_OK;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_Info1_SG_SignalGroup_EPS1_Info1_CtApComOutput(const EPS_SG_SignalGroup_EPS1_Info1_idt * data)
/* PRQA S 3673 -- */
{
    (void)data;
    return RTE_E_OK;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_Info3_SG_SignalGroup_EPS1_Info3_CtApComOutput(const EPS_SG_SignalGroup_EPS1_Info3_idt * data)
/* PRQA S 3673 -- */
{
    (void)data;
    return RTE_E_OK;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_TAS1_SG_SignalGroup_EPS1_TAS1_CtApComOutput(const EPS_SG_SignalGroup_EPS1_TAS1_idt * data)
/* PRQA S 3673 -- */
{
    (void)data;
    return RTE_E_OK;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_TAS2_SG_SignalGroup_EPS1_TAS2_CtApComOutput(const EPS_SG_SignalGroup_EPS1_TAS2_idt * data)
/* PRQA S 3673 -- */
{
    (void)data;
    return RTE_E_OK;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComOutputOutput_EPS_AgCtrlSts_u8p0_CtApComOutput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComOutputOutput_EPS_AgCtrlSts_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_OK;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpComOutputOutput_EPS_TqCtrlSts_u8p0_CtApComOutput(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiComOutputOutput_EPS_TqCtrlSts_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    return RTE_E_OK;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_AngleCtrlRequst_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_AngleRequst_InterCom_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleRequst_s16p4_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_AngleRequst_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_AngleRequst_s16p4_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_DMSRequestSelcet_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0_CtApComOutput(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_EngSpeed_InterCom_u16p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EngSpeed_u16p0_CtApComOutput(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_EngSpeed_u16p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_EngSpeed_u16p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_LacState_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_LacState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_LacState_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_MSselect_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_MSselect_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_MSselect_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_SteeringTorqueRequst_InterCom_s16p10_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_SteeringTorqueRequst_InterCom_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_SteeringTorqueRequst_InterCom_s16p10_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_SystemMode_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_SystemMode_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_SystemMode_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_TorqueCtrlRequst_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_CtApComOutput(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApComOutput(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_VehicleSpeed_u16p6_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_YawRate_InterCom_s16p7_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_YawRate_InterCom_s16p7_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_YawRate_InterCom_s16p7_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_YawRate_s16p7_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiComInputOutput_ComInput_YawRate_s16p7_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpComInputOutput_ComInput_YawRate_s16p7_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtApComOutput(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_BatVolt_u16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacCalOutput_LacCal_MotorTorqueOffest_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag_CtApComOutput(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_FunctionActive_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpLacStateOutput_LacState_FunctionActive_flag_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag_CtApComOutput(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_FunctionRampedIn_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpLacStateOutput_LacState_FunctionRampedIn_flag_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_HandsOnState_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_HandsOnState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpLacStateOutput_LacState_HandsOnState_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacAbortFeedback_u16p0_CtApComOutput(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_LacAbortFeedback_u16p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpLacStateOutput_LacState_LacAbortFeedback_u16p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacState_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLacStateOutput_LacState_LacState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpLacStateOutput_LacState_LacState_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_FunctionActive_flag_CtApComOutput(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLtcStateOutput_LtcState_FunctionActive_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpLtcStateOutput_LtcState_FunctionActive_flag_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_FunctionRampedIn_flag_CtApComOutput(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLtcStateOutput_LtcState_FunctionRampedIn_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpLtcStateOutput_LtcState_FunctionRampedIn_flag_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_CtApComOutput(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_LtcState_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiLtcStateOutput_LtcState_LtcState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpLtcStateOutput_LtcState_LtcState_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_CurrentABC_CtApComOutput(MotCtrl_CurrentABC data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(data,Rte_PiMotCtrlOutput_MotCtrl_CurrentABC_0_DEFAULT,sizeof(MotCtrl_CurrentABC));
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_CurrentABC_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_FocExportedData_CtApComOutput(IdtMotCtrl_FocExportedData * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    (void)Rte_MemCpy(data,&Rte_PiMotCtrlOutput_MotCtrl_FocExportedData_0_DEFAULT,sizeof(IdtMotCtrl_FocExportedData));
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_FocExportedData_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_IbusCurr_f32_CtApComOutput(float32 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiMotCtrlOutput_MotCtrl_IbusCurr_f32_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_IbusCurr_f32_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_CtApComOutput(float32 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_CtApComOutput(sint32 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiMotCtrlOutput_MotCtrl_MotorTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemFault_flag_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_SystemFault_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpStateMachineOutput_StateMachine_SystemFault_flag_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_CtApComOutput(boolean * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSvcStateOutput_SvcState_FunctionRampedIn_flag_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0_CtApComOutput(uint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSvcStateOutput_SvcState_SvcAbortFeedback_u16p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_SvcState_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSvcStateOutput_SvcState_SvcState_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpSvcStateOutput_SvcState_SvcState_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_CtApComOutput(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiSvcStateOutput_SvcState_VibrationLevel_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTasOutput_Tas_SteeringAngle_InterCom_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngle_s16p4_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTasOutput_Tas_SteeringAngle_s16p4_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpTasOutput_Tas_SteeringAngle_s16p4_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_InterCom_s16p10_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTosOutput_Tos_HandTorque_InterCom_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpTosOutput_Tos_HandTorque_InterCom_s16p10_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTosOutput_Tos_HandTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpTosOutput_Tos_HandTorque_s16p10_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtApComOutput(sint16 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiTqSumOutput_TqSum_RequestTorque_s16p10_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtApComOutput_PpTqSumOutput_TqSum_RequestTorque_s16p10_status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpTosOutput_Tos_HandTorque_InterCom_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpTosOutput_Tos_HandTorque_InterCom_s16p10_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpTosOutput_Tos_HandTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpTosOutput_Tos_HandTorque_s16p10_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_AngleRequst_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_AngleRequst_s16p4_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_EngSpeed_u16p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_EngSpeed_u16p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_LacState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_LacState_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_MSselect_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_MSselect_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_SystemMode_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_SystemMode_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_VehicleSpeed_u16p6_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_VehicleSpeed_u16p6_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_YawRate_InterCom_s16p7_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_YawRate_InterCom_s16p7_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpComInputOutput_ComInput_YawRate_s16p7_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpComInputOutput_ComInput_YawRate_s16p7_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpStateMachineOutput_StateMachine_SystemFault_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpStateMachineOutput_StateMachine_SystemFault_flag_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpLacStateOutput_LacState_FunctionActive_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpLacStateOutput_LacState_FunctionActive_flag_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpLacStateOutput_LacState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpLacStateOutput_LacState_FunctionRampedIn_flag_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpLacStateOutput_LacState_HandsOnState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpLacStateOutput_LacState_HandsOnState_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpLacStateOutput_LacState_LacAbortFeedback_u16p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpLacStateOutput_LacState_LacAbortFeedback_u16p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpLacStateOutput_LacState_LacState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpLacStateOutput_LacState_LacState_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpLtcStateOutput_LtcState_FunctionActive_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpLtcStateOutput_LtcState_FunctionActive_flag_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpLtcStateOutput_LtcState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpLtcStateOutput_LtcState_FunctionRampedIn_flag_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpLtcStateOutput_LtcState_LtcState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpLtcStateOutput_LtcState_LtcState_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpTqSumOutput_TqSum_RequestTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpTqSumOutput_TqSum_RequestTorque_s16p10_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpSvcStateOutput_SvcState_SvcState_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpSvcStateOutput_SvcState_SvcState_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_CurrentABC_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_CurrentABC_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_FocExportedData_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_FocExportedData_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_IbusCurr_f32_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_IbusCurr_f32_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpApComOutput_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtApComOutput_PpTasOutput_Tas_SteeringAngle_s16p4_RxHandle(Std_ReturnType status)
{
    Rte_CtApComOutput_PpTasOutput_Tas_SteeringAngle_s16p4_status = status;
}
#define RTE_CpApComOutput_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

