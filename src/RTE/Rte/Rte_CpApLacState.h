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
 * @file              : Rte_CpApLacState.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:10
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpApLacState
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPAPLACSTATE_H
#define RTE_CPAPLACSTATE_H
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
#include "Rte_CpApLacState_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpLacStateOutput_LacState_FunctionActive_flag 0
#define Rte_InitValue_PpLacStateOutput_LacState_FunctionRampedIn_flag 0
#define Rte_InitValue_PpLacStateOutput_LacState_LacAbortFeedback_u16p0 0U
#define Rte_InitValue_PpLacStateOutput_LacState_LacState_u8p0 0U
#define Rte_InitValue_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4 0
#endif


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
const IdtLacStateCon * Rte_CData_CpApLacState_CptLacStateCon(void);
const uint16 * Rte_CData_CpApLacState_CptLacState_MaxDeviationAngleForHandShakeTable_u16p4(void);
const uint16 * Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleGradTableUrgency_u16p3(void);
const uint16 * Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleGradTable_u16p3(void);
const uint16 * Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleTableUrgency_u16p4(void);
const uint16 * Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleTable_u16p4(void);
const uint16 * Rte_CData_CpApLacState_CptLacState_VehicleSpeedAxis_u16p6(void);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10_CpApLacState(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CpApLacState(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CpApLacState(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CpApLacState(uint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0_CpApLacState(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_CpApLacState(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_CpApLacState(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleRequst_s16p4_CpApLacState(sint16 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CpApLacState(boolean * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CpApLacState(uint8 * data);
Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_CpApLacState(uint16 * data);
Std_ReturnType Rte_Write_PpLacStateOutput_LacState_FunctionActive_flag_CpApLacState(boolean data);
Std_ReturnType Rte_Write_PpLacStateOutput_LacState_FunctionRampedIn_flag_CpApLacState(boolean data);
Std_ReturnType Rte_Write_PpLacStateOutput_LacState_HandsOnState_u8p0_CpApLacState(uint8 data);
Std_ReturnType Rte_Write_PpLacStateOutput_LacState_LacAbortFeedback_u16p0_CpApLacState(uint16 data);
Std_ReturnType Rte_Write_PpLacStateOutput_LacState_LacState_u8p0_CpApLacState(uint8 data);
Std_ReturnType Rte_Write_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4_CpApLacState(sint16 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE


/* Calibration API Mapping */
#define Rte_CData_CptLacStateCon Rte_CData_CpApLacState_CptLacStateCon
#define Rte_CData_CptLacState_MaxDeviationAngleForHandShakeTable_u16p4 Rte_CData_CpApLacState_CptLacState_MaxDeviationAngleForHandShakeTable_u16p4
#define Rte_CData_CptLacState_MaxRequstSteeringAngleGradTableUrgency_u16p3 Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleGradTableUrgency_u16p3
#define Rte_CData_CptLacState_MaxRequstSteeringAngleGradTable_u16p3 Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleGradTable_u16p3
#define Rte_CData_CptLacState_MaxRequstSteeringAngleTableUrgency_u16p4 Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleTableUrgency_u16p4
#define Rte_CData_CptLacState_MaxRequstSteeringAngleTable_u16p4 Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleTable_u16p4
#define Rte_CData_CptLacState_VehicleSpeedAxis_u16p6 Rte_CData_CpApLacState_CptLacState_VehicleSpeedAxis_u16p6

/* PIM API Mapping */
#define Rte_Write_PpLacStateOutput_LacState_FunctionActive_flag Rte_Write_PpLacStateOutput_LacState_FunctionActive_flag_CpApLacState
#define Rte_Write_PpLacStateOutput_LacState_FunctionRampedIn_flag Rte_Write_PpLacStateOutput_LacState_FunctionRampedIn_flag_CpApLacState
#define Rte_Write_PpLacStateOutput_LacState_HandsOnState_u8p0 Rte_Write_PpLacStateOutput_LacState_HandsOnState_u8p0_CpApLacState
#define Rte_Write_PpLacStateOutput_LacState_LacAbortFeedback_u16p0 Rte_Write_PpLacStateOutput_LacState_LacAbortFeedback_u16p0_CpApLacState
#define Rte_Write_PpLacStateOutput_LacState_LacState_u8p0 Rte_Write_PpLacStateOutput_LacState_LacState_u8p0_CpApLacState
#define Rte_Write_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4 Rte_Write_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4_CpApLacState
#define Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10 Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10_CpApLacState
#define Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3 Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CpApLacState
#define Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4 Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CpApLacState
#define Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6 Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CpApLacState
#define Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0 Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0_CpApLacState
#define Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0 Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_CpApLacState
#define Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0 Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_CpApLacState
#define Rte_Read_PpComInputOutput_ComInput_AngleRequst_s16p4 Rte_Read_PpComInputOutput_ComInput_AngleRequst_s16p4_CpApLacState
#define Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CpApLacState
#define Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0 Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CpApLacState
#define Rte_Read_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10 Rte_Read_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_CpApLacState


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_RCtApLacState_10ms RCtApLacState_10ms   

void RCtApLacState_10ms(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPAPLACSTATE_H */
