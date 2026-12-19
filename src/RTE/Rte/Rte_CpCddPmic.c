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
 * @file              : Rte_CpCddPmic.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:12
 * @customer          : iSoft
 * @description       : RTE implementation for CpCddPmic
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
#include "Rte_CpCddPmic.h"
#include "Rte_Dem.h"
#include "Rte_CpApStateMachine.h"
#include "Rte_CpCddIoHwAb.h"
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



extern boolean Rte_PiStateMachineOutput_StateMachine_AppEnable_flag_0_DEFAULT;
extern uint8 Rte_PiStateMachineOutput_StateMachine_SystemFault_flag_0_DEFAULT;
extern uint8 Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT;
extern boolean Rte_PiStateMachineOutput_StateMachine_UpDown_flag_0_DEFAULT;


/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
/* Client-Server */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_FlipWdtIn_CtCddPMIC(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_WriteWdtInLow_CtCddPMIC(void);
Std_ReturnType Rte_Call_Event_ID_PMIC_3V3_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_3V3_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_CHIP_LOCKOUT_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_CHIP_SELFTEST_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_NPOR_PIN_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_POE_PIN_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_PORT_OUTPUT_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_CHECKSUM_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_MESSAG_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_TIMEOUT_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5A_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5A_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5B_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5B_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5P_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_V5P_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VCC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VCC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VCP_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VCP_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VDD_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VDD_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VREG_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_VREG_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_WATCHDOG_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_WDIN_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PMIC_WDIN_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicDiagSt_CtCddPMIC(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicFFnSt_CtCddPMIC(void);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt_CtCddPMIC(void);


/* Sender-Receive */
void Rte_SR_CtCddPMIC_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpCddPmic_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtCddPMIC_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
#define RTE_CpCddPmic_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */
/* Client-Server */
#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_FlipWdtIn_CtCddPMIC(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpIoHwAbServer_IoHwAb_FlipWdtIn(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_WriteWdtInLow_CtCddPMIC(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        PpIoHwAbServer_IoHwAb_WriteWdtInLow(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_3V3_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(120, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_3V3_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(119, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_CHIP_LOCKOUT_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(107, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_CHIP_SELFTEST_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(111, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_NPOR_PIN_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(113, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_POE_PIN_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(112, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_PORT_OUTPUT_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(114, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_CHECKSUM_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(109, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_MESSAG_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(110, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_TIMEOUT_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(108, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(122, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(121, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(135, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(139, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(140, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_V5A_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(124, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_V5A_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(123, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_V5B_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(126, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_V5B_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(125, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(130, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(129, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_V5P_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(128, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_V5P_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(127, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_VCC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(132, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_VCC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(131, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_VCP_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(116, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_VCP_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(115, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_VDD_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(134, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_VDD_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(133, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_VREG_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(118, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_VREG_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(117, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_WATCHDOG_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(136, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_WDIN_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(137, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PMIC_WDIN_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPMIC(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(138, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicDiagSt_CtCddPMIC(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpIoHwAbServer_IoHwAb_GetPmicDiagSt(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicFFnSt_CtCddPMIC(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpIoHwAbServer_IoHwAb_GetPmicFFnSt(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt_CtCddPMIC(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpIoHwAbServer_IoHwAb_GetPoeSt(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

















/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtCddPMIC(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtCddPMIC_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
}
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddPmic_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtCddPMIC_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtCddPMIC_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status = status;
}
#define RTE_CpCddPmic_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

