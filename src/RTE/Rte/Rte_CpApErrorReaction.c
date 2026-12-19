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
 * @file              : Rte_CpApErrorReaction.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:10
 * @customer          : iSoft
 * @description       : RTE implementation for CpApErrorReaction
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
#include "Rte_CpApErrorReaction.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_Dem.h"
#include "Rte_FiM.h"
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




extern Rte_PEG_InitRamType_DEFAULT Rte_CalInitRam_DEFAULT;

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
/* Client-Server */
Std_ReturnType Rte_Call_Func_FiMFID_ASSIST_CUTOFF_GetFunctionPermission_CpApErrorReaction(Boolean* Permission);
Std_ReturnType Rte_Call_Func_FiMFID_ASSIST_FADEOUT_GetFunctionPermission_CpApErrorReaction(Boolean* Permission);
Std_ReturnType Rte_Call_Func_FiMFID_ASSIST_LIMPHOME_GetFunctionPermission_CpApErrorReaction(Boolean* Permission);
Std_ReturnType Rte_Call_Func_FiMFID_WLP_ON_YELLOW_GetFunctionPermission_CpApErrorReaction(Boolean* Permission);
Std_ReturnType Rte_Call_Func_FiMFID_PRE_OFF_GetFunctionPermission_CpApErrorReaction(Boolean* Permission);
Std_ReturnType Rte_Call_Func_FiMFID_WLP_ON_RED_GetFunctionPermission_CpApErrorReaction(Boolean* Permission);
Std_ReturnType Rte_Call_Cdd_ClearDTC_CpApErrorReaction(UInt32 DTC, Dem_DTCFormatType DTCFormat, Dem_DTCOriginType DTCOrigin);
Std_ReturnType Rte_Call_Event_ID_OS_ACCESS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_CALLEVEL_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_CORE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_DISABLEDINT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_ID_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_ILLEGAL_ADDRESS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_INTERFERENCE_DEADLOCK_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_LIMIT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_MISSINGEND_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_NESTING_DEADLOCK_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_NOFUNC_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_PARAM_POINTER_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_ARRIVAL_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_EXCEPTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_LOCKED_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_MEMORY_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_RATE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_TIME_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_RATE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_RESOURCE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_SERVICEID_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_SPINLOCK_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_STACKFAULT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_STATE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_OS_VALUE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_ERROR_TASK_BUDGET_OVRRUN_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXDTSRESULT_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXFWCHECK_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXLBIST_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXMONBIST_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXREGMON_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXSFRTST_CMPTEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXSFRTST_CRCTEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXSMUALIVEALARM_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXVMTMBIST_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_SWDGM_SERVICE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_TSTM_INIT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_TSTM_RUNTIME_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_TSTM_STARTUP_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_TSTM_SWITCH_TO_RUN_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_ACCESS_ENABLE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_CAN_SRAM_MONITOR_ERROR_CORRECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_CAN_SRAM_MONITOR_ERROR_DETECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_CCU_BACKUP_CLOCK_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_CCU_SAFETY_CORRECTABLE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_CONVERTER0_PHASE_SYNCHRONIZER_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_CPU0_EXCEPTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_CPU0_LOCKSTEP_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_CPU0_MPU_ACCESS_VIOLATION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_CPU0_PFLASH0_READ_PATH_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_DMA_SRI_ECC_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_FSI_FLASH_STORED_CONFIGURATION_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_FSI_PFLASH_ECC_OR_EDC_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_FSP_ACTIVATION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_HSM_VOLTAGE_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_INT_EDC_CONFIGURATION_AND_DATA_PATH_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_MISC_SRAM_MONITOR_ERROR_CORRECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_MISC_SRAM_MONITOR_ERROR_DETECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_PMS_TEMPERATURE_OVERFLOW_OR_UNDERLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_PMS_VOLTAGE_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SAFETY_FLIP_FLOP_CORRECTABLE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SAFETY_FLIP_FLOP_UNCORRECTABLE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SAFETY_UNCORRECTABLE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SBCU_SPB_BUS_ERROR_EVENT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_EXTERNAL_EMERGENCY_STOP_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_LBIST_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_LBIST_TEST_MODE_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_LOCKSTEP_DUAL_RAIL_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_OSC_CLOCK_FREQUENCY_OUT_OF_RANGE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_PAD_HEATING_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_PLL_DCO_LOSS_LOCK_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_UNDER_OR_OVER_TEMPERATURE_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_WATCHDOG_TIME_OUT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SOFTWARE_ALARM0_WDGM_WDG_TIMEOUT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SOFTWARE_ALARM1_WDGM_WDG_SETTRIGGER_CONDITION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SRAM_MONITOR_ERROR_CORRECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SRAM_MONITOR_ERROR_DETECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SRI_EDC_PHASE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SRI_END_TO_END_EDC_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_SRI_XBAR0_BUS_ERROR_EVENT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_TIMER_0_TIME_OUT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_SMU_UNKNOWN_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_ARITHMETIC_OVERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_CALL_DEPTH_OVERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_CALL_DEPTH_UNDERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_CALL_STACK_UNDERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_CONTEXT_TYPE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_COPROCESSOR_TRAP_ASYNCHRONOUS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_DATA_ACCESS_SYNCHRONOUS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_DATA_ACESS_ASYNCHRONOUS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_DATA_ADDRESS_ALIGN_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_DATA_MEMORY_INTEGRITY_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_FREE_CONTEXT_LIST_DEPLETION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_FREE_CONTEXT_LIST_UNDERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_ILLEGAL_OPCODE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_INVALID_LOCAL_MEMORY_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_INVALID_OPERAND_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_NESTING_ERRORE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_NMI_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_PROGRAM_FETCH_SYNCHRONOUS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_PROGRAM_MEMORY_INTEGRITY_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_STICKY_ARITHMETIC_OVERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_TEMPORAL_ASYNCHRONOUS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_UNIMPLEMENTED_OPCODE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_VIRTUAL_ADDRESS_FILL_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_TRAP_VIRTUAL_ADDRESS_PROTECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus);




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
#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Func_FiMFID_ASSIST_CUTOFF_GetFunctionPermission_CpApErrorReaction(Boolean* Permission)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = FiM_GetFunctionPermission(1, Permission); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Func_FiMFID_ASSIST_FADEOUT_GetFunctionPermission_CpApErrorReaction(Boolean* Permission)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = FiM_GetFunctionPermission(2, Permission); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Func_FiMFID_ASSIST_LIMPHOME_GetFunctionPermission_CpApErrorReaction(Boolean* Permission)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = FiM_GetFunctionPermission(3, Permission); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Func_FiMFID_WLP_ON_YELLOW_GetFunctionPermission_CpApErrorReaction(Boolean* Permission)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = FiM_GetFunctionPermission(6, Permission); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Func_FiMFID_PRE_OFF_GetFunctionPermission_CpApErrorReaction(Boolean* Permission)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = FiM_GetFunctionPermission(4, Permission); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Func_FiMFID_WLP_ON_RED_GetFunctionPermission_CpApErrorReaction(Boolean* Permission)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = FiM_GetFunctionPermission(5, Permission); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Cdd_ClearDTC_CpApErrorReaction(UInt32 DTC, Dem_DTCFormatType DTCFormat, Dem_DTCOriginType DTCOrigin)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_ClearDTC(DTC, DTCFormat, DTCOrigin); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_ACCESS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(106, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_CALLEVEL_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(82, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_CORE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(101, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_DISABLEDINT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(93, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_ID_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(83, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_ILLEGAL_ADDRESS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(91, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_INTERFERENCE_DEADLOCK_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(102, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_LIMIT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(84, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_MISSINGEND_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(92, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_NESTING_DEADLOCK_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(103, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_NOFUNC_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(85, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_PARAM_POINTER_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(105, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_ARRIVAL_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(100, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_EXCEPTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(98, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_LOCKED_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(97, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_MEMORY_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(95, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_RATE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(99, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_PROTECTION_TIME_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(96, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_RATE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(90, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_RESOURCE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(86, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_SERVICEID_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(89, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_SPINLOCK_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(104, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_STACKFAULT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(94, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_STATE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(87, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_OS_VALUE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(88, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_ERROR_TASK_BUDGET_OVRRUN_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(46, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXDTSRESULT_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(57, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXFWCHECK_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(51, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXLBIST_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(49, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXMONBIST_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(50, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXREGMON_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(55, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXSFRTST_CMPTEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(52, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXSFRTST_CRCTEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(53, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXSMUALIVEALARM_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(54, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_HTXVMTMBIST_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(56, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_SWDGM_SERVICE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(48, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_TSTM_INIT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(43, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_TSTM_RUNTIME_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(47, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_TSTM_STARTUP_TEST_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(44, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SAFETPACK_TSTM_SWITCH_TO_RUN_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(45, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_ACCESS_ENABLE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(39, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_CAN_SRAM_MONITOR_ERROR_CORRECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(10, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_CAN_SRAM_MONITOR_ERROR_DETECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(11, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_CCU_BACKUP_CLOCK_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(19, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_CCU_SAFETY_CORRECTABLE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(37, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_CONVERTER0_PHASE_SYNCHRONIZER_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(41, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_CPU0_EXCEPTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(7, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_CPU0_LOCKSTEP_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(1, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_CPU0_MPU_ACCESS_VIOLATION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(2, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_CPU0_PFLASH0_READ_PATH_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(3, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_DMA_SRI_ECC_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(28, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_FSI_FLASH_STORED_CONFIGURATION_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(17, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_FSI_PFLASH_ECC_OR_EDC_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(16, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_FSP_ACTIVATION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(36, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_HSM_VOLTAGE_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(32, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_INT_EDC_CONFIGURATION_AND_DATA_PATH_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(27, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_MISC_SRAM_MONITOR_ERROR_CORRECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(12, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_MISC_SRAM_MONITOR_ERROR_DETECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(13, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_PMS_TEMPERATURE_OVERFLOW_OR_UNDERLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(30, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_PMS_VOLTAGE_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(31, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SAFETY_FLIP_FLOP_CORRECTABLE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(9, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SAFETY_FLIP_FLOP_UNCORRECTABLE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(8, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SAFETY_UNCORRECTABLE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(38, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SBCU_SPB_BUS_ERROR_EVENT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(15, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_EXTERNAL_EMERGENCY_STOP_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(24, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_LBIST_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(21, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_LBIST_TEST_MODE_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(26, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_LOCKSTEP_DUAL_RAIL_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(23, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_OSC_CLOCK_FREQUENCY_OUT_OF_RANGE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(18, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_PAD_HEATING_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(25, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_PLL_DCO_LOSS_LOCK_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(20, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_UNDER_OR_OVER_TEMPERATURE_ALARM_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(29, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SCU_WATCHDOG_TIME_OUT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(22, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SOFTWARE_ALARM0_WDGM_WDG_TIMEOUT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(33, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SOFTWARE_ALARM1_WDGM_WDG_SETTRIGGER_CONDITION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(34, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SRAM_MONITOR_ERROR_CORRECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(5, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SRAM_MONITOR_ERROR_DETECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(4, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SRI_EDC_PHASE_ERROR_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(40, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SRI_END_TO_END_EDC_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(6, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_SRI_XBAR0_BUS_ERROR_EVENT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(14, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_TIMER_0_TIME_OUT_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(35, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_SMU_UNKNOWN_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(42, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_ARITHMETIC_OVERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(70, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_CALL_DEPTH_OVERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(76, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_CALL_DEPTH_UNDERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(77, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_CALL_STACK_UNDERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(79, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_CONTEXT_TYPE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(80, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_COPROCESSOR_TRAP_ASYNCHRONOUS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(66, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_DATA_ACCESS_SYNCHRONOUS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(64, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_DATA_ACESS_ASYNCHRONOUS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(65, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_DATA_ADDRESS_ALIGN_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(61, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_DATA_MEMORY_INTEGRITY_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(68, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_FREE_CONTEXT_LIST_DEPLETION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(75, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_FREE_CONTEXT_LIST_UNDERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(78, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_ILLEGAL_OPCODE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(58, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_INVALID_LOCAL_MEMORY_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(62, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_INVALID_OPERAND_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(60, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_NESTING_ERRORE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(81, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_NMI_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(72, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_PROGRAM_FETCH_SYNCHRONOUS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(63, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_PROGRAM_MEMORY_INTEGRITY_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(67, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_STICKY_ARITHMETIC_OVERFLOW_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(71, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_TEMPORAL_ASYNCHRONOUS_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(69, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_UNIMPLEMENTED_OPCODE_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(59, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_VIRTUAL_ADDRESS_FILL_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(73, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_TRAP_VIRTUAL_ADDRESS_PROTECTION_FAILURE_SetEventStatus_CpApErrorReaction(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(74, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"










/* Measurement and Calibration */
#define RTE_CpApErrorReaction_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
const IdtErrorReation_Con * Rte_CData_CpApErrorReaction_CptErrorReation_Con(void)
{
    const IdtErrorReation_Con * rtn;
    rtn = (const IdtErrorReation_Con *)(&Rte_CalInitRam_DEFAULT.PEGs_CpApErrorReaction_Default.CptErrorReation_Con);
    return rtn;
}
#define RTE_CpApErrorReaction_STOP_SEC_CODE_DEFAULT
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

