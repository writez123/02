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
 * @file              : Rte_NvM.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:13
 * @customer          : iSoft
 * @description       : RTE implementation for NvM
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/
 
/* PRQA S 0791, 0779, 0787, 1710, 1712 EOF */ /* VL_Rte_SimilarIdentifier */
/* PRQA S 1505, 1503, 3219, 1514 EOF */ /* VL_QAC_NoUsedApi */
/* PRQA S 3218 EOF */ /* VL_Rte_GlobalVarUsed */
/* PRQA S 2992, 2996 EOF */ /* VL_Rte_AlwaysFalse */
/* PRQA S 2872 EOF */ /* VL_Rte_DeadLoop */
/* PRQA S 1510 EOF */ /* VL_Rte_Redeclaration */
/* PRQA S 1294, 4304 EOF */ /* VL_Rte_VarInitTypeDiff */
#define RTE_CORE
#include "Rte.h"
#include "Rte_NvM.h"
#include "Rte_CpApNvmInterface.h"
#include "NvM.h"
#include "Rte_Cbk.h"
#include "Ioc.h"

/*******************************************************************************
**                      External Function                                     **
*******************************************************************************/


/*******************************************************************************
**                      External Variable                                     **
*******************************************************************************/
extern Rte_StateType Rte_State;





/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/


/* Sender-Receive */
static Std_ReturnType Rte_Write_NV_NvMBlock_AngleOffset_PPort_nvData_NvMBlock_AngleOffset_NvM(const ArrayType_NvMBlock_AngleOffset data);
static Std_ReturnType Rte_Write_NV_NvMBlock_CtCddMotPos_PPort_nvData_NvMBlock_CtCddMotPos_NvM(const ArrayType_NvMBlock_CtCddMotPos data);
static Std_ReturnType Rte_Write_NV_NvMBlock_DID_0xF190_VIN_PPort_nvData_NvMBlock_DID_0xF190_VIN_NvM(const ArrayType_NvMBlock_DID_0xF190_VIN data);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/




/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/










/* NvM */
extern boolean Rte_NvMWritePending_NvMBlock_AngleOffset;
extern boolean Rte_NvMWritePending_NvMBlock_CtCddMotPos;
extern boolean Rte_NvMWritePending_NvMBlock_DID_0xF190_VIN;
/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */









/* NvRE */
#define RTE_NvM_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
void RE_NVSwc_NvMBlock_AngleOffset(void)
{
    if (TRUE == Rte_NvMWritePending_NvMBlock_AngleOffset)
    {
        (void)NvM_CancelJobs(NvMBlock_AngleOffset);
        (void)NvM_WritePRAMBlock(NvMBlock_AngleOffset);
        (void)Rte_Write_NV_NvMBlock_AngleOffset_PPort_nvData_NvMBlock_AngleOffset_NvM(Rte_nvDataInterface_NvMBlock_AngleOffset_nvData_NvMBlock_AngleOffset_1_DEFAULT);
        Rte_NvMWritePending_NvMBlock_AngleOffset = FALSE;
    }
}
#define RTE_NvM_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

#define RTE_NvM_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
void RE_NVSwc_NvMBlock_CtCddMotPos(void)
{
    if (TRUE == Rte_NvMWritePending_NvMBlock_CtCddMotPos)
    {
        (void)NvM_CancelJobs(NvMBlock_CtCddMotPos);
        (void)NvM_WritePRAMBlock(NvMBlock_CtCddMotPos);
        (void)Rte_Write_NV_NvMBlock_CtCddMotPos_PPort_nvData_NvMBlock_CtCddMotPos_NvM(Rte_nvDataInterface_NvMBlock_CtCddMotPos_nvData_NvMBlock_CtCddMotPos_1_DEFAULT);
        Rte_NvMWritePending_NvMBlock_CtCddMotPos = FALSE;
    }
}
#define RTE_NvM_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

#define RTE_NvM_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
void RE_NVSwc_NvMBlock_DID_0xF190_VIN(void)
{
    if (TRUE == Rte_NvMWritePending_NvMBlock_DID_0xF190_VIN)
    {
        (void)NvM_CancelJobs(NvMBlock_DID_0xF190_VIN);
        (void)NvM_WritePRAMBlock(NvMBlock_DID_0xF190_VIN);
        (void)Rte_Write_NV_NvMBlock_DID_0xF190_VIN_PPort_nvData_NvMBlock_DID_0xF190_VIN_NvM(Rte_nvDataInterface_NvMBlock_DID_0xF190_VIN_nvData_NvMBlock_DID_0xF190_VIN_1_DEFAULT);
        Rte_NvMWritePending_NvMBlock_DID_0xF190_VIN = FALSE;
    }
}
#define RTE_NvM_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_NvM_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
static Std_ReturnType Rte_Write_NV_NvMBlock_AngleOffset_PPort_nvData_NvMBlock_AngleOffset_NvM(const ArrayType_NvMBlock_AngleOffset data)
/* PRQA S 3673 -- */
{
    (void)data;
    return RTE_E_OK;
}
#define RTE_NvM_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_NvM_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
static Std_ReturnType Rte_Write_NV_NvMBlock_CtCddMotPos_PPort_nvData_NvMBlock_CtCddMotPos_NvM(const ArrayType_NvMBlock_CtCddMotPos data)
/* PRQA S 3673 -- */
{
    (void)data;
    return RTE_E_OK;
}
#define RTE_NvM_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_NvM_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
static Std_ReturnType Rte_Write_NV_NvMBlock_DID_0xF190_VIN_PPort_nvData_NvMBlock_DID_0xF190_VIN_NvM(const ArrayType_NvMBlock_DID_0xF190_VIN data)
/* PRQA S 3673 -- */
{
    (void)data;
    return RTE_E_OK;
}
#define RTE_NvM_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

