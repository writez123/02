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
 * @file              : Rte_CpCddMotPos.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:12
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpCddMotPos
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPCDDMOTPOS_H
#define RTE_CPCDDMOTPOS_H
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
#include "Rte_CpCddMotPos_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

/* Application Errors */
#define RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK 2U
#define RTE_E_PiNvmInterfaceServer_NVM_IS_OK 1U
#define RTE_E_PiNvmInterfaceServer_NVM_IS_PENDING 3U
#define RTE_E_DiagnosticMonitor_E_NOT_OK 1U
#define RTE_E_DiagnosticMonitor_E_OK 0U
#define RTE_E_PiMotPosService_MotPos_Failure 2U
#define RTE_E_PiMotPosService_MotPos_Ok 1U
#define RTE_E_PiMotPosService_MotPos_Pending 3U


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
Std_ReturnType Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteMotorPosition_CtCddMotPos(const IdtMotorPosCalData* MotorPosCalData);
Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_ALL_FAILURE_SetEventStatus_CtCddMotPos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_ALL_TIMEOUT_FAILURE_SetEventStatus_CtCddMotPos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_A_FAILURE_SetEventStatus_CtCddMotPos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_A_TIMEOUT_FAILURE_SetEventStatus_CtCddMotPos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_B_FAILURE_SetEventStatus_CtCddMotPos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_B_TIMEOUT_FAILURE_SetEventStatus_CtCddMotPos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_NOT_OK_FAILURE_SetEventStatus_CtCddMotPos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_TIMEOUT_FAILURE_SetEventStatus_CtCddMotPos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTPOS_TIMEOUT_SYNC_FAILURE_SetEventStatus_CtCddMotPos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTPOS_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddMotPos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_MOTPOS_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddMotPos(Dem_EventStatusType EventStatus);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteMotorPosition Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteMotorPosition_CtCddMotPos
#define Rte_Call_Event_ID_MOTPOS_CHANNEL_ALL_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTPOS_CHANNEL_ALL_FAILURE_SetEventStatus_CtCddMotPos
#define Rte_Call_Event_ID_MOTPOS_CHANNEL_ALL_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTPOS_CHANNEL_ALL_TIMEOUT_FAILURE_SetEventStatus_CtCddMotPos
#define Rte_Call_Event_ID_MOTPOS_CHANNEL_A_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTPOS_CHANNEL_A_FAILURE_SetEventStatus_CtCddMotPos
#define Rte_Call_Event_ID_MOTPOS_CHANNEL_A_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTPOS_CHANNEL_A_TIMEOUT_FAILURE_SetEventStatus_CtCddMotPos
#define Rte_Call_Event_ID_MOTPOS_CHANNEL_B_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTPOS_CHANNEL_B_FAILURE_SetEventStatus_CtCddMotPos
#define Rte_Call_Event_ID_MOTPOS_CHANNEL_B_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTPOS_CHANNEL_B_TIMEOUT_FAILURE_SetEventStatus_CtCddMotPos
#define Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_NOT_OK_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_NOT_OK_FAILURE_SetEventStatus_CtCddMotPos
#define Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_TIMEOUT_FAILURE_SetEventStatus_CtCddMotPos
#define Rte_Call_Event_ID_MOTPOS_TIMEOUT_SYNC_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTPOS_TIMEOUT_SYNC_FAILURE_SetEventStatus_CtCddMotPos
#define Rte_Call_Event_ID_MOTPOS_UNKNOWN_ONE_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTPOS_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddMotPos
#define Rte_Call_Event_ID_MOTPOS_UNKNOWN_TWO_FAILURE_SetEventStatus Rte_Call_Event_ID_MOTPOS_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddMotPos


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_PpMotPosService_MotPos_CalibrationDataReadFromE2Prom PpMotPosService_MotPos_CalibrationDataReadFromE2Prom   
#define RTE_RUNNABLE_PpMotPosService_MotPos_CalibrationPositionOffset PpMotPosService_MotPos_CalibrationPositionOffset   
#define RTE_RUNNABLE_PpMotPosService_MotPos_CalibrationPositionSensor PpMotPosService_MotPos_CalibrationPositionSensor   
#define RTE_RUNNABLE_PpMotPosService_MotPos_GetFilteredSpeedRpm PpMotPosService_MotPos_GetFilteredSpeedRpm   
#define RTE_RUNNABLE_PpMotPosService_MotPos_GetPosition PpMotPosService_MotPos_GetPosition   
#define RTE_RUNNABLE_PpMotPosService_MotPos_SamplePosition PpMotPosService_MotPos_SamplePosition   
#define RTE_RUNNABLE_RCtCddMotPos_CheckDiag RCtCddMotPos_CheckDiag   
#define RTE_RUNNABLE_RCtCddMotPos_Init RCtCddMotPos_Init   

void PpMotPosService_MotPos_CalibrationDataReadFromE2Prom(IdtMotorPosCalData*);
Std_ReturnType PpMotPosService_MotPos_CalibrationPositionOffset(void);
Std_ReturnType PpMotPosService_MotPos_CalibrationPositionSensor(void);
void PpMotPosService_MotPos_GetFilteredSpeedRpm(sint16*);
void PpMotPosService_MotPos_GetPosition(float32*);
void PpMotPosService_MotPos_SamplePosition(float32*);
void RCtCddMotPos_CheckDiag(void);
void RCtCddMotPos_Init(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPCDDMOTPOS_H */
