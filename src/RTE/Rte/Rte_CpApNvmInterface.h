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
 * @file              : Rte_CpApNvmInterface.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:11
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpApNvmInterface
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPAPNVMINTERFACE_H
#define RTE_CPAPNVMINTERFACE_H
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
#include "Rte_CpApNvmInterface_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04 32767
#define Rte_InitValue_PpNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10 0
#define Rte_InitValue_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData {0U,0U,0U,0U,0.0F,0.0F,0.0F,0.0F,0.0F,0U}
#define Rte_InitValue_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4 32767
#define Rte_InitValue_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0 0U
#define Rte_InitValue_PpNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10 0
#define Rte_InitValue_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4 32767
#define Rte_InitValue_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0 0U
#define Rte_InitValue_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0 0U
#endif
/* Application Errors */
#define RTE_E_NvMService_E_NOT_OK 1U
#define RTE_E_NvMService_E_OK 0U
#define RTE_E_DiagnosticMonitor_E_NOT_OK 1U
#define RTE_E_DiagnosticMonitor_E_OK 0U
#define RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK 2U
#define RTE_E_PiNvmInterfaceServer_NVM_IS_OK 1U
#define RTE_E_PiNvmInterfaceServer_NVM_IS_PENDING 3U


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
Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_GetErrorStatus_CtApNvmInterface(NvM_RequestResultType* RequestResultPtr);
Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_ReadPRAMBlock_CtApNvmInterface(void);
Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_WritePRAMBlock_CtApNvmInterface(void);
Std_ReturnType Rte_Call_Event_ID_NVM_REQ_PENDING_MOTPOS_WRITE_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_GetErrorStatus_CtApNvmInterface(NvM_RequestResultType* RequestResultPtr);
Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_RestorePRAMBlockDefaults_CtApNvmInterface(void);
Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_WritePRAMBlock_CtApNvmInterface(void);
Std_ReturnType Rte_Call_Event_ID_NVM_REQ_PENDING_ANGLEOFFSET_WRITE_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_GetErrorStatus_CtApNvmInterface(NvM_RequestResultType* RequestResultPtr);
Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_RestorePRAMBlockDefaults_CtApNvmInterface(void);
Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_WritePRAMBlock_CtApNvmInterface(void);
Std_ReturnType Rte_Call_Event_ID_NVM_READALL_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Read_PpDMSOutput_DMS_FunctionState_u8p0_CtApNvmInterface(uint8 * data);
Std_ReturnType Rte_Read_PpDMSOutput_DMS_StyleSelect_u8p0_CtApNvmInterface(uint8 * data);
Std_ReturnType Rte_Read_PpFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10_CtApNvmInterface(sint16 * data);
Std_ReturnType Rte_Read_PpPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10_CtApNvmInterface(sint16 * data);
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_CtApNvmInterface(sint16 * data);
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_CtApNvmInterface(uint8 * data);
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_CtApNvmInterface(sint16 * data);
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_CtApNvmInterface(uint8 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApNvmInterface(uint8 * data);
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_CtApNvmInterface(sint16 data);
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10_CtApNvmInterface(sint16 data);
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData_CtApNvmInterface(const IdtMotorPosCalData * data);
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_CtApNvmInterface(sint16 data);
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_CtApNvmInterface(uint8 data);
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10_CtApNvmInterface(sint16 data);
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_CtApNvmInterface(sint16 data);
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_CtApNvmInterface(uint8 data);
Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_CtApNvmInterface(uint8 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_PS_NvMBlock_DID_0xF190_VIN_GetErrorStatus Rte_Call_PS_NvMBlock_DID_0xF190_VIN_GetErrorStatus_CtApNvmInterface
#define Rte_Call_PS_NvMBlock_DID_0xF190_VIN_ReadPRAMBlock Rte_Call_PS_NvMBlock_DID_0xF190_VIN_ReadPRAMBlock_CtApNvmInterface
#define Rte_Call_PS_NvMBlock_DID_0xF190_VIN_WritePRAMBlock Rte_Call_PS_NvMBlock_DID_0xF190_VIN_WritePRAMBlock_CtApNvmInterface
#define Rte_Call_Event_ID_NVM_REQ_PENDING_MOTPOS_WRITE_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_NVM_REQ_PENDING_MOTPOS_WRITE_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface
#define Rte_Call_PS_NvMBlock_CtCddMotPos_GetErrorStatus Rte_Call_PS_NvMBlock_CtCddMotPos_GetErrorStatus_CtApNvmInterface
#define Rte_Call_PS_NvMBlock_CtCddMotPos_RestorePRAMBlockDefaults Rte_Call_PS_NvMBlock_CtCddMotPos_RestorePRAMBlockDefaults_CtApNvmInterface
#define Rte_Call_PS_NvMBlock_CtCddMotPos_WritePRAMBlock Rte_Call_PS_NvMBlock_CtCddMotPos_WritePRAMBlock_CtApNvmInterface
#define Rte_Call_Event_ID_NVM_REQ_PENDING_ANGLEOFFSET_WRITE_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_NVM_REQ_PENDING_ANGLEOFFSET_WRITE_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface
#define Rte_Call_PS_NvMBlock_AngleOffset_GetErrorStatus Rte_Call_PS_NvMBlock_AngleOffset_GetErrorStatus_CtApNvmInterface
#define Rte_Call_PS_NvMBlock_AngleOffset_RestorePRAMBlockDefaults Rte_Call_PS_NvMBlock_AngleOffset_RestorePRAMBlockDefaults_CtApNvmInterface
#define Rte_Call_PS_NvMBlock_AngleOffset_WritePRAMBlock Rte_Call_PS_NvMBlock_AngleOffset_WritePRAMBlock_CtApNvmInterface
#define Rte_Call_Event_ID_NVM_READALL_TIMEOUT_FAILURE_SetEventStatus Rte_Call_Event_ID_NVM_READALL_TIMEOUT_FAILURE_SetEventStatus_CtApNvmInterface

/* PIM API Mapping */
#define Rte_Write_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04 Rte_Write_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_CtApNvmInterface
#define Rte_Write_PpNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10 Rte_Write_PpNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10_CtApNvmInterface
#define Rte_Write_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData Rte_Write_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData_CtApNvmInterface
#define Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4 Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4_CtApNvmInterface
#define Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0 Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0_CtApNvmInterface
#define Rte_Write_PpNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10 Rte_Write_PpNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10_CtApNvmInterface
#define Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4 Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4_CtApNvmInterface
#define Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0 Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0_CtApNvmInterface
#define Rte_Write_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0 Rte_Write_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_CtApNvmInterface
#define Rte_Read_PpDMSOutput_DMS_FunctionState_u8p0 Rte_Read_PpDMSOutput_DMS_FunctionState_u8p0_CtApNvmInterface
#define Rte_Read_PpDMSOutput_DMS_StyleSelect_u8p0 Rte_Read_PpDMSOutput_DMS_StyleSelect_u8p0_CtApNvmInterface
#define Rte_Read_PpFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10 Rte_Read_PpFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10_CtApNvmInterface
#define Rte_Read_PpPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10 Rte_Read_PpPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10_CtApNvmInterface
#define Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4 Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_CtApNvmInterface
#define Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0 Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_CtApNvmInterface
#define Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4 Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_CtApNvmInterface
#define Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0 Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_CtApNvmInterface
#define Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0 Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApNvmInterface


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_PpNvmInterfaceServer_NvmInterface_DID_0xF190_ReadVIN PpNvmInterfaceServer_NvmInterface_DID_0xF190_ReadVIN   
#define RTE_RUNNABLE_PpNvmInterfaceServer_NvmInterface_DID_0xF190_WriteVIN PpNvmInterfaceServer_NvmInterface_DID_0xF190_WriteVIN   
#define RTE_RUNNABLE_PpNvmInterfaceServer_NvmInterface_WriteInitValue PpNvmInterfaceServer_NvmInterface_WriteInitValue   
#define RTE_RUNNABLE_PpNvmInterfaceServer_NvmInterface_WriteMotorPosition PpNvmInterfaceServer_NvmInterface_WriteMotorPosition   
#define RTE_RUNNABLE_PpNvmInterfaceServer_NvmInterface_WriteSteeringAngle PpNvmInterfaceServer_NvmInterface_WriteSteeringAngle   
#define RTE_RUNNABLE_RCtApNvmInterface_2ms RCtApNvmInterface_2ms   
#define RTE_RUNNABLE_RctApNvmInterface_Init RctApNvmInterface_Init   

Std_ReturnType PpNvmInterfaceServer_NvmInterface_DID_0xF190_ReadVIN(ArrayType_NvMBlock_DID_0xF190_VIN);
Std_ReturnType PpNvmInterfaceServer_NvmInterface_DID_0xF190_WriteVIN(const Dcm_DataElement_DcmDspData_0xF190_ArrayType);
void PpNvmInterfaceServer_NvmInterface_WriteInitValue(void);
Std_ReturnType PpNvmInterfaceServer_NvmInterface_WriteMotorPosition(const IdtMotorPosCalData*);
Std_ReturnType PpNvmInterfaceServer_NvmInterface_WriteSteeringAngle(sint16);
void RCtApNvmInterface_2ms(void);
void RctApNvmInterface_Init(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPAPNVMINTERFACE_H */
