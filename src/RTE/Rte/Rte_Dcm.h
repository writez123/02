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
 * @file              : Rte_Dcm.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:13
 * @customer          : iSoft
 * @description       : Application Header File for SWC-Dcm
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_DCM_H
#define RTE_DCM_H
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
#include "Rte_Dcm_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

/* Application Errors */
#define RTE_E_CSDataServices_DcmDspData_0x0110_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0110_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0110_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0122_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0122_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0122_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0123_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0123_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0123_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0124_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0124_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0124_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0125_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0125_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0125_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0126_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0126_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0126_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0127_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0127_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0127_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0128_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0128_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0128_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x012A_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x012A_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x012A_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x012B_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x012B_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x012B_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x012C_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x012C_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x012C_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x012E_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x012E_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x012E_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x012F_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x012F_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x012F_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0130_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0130_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0130_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0131_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0131_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0131_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0132_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0132_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0132_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0133_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0133_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0133_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0B00_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0B00_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0B00_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0B01_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0B01_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0B01_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0B02_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0B02_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0B02_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0B03_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0B03_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0B03_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0B04_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0B04_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0B04_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0B05_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0B05_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0B05_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0x0B06_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0x0B06_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0x0B06_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF010_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF010_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF010_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF170_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF170_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF170_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF171_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF171_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF171_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF179_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF179_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF179_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF17F_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF17F_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF17F_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF182_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF182_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF182_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF184_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF184_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF184_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF187_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF187_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF187_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF188_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF188_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF188_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF189_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF189_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF189_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF18A_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF18A_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF18A_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF18C_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF18C_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF18C_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF193_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF193_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF193_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF195_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF195_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF195_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF197_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF197_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF197_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF199_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF199_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF199_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF19C_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF19C_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF19C_E_PENDING 10U
#define RTE_E_CSDataServices_DcmDspData_0xF1A1_E_NOT_OK 1U
#define RTE_E_CSDataServices_DcmDspData_0xF1A1_E_OK 0U
#define RTE_E_CSDataServices_DcmDspData_0xF1A1_E_PENDING 10U
#define RTE_E_RoutineServices_DcmDspRoutine_0x5500_DCM_E_FORCE_RCRRP 12U
#define RTE_E_RoutineServices_DcmDspRoutine_0x5500_DCM_E_PENDING 10U
#define RTE_E_RoutineServices_DcmDspRoutine_0x5500_E_NOT_OK 1U
#define RTE_E_RoutineServices_DcmDspRoutine_0x5500_E_OK 0U
#define RTE_E_RoutineServices_DcmDspRoutine_0x5501_DCM_E_FORCE_RCRRP 12U
#define RTE_E_RoutineServices_DcmDspRoutine_0x5501_DCM_E_PENDING 10U
#define RTE_E_RoutineServices_DcmDspRoutine_0x5501_E_NOT_OK 1U
#define RTE_E_RoutineServices_DcmDspRoutine_0x5501_E_OK 0U
#define RTE_E_RoutineServices_DcmDspRoutine_0x0203_DCM_E_FORCE_RCRRP 12U
#define RTE_E_RoutineServices_DcmDspRoutine_0x0203_DCM_E_PENDING 10U
#define RTE_E_RoutineServices_DcmDspRoutine_0x0203_E_NOT_OK 1U
#define RTE_E_RoutineServices_DcmDspRoutine_0x0203_E_OK 0U
#define RTE_E_DCMServices_E_NOT_OK 1U
#define RTE_E_DCMServices_E_OK 0U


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
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0110_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0110_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0122_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0122_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0123_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0123_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0124_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0124_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0125_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0125_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0126_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0126_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0127_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0127_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0128_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0128_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x012A_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x012A_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x012B_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x012B_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x012C_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x012C_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x012E_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x012E_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x012F_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x012F_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0130_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0130_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0131_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0131_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0132_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0132_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0133_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0133_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B00_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B00_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B01_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B01_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B02_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B02_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B03_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B03_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B04_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B04_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B05_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B05_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B06_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B06_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF010_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF010_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF170_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF170_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF171_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF171_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF179_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF179_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF17F_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF17F_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF182_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF182_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF184_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF184_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF187_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF187_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF188_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF188_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF189_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF189_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF18A_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF18A_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF18C_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF18C_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF193_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF193_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF195_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF195_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF197_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF197_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF199_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF199_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF19C_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF19C_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF1A1_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF1A1_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_RoutineServices_DcmDspRoutine_0x5500_RequestResults_Dcm(Dcm_OpStatusType OpStatus, Dcm_RequestDataOut_DcmDspRoutine_0x5500_DcmDspRequestRoutineResultsOutSignal_0TypeArrayType DataOut_DcmDspRequestRoutineResultsOutSignal_0, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_RoutineServices_DcmDspRoutine_0x5501_RequestResults_Dcm(Dcm_OpStatusType OpStatus, Dcm_RequestDataOut_DcmDspRoutine_0x5501_DcmDspRequestRoutineResultsOutSignal_0TypeArrayType DataOut_DcmDspRequestRoutineResultsOutSignal_0, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_RoutineServices_DcmDspRoutine_0x0203_Start_Dcm(Dcm_OpStatusType OpStatus, Dcm_StartDataOut_DcmDspRoutine_0x0203_DcmDspStartRoutineOutSignal_0PrimitiveType* DataOut_DcmDspStartRoutineOutSignal_0, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_RoutineServices_DcmDspRoutine_0x5500_Start_Dcm(Dcm_OpStatusType OpStatus, Dcm_StartDataOut_DcmDspRoutine_0x5500_DcmDspStartRoutineOutSignal_0PrimitiveType* DataOut_DcmDspStartRoutineOutSignal_0, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_RoutineServices_DcmDspRoutine_0x5501_Start_Dcm(Dcm_OpStatusType OpStatus, Dcm_StartDataOut_DcmDspRoutine_0x5501_DcmDspStartRoutineOutSignal_0PrimitiveType* DataOut_DcmDspStartRoutineOutSignal_0, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF010_WriteData_Dcm(const Dcm_DataElement_DcmDspData_0xF010_ArrayType Data, Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF1A1_WriteData_Dcm(const Dcm_DataElement_DcmDspData_0xF1A1_ArrayType Data, Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode);
Std_ReturnType SchM_Switch_DcmControlDTCSetting_Dcm(UInt8 mode);
Std_ReturnType SchM_Switch_DcmDiagnosticSessionControl_Dcm(UInt8 mode);
Std_ReturnType SchM_Switch_DcmEcuReset_Dcm(UInt8 mode);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_CSDataServices_DcmDspData_0x0110_ReadData Rte_Call_CSDataServices_DcmDspData_0x0110_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0122_ReadData Rte_Call_CSDataServices_DcmDspData_0x0122_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0123_ReadData Rte_Call_CSDataServices_DcmDspData_0x0123_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0124_ReadData Rte_Call_CSDataServices_DcmDspData_0x0124_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0125_ReadData Rte_Call_CSDataServices_DcmDspData_0x0125_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0126_ReadData Rte_Call_CSDataServices_DcmDspData_0x0126_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0127_ReadData Rte_Call_CSDataServices_DcmDspData_0x0127_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0128_ReadData Rte_Call_CSDataServices_DcmDspData_0x0128_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x012A_ReadData Rte_Call_CSDataServices_DcmDspData_0x012A_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x012B_ReadData Rte_Call_CSDataServices_DcmDspData_0x012B_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x012C_ReadData Rte_Call_CSDataServices_DcmDspData_0x012C_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x012E_ReadData Rte_Call_CSDataServices_DcmDspData_0x012E_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x012F_ReadData Rte_Call_CSDataServices_DcmDspData_0x012F_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0130_ReadData Rte_Call_CSDataServices_DcmDspData_0x0130_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0131_ReadData Rte_Call_CSDataServices_DcmDspData_0x0131_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0132_ReadData Rte_Call_CSDataServices_DcmDspData_0x0132_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0133_ReadData Rte_Call_CSDataServices_DcmDspData_0x0133_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0B00_ReadData Rte_Call_CSDataServices_DcmDspData_0x0B00_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0B01_ReadData Rte_Call_CSDataServices_DcmDspData_0x0B01_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0B02_ReadData Rte_Call_CSDataServices_DcmDspData_0x0B02_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0B03_ReadData Rte_Call_CSDataServices_DcmDspData_0x0B03_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0B04_ReadData Rte_Call_CSDataServices_DcmDspData_0x0B04_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0B05_ReadData Rte_Call_CSDataServices_DcmDspData_0x0B05_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0x0B06_ReadData Rte_Call_CSDataServices_DcmDspData_0x0B06_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF010_ReadData Rte_Call_CSDataServices_DcmDspData_0xF010_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF170_ReadData Rte_Call_CSDataServices_DcmDspData_0xF170_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF171_ReadData Rte_Call_CSDataServices_DcmDspData_0xF171_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF179_ReadData Rte_Call_CSDataServices_DcmDspData_0xF179_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF17F_ReadData Rte_Call_CSDataServices_DcmDspData_0xF17F_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF182_ReadData Rte_Call_CSDataServices_DcmDspData_0xF182_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF184_ReadData Rte_Call_CSDataServices_DcmDspData_0xF184_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF187_ReadData Rte_Call_CSDataServices_DcmDspData_0xF187_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF188_ReadData Rte_Call_CSDataServices_DcmDspData_0xF188_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF189_ReadData Rte_Call_CSDataServices_DcmDspData_0xF189_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF18A_ReadData Rte_Call_CSDataServices_DcmDspData_0xF18A_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF18C_ReadData Rte_Call_CSDataServices_DcmDspData_0xF18C_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF193_ReadData Rte_Call_CSDataServices_DcmDspData_0xF193_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF195_ReadData Rte_Call_CSDataServices_DcmDspData_0xF195_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF197_ReadData Rte_Call_CSDataServices_DcmDspData_0xF197_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF199_ReadData Rte_Call_CSDataServices_DcmDspData_0xF199_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF19C_ReadData Rte_Call_CSDataServices_DcmDspData_0xF19C_ReadData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF1A1_ReadData Rte_Call_CSDataServices_DcmDspData_0xF1A1_ReadData_Dcm
#define Rte_Call_RoutineServices_DcmDspRoutine_0x5500_RequestResults Rte_Call_RoutineServices_DcmDspRoutine_0x5500_RequestResults_Dcm
#define Rte_Call_RoutineServices_DcmDspRoutine_0x5501_RequestResults Rte_Call_RoutineServices_DcmDspRoutine_0x5501_RequestResults_Dcm
#define Rte_Call_RoutineServices_DcmDspRoutine_0x0203_Start Rte_Call_RoutineServices_DcmDspRoutine_0x0203_Start_Dcm
#define Rte_Call_RoutineServices_DcmDspRoutine_0x5500_Start Rte_Call_RoutineServices_DcmDspRoutine_0x5500_Start_Dcm
#define Rte_Call_RoutineServices_DcmDspRoutine_0x5501_Start Rte_Call_RoutineServices_DcmDspRoutine_0x5501_Start_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF010_WriteData Rte_Call_CSDataServices_DcmDspData_0xF010_WriteData_Dcm
#define Rte_Call_CSDataServices_DcmDspData_0xF1A1_WriteData Rte_Call_CSDataServices_DcmDspData_0xF1A1_WriteData_Dcm

/* Mode API Mapping */
#define SchM_Switch_DcmControlDTCSetting   SchM_Switch_DcmControlDTCSetting_Dcm
#define SchM_Switch_DcmDiagnosticSessionControl   SchM_Switch_DcmDiagnosticSessionControl_Dcm
#define SchM_Switch_DcmEcuReset   SchM_Switch_DcmEcuReset_Dcm


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_Dcm_MainFunction Dcm_MainFunction   
#define RTE_RUNNABLE_GetActiveProtocol Dcm_GetActiveProtocol   
#define RTE_RUNNABLE_GetSecurityLevel Dcm_GetSecurityLevel   
#define RTE_RUNNABLE_GetSesCtrlType Dcm_GetSesCtrlType   
#define RTE_RUNNABLE_ResetToDefaultSession Dcm_ResetToDefaultSession   
#define RTE_RUNNABLE_SetActiveDiagnostic Dcm_SetActiveDiagnostic   

void Dcm_MainFunction(void);
Std_ReturnType Dcm_GetActiveProtocol(Dcm_ProtocolType*);
Std_ReturnType Dcm_GetSecurityLevel(Dcm_SecLevelType*);
Std_ReturnType Dcm_GetSesCtrlType(Dcm_SesCtrlType*);
Std_ReturnType Dcm_ResetToDefaultSession(void);
Std_ReturnType Dcm_SetActiveDiagnostic(Boolean);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_DCM_H */
