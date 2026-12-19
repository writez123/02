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
 * @file              : Rte_CpCddPmic.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:12
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpCddPmic
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPCDDPMIC_H
#define RTE_CPCDDPMIC_H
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
#include "Rte_CpCddPmic_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

/* Application Errors */
#define RTE_E_PiIoHwAbServer_IoHwAb_HIGH 1U
#define RTE_E_PiIoHwAbServer_IoHwAb_LOW 2U
#define RTE_E_DiagnosticMonitor_E_NOT_OK 1U
#define RTE_E_DiagnosticMonitor_E_OK 0U
#define RTE_E_PiPmicService_PMIC_FAIL 2U
#define RTE_E_PiPmicService_PMIC_OK 1U
#define RTE_E_PiPmicService_PMIC_PENDING 3U
#define RTE_E_PiPmicService_PMIC_UNKNOWN 4U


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
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_FlipWdtIn_CtCddPMIC(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_WriteWdtInLow_CtCddPMIC(void);
Std_ReturnType Rte_Call_Event_ID_PMIC_3V3_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_3V3_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_CHIP_LOCKOUT_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_CHIP_SELFTEST_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_NPOR_PIN_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_POE_PIN_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_PORT_OUTPUT_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_CHECKSUM_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_MESSAG_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_TIMEOUT_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5A_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5A_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5B_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5B_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5P_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5P_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VCC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VCC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VCP_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VCP_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VDD_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VDD_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VREG_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VREG_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_WATCHDOG_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_WDIN_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_WDIN_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicDiagSt_CtCddPMIC(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicFFnSt_CtCddPMIC(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt_CtCddPMIC(void);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtCddPMIC(uint8 * data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_PpIoHwAbServer_IoHwAb_FlipWdtIn Rte_Call_PpIoHwAbServer_IoHwAb_FlipWdtIn_CtCddPMIC
#define Rte_Call_PpIoHwAbServer_IoHwAb_WriteWdtInLow Rte_Call_PpIoHwAbServer_IoHwAb_WriteWdtInLow_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_3V3_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_3V3_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_3V3_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_3V3_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_CHIP_LOCKOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_CHIP_LOCKOUT_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_CHIP_SELFTEST_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_CHIP_SELFTEST_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_NPOR_PIN_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_NPOR_PIN_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_POE_PIN_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_POE_PIN_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_PORT_OUTPUT_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_PORT_OUTPUT_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_SPI_CHECKSUM_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_SPI_CHECKSUM_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_SPI_MESSAG_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_SPI_MESSAG_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_SPI_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_SPI_TIMEOUT_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_UNKNOWN_ONE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_UNKNOWN_TWO_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_V5A_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_V5A_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_V5A_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_V5A_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_V5B_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_V5B_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_V5B_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_V5B_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_V5P_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_V5P_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_V5P_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_V5P_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_VCC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_VCC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_VCC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_VCC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_VCP_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_VCP_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_VCP_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_VCP_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_VDD_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_VDD_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_VDD_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_VDD_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_VREG_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_VREG_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_VREG_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_VREG_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_WATCHDOG_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_WATCHDOG_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_WDIN_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_WDIN_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_Event_ID_PMIC_WDIN_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_PMIC_WDIN_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC
#define Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicDiagSt Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicDiagSt_CtCddPMIC
#define Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicFFnSt Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicFFnSt_CtCddPMIC
#define Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt_CtCddPMIC

/* PIM API Mapping */
#define Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0 Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtCddPMIC


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_PpPmicService_Pmic_CfgInit PpPmicService_Pmic_CfgInit   
#define RTE_RUNNABLE_PpPmicService_Pmic_CheckSelfTest PpPmicService_Pmic_CheckSelfTest   
#define RTE_RUNNABLE_PpPmicService_Pmic_ClearFault PpPmicService_Pmic_ClearFault   
#define RTE_RUNNABLE_PpPmicService_Pmic_InitVal PpPmicService_Pmic_InitVal   
#define RTE_RUNNABLE_PpPmicService_Pmic_SetFlashMode PpPmicService_Pmic_SetFlashMode   
#define RTE_RUNNABLE_PpPmicService_Pmic_SetNormalMode PpPmicService_Pmic_SetNormalMode   
#define RTE_RUNNABLE_RCtCddPmic_CheckDiag RCtCddPmic_CheckDiag   

Std_ReturnType PpPmicService_Pmic_CfgInit(void);
Std_ReturnType PpPmicService_Pmic_CheckSelfTest(void);
Std_ReturnType PpPmicService_Pmic_ClearFault(void);
void PpPmicService_Pmic_InitVal(void);
void PpPmicService_Pmic_SetFlashMode(void);
Std_ReturnType PpPmicService_Pmic_SetNormalMode(void);
void RCtCddPmic_CheckDiag(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPCDDPMIC_H */
