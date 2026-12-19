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
 * @file              : Rte_Dem.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:13
 * @customer          : iSoft
 * @description       : Application Header File for SWC-Dem
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_DEM_H
#define RTE_DEM_H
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
#include "Rte_Dem_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

/* Application Errors */
#define RTE_E_CS_DataServices_DemDataElementClass_0110_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_0110_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_0122_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_0122_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_012A_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_012A_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_012B_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_012B_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_012C_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_012C_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_012E_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_012E_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_012F_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_012F_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_0B00_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_0B00_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_0B01_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_0B01_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_0B02_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_0B02_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_0B03_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_0B03_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_0B04_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_0B04_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_0B05_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_0B05_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_0B06_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_0B06_E_OK 0U
#define RTE_E_CS_DataServices_DemDataElementClass_0B07_E_NOT_OK 1U
#define RTE_E_CS_DataServices_DemDataElementClass_0B07_E_OK 0U
#define RTE_E_AgingCycle_E_NOT_OK 1U
#define RTE_E_AgingCycle_E_OK 0U
#define RTE_E_CddIf_DEM_CLEAR_BUSY 5U
#define RTE_E_CddIf_DEM_CLEAR_FAILED 3U
#define RTE_E_CddIf_DEM_CLEAR_MEMORY_ERROR 6U
#define RTE_E_CddIf_DEM_CLEAR_PENDING 4U
#define RTE_E_CddIf_DEM_CLEAR_WRONG_DTC 1U
#define RTE_E_CddIf_DEM_CLEAR_WRONG_DTCORIGIN 2U
#define RTE_E_CddIf_E_OK 0U
#define RTE_E_DTCSuppression_E_NOT_OK 1U
#define RTE_E_DTCSuppression_E_OK 0U
#define RTE_E_DcmIf_DEM_CLEAR_BUSY 5U
#define RTE_E_DcmIf_DEM_CLEAR_FAILED 3U
#define RTE_E_DcmIf_DEM_CLEAR_MEMORY_ERROR 6U
#define RTE_E_DcmIf_DEM_CLEAR_PENDING 4U
#define RTE_E_DcmIf_DEM_CLEAR_WRONG_DTC 1U
#define RTE_E_DcmIf_DEM_CLEAR_WRONG_DTCORIGIN 2U
#define RTE_E_DcmIf_DEM_CONTROL_DTC_SETTING_N_OK 1U
#define RTE_E_DcmIf_DEM_CONTROL_DTC_WRONG_DTCGROUP 2U
#define RTE_E_DcmIf_E_OK 0U
#define RTE_E_EnableCondition_E_NOT_OK 1U
#define RTE_E_EnableCondition_E_OK 0U
#define RTE_E_EventAvailable_E_NOT_OK 1U
#define RTE_E_EventAvailable_E_OK 0U
#define RTE_E_DiagnosticInfo_DEM_E_NODATAAVAILABLE 48U
#define RTE_E_DiagnosticInfo_DEM_E_NO_DTC_AVAILABLE 2U
#define RTE_E_DiagnosticInfo_DEM_E_NO_FDC_AVAILABLE 3U
#define RTE_E_DiagnosticInfo_DEM_E_WRONG_BUFFERSIZE 21U
#define RTE_E_DiagnosticInfo_DEM_E_WRONG_DIDNUMBER 50U
#define RTE_E_DiagnosticInfo_DEM_E_WRONG_RECORDNUMBER 49U
#define RTE_E_DiagnosticInfo_E_NOT_OK 1U
#define RTE_E_DiagnosticInfo_E_OK 0U
#define RTE_E_EventStatus_E_NOT_OK 1U
#define RTE_E_EventStatus_E_OK 0U
#define RTE_E_DiagnosticMonitor_E_NOT_OK 1U
#define RTE_E_DiagnosticMonitor_E_OK 0U
#define RTE_E_OperationCycle_E_NOT_OK 1U
#define RTE_E_OperationCycle_E_OK 0U
#define RTE_E_EvMemOverflowIndication_E_NOT_OK 1U
#define RTE_E_EvMemOverflowIndication_E_OK 0U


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
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0110_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0110 Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0122_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0122 Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_012A_ReadData_Dem(Dem_DataPrimitiveType_DemDataElementClass_012A* Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_012B_ReadData_Dem(Dem_DataPrimitiveType_DemDataElementClass_012B* Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_012C_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_012C Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_012E_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_012E Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_012F_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_012F Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B00_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B00 Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B01_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B01 Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B02_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B02 Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B03_ReadData_Dem(Dem_DataPrimitiveType_DemDataElementClass_0B03* Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B04_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B04 Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B05_ReadData_Dem(Dem_DataPrimitiveType_DemDataElementClass_0B05* Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B06_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B06 Data);
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B07_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B07 Data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_CS_DataServices_DemDataElementClass_0110_ReadData Rte_Call_CS_DataServices_DemDataElementClass_0110_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_0122_ReadData Rte_Call_CS_DataServices_DemDataElementClass_0122_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_012A_ReadData Rte_Call_CS_DataServices_DemDataElementClass_012A_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_012B_ReadData Rte_Call_CS_DataServices_DemDataElementClass_012B_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_012C_ReadData Rte_Call_CS_DataServices_DemDataElementClass_012C_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_012E_ReadData Rte_Call_CS_DataServices_DemDataElementClass_012E_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_012F_ReadData Rte_Call_CS_DataServices_DemDataElementClass_012F_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_0B00_ReadData Rte_Call_CS_DataServices_DemDataElementClass_0B00_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_0B01_ReadData Rte_Call_CS_DataServices_DemDataElementClass_0B01_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_0B02_ReadData Rte_Call_CS_DataServices_DemDataElementClass_0B02_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_0B03_ReadData Rte_Call_CS_DataServices_DemDataElementClass_0B03_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_0B04_ReadData Rte_Call_CS_DataServices_DemDataElementClass_0B04_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_0B05_ReadData Rte_Call_CS_DataServices_DemDataElementClass_0B05_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_0B06_ReadData Rte_Call_CS_DataServices_DemDataElementClass_0B06_ReadData_Dem
#define Rte_Call_CS_DataServices_DemDataElementClass_0B07_ReadData Rte_Call_CS_DataServices_DemDataElementClass_0B07_ReadData_Dem


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_ClearDTC Dem_ClearDTC   
#define RTE_RUNNABLE_DcmClearDTC Dem_DcmClearDTC   
#define RTE_RUNNABLE_DcmEnableDTCSetting Dem_DcmEnableDTCSetting   
#define RTE_RUNNABLE_Dem_MainFunction Dem_MainFunction   
#define RTE_RUNNABLE_GetDTCOfEvent Dem_GetDTCOfEvent   
#define RTE_RUNNABLE_GetDebouncingOfEvent Dem_GetDebouncingOfEvent   
#define RTE_RUNNABLE_GetEventExtendedDataRecordEx Dem_GetEventExtendedDataRecordEx   
#define RTE_RUNNABLE_GetEventFailed Dem_GetEventFailed   
#define RTE_RUNNABLE_GetEventFreezeFrameDataEx Dem_GetEventFreezeFrameDataEx   
#define RTE_RUNNABLE_GetEventMemoryOverflow Dem_GetEventMemoryOverflow   
#define RTE_RUNNABLE_GetEventStatus Dem_GetEventStatus   
#define RTE_RUNNABLE_GetEventTested Dem_GetEventTested   
#define RTE_RUNNABLE_GetFaultDetectionCounter Dem_GetFaultDetectionCounter   
#define RTE_RUNNABLE_GetNumberOfEventMemoryEntries Dem_GetNumberOfEventMemoryEntries   
#define RTE_RUNNABLE_GetOperationCycleState Dem_GetOperationCycleState   
#define RTE_RUNNABLE_ResetEventDebounceStatus Dem_ResetEventDebounceStatus   
#define RTE_RUNNABLE_ResetEventStatus Dem_ResetEventStatus   
#define RTE_RUNNABLE_SetAgingCycleState Dem_SetAgingCycleState   
#define RTE_RUNNABLE_SetDTCSuppression Dem_SetDTCSuppression   
#define RTE_RUNNABLE_SetEnableCondition Dem_SetEnableCondition   
#define RTE_RUNNABLE_SetEventAvailable Dem_SetEventAvailable   
#define RTE_RUNNABLE_SetEventStatus Dem_SetEventStatus   
#define RTE_RUNNABLE_SetOperationCycleState Dem_SetOperationCycleState   
#define RTE_RUNNABLE_SetWIRStatus Dem_SetWIRStatus   

Std_ReturnType Dem_ClearDTC(UInt32, Dem_DTCFormatType, Dem_DTCOriginType);
Std_ReturnType Dem_DcmClearDTC(UInt32, Dem_DTCFormatType, Dem_DTCOriginType);
Std_ReturnType Dem_DcmEnableDTCSetting(UInt32, Dem_DTCKindType);
void Dem_MainFunction(void);
Std_ReturnType Dem_GetDTCOfEvent(Dem_EventIdType, Dem_DTCFormatType, UInt32*);
Std_ReturnType Dem_GetDebouncingOfEvent(Dem_EventIdType, Dem_DebouncingStateType*);
Std_ReturnType Dem_GetEventExtendedDataRecordEx(Dem_EventIdType, UInt8, Dem_MaxDataValueType, UInt16*);
Std_ReturnType Dem_GetEventFailed(Dem_EventIdType, Boolean*);
Std_ReturnType Dem_GetEventFreezeFrameDataEx(Dem_EventIdType, UInt8, UInt16, Dem_MaxDataValueType, UInt16*);
Std_ReturnType Dem_GetEventMemoryOverflow(Dem_DTCOriginType, Boolean*);
Std_ReturnType Dem_GetEventStatus(Dem_EventIdType, Dem_UdsStatusByteType*);
Std_ReturnType Dem_GetEventTested(Dem_EventIdType, Boolean*);
Std_ReturnType Dem_GetFaultDetectionCounter(Dem_EventIdType, SInt8*);
Std_ReturnType Dem_GetNumberOfEventMemoryEntries(Dem_DTCOriginType, UInt8*);
Std_ReturnType Dem_GetOperationCycleState(UInt8, Dem_OperationCycleStateType*);
Std_ReturnType Dem_ResetEventDebounceStatus(Dem_EventIdType, Dem_DebounceResetStatusType);
Std_ReturnType Dem_ResetEventStatus(Dem_EventIdType);
Std_ReturnType Dem_SetAgingCycleState(UInt8);
Std_ReturnType Dem_SetDTCSuppression(UInt32, Dem_DTCFormatType, Boolean);
Std_ReturnType Dem_SetEnableCondition(UInt8, Boolean);
Std_ReturnType Dem_SetEventAvailable(Dem_EventIdType, Boolean);
Std_ReturnType Dem_SetEventStatus(Dem_EventIdType, Dem_EventStatusType);
Std_ReturnType Dem_SetOperationCycleState(UInt8, Dem_OperationCycleStateType);
Std_ReturnType Dem_SetWIRStatus(Dem_EventIdType, Boolean);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_DEM_H */
