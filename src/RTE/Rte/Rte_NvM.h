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
 * @file              : Rte_NvM.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:13
 * @customer          : iSoft
 * @description       : Application Header File for SWC-NvM
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_NVM_H
#define RTE_NVM_H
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
#include "Rte_NvM_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

/* Application Errors */
#define RTE_E_NvMAdmin_E_NOT_OK 1U
#define RTE_E_NvMAdmin_E_OK 0U
#define RTE_E_NvMService_E_NOT_OK 1U
#define RTE_E_NvMService_E_OK 0U


/*******************************************************************************
**                      External Variable                                     **
*******************************************************************************/


/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/



/*******************************************************************************
**                      Global Data Declaration                               **
*******************************************************************************/


extern ArrayType_NvMBlock_AngleOffset Rte_nvDataInterface_NvMBlock_AngleOffset_nvData_NvMBlock_AngleOffset_1_DEFAULT;
extern ArrayType_NvMBlock_CtCddMotPos Rte_nvDataInterface_NvMBlock_CtCddMotPos_nvData_NvMBlock_CtCddMotPos_1_DEFAULT;
extern ArrayType_NvMBlock_DID_0xF190_VIN Rte_nvDataInterface_NvMBlock_DID_0xF190_VIN_nvData_NvMBlock_DID_0xF190_VIN_1_DEFAULT;

/* NvM RamBlockDataAddress */
#define NvMBlock_AngleOffset_Rambuff Rte_nvDataInterface_NvMBlock_AngleOffset_nvData_NvMBlock_AngleOffset_1_DEFAULT
#define NvMBlock_CtCddMotPos_Rambuff Rte_nvDataInterface_NvMBlock_CtCddMotPos_nvData_NvMBlock_CtCddMotPos_1_DEFAULT
#define NvMBlock_DID_0xF190_VIN_Rambuff Rte_nvDataInterface_NvMBlock_DID_0xF190_VIN_nvData_NvMBlock_DID_0xF190_VIN_1_DEFAULT


/*******************************************************************************
**                      Global Functions                                      **
*******************************************************************************/

/* RTE-Component Interface. */ 
#ifndef RTE_CORE



#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_NvMAdmin_SetBlockProtection NvM_SetBlockProtection   
#define RTE_RUNNABLE_NvMService_EraseBlock NvM_EraseNvBlock   
#define RTE_RUNNABLE_NvMService_GetDataIndex NvM_GetDataIndex   
#define RTE_RUNNABLE_NvMService_GetErrorStatus NvM_GetErrorStatus   
#define RTE_RUNNABLE_NvMService_InvalidateNvBlock NvM_InvalidateNvBlock   
#define RTE_RUNNABLE_NvMService_ReadBlock NvM_ReadBlock   
#define RTE_RUNNABLE_NvMService_ReadPRAMBlock NvM_ReadPRAMBlock   
#define RTE_RUNNABLE_NvMService_RestoreBlockDefaults NvM_RestoreBlockDefaults   
#define RTE_RUNNABLE_NvMService_RestorePRAMBlockDefaults NvM_RestorePRAMBlockDefaults   
#define RTE_RUNNABLE_NvMService_WriteBlock NvM_WriteBlock   
#define RTE_RUNNABLE_NvMService_WritePRAMBlock NvM_WritePRAMBlock   
#define RTE_RUNNABLE_NvM_MainFunction NvM_MainFunction   
#define RTE_RUNNABLE_RE_NVSwc_NvMBlock_AngleOffset RE_NVSwc_NvMBlock_AngleOffset   
#define RTE_RUNNABLE_RE_NVSwc_NvMBlock_CtCddMotPos RE_NVSwc_NvMBlock_CtCddMotPos   
#define RTE_RUNNABLE_RE_NVSwc_NvMBlock_DID_0xF190_VIN RE_NVSwc_NvMBlock_DID_0xF190_VIN   

Std_ReturnType NvM_SetBlockProtection(NvM_BlockIdType, Boolean);
Std_ReturnType NvM_EraseNvBlock(NvM_BlockIdType);
Std_ReturnType NvM_GetDataIndex(NvM_BlockIdType, UInt8*);
Std_ReturnType NvM_GetErrorStatus(NvM_BlockIdType, NvM_RequestResultType*);
Std_ReturnType NvM_InvalidateNvBlock(NvM_BlockIdType);
Std_ReturnType NvM_ReadBlock(NvM_BlockIdType, void *);
Std_ReturnType NvM_ReadPRAMBlock(NvM_BlockIdType);
Std_ReturnType NvM_RestoreBlockDefaults(NvM_BlockIdType, void *);
Std_ReturnType NvM_RestorePRAMBlockDefaults(NvM_BlockIdType);
Std_ReturnType NvM_WriteBlock(NvM_BlockIdType, const void *);
Std_ReturnType NvM_WritePRAMBlock(NvM_BlockIdType);
void NvM_MainFunction(void);
void RE_NVSwc_NvMBlock_AngleOffset(void);
void RE_NVSwc_NvMBlock_CtCddMotPos(void);
void RE_NVSwc_NvMBlock_DID_0xF190_VIN(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_NVM_H */
