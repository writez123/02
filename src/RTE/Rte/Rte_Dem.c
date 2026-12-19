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
 * @file              : Rte_Dem.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:13
 * @customer          : iSoft
 * @description       : RTE implementation for Dem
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
#include "Rte_Dem.h"
#include "Rte_CpCddIoHwAb.h"
#include "Rte_CpCddMotCtrl.h"
#include "Rte_CpCddMotPos.h"
#include "Rte_CpCddPmic.h"
#include "Rte_CpCddPreDrive.h"
#include "Rte_CpSaTas.h"
#include "Rte_CpSaTos.h"
#include "Rte_CpApComCon.h"
#include "Rte_CpApComInput.h"
#include "Rte_CpApComOutput.h"
#include "Rte_CpApXcp.h"
#include "Rte_CpApNvmInterface.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApErrorReaction.h"
#include "Rte_CpApUdsServices.h"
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
/* Client-Server */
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




/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/




/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */
/* Client-Server */
#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0110_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0110 Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_0110_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0122_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0122 Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_0122_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_012A_ReadData_Dem(Dem_DataPrimitiveType_DemDataElementClass_012A* Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_012A_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_012B_ReadData_Dem(Dem_DataPrimitiveType_DemDataElementClass_012B* Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_012B_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_012C_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_012C Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_012C_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_012E_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_012E Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_012E_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_012F_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_012F Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_012F_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B00_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B00 Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_0B00_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B01_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B01 Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_0B01_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B02_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B02 Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_0B02_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B03_ReadData_Dem(Dem_DataPrimitiveType_DemDataElementClass_0B03* Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_0B03_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B04_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B04 Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_0B04_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B05_ReadData_Dem(Dem_DataPrimitiveType_DemDataElementClass_0B05* Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_0B05_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B06_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B06 Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_0B06_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dem_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CS_DataServices_DemDataElementClass_0B07_ReadData_Dem(Dem_DataArrayType_DemDataElementClass_0B07 Data)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CS_DataServices_DemDataElementClass_0B07_ReadData(Data); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dem_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

















/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/



/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

