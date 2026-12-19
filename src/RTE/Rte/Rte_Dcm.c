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
 * @file              : Rte_Dcm.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:13
 * @customer          : iSoft
 * @description       : RTE implementation for Dcm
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
#include "Rte_Dcm.h"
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

/* Mode-Switch */
static uint8 Rte_GetExplicitIdx_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm(Rte_ModeType_DcmEcuReset modeValue);
static void Rte_MSACk_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm(void);
void Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm_Handle(void);



/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/




/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/





/* Mode-Switch */
/* PRQA S 3229, 3210, 3120, 0779, 0789, 3207, 3678 ++ */ /* VL_Rte_GlobalVarUsed */
#define RTE_Dcm_START_SEC_VAR_INIT_8_DEFAULT
#include "Rte_MemMap.h" 
Rte_ModeType_DcmEcuReset Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Mode_Dcm [3U] = { RTE_MODE_DcmEcuReset_NONE , RTE_MODE_DcmEcuReset_NONE , RTE_MODE_DcmEcuReset_NONE};

#define RTE_Dcm_STOP_SEC_VAR_INIT_8_DEFAULT
#include "Rte_MemMap.h"

#define RTE_Dcm_START_SEC_VAR_INIT_UNSPECIFIED_DEFAULT
#include "Rte_MemMap.h" 
Rte_ModeMachine_Type Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm = 
{
    .currentMode  = &Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Mode_Dcm[0],
    .nextMode     = &Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Mode_Dcm[1],
    .fromMode     = &Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Mode_Dcm[2],
    .qRear        = 0U,
    .qFront       = 0U,
    .inTransition = 0U,
    .fbVar        = RTE_E_NO_DATA,
};
#define RTE_Dcm_STOP_SEC_VAR_INIT_UNSPECIFIED_DEFAULT
#include "Rte_MemMap.h"


/* PRQA S 3229, 3210, 3120, 0779, 0789, 3207, 3678 -- */






/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */
/* Client-Server */
#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0110_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0110_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0110_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0122_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0122_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0122_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0123_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0123_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0123_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0124_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0124_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0124_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0125_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0125_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0125_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0126_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0126_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0126_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0127_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0127_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0127_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0128_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0128_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0128_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x012A_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x012A_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x012A_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x012B_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x012B_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x012B_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x012C_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x012C_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x012C_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x012E_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x012E_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x012E_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x012F_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x012F_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x012F_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0130_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0130_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0130_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0131_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0131_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0131_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0132_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0132_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0132_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0133_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0133_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0133_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B00_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B00_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0B00_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B01_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B01_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0B01_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B02_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B02_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0B02_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B03_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B03_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0B03_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B04_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B04_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0B04_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B05_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B05_PrimitiveType* Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0B05_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0x0B06_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0x0B06_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0x0B06_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF010_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF010_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF010_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF170_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF170_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF170_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF171_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF171_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF171_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF179_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF179_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF179_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF17F_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF17F_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF17F_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF182_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF182_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF182_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF184_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF184_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF184_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF187_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF187_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF187_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF188_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF188_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF188_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF189_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF189_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF189_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF18A_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF18A_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF18A_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF18C_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF18C_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF18C_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF193_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF193_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF193_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF195_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF195_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF195_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF197_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF197_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF197_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF199_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF199_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF199_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF19C_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF19C_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF19C_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF1A1_ReadData_Dcm(Dcm_OpStatusType OpStatus, Dcm_DataElement_DcmDspData_0xF1A1_ArrayType Data, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF1A1_ReadData(OpStatus, Data, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_RoutineServices_DcmDspRoutine_0x5500_RequestResults_Dcm(Dcm_OpStatusType OpStatus, Dcm_RequestDataOut_DcmDspRoutine_0x5500_DcmDspRequestRoutineResultsOutSignal_0TypeArrayType DataOut_DcmDspRequestRoutineResultsOutSignal_0, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = DcmDspRoutine_0x5500_RequestResults(OpStatus, DataOut_DcmDspRequestRoutineResultsOutSignal_0, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_RoutineServices_DcmDspRoutine_0x5501_RequestResults_Dcm(Dcm_OpStatusType OpStatus, Dcm_RequestDataOut_DcmDspRoutine_0x5501_DcmDspRequestRoutineResultsOutSignal_0TypeArrayType DataOut_DcmDspRequestRoutineResultsOutSignal_0, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = DcmDspRoutine_0x5501_RequestResults(OpStatus, DataOut_DcmDspRequestRoutineResultsOutSignal_0, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_RoutineServices_DcmDspRoutine_0x0203_Start_Dcm(Dcm_OpStatusType OpStatus, Dcm_StartDataOut_DcmDspRoutine_0x0203_DcmDspStartRoutineOutSignal_0PrimitiveType* DataOut_DcmDspStartRoutineOutSignal_0, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = DcmDspRoutine_0x0203_Start(OpStatus, DataOut_DcmDspStartRoutineOutSignal_0, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_RoutineServices_DcmDspRoutine_0x5500_Start_Dcm(Dcm_OpStatusType OpStatus, Dcm_StartDataOut_DcmDspRoutine_0x5500_DcmDspStartRoutineOutSignal_0PrimitiveType* DataOut_DcmDspStartRoutineOutSignal_0, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = DcmDspRoutine_0x5500_Start(OpStatus, DataOut_DcmDspStartRoutineOutSignal_0, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_RoutineServices_DcmDspRoutine_0x5501_Start_Dcm(Dcm_OpStatusType OpStatus, Dcm_StartDataOut_DcmDspRoutine_0x5501_DcmDspStartRoutineOutSignal_0PrimitiveType* DataOut_DcmDspStartRoutineOutSignal_0, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = DcmDspRoutine_0x5501_Start(OpStatus, DataOut_DcmDspStartRoutineOutSignal_0, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF010_WriteData_Dcm(const Dcm_DataElement_DcmDspData_0xF010_ArrayType Data, Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF010_WriteData(Data, OpStatus, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_CSDataServices_DcmDspData_0xF1A1_WriteData_Dcm(const Dcm_DataElement_DcmDspData_0xF1A1_ArrayType Data, Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = CSDataServices_DcmDspData_0xF1A1_WriteData(Data, OpStatus, ErrorCode); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"








/* Mode-Switch */
#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
Std_ReturnType SchM_Switch_DcmControlDTCSetting_Dcm(UInt8 mode)
{
    Std_ReturnType rtn = RTE_E_OK;
    (void)mode;

 
    return rtn;
}
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
Std_ReturnType SchM_Switch_DcmDiagnosticSessionControl_Dcm(UInt8 mode)
{
    Std_ReturnType rtn = RTE_E_OK;
    (void)mode;

 
    return rtn;
}
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
Std_ReturnType SchM_Switch_DcmEcuReset_Dcm(UInt8 mode)
{
    Std_ReturnType rtn = RTE_E_OK;
    UInt8 currentMode;
        
    currentMode = Rte_ModeConvert(UInt8, Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.currentMode); /* PRQA S 3432 */ /* VL_Rte_MacroUse */
    uint8 nextModeIdx = Rte_GetExplicitIdx_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm(mode);
    if (nextModeIdx >= 7U)
    {
        rtn = RTE_E_LIMIT;
        return rtn;
    }
    if (1U == Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.inTransition)
    {
            rtn = RTE_E_LIMIT;
    }
    else
    {
        /* PRQA S 3432 ++ */ /* VL_Rte_MacroUse */
        Rte_ModeConvert(UInt8, Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.nextMode) = mode;
        Rte_ModeConvert(UInt8, Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.fromMode) = currentMode;
        /* PRQA S 3432 -- */
        Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.inTransition = 1U;
        Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.fbVar = RTE_E_NO_DATA;

     
           
        (void)SetEventAsyn(iSoft_Auto_OsTask_ModeManager_DEFAULT,iSoft_Auto_OsEvent_Dcm_MainFunction_modeSwitchPort_DcmEcuReset); 
    }

 
    return rtn;
}
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"










/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/

/* Rte Mode-Switch */
#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
static uint8 Rte_GetExplicitIdx_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm(Rte_ModeType_DcmEcuReset modeValue)
{
    uint8 rtn = 7U;     
    switch (modeValue)
    {
        case 0:  
            rtn = 0U;
            break;
        case 1:  
            rtn = 1U;
            break;
        case 2:  
            rtn = 2U;
            break;
        case 3:  
            rtn = 3U;
            break;
        case 4:  
            rtn = 4U;
            break;
        case 5:  
            rtn = 5U;
            break;
        case 6:  
            rtn = 6U;
            break;
        /* PRQA S 2016 ++ */ /* VL_QAC_EmptyClause */
        default:
            break;
        /* PRQA S 2016 -- */
    }
    return rtn;
}
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
static void Rte_MSACk_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm(void)
{
    Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.fbVar = RTE_E_TRANSMIT_ACK;
}
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

#define RTE_Dcm_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
void Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm_Handle(void)
{
    Rte_ModeType_DcmEcuReset nextMode;
    nextMode = Rte_ModeConvert(Rte_ModeType_DcmEcuReset, Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.nextMode); /* PRQA S 3432 */ /* VL_Rte_MacroUse */

    if (RTE_MODE_DcmEcuReset_EXECUTE == nextMode)
    {
        
        DcmReset_Runnable();




    }

    if (Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.inTransition == 1U) 
    {
        /* PRQA S 3432 ++ */ /* VL_Rte_MacroUse */
        Rte_ModeConvert(Rte_ModeType_DcmEcuReset, Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.fromMode) 
            = Rte_ModeConvert(Rte_ModeType_DcmEcuReset, Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.currentMode);
        Rte_ModeConvert(Rte_ModeType_DcmEcuReset, Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.currentMode)
            = Rte_ModeConvert(Rte_ModeType_DcmEcuReset, Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.nextMode);
        /* PRQA S 3432 -- */
        Rte_ModeMachine_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm.inTransition = 0U;

 
        Rte_MSACk_modeSwitchPort_DcmEcuReset_DcmEcuReset_Dcm();
    }
}
#define RTE_Dcm_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

