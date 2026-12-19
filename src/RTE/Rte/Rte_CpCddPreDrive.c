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
 * @file              : Rte_CpCddPreDrive.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:12
 * @customer          : iSoft
 * @description       : RTE implementation for CpCddPreDrive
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
#include "Rte_CpCddPreDrive.h"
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
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_ALARM_DISABLE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_FREQ_OVERFREQ_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_FREQ_UNDERFREQ_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_UPHASE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_VPHASE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_WPHASE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_NDIAG_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_CHECKSUM_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_MESSAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_TIMEOUT_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_WRITE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VB_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCCOP_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCCOP_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCC_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCPH_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus);
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetDriverFaultSt_CtCddPreDrive(void);


/* Sender-Receive */
void Rte_SR_CtCddPreDrive_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status);


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define RTE_CpCddPreDrive_START_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_CtCddPreDrive_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
#define RTE_CpCddPreDrive_STOP_SEC_VAR_CLEARED_8_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/











/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */
/* Client-Server */
#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_ALARM_DISABLE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(146, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_FREQ_OVERFREQ_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(151, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_FREQ_UNDERFREQ_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(150, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_UPHASE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(149, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_VPHASE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(148, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_WPHASE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(147, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(168, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(166, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(164, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(162, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(160, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(158, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(169, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(167, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(165, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(163, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_HIGH_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(161, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_LOW_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(159, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_NDIAG_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(141, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_CHECKSUM_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(143, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_MESSAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(145, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_TIMEOUT_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(142, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_WRITE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(144, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(152, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VB_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(157, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCCOP_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(153, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCCOP_UNDERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(154, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCC_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(156, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCPH_OVERVOLTAGE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(155, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(170, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_ONE_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(171, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_TWO_FAILURE_SetEventStatus_CtCddPreDrive(Dem_EventStatusType EventStatus)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = Dem_SetEventStatus(172, EventStatus); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
/* PRQA S 3673, 3677, 3678 ++ */ /* VL_Rte_ParamNoConst */
Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetDriverFaultSt_CtCddPreDrive(void)
{
    Std_ReturnType result = RTE_E_OK;
    

    if (RTE_STATE_RTE_INIT == Rte_State)
    {
        result = PpIoHwAbServer_IoHwAb_GetDriverFaultSt(); /* PRQA S 3639 */ /* VL_Rte_ArrayQualifier */
    }
    else
    {
        result = RTE_E_TIMEOUT;
    }

    return result;
}
/* PRQA S 3673, 3677 -- */
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

















/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
/* Rte SR Function */
#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtCddPreDrive(uint8 * data)
{
    RTE_ENTER_INTERNAL_INTRACORE;
    *data = Rte_PiStateMachineOutput_StateMachine_SystemMode_u8p0_0_DEFAULT;
    RTE_EXIT_INTERNAL_INTRACORE;
    return Rte_CtCddPreDrive_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status;
}
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
#define RTE_CpCddPreDrive_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"
void Rte_SR_CtCddPreDrive_PpStateMachineOutput_StateMachine_SystemMode_u8p0_RxHandle(Std_ReturnType status)
{
    Rte_CtCddPreDrive_PpStateMachineOutput_StateMachine_SystemMode_u8p0_status = status;
}
#define RTE_CpCddPreDrive_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"


/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

