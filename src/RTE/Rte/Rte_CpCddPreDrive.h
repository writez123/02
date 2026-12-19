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
 * @file              : Rte_CpCddPreDrive.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:12
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpCddPreDrive
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPCDDPREDRIVE_H
#define RTE_CPCDDPREDRIVE_H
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
#include "Rte_CpCddPreDrive_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

/* Application Errors */
#define RTE_E_DiagnosticMonitor_E_NOT_OK 1U
#define RTE_E_DiagnosticMonitor_E_OK 0U
#define RTE_E_PiIoHwAbServer_IoHwAb_HIGH 1U
#define RTE_E_PiIoHwAbServer_IoHwAb_LOW 2U
#define RTE_E_PiPreDriveService_PREDRIVE_FAIL 2U
#define RTE_E_PiPreDriveService_PREDRIVE_OK 1U
#define RTE_E_PiPreDriveService_PREDRIVE_PENDING 3U
#define RTE_E_PiPreDriveService_PREDRIVE_UNKNOWM 4U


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
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_ALARM_DISABLE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_FREQ_OVERFREQ_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_FREQ_UNDERFREQ_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_UPHASE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_VPHASE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_WPHASE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_NDIAG_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_CHECKSUM_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_MESSAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_TIMEOUT_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_WRITE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VB_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCCOP_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCCOP_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCC_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCPH_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetDriverFaultSt_CtCddPreDrive(void);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtCddPreDrive(uint8 * data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_Event_ID_PREDRIVE_ALARM_DISABLE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_ALARM_DISABLE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_FREQ_OVERFREQ_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_FREQ_OVERFREQ_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_FREQ_UNDERFREQ_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_FREQ_UNDERFREQ_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_UPHASE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_UPHASE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_VPHASE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_VPHASE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_WPHASE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_WPHASE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_HIGH_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_HIGH_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_LOW_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_LOW_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_HIGH_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_HIGH_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_LOW_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_LOW_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_HIGH_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_HIGH_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_LOW_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_LOW_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_HIGH_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_HIGH_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_LOW_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_LOW_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_HIGH_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_HIGH_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_LOW_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_LOW_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_HIGH_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_HIGH_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_LOW_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_LOW_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_NDIAG_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_NDIAG_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_SPI_CHECKSUM_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_SPI_CHECKSUM_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_SPI_MESSAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_SPI_MESSAGE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_SPI_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_SPI_TIMEOUT_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_SPI_WRITE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_SPI_WRITE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_VB_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_VB_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_VCCOP_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_VCCOP_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_VCCOP_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_VCCOP_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_VCC_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_VCC_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_VCPH_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_VCPH_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_UNKNOWN_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_UNKNOWN_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_UNKNOWN_ONE_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_Event_ID_PREDRIVE_UNKNOWN_TWO_FAILURE_SetEventStatus Rte_Call_Event_ID_PREDRIVE_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddPreDrive
#define Rte_Call_PpIoHwAbServer_IoHwAb_GetDriverFaultSt Rte_Call_PpIoHwAbServer_IoHwAb_GetDriverFaultSt_CtCddPreDrive

/* PIM API Mapping */
#define Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0 Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtCddPreDrive


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_PpPreDriveService_PreDrive_CfgInit PpPreDriveService_PreDrive_CfgInit   
#define RTE_RUNNABLE_PpPreDriveService_PreDrive_CheckSelfTest PpPreDriveService_PreDrive_CheckSelfTest   
#define RTE_RUNNABLE_PpPreDriveService_PreDrive_ClearFault PpPreDriveService_PreDrive_ClearFault   
#define RTE_RUNNABLE_PpPreDriveService_PreDrive_InitVal PpPreDriveService_PreDrive_InitVal   
#define RTE_RUNNABLE_RCtCddPreDrive_CheckDiag RCtCddPreDrive_CheckDiag   

Std_ReturnType PpPreDriveService_PreDrive_CfgInit(void);
Std_ReturnType PpPreDriveService_PreDrive_CheckSelfTest(void);
Std_ReturnType PpPreDriveService_PreDrive_ClearFault(void);
void PpPreDriveService_PreDrive_InitVal(void);
void RCtCddPreDrive_CheckDiag(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPCDDPREDRIVE_H */
