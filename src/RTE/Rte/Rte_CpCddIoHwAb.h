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
 * @file              : Rte_CpCddIoHwAb.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:12
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpCddIoHwAb
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPCDDIOHWAB_H
#define RTE_CPCDDIOHWAB_H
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
#include "Rte_CpCddIoHwAb_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10 0U
#define Rte_InitValue_PpIoHwAbOutput_IoHwAb_IgSt_u8p0 0U
#define Rte_InitValue_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3 0
#define Rte_InitValue_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3 0
#define Rte_InitValue_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3 0
#define Rte_InitValue_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3 0
#define Rte_InitValue_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10 0U
#endif
/* Application Errors */
#define RTE_E_EnableCondition_E_NOT_OK 1U
#define RTE_E_EnableCondition_E_OK 0U
#define RTE_E_DiagnosticMonitor_E_NOT_OK 1U
#define RTE_E_DiagnosticMonitor_E_OK 0U
#define RTE_E_PiIoHwAbServer_IoHwAb_HIGH 1U
#define RTE_E_PiIoHwAbServer_IoHwAb_LOW 2U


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
Std_ReturnType Rte_Call_EnableCond_DemCondition_V9_V16_On3000ms_SetEnableCondition_CtCddIoHwAb(Boolean ConditionFulfilled);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUPMS_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUSCU_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS1_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS1_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS2_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS2_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_HIGH_VOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_LOW_VOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_ECU_TEMP_HIGH_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUPMS_TEMP_UNDERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUSCU_TEMP_UNDERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_MainFunction_CtCddIoHwAb(void);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_TORQUE_SENSORVOLT_ABNORMALITY_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_IOHWAB_TORQUE_SENSOR_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtCddIoHwAb(uint16 data);
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_IgSt_u8p0_CtCddIoHwAb(uint8 data);
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_CtCddIoHwAb(sint16 data);
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_CtCddIoHwAb(sint16 data);
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_CtCddIoHwAb(sint16 data);
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_CtCddIoHwAb(sint16 data);
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10_CtCddIoHwAb(uint16 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_EnableCond_DemCondition_V9_V16_On3000ms_SetEnableCondition Rte_Call_EnableCond_DemCondition_V9_V16_On3000ms_SetEnableCondition_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_UNDERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_MCUPMS_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_MCUPMS_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_MCUSCU_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_MCUSCU_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_MOS1_HARDWARE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_MOS1_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_MOS1_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_MOS1_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_MOS2_HARDWARE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_MOS2_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_MOS2_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_MOS2_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_OVERVOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_BATVOLT_HARDWARE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_BATVOLT_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_HIGH_VOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_HIGH_VOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_LOW_VOLTAGE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_LOW_VOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_ECU_TEMP_HIGH_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_ECU_TEMP_HIGH_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_MCUPMS_TEMP_UNDERTEMPERATURE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_MCUPMS_TEMP_UNDERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_MCUSCU_TEMP_UNDERTEMPERATURE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_MCUSCU_TEMP_UNDERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_UNKNOWN_ONE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_UNKNOWN_TWO_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_PpMotCtrlService_MotCtrl_MainFunction Rte_Call_PpMotCtrlService_MotCtrl_MainFunction_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_TORQUE_SENSORVOLT_ABNORMALITY_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_TORQUE_SENSORVOLT_ABNORMALITY_FAILURE_SetEventStatus_CtCddIoHwAb
#define Rte_Call_Event_ID_IOHWAB_TORQUE_SENSOR_HARDWARE_FAILURE_SetEventStatus Rte_Call_Event_ID_IOHWAB_TORQUE_SENSOR_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb

/* PIM API Mapping */
#define Rte_Write_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10 Rte_Write_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtCddIoHwAb
#define Rte_Write_PpIoHwAbOutput_IoHwAb_IgSt_u8p0 Rte_Write_PpIoHwAbOutput_IoHwAb_IgSt_u8p0_CtCddIoHwAb
#define Rte_Write_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3 Rte_Write_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_CtCddIoHwAb
#define Rte_Write_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3 Rte_Write_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_CtCddIoHwAb
#define Rte_Write_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3 Rte_Write_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_CtCddIoHwAb
#define Rte_Write_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3 Rte_Write_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_CtCddIoHwAb
#define Rte_Write_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10 Rte_Write_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10_CtCddIoHwAb


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_DisableDriverOut PpIoHwAbServer_IoHwAb_DisableDriverOut   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_DisableEmergencyStop PpIoHwAbServer_IoHwAb_DisableEmergencyStop   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_DisableMCUnERROR PpIoHwAbServer_IoHwAb_DisableMCUnERROR   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_DisableVctrl PpIoHwAbServer_IoHwAb_DisableVctrl   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_EnableDriverOut PpIoHwAbServer_IoHwAb_EnableDriverOut   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_EnableEmergencyStop PpIoHwAbServer_IoHwAb_EnableEmergencyStop   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_EnableMCUnERROR PpIoHwAbServer_IoHwAb_EnableMCUnERROR   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_EnableVctrl PpIoHwAbServer_IoHwAb_EnableVctrl   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_FlipWdtIn PpIoHwAbServer_IoHwAb_FlipWdtIn   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_GetDriverFaultSt PpIoHwAbServer_IoHwAb_GetDriverFaultSt   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_GetPmicDiagSt PpIoHwAbServer_IoHwAb_GetPmicDiagSt   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_GetPmicFFnSt PpIoHwAbServer_IoHwAb_GetPmicFFnSt   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_GetPoeSt PpIoHwAbServer_IoHwAb_GetPoeSt   
#define RTE_RUNNABLE_PpIoHwAbServer_IoHwAb_WriteWdtInLow PpIoHwAbServer_IoHwAb_WriteWdtInLow   
#define RTE_RUNNABLE_RCtCddIoHwAb_10ms RCtCddIoHwAb_10ms   
#define RTE_RUNNABLE_RCtCddIoHwAb_2ms RCtCddIoHwAb_2ms   

void PpIoHwAbServer_IoHwAb_DisableDriverOut(void);
void PpIoHwAbServer_IoHwAb_DisableEmergencyStop(void);
void PpIoHwAbServer_IoHwAb_DisableMCUnERROR(void);
void PpIoHwAbServer_IoHwAb_DisableVctrl(void);
void PpIoHwAbServer_IoHwAb_EnableDriverOut(void);
void PpIoHwAbServer_IoHwAb_EnableEmergencyStop(void);
void PpIoHwAbServer_IoHwAb_EnableMCUnERROR(void);
void PpIoHwAbServer_IoHwAb_EnableVctrl(void);
void PpIoHwAbServer_IoHwAb_FlipWdtIn(void);
Std_ReturnType PpIoHwAbServer_IoHwAb_GetDriverFaultSt(void);
Std_ReturnType PpIoHwAbServer_IoHwAb_GetPmicDiagSt(void);
Std_ReturnType PpIoHwAbServer_IoHwAb_GetPmicFFnSt(void);
Std_ReturnType PpIoHwAbServer_IoHwAb_GetPoeSt(void);
void PpIoHwAbServer_IoHwAb_WriteWdtInLow(void);
void RCtCddIoHwAb_10ms(void);
void RCtCddIoHwAb_2ms(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPCDDIOHWAB_H */
