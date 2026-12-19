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
 * @file              : CpSaTos.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpSaTos implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpSaTos.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtSaTos_1ms_START_SEC_CODE_DEFAULT
#include "CpSaTos_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtSaTos_1ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 1ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_HandTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10(uint16 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpTosOutput_Tos_HandTorqueAngle_s16p4(sint16);
 *  Std_ReturnType Rte_Write_PpTosOutput_Tos_HandTorque_InterCom_s16p10(sint16);
 *  Std_ReturnType Rte_Write_PpTosOutput_Tos_HandTorque_s16p10(sint16);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtTos_Con Rte_CData_CptTos_Con();

*************************************************************************************************************************/

void RCtSaTos_1ms(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtSaTos_1ms_STOP_SEC_CODE_DEFAULT
#include "CpSaTos_MemMap.h"

#define RCtSaTos_CheckDiag_START_SEC_CODE_DEFAULT
#include "CpSaTos_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtSaTos_CheckDiag
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 1ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0(uint8 *);

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENSOR_VOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1CRCI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1FDI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1FRI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1NNI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1NVI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1WDI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T1WSI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2CRCI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2FDI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2FRI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2NNI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2NVI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2WDI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SENT_T2WSI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SIGNALS_SYSTEM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SIGNALVALUE_T1XB_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SIGNALVALUE_T2XB_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_SYNCHRONICITY_T1XBT2XB_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_TIMEOUT_T1XB_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_TIMEOUT_T2XB_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TOS_UNKNOWN_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtTos_Con Rte_CData_CptTos_Con();

*************************************************************************************************************************/

void RCtSaTos_CheckDiag(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtSaTos_CheckDiag_STOP_SEC_CODE_DEFAULT
#include "CpSaTos_MemMap.h"

#define RCtSaTos_Init_START_SEC_CODE_DEFAULT
#include "CpSaTos_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtSaTos_Init
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on InitEvent run just once
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10(uint16 *);

*************************************************************************************************************************/

void RCtSaTos_Init(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtSaTos_Init_STOP_SEC_CODE_DEFAULT
#include "CpSaTos_MemMap.h"

