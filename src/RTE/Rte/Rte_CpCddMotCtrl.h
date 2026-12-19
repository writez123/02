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
 * @file              : Rte_CpCddMotCtrl.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:12
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpCddMotCtrl
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPCDDMOTCTRL_H
#define RTE_CPCDDMOTCTRL_H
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
#include "Rte_CpCddMotCtrl_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpMotCtrlOutput_MotCtrl_CurrentABC {0.0F,0.0F,0.0F}
#define Rte_InitValue_PpMotCtrlOutput_MotCtrl_FocExportedData {0.0F,0.0F,0.0F,0.0F,0.0F,0.0F}
#define Rte_InitValue_PpMotCtrlOutput_MotCtrl_IbusCurr_f32 0.0F
#define Rte_InitValue_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32 0.0F
#define Rte_InitValue_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0 0L
#define Rte_InitValue_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10 0
#define Rte_InitValue_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3 0
#define Rte_InitValue_PpMotCtrlOutput_MotCtrl_SteeringAngles_16p4 0
#define Rte_InitValue_PpMotCtrlOutput_MotCtrl_SvgExportedData {0.0F,0.0F,0.0F}
#endif
/* Application Errors */
#define RTE_E_PiMotPosService_MotPos_Failure 2U
#define RTE_E_PiMotPosService_MotPos_Ok 1U
#define RTE_E_PiMotPosService_MotPos_Pending 3U
#define RTE_E_DiagnosticMonitor_E_NOT_OK 1U
#define RTE_E_DiagnosticMonitor_E_OK 0U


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
Std_ReturnType Rte_Call_PpMotPosService_MotPos_GetPosition_CtCddMotCtrl(float32* ElectricAngle);
Std_ReturnType Rte_Call_PpMotPosService_MotPos_SamplePosition_CtCddMotCtrl(float32* ElectricAngleFocPtr);
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_CURRENTMID_OFFSET_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_CURRENT_LOST_FOLLOW_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_INVERSE_OUTPUT_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_OVERCURRENT_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTCTRL_UNINTEDED_OUTPUT_FAILURE_SetEventStatus_CtCddMotCtrl(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PpMotPosService_MotPos_GetFilteredSpeedRpm_CtCddMotCtrl(sint16* SpeedRpm);
const IdtMotCtrl_Con * Rte_CData_CtCddMotCtrl_CptMotCtrl_Con(void);
const IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 * Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10(void);
const IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 * Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakFspTableSpeed_u16p0(void);
const uint16 * Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6(void);
const uint16 * Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakRIQTableIq_u16p10(void);
const uint16 * Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10(void);
const IdtMotCtrl_PidMotorType * Rte_CData_CtCddMotCtrl_CptMotCtrl_PidFactor_A_f32(void);
const IdtMotCtrl_PidMotorType * Rte_CData_CtCddMotCtrl_CptMotCtrl_PidFactor_f32(void);
const IdtPidHandTorqueDiff * Rte_CData_CtCddMotCtrl_CptMotCtrl_PidHandTorqueDiff(void);
const uint16 * Rte_CData_CtCddMotCtrl_CptMotCtrl_PidMotorSpeedAxis_u16p0(void);
const uint16 * Rte_CData_CtCddMotCtrl_CptMotCtrl_PidVehicleSpeedAxis_u16p6(void);
void Rte_IrvWrite_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32_CtCddMotCtrl(float32 data);
void Rte_IrvWrite_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10_CtCddMotCtrl(sint16 data);
sint16 Rte_IrvRead_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10_CtCddMotCtrl(void);
float32 Rte_IrvRead_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32_CtCddMotCtrl(void);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtCddMotCtrl(uint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtCddMotCtrl(uint16 * data);
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag_CtCddMotCtrl(boolean * data);
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacState_u8p0_CtCddMotCtrl(uint8 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtCddMotCtrl(boolean * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtCddMotCtrl(uint8 * data);
Std_ReturnType Rte_Read_PpSysMediationOutput_SysRequestTorque_s16p10_CtCddMotCtrl(sint16 * data);
Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtCddMotCtrl(sint16 * data);
Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtCddMotCtrl(sint16 * data);
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_CurrentABC_CtCddMotCtrl(const MotCtrl_CurrentABC data);
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_FocExportedData_CtCddMotCtrl(const IdtMotCtrl_FocExportedData * data);
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_IbusCurr_f32_CtCddMotCtrl(float32 data);
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_CtCddMotCtrl(float32 data);
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_CtCddMotCtrl(sint32 data);
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_CtCddMotCtrl(sint16 data);
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtCddMotCtrl(sint16 data);
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_SteeringAngles_16p4_CtCddMotCtrl(sint16 data);
Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_SvgExportedData_CtCddMotCtrl(const IdtMotCtrl_SvgExportedData * data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_PpMotPosService_MotPos_GetPosition Rte_Call_PpMotPosService_MotPos_GetPosition_CtCddMotCtrl
#define Rte_Call_PpMotPosService_MotPos_SamplePosition Rte_Call_PpMotPosService_MotPos_SamplePosition_CtCddMotCtrl
#define Rte_Call_Event_ID_MOTCTRL_CURRENTMID_OFFSET_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTCTRL_CURRENTMID_OFFSET_FAILURE_SetEventStatus_CtCddMotCtrl
#define Rte_Call_Event_ID_MOTCTRL_CURRENT_LOST_FOLLOW_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTCTRL_CURRENT_LOST_FOLLOW_FAILURE_SetEventStatus_CtCddMotCtrl
#define Rte_Call_Event_ID_MOTCTRL_INVERSE_OUTPUT_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTCTRL_INVERSE_OUTPUT_FAILURE_SetEventStatus_CtCddMotCtrl
#define Rte_Call_Event_ID_MOTCTRL_OVERCURRENT_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTCTRL_OVERCURRENT_FAILURE_SetEventStatus_CtCddMotCtrl
#define Rte_Call_Event_ID_MOTCTRL_UNINTEDED_OUTPUT_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTCTRL_UNINTEDED_OUTPUT_FAILURE_SetEventStatus_CtCddMotCtrl
#define Rte_Call_PpMotPosService_MotPos_GetFilteredSpeedRpm Rte_Call_PpMotPosService_MotPos_GetFilteredSpeedRpm_CtCddMotCtrl

/* Calibration API Mapping */
#define Rte_CData_CptMotCtrl_Con Rte_CData_CtCddMotCtrl_CptMotCtrl_Con
#define Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10 Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10
#define Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0 Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakFspTableSpeed_u16p0
#define Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6 Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6
#define Rte_CData_CptMotCtrl_FluxWeakRIQTableIq_u16p10 Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakRIQTableIq_u16p10
#define Rte_CData_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 Rte_CData_CtCddMotCtrl_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10
#define Rte_CData_CptMotCtrl_PidFactor_A_f32 Rte_CData_CtCddMotCtrl_CptMotCtrl_PidFactor_A_f32
#define Rte_CData_CptMotCtrl_PidFactor_f32 Rte_CData_CtCddMotCtrl_CptMotCtrl_PidFactor_f32
#define Rte_CData_CptMotCtrl_PidHandTorqueDiff Rte_CData_CtCddMotCtrl_CptMotCtrl_PidHandTorqueDiff
#define Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0 Rte_CData_CtCddMotCtrl_CptMotCtrl_PidMotorSpeedAxis_u16p0
#define Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6 Rte_CData_CtCddMotCtrl_CptMotCtrl_PidVehicleSpeedAxis_u16p6

/* PIM API Mapping */
#define Rte_Write_PpMotCtrlOutput_MotCtrl_CurrentABC Rte_Write_PpMotCtrlOutput_MotCtrl_CurrentABC_CtCddMotCtrl
#define Rte_Write_PpMotCtrlOutput_MotCtrl_FocExportedData Rte_Write_PpMotCtrlOutput_MotCtrl_FocExportedData_CtCddMotCtrl
#define Rte_Write_PpMotCtrlOutput_MotCtrl_IbusCurr_f32 Rte_Write_PpMotCtrlOutput_MotCtrl_IbusCurr_f32_CtCddMotCtrl
#define Rte_Write_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32 Rte_Write_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_CtCddMotCtrl
#define Rte_Write_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0 Rte_Write_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_CtCddMotCtrl
#define Rte_Write_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10 Rte_Write_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_CtCddMotCtrl
#define Rte_Write_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3 Rte_Write_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtCddMotCtrl
#define Rte_Write_PpMotCtrlOutput_MotCtrl_SteeringAngles_16p4 Rte_Write_PpMotCtrlOutput_MotCtrl_SteeringAngles_16p4_CtCddMotCtrl
#define Rte_Write_PpMotCtrlOutput_MotCtrl_SvgExportedData Rte_Write_PpMotCtrlOutput_MotCtrl_SvgExportedData_CtCddMotCtrl
#define Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6 Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtCddMotCtrl
#define Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10 Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtCddMotCtrl
#define Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag_CtCddMotCtrl
#define Rte_Read_PpLacStateOutput_LacState_LacState_u8p0 Rte_Read_PpLacStateOutput_LacState_LacState_u8p0_CtCddMotCtrl
#define Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtCddMotCtrl
#define Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0 Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtCddMotCtrl
#define Rte_Read_PpSysMediationOutput_SysRequestTorque_s16p10 Rte_Read_PpSysMediationOutput_SysRequestTorque_s16p10_CtCddMotCtrl
#define Rte_Read_PpTosOutput_Tos_HandTorque_s16p10 Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtCddMotCtrl
#define Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10 Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtCddMotCtrl
#define Rte_IrvWrite_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32 Rte_IrvWrite_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32_CtCddMotCtrl
#define Rte_IrvWrite_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10 Rte_IrvWrite_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10_CtCddMotCtrl
#define Rte_IrvRead_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10 Rte_IrvRead_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10_CtCddMotCtrl
#define Rte_IrvRead_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32 Rte_IrvRead_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32_CtCddMotCtrl


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_PpMotCtrlService_MotCtrl_CurrentMidpointDetection PpMotCtrlService_MotCtrl_CurrentMidpointDetection   
#define RTE_RUNNABLE_PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput   
#define RTE_RUNNABLE_PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput   
#define RTE_RUNNABLE_PpMotCtrlService_MotCtrl_MainFunction PpMotCtrlService_MotCtrl_MainFunction   
#define RTE_RUNNABLE_PpMotCtrlService_MotCtrl_MotorOff PpMotCtrlService_MotCtrl_MotorOff   
#define RTE_RUNNABLE_PpMotCtrlService_MotCtrl_MotorOn PpMotCtrlService_MotCtrl_MotorOn   
#define RTE_RUNNABLE_PpMotCtrlService_MotCtrl_ResetSvgenOutput PpMotCtrlService_MotCtrl_ResetSvgenOutput   
#define RTE_RUNNABLE_RCtCddMotCtrl_CheckDiag RCtCddMotCtrl_CheckDiag   
#define RTE_RUNNABLE_RCtCddMotCtrl_InputUpData RCtCddMotCtrl_InputUpData   
#define RTE_RUNNABLE_RCtCddMotCtrl_OutputUpData RCtCddMotCtrl_OutputUpData   

void PpMotCtrlService_MotCtrl_CurrentMidpointDetection(uint8, uint16*, uint16*);
void PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput(void);
void PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput(void);
void PpMotCtrlService_MotCtrl_MainFunction(void);
void PpMotCtrlService_MotCtrl_MotorOff(void);
void PpMotCtrlService_MotCtrl_MotorOn(void);
void PpMotCtrlService_MotCtrl_ResetSvgenOutput(void);
void RCtCddMotCtrl_CheckDiag(void);
void RCtCddMotCtrl_InputUpData(void);
void RCtCddMotCtrl_OutputUpData(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPCDDMOTCTRL_H */
