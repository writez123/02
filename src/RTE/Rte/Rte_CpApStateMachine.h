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
 * @file              : Rte_CpApStateMachine.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:11
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpApStateMachine
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPAPSTATEMACHINE_H
#define RTE_CPAPSTATEMACHINE_H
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
#include "Rte_CpApStateMachine_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpStateMachineOutput_StateMachine_AppEnable_flag 0
#define Rte_InitValue_PpStateMachineOutput_StateMachine_SystemFault_flag 0U
#define Rte_InitValue_PpStateMachineOutput_StateMachine_SystemMode_u8p0 0U
#define Rte_InitValue_PpStateMachineOutput_StateMachine_UpDown_flag 0
#endif
/* Application Errors */
#define RTE_E_EcuM_StateRequest_E_NOT_OK 1U
#define RTE_E_EcuM_StateRequest_E_OK 0U
#define RTE_E_EnableCondition_E_NOT_OK 1U
#define RTE_E_EnableCondition_E_OK 0U
#define RTE_E_DiagnosticMonitor_E_NOT_OK 1U
#define RTE_E_DiagnosticMonitor_E_OK 0U
#define RTE_E_PiErrorReactionService_ASSIST_CUTOFF 4U
#define RTE_E_PiErrorReactionService_ASSIST_FADEOUT 3U
#define RTE_E_PiErrorReactionService_ASSIST_LIMPHOME 2U
#define RTE_E_PiErrorReactionService_ASSIST_ON 1U
#define RTE_E_PiErrorReactionService_PRE_OFF 9U
#define RTE_E_PiErrorReactionService_PRE_ON 8U
#define RTE_E_PiErrorReactionService_WLP_OFF 5U
#define RTE_E_PiErrorReactionService_WLP_ON_RED 6U
#define RTE_E_PiErrorReactionService_WLP_ON_YELLOW 7U
#define RTE_E_PiIoHwAbServer_IoHwAb_HIGH 1U
#define RTE_E_PiIoHwAbServer_IoHwAb_LOW 2U
#define RTE_E_PiMotPosService_MotPos_Failure 2U
#define RTE_E_PiMotPosService_MotPos_Ok 1U
#define RTE_E_PiMotPosService_MotPos_Pending 3U
#define RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK 2U
#define RTE_E_PiNvmInterfaceServer_NVM_IS_OK 1U
#define RTE_E_PiNvmInterfaceServer_NVM_IS_PENDING 3U
#define RTE_E_PiPmicService_PMIC_FAIL 2U
#define RTE_E_PiPmicService_PMIC_OK 1U
#define RTE_E_PiPmicService_PMIC_PENDING 3U
#define RTE_E_PiPmicService_PMIC_UNKNOWN 4U
#define RTE_E_PiPreDriveService_PREDRIVE_FAIL 2U
#define RTE_E_PiPreDriveService_PREDRIVE_OK 1U
#define RTE_E_PiPreDriveService_PREDRIVE_PENDING 3U
#define RTE_E_PiPreDriveService_PREDRIVE_UNKNOWM 4U
#define RTE_E_PiTasService_TAS_TS_NOT_OK 2U
#define RTE_E_PiTasService_TAS_TS_OK 1U
#define RTE_E_PiTasService_TAS_TS_PENDING 3U
#define RTE_E_WdgM_LocalSupervision_E_NOT_OK 1U
#define RTE_E_WdgM_LocalSupervision_E_OK 0U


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
Std_ReturnType Rte_Call_EcuM_StateRequest_ReleasePOSTRUN_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_EcuM_StateRequest_ReleaseRUN_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_EcuM_StateRequest_RequestPOSTRUN_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_EcuM_StateRequest_RequestRUN_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_EnableCond_DemCondition_KL50_ON_SetEnableCondition_CtApSystemStateMachine(Boolean ConditionFulfilled);
Std_ReturnType Rte_Call_EnableCond_DemCondition_KL50_ON_or_KL15_ON_SetEnableCondition_CtApSystemStateMachine(Boolean ConditionFulfilled);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_EXCEEDED_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_TIMEOUT_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_IGNITION_LOST_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_PMIC_INIT_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_POE_LOW_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_PREDRIVE_INIT_FAILURE_SetEventStatus_CtApSystemStateMachine(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetAssistStatus_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetPreAlarmStatus_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetWlpStatus_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableDriverOut_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableEmergencyStop_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableMCUnERROR_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableVctrl_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableDriverOut_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableEmergencyStop_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableMCUnERROR_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableVctrl_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_CurrentMidpointDetection_CtApSystemStateMachine(uint8 CurrentChannel, uint16* CalibrationStatus, uint16* CurMid);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_MotorOff_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_MotorOn_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_ResetSvgenOutput_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpMotPosService_MotPos_CalibrationDataReadFromE2Prom_CtApSystemStateMachine(IdtMotorPosCalData* MotPosCalData);
Std_ReturnType Rte_Call_PpMotPosService_MotPos_CalibrationPositionSensor_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteInitValue_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_CfgInit_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_CheckSelfTest_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_ClearFault_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_InitVal_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_SetFlashMode_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPmicService_Pmic_SetNormalMode_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_CfgInit_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_CheckSelfTest_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_ClearFault_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_InitVal_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpTasService_Tas_CleanAngle_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_PpTasService_Tas_StudyAngle_CtApSystemStateMachine(void);
Std_ReturnType Rte_Call_WdgM_LocalSupervision_CheckpointReached_CtApSystemStateMachine(WdgM_CheckpointIdType CheckpointID);
UInt8 Rte_Mode_EcuM_CurrentMode_currentMode_CtApSystemStateMachine(void);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EngSpeed_u16p0_CtApSystemStateMachine(uint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApSystemStateMachine(uint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtApSystemStateMachine(uint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_IgSt_u8p0_CtApSystemStateMachine(uint8 * data);
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_CurrentABC_CtApSystemStateMachine(MotCtrl_CurrentABC data);
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtApSystemStateMachine(sint16 * data);
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_CtApSystemStateMachine(sint16 * data);
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData_CtApSystemStateMachine(IdtMotorPosCalData * data);
Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtApSystemStateMachine(sint16 * data);
Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0_CtApSystemStateMachine(uint8 * data);
Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtApSystemStateMachine(sint16 * data);
Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApSystemStateMachine(boolean data);
Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_SystemFault_flag_CtApSystemStateMachine(uint8 data);
Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApSystemStateMachine(uint8 data);
Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_UpDown_flag_CtApSystemStateMachine(boolean data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_EcuM_StateRequest_ReleasePOSTRUN Rte_Call_EcuM_StateRequest_ReleasePOSTRUN_CtApSystemStateMachine
#define Rte_Call_EcuM_StateRequest_ReleaseRUN Rte_Call_EcuM_StateRequest_ReleaseRUN_CtApSystemStateMachine
#define Rte_Call_EcuM_StateRequest_RequestPOSTRUN Rte_Call_EcuM_StateRequest_RequestPOSTRUN_CtApSystemStateMachine
#define Rte_Call_EcuM_StateRequest_RequestRUN Rte_Call_EcuM_StateRequest_RequestRUN_CtApSystemStateMachine
#define Rte_Call_EnableCond_DemCondition_KL50_ON_SetEnableCondition Rte_Call_EnableCond_DemCondition_KL50_ON_SetEnableCondition_CtApSystemStateMachine
#define Rte_Call_EnableCond_DemCondition_KL50_ON_or_KL15_ON_SetEnableCondition Rte_Call_EnableCond_DemCondition_KL50_ON_or_KL15_ON_SetEnableCondition_CtApSystemStateMachine
#define Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_EXCEEDED_FAILURE_SetEventStatus Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_EXCEEDED_FAILURE_SetEventStatus_CtApSystemStateMachine
#define Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_TIMEOUT_FAILURE_SetEventStatus_CtApSystemStateMachine
#define Rte_Call_Event_ID_STATEMAINCH_IGNITION_LOST_FAILURE_SetEventStatus Rte_Call_Event_ID_STATEMAINCH_IGNITION_LOST_FAILURE_SetEventStatus_CtApSystemStateMachine
#define Rte_Call_Event_ID_STATEMAINCH_PMIC_INIT_FAILURE_SetEventStatus Rte_Call_Event_ID_STATEMAINCH_PMIC_INIT_FAILURE_SetEventStatus_CtApSystemStateMachine
#define Rte_Call_Event_ID_STATEMAINCH_POE_LOW_FAILURE_SetEventStatus Rte_Call_Event_ID_STATEMAINCH_POE_LOW_FAILURE_SetEventStatus_CtApSystemStateMachine
#define Rte_Call_Event_ID_STATEMAINCH_PREDRIVE_INIT_FAILURE_SetEventStatus Rte_Call_Event_ID_STATEMAINCH_PREDRIVE_INIT_FAILURE_SetEventStatus_CtApSystemStateMachine
#define Rte_Call_PpErrorReactionService_ErrorReaction_GetAssistStatus Rte_Call_PpErrorReactionService_ErrorReaction_GetAssistStatus_CtApSystemStateMachine
#define Rte_Call_PpErrorReactionService_ErrorReaction_GetPreAlarmStatus Rte_Call_PpErrorReactionService_ErrorReaction_GetPreAlarmStatus_CtApSystemStateMachine
#define Rte_Call_PpErrorReactionService_ErrorReaction_GetWlpStatus Rte_Call_PpErrorReactionService_ErrorReaction_GetWlpStatus_CtApSystemStateMachine
#define Rte_Call_PpIoHwAbServer_IoHwAb_DisableDriverOut Rte_Call_PpIoHwAbServer_IoHwAb_DisableDriverOut_CtApSystemStateMachine
#define Rte_Call_PpIoHwAbServer_IoHwAb_DisableEmergencyStop Rte_Call_PpIoHwAbServer_IoHwAb_DisableEmergencyStop_CtApSystemStateMachine
#define Rte_Call_PpIoHwAbServer_IoHwAb_DisableMCUnERROR Rte_Call_PpIoHwAbServer_IoHwAb_DisableMCUnERROR_CtApSystemStateMachine
#define Rte_Call_PpIoHwAbServer_IoHwAb_DisableVctrl Rte_Call_PpIoHwAbServer_IoHwAb_DisableVctrl_CtApSystemStateMachine
#define Rte_Call_PpIoHwAbServer_IoHwAb_EnableDriverOut Rte_Call_PpIoHwAbServer_IoHwAb_EnableDriverOut_CtApSystemStateMachine
#define Rte_Call_PpIoHwAbServer_IoHwAb_EnableEmergencyStop Rte_Call_PpIoHwAbServer_IoHwAb_EnableEmergencyStop_CtApSystemStateMachine
#define Rte_Call_PpIoHwAbServer_IoHwAb_EnableMCUnERROR Rte_Call_PpIoHwAbServer_IoHwAb_EnableMCUnERROR_CtApSystemStateMachine
#define Rte_Call_PpIoHwAbServer_IoHwAb_EnableVctrl Rte_Call_PpIoHwAbServer_IoHwAb_EnableVctrl_CtApSystemStateMachine
#define Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt_CtApSystemStateMachine
#define Rte_Call_PpMotCtrlService_MotCtrl_CurrentMidpointDetection Rte_Call_PpMotCtrlService_MotCtrl_CurrentMidpointDetection_CtApSystemStateMachine
#define Rte_Call_PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput Rte_Call_PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput_CtApSystemStateMachine
#define Rte_Call_PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput Rte_Call_PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput_CtApSystemStateMachine
#define Rte_Call_PpMotCtrlService_MotCtrl_MotorOff Rte_Call_PpMotCtrlService_MotCtrl_MotorOff_CtApSystemStateMachine
#define Rte_Call_PpMotCtrlService_MotCtrl_MotorOn Rte_Call_PpMotCtrlService_MotCtrl_MotorOn_CtApSystemStateMachine
#define Rte_Call_PpMotCtrlService_MotCtrl_ResetSvgenOutput Rte_Call_PpMotCtrlService_MotCtrl_ResetSvgenOutput_CtApSystemStateMachine
#define Rte_Call_PpMotPosService_MotPos_CalibrationDataReadFromE2Prom Rte_Call_PpMotPosService_MotPos_CalibrationDataReadFromE2Prom_CtApSystemStateMachine
#define Rte_Call_PpMotPosService_MotPos_CalibrationPositionSensor Rte_Call_PpMotPosService_MotPos_CalibrationPositionSensor_CtApSystemStateMachine
#define Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteInitValue Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteInitValue_CtApSystemStateMachine
#define Rte_Call_PpPmicService_Pmic_CfgInit Rte_Call_PpPmicService_Pmic_CfgInit_CtApSystemStateMachine
#define Rte_Call_PpPmicService_Pmic_CheckSelfTest Rte_Call_PpPmicService_Pmic_CheckSelfTest_CtApSystemStateMachine
#define Rte_Call_PpPmicService_Pmic_ClearFault Rte_Call_PpPmicService_Pmic_ClearFault_CtApSystemStateMachine
#define Rte_Call_PpPmicService_Pmic_InitVal Rte_Call_PpPmicService_Pmic_InitVal_CtApSystemStateMachine
#define Rte_Call_PpPmicService_Pmic_SetFlashMode Rte_Call_PpPmicService_Pmic_SetFlashMode_CtApSystemStateMachine
#define Rte_Call_PpPmicService_Pmic_SetNormalMode Rte_Call_PpPmicService_Pmic_SetNormalMode_CtApSystemStateMachine
#define Rte_Call_PpPreDriveService_PreDrive_CfgInit Rte_Call_PpPreDriveService_PreDrive_CfgInit_CtApSystemStateMachine
#define Rte_Call_PpPreDriveService_PreDrive_CheckSelfTest Rte_Call_PpPreDriveService_PreDrive_CheckSelfTest_CtApSystemStateMachine
#define Rte_Call_PpPreDriveService_PreDrive_ClearFault Rte_Call_PpPreDriveService_PreDrive_ClearFault_CtApSystemStateMachine
#define Rte_Call_PpPreDriveService_PreDrive_InitVal Rte_Call_PpPreDriveService_PreDrive_InitVal_CtApSystemStateMachine
#define Rte_Call_PpTasService_Tas_CleanAngle Rte_Call_PpTasService_Tas_CleanAngle_CtApSystemStateMachine
#define Rte_Call_PpTasService_Tas_StudyAngle Rte_Call_PpTasService_Tas_StudyAngle_CtApSystemStateMachine
#define Rte_Call_WdgM_LocalSupervision_CheckpointReached Rte_Call_WdgM_LocalSupervision_CheckpointReached_CtApSystemStateMachine

/* Mode API Mapping */
#define Rte_Mode_EcuM_CurrentMode_currentMode   Rte_Mode_EcuM_CurrentMode_currentMode_CtApSystemStateMachine

/* PIM API Mapping */
#define Rte_Write_PpStateMachineOutput_StateMachine_AppEnable_flag Rte_Write_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApSystemStateMachine
#define Rte_Write_PpStateMachineOutput_StateMachine_SystemFault_flag Rte_Write_PpStateMachineOutput_StateMachine_SystemFault_flag_CtApSystemStateMachine
#define Rte_Write_PpStateMachineOutput_StateMachine_SystemMode_u8p0 Rte_Write_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApSystemStateMachine
#define Rte_Write_PpStateMachineOutput_StateMachine_UpDown_flag Rte_Write_PpStateMachineOutput_StateMachine_UpDown_flag_CtApSystemStateMachine
#define Rte_Read_PpComInputOutput_ComInput_EngSpeed_u16p0 Rte_Read_PpComInputOutput_ComInput_EngSpeed_u16p0_CtApSystemStateMachine
#define Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6 Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApSystemStateMachine
#define Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10 Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtApSystemStateMachine
#define Rte_Read_PpIoHwAbOutput_IoHwAb_IgSt_u8p0 Rte_Read_PpIoHwAbOutput_IoHwAb_IgSt_u8p0_CtApSystemStateMachine
#define Rte_Read_PpMotCtrlOutput_MotCtrl_CurrentABC Rte_Read_PpMotCtrlOutput_MotCtrl_CurrentABC_CtApSystemStateMachine
#define Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3 Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtApSystemStateMachine
#define Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04 Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_CtApSystemStateMachine
#define Rte_Read_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData Rte_Read_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData_CtApSystemStateMachine
#define Rte_Read_PpTosOutput_Tos_HandTorque_s16p10 Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtApSystemStateMachine
#define Rte_Read_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0 Rte_Read_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0_CtApSystemStateMachine
#define Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10 Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtApSystemStateMachine


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_RCpApStateMachine_Function RCpApStateMachine_Function   
#define RTE_RUNNABLE_WdgM_Checkpoint_10ms WdgM_Checkpoint_10ms   

void RCpApStateMachine_Function(void);
void WdgM_Checkpoint_10ms(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPAPSTATEMACHINE_H */
