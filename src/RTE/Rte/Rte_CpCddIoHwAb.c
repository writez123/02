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
 * @file              : Rte_CpCddIoHwAb.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:12
 * @customer          : iSoft
 * @description       : RTE implementation for CpCddIoHwAb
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
#include "Rte_CpCddIoHwAb.h"
#include "Rte_Dem.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpApComOutput.h"
#include "Rte_CpApAppIf.h"
#include "Rte_CpApUdsServices.h"
#include "Rte_CpSaTas.h"
#include "Rte_CpSaTos.h"
#include "Rte_CpCddMotCtrl.h"
#include "Rte_CpCddPreDrive.h"
#include "Rte_CpCddPmic.h"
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



extern uint16 Rte_PiIoHwAbOutput_IoHwAb_BatVolt_u16p10_0_DEFAULT;
extern uint8 Rte_PiIoHwAbOutput_IoHwAb_IgSt_u8p0_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_0_DEFAULT;
extern sint16 Rte_PiIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_0_DEFAULT;
extern uint16 Rte_PiIoHwAbOutput_IoHwAb_SensorVolt_u16p10_0_DEFAULT;
extern boolean Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
extern uint8 Rte_PiStateMachineOutput_StateMachine_SystemFault_flag_0_DEFAULT;
extern uint8 Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT;
extern boolean Rte_PiStateMachineOutput_StateMachine_UpDown_flag_0_DEFAULT;


/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
/* Client-Server */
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
#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_EnableCond_DemCondition_V9_V16_On3000ms_SetEnableCondition_CtCddIoHwAb(Boolean ConditionFulfilled)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEnableCondition(3, ConditionFulfilled); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(188, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUPMS_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(192, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUSCU_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(193, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS1_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(194, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS1_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(195, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS2_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(196, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS2_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(197, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(187, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(184, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_HIGH_VOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(185, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_LOW_VOLTAGE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(186, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_ECU_TEMP_HIGH_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(191, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUPMS_TEMP_UNDERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(198, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUSCU_TEMP_UNDERTEMPERATURE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(199, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(200, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(201, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_MainFunction_CtCddIoHwAb(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpMotCtrlService_MotCtrl_MainFunction(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_TORQUE_SENSORVOLT_ABNORMALITY_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(190, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_IOHWAB_TORQUE_SENSOR_HARDWARE_FAILURE_SetEventStatus_CtCddIoHwAb(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(189, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

















/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtCddIoHwAb(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiIoHwAbOutput_IoHwAb_BatVolt_u16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiIoHwAbOutput_IoHwAb_BatVolt_u16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_IgSt_u8p0_CtCddIoHwAb(uint8 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiIoHwAbOutput_IoHwAb_IgSt_u8p0_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiIoHwAbOutput_IoHwAb_IgSt_u8p0_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_CtCddIoHwAb(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_CtCddIoHwAb(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_CtCddIoHwAb(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_CtCddIoHwAb(sint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddIoHwAb_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
/* PRQA S 3673 ++ */ /* VL_QAC_3673 */
Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10_CtCddIoHwAb(uint16 data)
/* PRQA S 3673 -- */
{
    RTE_ENTER_INTERNAL_INTRACORE;
    Rte_PiIoHwAbOutput_IoHwAb_SensorVolt_u16p10_0_DEFAULT = data;
    RTE_EXIT_INTERNAL_INTRACORE;
    /* PRQA S 2987 ++ */ /* VL_Rte_FuncCallRedundant */
    Rte_SR_PiIoHwAbOutput_IoHwAb_SensorVolt_u16p10_0_DEFAULT_RxHandle();
    /* PRQA S 2987 -- */
    return RTE_E_OK;
}
#define RTE_CpCddIoHwAb_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

