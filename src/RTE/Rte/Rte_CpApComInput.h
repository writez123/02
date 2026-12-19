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
 * @file              : Rte_CpApComInput.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:10
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpApComInput
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPAPCOMINPUT_H
#define RTE_CPAPCOMINPUT_H
/* PRQA S 1335, 1336, 3001 EOF */ /* VL_Rte_NoFuncParaIdentifier */
/* PRQA S 3451, 3449, 1513, 1510, 1707, 1758, 1756 EOF */ /* VL_Rte_Redeclaration */
/* PRQA S 0787, 1710, 1712, 0786 EOF */ /* VL_Rte_SimilarIdentifier */
/* PRQA S 1753 EOF */ /* VL_Rte_NoDefination */
/* PRQA S 1507, 1506 EOF */ /* VL_Rte_Mutitypedef */
/* PRQA S 3472 EOF */ /* VL_Rte_MaCroDefExpression */
/* PRQA S 0844 EOF */ /* VL_Rte_UniqueDefinition */
#ifndef RTE_CORE
#ifdef RTE_APPLICATION_HEADER_FILE
#error "Multiple application header files included."
#endif
#define RTE_APPLICATION_HEADER_FILE
#endif

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApComInput_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4 0
#define Rte_InitValue_PpComInputOutput_ComInput_AngleRequst_s16p4 0
#define Rte_InitValue_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_EngSpeed_u16p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_HandTorque_s16p10 0
#define Rte_InitValue_PpComInputOutput_ComInput_RequestTorque_s16p10 0
#define Rte_InitValue_PpComInputOutput_ComInput_SteeringAngle_s16p4 0
#define Rte_InitValue_PpComInputOutput_ComInput_SteeringTorqueRequst_s16p10 0
#define Rte_InitValue_PpComInputOutput_ComInput_SystemMode_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_Time_StructType {0U,0U,0U,0U,0U,0U}
#define Rte_InitValue_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6 65535U
#define Rte_InitValue_PpComInputOutput_ComInput_VehicleSpeed_u16p6 65535U
#define Rte_InitValue_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_VibrationCtrlRequst_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_VibrationLevelRequst_u8p0 0U
#define Rte_InitValue_PpComInputOutput_ComInput_YawRate_InterCom_s16p7 0
#define Rte_InitValue_PpComInputOutput_ComInput_YawRate_s16p7 0
#endif
/* Application Errors */
#define RTE_E_DiagnosticMonitor_E_NOT_OK 1U
#define RTE_E_DiagnosticMonitor_E_OK 0U
#define RTE_E_EnableCondition_E_NOT_OK 1U
#define RTE_E_EnableCondition_E_OK 0U
#define RTE_E_DiagnosticInfo_DEM_E_NODATAAVAILABLE 48U
#define RTE_E_DiagnosticInfo_DEM_E_NO_DTC_AVAILABLE 2U
#define RTE_E_DiagnosticInfo_DEM_E_NO_FDC_AVAILABLE 3U
#define RTE_E_DiagnosticInfo_DEM_E_WRONG_BUFFERSIZE 21U
#define RTE_E_DiagnosticInfo_DEM_E_WRONG_DIDNUMBER 50U
#define RTE_E_DiagnosticInfo_DEM_E_WRONG_RECORDNUMBER 49U
#define RTE_E_DiagnosticInfo_E_NOT_OK 1U
#define RTE_E_DiagnosticInfo_E_OK 0U


/*******************************************************************************
**                      External Variable                                     **
*******************************************************************************/


/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/



/*******************************************************************************
**                      Global Data Declaration                               **
*******************************************************************************/



/*******************************************************************************
**                      Global Functions                                      **
*******************************************************************************/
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
Std_ReturnType Rte_Read_EPS_SG_EPS_Private_EPS2_Private_SG_EPS_Private_EPS2_Private_CtApComInput(EPS_SG_EPS_Private_EPS2_Private_idt * data);
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_ACU_YRS_119_SG_SignalGroup_ACU_YRS_119_CtApComInput(EPS_SG_SignalGroup_ACU_YRS_119_idt * data);
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_ESC2_SG_SignalGroup_ESC2_CtApComInput(EPS_SG_SignalGroup_ESC2_idt * data);
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_ESC_WheelSpd_SG_SignalGroup_ESC_WheelSpd_CtApComInput(EPS_SG_SignalGroup_ESC_WheelSpd_idt * data);
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_HAD_EPS1_SG_SignalGroup_HAD_EPS1_CtApComInput(EPS_SG_SignalGroup_HAD_EPS1_idt * data);
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_IBCM3_SG_SignalGroup_IBCM3_CtApComInput(EPS_SG_SignalGroup_IBCM3_idt * data);
Std_ReturnType Rte_Read_EPS_SG_SignalGroup_IC1_SG_SignalGroup_IC1_CtApComInput(EPS_SG_SignalGroup_IC1_idt * data);
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacState_u8p0_CtApComInput(uint8 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApComInput(uint8 * data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4_CtApComInput(sint16 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleRequst_s16p4_CtApComInput(sint16 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0_CtApComInput(uint16 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_EngSpeed_u16p0_CtApComInput(uint16 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_HandTorque_s16p10_CtApComInput(sint16 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_IGState_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_LacState_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_MSselect_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_RequestTorque_s16p10_CtApComInput(sint16 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_SteeringAngle_s16p4_CtApComInput(sint16 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_SteeringTorqueRequst_s16p10_CtApComInput(sint16 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_SystemMode_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_TotalOdmeter_u32p0_CtApComInput(uint32 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_CtApComInput(uint16 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApComInput(uint16 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationCtrlRequst_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationLevelRequst_u8p0_CtApComInput(uint8 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_YawRate_InterCom_s16p7_CtApComInput(sint16 data);
Std_ReturnType Rte_Write_PpComInputOutput_ComInput_YawRate_s16p7_CtApComInput(sint16 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_ALIVECOUNTER_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_CHECKSUM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_CHECKSUM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_INVALID_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_INVALID_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_SYSTEM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_SYSTEM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_TIMEOUT_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ANGLE_REQUST_ALIVECOUNTER_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ANGLE_REQUST_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ANGLE_REQUST_CHECKSUM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ANGLE_REQUST_CHECKSUM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ANGLE_REQUST_INVALID_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ANGLE_REQUST_INVALID_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ANGLE_REQUST_SYSTEM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ANGLE_REQUST_SYSTEM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ANGLE_REQUST_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ANGLE_REQUST_TIMEOUT_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ENGINE_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ENGINE_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ENGINE_SPEED_CHECKSUM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ENGINE_SPEED_CHECKSUM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ENGINE_SPEED_INVALID_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ENGINE_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ENGINE_SPEED_SYSTEM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ENGINE_SPEED_SYSTEM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_ENGINE_SPEED_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_ENGINE_SPEED_TIMEOUT_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_CHECKSUM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_CHECKSUM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_TIMEOUT_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_LEFT_FRONT_WHEEL_SPEED_INVALID_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_LEFT_FRONT_WHEEL_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_CHECKSUM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_CHECKSUM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_INVALID_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_INVALID_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_SYSTEM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_SYSTEM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_TIMEOUT_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_CHECKSUM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_CHECKSUM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_TIMEOUT_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_RIGHT_FRONT_WHEEL_SPEED_INVALID_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_RIGHT_FRONT_WHEEL_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_VEHICLE_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_VEHICLE_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_VEHICLE_SPEED_CHECKSUM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_VEHICLE_SPEED_CHECKSUM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_VEHICLE_SPEED_INVALID_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_VEHICLE_SPEED_INVALID_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_VEHICLE_SPEED_SYSTEM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_VEHICLE_SPEED_SYSTEM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_VEHICLE_SPEED_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_VEHICLE_SPEED_TIMEOUT_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_CHECKSUM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_CHECKSUM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_INVALID_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_INVALID_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_SYSTEM_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_SYSTEM_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_TIMEOUT_FAILURE_SetEventStatus_CtApComInput
#define Rte_Call_EnableCond_DemCondition_NoBusOff_Internal_SetEnableCondition Rte_Call_EnableCond_DemCondition_NoBusOff_Internal_SetEnableCondition_CtApComInput
#define Rte_Call_EventInfo_ID_CAN_INTERNAL_BUSOFF_FAILURE_GetEventFailed Rte_Call_EventInfo_ID_CAN_INTERNAL_BUSOFF_FAILURE_GetEventFailed_CtApComInput
#define Rte_Call_EnableCond_DemCondition_NoBusOff_External_SetEnableCondition Rte_Call_EnableCond_DemCondition_NoBusOff_External_SetEnableCondition_CtApComInput
#define Rte_Call_EventInfo_ID_CAN_EXTERNAL_BUSOFF_FAILURE_GetEventFailed Rte_Call_EventInfo_ID_CAN_EXTERNAL_BUSOFF_FAILURE_GetEventFailed_CtApComInput

/* PIM API Mapping */
#define Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0 Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0 Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0 Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0 Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0 Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4 Rte_Write_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_AngleRequst_s16p4 Rte_Write_PpComInputOutput_ComInput_AngleRequst_s16p4_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0 Rte_Write_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0 Rte_Write_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0 Rte_Write_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0 Rte_Write_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_EngSpeed_u16p0 Rte_Write_PpComInputOutput_ComInput_EngSpeed_u16p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_HandTorque_s16p10 Rte_Write_PpComInputOutput_ComInput_HandTorque_s16p10_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_IGState_u8p0 Rte_Write_PpComInputOutput_ComInput_IGState_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_LacState_u8p0 Rte_Write_PpComInputOutput_ComInput_LacState_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_MSselect_u8p0 Rte_Write_PpComInputOutput_ComInput_MSselect_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_RequestTorque_s16p10 Rte_Write_PpComInputOutput_ComInput_RequestTorque_s16p10_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_SteeringAngle_s16p4 Rte_Write_PpComInputOutput_ComInput_SteeringAngle_s16p4_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_SteeringTorqueRequst_s16p10 Rte_Write_PpComInputOutput_ComInput_SteeringTorqueRequst_s16p10_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_SystemMode_u8p0 Rte_Write_PpComInputOutput_ComInput_SystemMode_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0 Rte_Write_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0 Rte_Write_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_TotalOdmeter_u32p0 Rte_Write_PpComInputOutput_ComInput_TotalOdmeter_u32p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6 Rte_Write_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_VehicleSpeed_u16p6 Rte_Write_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0 Rte_Write_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_VibrationCtrlRequst_u8p0 Rte_Write_PpComInputOutput_ComInput_VibrationCtrlRequst_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0 Rte_Write_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_VibrationLevelRequst_u8p0 Rte_Write_PpComInputOutput_ComInput_VibrationLevelRequst_u8p0_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_YawRate_InterCom_s16p7 Rte_Write_PpComInputOutput_ComInput_YawRate_InterCom_s16p7_CtApComInput
#define Rte_Write_PpComInputOutput_ComInput_YawRate_s16p7 Rte_Write_PpComInputOutput_ComInput_YawRate_s16p7_CtApComInput
#define Rte_Read_EPS_SG_EPS_Private_EPS2_Private_SG_EPS_Private_EPS2_Private Rte_Read_EPS_SG_EPS_Private_EPS2_Private_SG_EPS_Private_EPS2_Private_CtApComInput
#define Rte_Read_EPS_SG_SignalGroup_ACU_YRS_119_SG_SignalGroup_ACU_YRS_119 Rte_Read_EPS_SG_SignalGroup_ACU_YRS_119_SG_SignalGroup_ACU_YRS_119_CtApComInput
#define Rte_Read_EPS_SG_SignalGroup_ESC2_SG_SignalGroup_ESC2 Rte_Read_EPS_SG_SignalGroup_ESC2_SG_SignalGroup_ESC2_CtApComInput
#define Rte_Read_EPS_SG_SignalGroup_ESC_WheelSpd_SG_SignalGroup_ESC_WheelSpd Rte_Read_EPS_SG_SignalGroup_ESC_WheelSpd_SG_SignalGroup_ESC_WheelSpd_CtApComInput
#define Rte_Read_EPS_SG_SignalGroup_HAD_EPS1_SG_SignalGroup_HAD_EPS1 Rte_Read_EPS_SG_SignalGroup_HAD_EPS1_SG_SignalGroup_HAD_EPS1_CtApComInput
#define Rte_Read_EPS_SG_SignalGroup_IBCM3_SG_SignalGroup_IBCM3 Rte_Read_EPS_SG_SignalGroup_IBCM3_SG_SignalGroup_IBCM3_CtApComInput
#define Rte_Read_EPS_SG_SignalGroup_IC1_SG_SignalGroup_IC1 Rte_Read_EPS_SG_SignalGroup_IC1_SG_SignalGroup_IC1_CtApComInput
#define Rte_Read_PpLacStateOutput_LacState_LacState_u8p0 Rte_Read_PpLacStateOutput_LacState_LacState_u8p0_CtApComInput
#define Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0 Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApComInput


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_RCtApComInput_10ms RCtApComInput_10ms   
#define RTE_RUNNABLE_RCtApComInput_1ms RCtApComInput_1ms   
#define RTE_RUNNABLE_RCtApComInput_50ms RCtApComInput_50ms   
#define RTE_RUNNABLE_RCtApComInput_5ms RCtApComInput_5ms   

void RCtApComInput_10ms(void);
void RCtApComInput_1ms(void);
void RCtApComInput_50ms(void);
void RCtApComInput_5ms(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPAPCOMINPUT_H */
