/*==============================================================================*/
/**
 *
 * Copyright (C) iSOFT   (2023)
 *
 * All rights reserved.
 *
 * This document contains proprietary information belonging to iSOFT.
 * Passing on and copying of this document, and communication
 * of its contents is not permitted without prior written authorization.
 * 
 ********************************************************************************
 * 
 *  @MCU                : FC7240F2MDS
 *  @file               : Dcm_MatchFormat.c
 *  @author             : iSoft
 *  @date               : 2026-10-29 14:00:43
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/******************************* references ************************************/
#include "Dcm_Types.h"
#include "Rte_Dcm.h"

/* PRQA S 3408,0795,0431,3673,0777,0787++ */ /* MISRA Rule 8.4,5.3,1.1,8.13,5.1,5.5 */

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0xF186_DID_0xF186_ConditionCheckRead_matchFormat(Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode)
{
    DCM_UNUSED(OpStatus);
    return Rte_Call_DataServices_Data_0xF186_DID_0xF186_ConditionCheckRead(OpStatus, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0xF186_DID_0xF186_ReadData_matchFormat(Dcm_OpStatusType OpStatus, uint8* Data,
Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result;
    uint8 transformedData;
    DCM_UNUSED(OpStatus);
    DCM_UNUSED(ErrorCode);
    result = Rte_Call_DataServices_Data_0xF186_DID_0xF186_ReadData(OpStatus, &transformedData, ErrorCode);
    if (E_OK == result)
    {
        Data[0] = transformedData;
    }
    return result;
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0xF121_DID_0xF187_ConditionCheckRead_matchFormat(Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode)
{
    DCM_UNUSED(OpStatus);
    return Rte_Call_DataServices_Data_0xF121_DID_0xF187_ConditionCheckRead(OpStatus, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0xF121_DID_0xF187_ReadData_matchFormat(Dcm_OpStatusType OpStatus, uint8* Data,
Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result;
    DCM_UNUSED(OpStatus);
    DCM_UNUSED(ErrorCode);
    result = Rte_Call_DataServices_Data_0xF121_DID_0xF187_ReadData(OpStatus, Data, ErrorCode);
    return result;
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0xF181_DID_0xF181_ConditionCheckRead_matchFormat(Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode)
{
    DCM_UNUSED(OpStatus);
    return Rte_Call_DataServices_Data_0xF181_DID_0xF181_ConditionCheckRead(OpStatus, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0xF181_DID_0xF181_ReadData_matchFormat(Dcm_OpStatusType OpStatus, uint8* Data,
Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result;
    DCM_UNUSED(OpStatus);
    DCM_UNUSED(ErrorCode);
    result = Rte_Call_DataServices_Data_0xF181_DID_0xF181_ReadData(OpStatus, Data, ErrorCode);
    return result;
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0110_DID_0x0110_ConditionCheckRead_matchFormat(Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode)
{
    DCM_UNUSED(OpStatus);
    return Rte_Call_DataServices_Data_0x0110_DID_0x0110_ConditionCheckRead(OpStatus, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0110_DID_0x0110_ReadData_matchFormat(Dcm_OpStatusType OpStatus, uint8* Data,
Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result;
    uint8 transformedData;
    DCM_UNUSED(OpStatus);
    DCM_UNUSED(ErrorCode);
    result = Rte_Call_DataServices_Data_0x0110_DID_0x0110_ReadData(OpStatus, &transformedData, ErrorCode);
    if (E_OK == result)
    {
        Data[0] = transformedData;
    }
    return result;
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0111_DID_0x0111_ConditionCheckRead_matchFormat(Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode)
{
    DCM_UNUSED(OpStatus);
    return Rte_Call_DataServices_Data_0x0111_DID_0x0111_ConditionCheckRead(OpStatus, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0111_DID_0x0111_ReadData_matchFormat(Dcm_OpStatusType OpStatus, uint8* Data,
Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result;
    DCM_UNUSED(OpStatus);
    DCM_UNUSED(ErrorCode);
    result = Rte_Call_DataServices_Data_0x0111_DID_0x0111_ReadData(OpStatus, Data, ErrorCode);
    return result;
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0120_DID_0x0120_ConditionCheckRead_matchFormat(Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode)
{
    DCM_UNUSED(OpStatus);
    return Rte_Call_DataServices_Data_0x0120_DID_0x0120_ConditionCheckRead(OpStatus, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0120_DID_0x0120_ReadData_matchFormat(Dcm_OpStatusType OpStatus, uint8* Data,
Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result;
    uint8 transformedData;
    DCM_UNUSED(OpStatus);
    DCM_UNUSED(ErrorCode);
    result = Rte_Call_DataServices_Data_0x0120_DID_0x0120_ReadData(OpStatus, &transformedData, ErrorCode);
    if (E_OK == result)
    {
        Data[0] = transformedData;
    }
    return result;
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0120_DID_0x0120_ResetToDefault_matchFormat(
    Dcm_OpStatusType OpStatus,
    /* PRQA S 3432++ */ /* MISRA Rule 20.7 */
    P2CONST(uint8,AUTOMATIC,DCM_VAR)ControlEnableMaskRecord,
    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_VAR)ErrorCode)
/* PRQA S 3432-- */ /* MISRA Rule 20.7 */
{
    DCM_UNUSED(OpStatus);
    DCM_UNUSED(ControlEnableMaskRecord);
    return Rte_Call_DataServices_Data_0x0120_DID_0x0120_ResetToDefault(OpStatus, ControlEnableMaskRecord, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0120_DID_0x0120_ReturnControlToECU_matchFormat(
    /* PRQA S 3432++ */ /* MISRA Rule 20.7 */
    P2CONST(uint8,AUTOMATIC,DCM_VAR)ControlEnableMaskRecord,
    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_VAR)ErrorCode)
/* PRQA S 3432-- */ /* MISRA Rule 20.7 */
{
    DCM_UNUSED(ControlEnableMaskRecord);
    return Rte_Call_DataServices_Data_0x0120_DID_0x0120_ReturnControlToECU(ControlEnableMaskRecord, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0120_DID_0x0120_ShortTermAdjustment_matchFormat(
    /* PRQA S 3432++ */ /* MISRA Rule 20.7 */
    P2CONST(uint8,AUTOMATIC,DCM_VAR) ControlStateInfo,
    uint16 DataLength,
    Dcm_OpStatusType OpStatus,
    P2VAR(uint8,AUTOMATIC,DCM_VAR) ControlMask,
    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_VAR)ErrorCode)
/* PRQA S 3432-- */ /* MISRA Rule 20.7 */
{
    DCM_UNUSED(OpStatus);
    DCM_UNUSED(DataLength);
    DCM_UNUSED(ControlMask);
    return Rte_Call_DataServices_Data_0x0120_DID_0x0120_ShortTermAdjustment(ControlStateInfo, DataLength, OpStatus, ControlMask, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0121_DID_0x0121_ConditionCheckRead_matchFormat(Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode)
{
    DCM_UNUSED(OpStatus);
    return Rte_Call_DataServices_Data_0x0121_DID_0x0121_ConditionCheckRead(OpStatus, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0121_DID_0x0121_ReadData_matchFormat(Dcm_OpStatusType OpStatus, uint8* Data,
Dcm_NegativeResponseCodeType* ErrorCode)
{
    Std_ReturnType result;
    uint8 transformedData;
    DCM_UNUSED(OpStatus);
    DCM_UNUSED(ErrorCode);
    result = Rte_Call_DataServices_Data_0x0121_DID_0x0121_ReadData(OpStatus, &transformedData, ErrorCode);

    if (E_OK == result)
    {
        Data[0] = transformedData;
    }
    return result;
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0121_DID_0x0121_ResetToDefault_matchFormat(
    Dcm_OpStatusType OpStatus,
    /* PRQA S 3432++ */ /* MISRA Rule 20.7 */
    P2CONST(uint8,AUTOMATIC,DCM_VAR)ControlEnableMaskRecord,
    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_VAR)ErrorCode)
/* PRQA S 3432-- */ /* MISRA Rule 20.7 */
{
    DCM_UNUSED(OpStatus);
    DCM_UNUSED(ControlEnableMaskRecord);
    return Rte_Call_DataServices_Data_0x0121_DID_0x0121_ResetToDefault(OpStatus, ControlEnableMaskRecord, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0121_DID_0x0121_ReturnControlToECU_matchFormat(
    /* PRQA S 3432++ */ /* MISRA Rule 20.7 */
    P2CONST(uint8,AUTOMATIC,DCM_VAR)ControlEnableMaskRecord,
    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_VAR)ErrorCode)
/* PRQA S 3432-- */ /* MISRA Rule 20.7 */
{
    DCM_UNUSED(ControlEnableMaskRecord);
    return Rte_Call_DataServices_Data_0x0121_DID_0x0121_ReturnControlToECU(ControlEnableMaskRecord, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_DataServices_Data_0x0121_DID_0x0121_ShortTermAdjustment_matchFormat(
    /* PRQA S 3432++ */ /* MISRA Rule 20.7 */
    P2CONST(uint8,AUTOMATIC,DCM_VAR) ControlStateInfo,
    uint16 DataLength,
    Dcm_OpStatusType OpStatus,
    P2VAR(uint8,AUTOMATIC,DCM_VAR) ControlMask,
    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_VAR)ErrorCode)
/* PRQA S 3432-- */ /* MISRA Rule 20.7 */
{
    DCM_UNUSED(OpStatus);
    DCM_UNUSED(DataLength);
    DCM_UNUSED(ControlMask);
    return Rte_Call_DataServices_Data_0x0121_DID_0x0121_ShortTermAdjustment(ControlStateInfo, DataLength, OpStatus, ControlMask, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

/***************************Routine Part****************************************/ 

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_RoutineServices_Routine_0x0203_Start_matchFormat(
    /* PRQA S 3432++ */ /* MISRA Rule 20.7 */
    P2CONST(uint8,AUTOMATIC,DCM_VAR)InBuffer,
    Dcm_OpStatusType OpStatus,
    P2VAR(uint8,AUTOMATIC,DCM_VAR)OutBuffer,
    P2VAR(uint16,AUTOMATIC,DCM_VAR) currentDataLength,
    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_VAR)ErrorCode)
/* PRQA S 3432-- */ /* MISRA Rule 20.7 */
{
    return Rte_Call_RoutineServices_Routine_0x0203_Start(InBuffer, OpStatus, OutBuffer, currentDataLength, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_RoutineServices_Routine_0x0200_Start_matchFormat(
    /* PRQA S 3432++ */ /* MISRA Rule 20.7 */
    P2CONST(uint8,AUTOMATIC,DCM_VAR)InBuffer,
    Dcm_OpStatusType OpStatus,
    P2VAR(uint8,AUTOMATIC,DCM_VAR)OutBuffer,
    P2VAR(uint16,AUTOMATIC,DCM_VAR) currentDataLength,
    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_VAR)ErrorCode)
/* PRQA S 3432-- */ /* MISRA Rule 20.7 */
{
    return Rte_Call_RoutineServices_Routine_0x0200_Start(InBuffer, OpStatus, OutBuffer, currentDataLength, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_MemMap.h"
Std_ReturnType Rte_Call_RoutineServices_Routine_0x0201_Start_matchFormat(
    /* PRQA S 3432++ */ /* MISRA Rule 20.7 */
    P2CONST(uint8,AUTOMATIC,DCM_VAR)InBuffer,
    Dcm_OpStatusType OpStatus,
    P2VAR(uint8,AUTOMATIC,DCM_VAR)OutBuffer,
    P2VAR(uint16,AUTOMATIC,DCM_VAR) currentDataLength,
    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_VAR)ErrorCode)
/* PRQA S 3432-- */ /* MISRA Rule 20.7 */
{
    return Rte_Call_RoutineServices_Routine_0x0201_Start(InBuffer, OpStatus, OutBuffer, currentDataLength, ErrorCode);
}
#define DCM_STOP_SEC_CODE
#include "Dcm_MemMap.h"

/* PRQA S 3408,0795,0431,3673,0777,0787-- */ /* MISRA Rule 8.4,5.3,1.1,8.13,5.1,5.5 */
