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
 * @file              : Rte_CpApLtcState.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:11
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpApLtcState
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPAPLTCSTATE_H
#define RTE_CPAPLTCSTATE_H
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
#include "Rte_CpApLtcState_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpLtcStateOutput_LtcState_FunctionActive_flag 0
#define Rte_InitValue_PpLtcStateOutput_LtcState_FunctionRampedIn_flag 0
#define Rte_InitValue_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0 0U
#define Rte_InitValue_PpLtcStateOutput_LtcState_LtcState_u8p0 0U
#define Rte_InitValue_PpLtcStateOutput_LtcState_TargetSteeringTorque_s16p10 0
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
const IdtLtcStateCon * Rte_CData_CpApLtcState_CptLtcStateCon(void);
const uint16 * Rte_CData_CpApLtcState_CptLtcState_MaxRequstSteeringTorqueGradTable_u16p10(void);
const uint16 * Rte_CData_CpApLtcState_CptLtcState_MaxRequstSteeringTorqueTable_u16p10(void);
const uint16 * Rte_CData_CpApLtcState_CptLtcState_VehicleSpeedAxis_u16p6(void);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10_CpApLtcState(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CpApLtcState(uint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_SteeringTorqueRequst_s16p10_CpApLtcState(sint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_CpApLtcState(uint8 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CpApLtcState(boolean * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CpApLtcState(uint8 * data);
Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_CpApLtcState(uint16 * data);
Std_ReturnType Rte_Write_PpLtcStateOutput_LtcState_FunctionActive_flag_CpApLtcState(boolean data);
Std_ReturnType Rte_Write_PpLtcStateOutput_LtcState_FunctionRampedIn_flag_CpApLtcState(boolean data);
Std_ReturnType Rte_Write_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_CpApLtcState(uint16 data);
Std_ReturnType Rte_Write_PpLtcStateOutput_LtcState_LtcState_u8p0_CpApLtcState(uint8 data);
Std_ReturnType Rte_Write_PpLtcStateOutput_LtcState_TargetSteeringTorque_s16p10_CpApLtcState(sint16 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE


/* Calibration API Mapping */
#define Rte_CData_CptLtcStateCon Rte_CData_CpApLtcState_CptLtcStateCon
#define Rte_CData_CptLtcState_MaxRequstSteeringTorqueGradTable_u16p10 Rte_CData_CpApLtcState_CptLtcState_MaxRequstSteeringTorqueGradTable_u16p10
#define Rte_CData_CptLtcState_MaxRequstSteeringTorqueTable_u16p10 Rte_CData_CpApLtcState_CptLtcState_MaxRequstSteeringTorqueTable_u16p10
#define Rte_CData_CptLtcState_VehicleSpeedAxis_u16p6 Rte_CData_CpApLtcState_CptLtcState_VehicleSpeedAxis_u16p6

/* PIM API Mapping */
#define Rte_Write_PpLtcStateOutput_LtcState_FunctionActive_flag Rte_Write_PpLtcStateOutput_LtcState_FunctionActive_flag_CpApLtcState
#define Rte_Write_PpLtcStateOutput_LtcState_FunctionRampedIn_flag Rte_Write_PpLtcStateOutput_LtcState_FunctionRampedIn_flag_CpApLtcState
#define Rte_Write_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0 Rte_Write_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_CpApLtcState
#define Rte_Write_PpLtcStateOutput_LtcState_LtcState_u8p0 Rte_Write_PpLtcStateOutput_LtcState_LtcState_u8p0_CpApLtcState
#define Rte_Write_PpLtcStateOutput_LtcState_TargetSteeringTorque_s16p10 Rte_Write_PpLtcStateOutput_LtcState_TargetSteeringTorque_s16p10_CpApLtcState
#define Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10 Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10_CpApLtcState
#define Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6 Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CpApLtcState
#define Rte_Read_PpComInputOutput_ComInput_SteeringTorqueRequst_s16p10 Rte_Read_PpComInputOutput_ComInput_SteeringTorqueRequst_s16p10_CpApLtcState
#define Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0 Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_CpApLtcState
#define Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CpApLtcState
#define Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0 Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CpApLtcState
#define Rte_Read_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10 Rte_Read_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_CpApLtcState


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_RCtApLtcState_10ms RCtApLtcState_10ms   

void RCtApLtcState_10ms(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPAPLTCSTATE_H */
