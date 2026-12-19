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
 * @file              : Rte_CpSaTos.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:13
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpSaTos
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPSATOS_H
#define RTE_CPSATOS_H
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
#include "Rte_CpSaTos_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpTosOutput_Tos_HandTorqueAngle_s16p4 0
#define Rte_InitValue_PpTosOutput_Tos_HandTorque_s16p10 0
#endif
/* Application Errors */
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
Std_ReturnType Rte_Call_Event_ID_TOS_SENSOR_VOLTAGE_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1CRCI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1FDI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1FRI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1NNI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1NVI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1WDI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1WSI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2CRCI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2FDI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2FRI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2NNI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2NVI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2WDI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2WSI_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SIGNALS_SYSTEM_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SIGNALVALUE_T1XB_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SIGNALVALUE_T2XB_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_SYNCHRONICITY_T1XBT2XB_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_TIMEOUT_T1XB_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_TIMEOUT_T2XB_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TOS_UNKNOWN_FAILURE_SetEventStatus_CtSaTos(Dem_EventStatusType EventStatus);
const IdtTos_Con * Rte_CData_CtSaTos_CptTos_Con(void);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_HandTorque_s16p10_CtSaTos(sint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10_CtSaTos(uint16 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtSaTos(uint8 * data);
Std_ReturnType Rte_Write_PpTosOutput_Tos_HandTorqueAngle_s16p4_CtSaTos(sint16 data);
Std_ReturnType Rte_Write_PpTosOutput_Tos_HandTorque_InterCom_s16p10_CtSaTos(sint16 data);
Std_ReturnType Rte_Write_PpTosOutput_Tos_HandTorque_s16p10_CtSaTos(sint16 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_Event_ID_TOS_SENSOR_VOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENSOR_VOLTAGE_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T1CRCI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T1CRCI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T1FDI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T1FDI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T1FRI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T1FRI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T1NNI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T1NNI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T1NVI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T1NVI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T1WDI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T1WDI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T1WSI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T1WSI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T2CRCI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T2CRCI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T2FDI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T2FDI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T2FRI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T2FRI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T2NNI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T2NNI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T2NVI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T2NVI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T2WDI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T2WDI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SENT_T2WSI_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SENT_T2WSI_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SIGNALS_SYSTEM_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SIGNALS_SYSTEM_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SIGNALVALUE_T1XB_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SIGNALVALUE_T1XB_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SIGNALVALUE_T2XB_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SIGNALVALUE_T2XB_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_SYNCHRONICITY_T1XBT2XB_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_SYNCHRONICITY_T1XBT2XB_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_TIMEOUT_T1XB_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_TIMEOUT_T1XB_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_TIMEOUT_T2XB_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_TIMEOUT_T2XB_FAILURE_SetEventStatus_CtSaTos
#define Rte_Call_Event_ID_TOS_UNKNOWN_FAILURE_SetEventStatus Rte_Call_Event_ID_TOS_UNKNOWN_FAILURE_SetEventStatus_CtSaTos

/* Calibration API Mapping */
#define Rte_CData_CptTos_Con Rte_CData_CtSaTos_CptTos_Con

/* PIM API Mapping */
#define Rte_Write_PpTosOutput_Tos_HandTorqueAngle_s16p4 Rte_Write_PpTosOutput_Tos_HandTorqueAngle_s16p4_CtSaTos
#define Rte_Write_PpTosOutput_Tos_HandTorque_InterCom_s16p10 Rte_Write_PpTosOutput_Tos_HandTorque_InterCom_s16p10_CtSaTos
#define Rte_Write_PpTosOutput_Tos_HandTorque_s16p10 Rte_Write_PpTosOutput_Tos_HandTorque_s16p10_CtSaTos
#define Rte_Read_PpComInputOutput_ComInput_HandTorque_s16p10 Rte_Read_PpComInputOutput_ComInput_HandTorque_s16p10_CtSaTos
#define Rte_Read_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10 Rte_Read_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10_CtSaTos
#define Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0 Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtSaTos


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_RCtSaTos_1ms RCtSaTos_1ms   
#define RTE_RUNNABLE_RCtSaTos_CheckDiag RCtSaTos_CheckDiag   
#define RTE_RUNNABLE_RCtSaTos_Init RCtSaTos_Init   

void RCtSaTos_1ms(void);
void RCtSaTos_CheckDiag(void);
void RCtSaTos_Init(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPSATOS_H */
