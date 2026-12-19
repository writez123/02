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
 * @file              : CpSaTas.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpSaTas implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpSaTas.h"
/* Start of user include file section */
/* End of user include file section */


#define PpTasService_Tas_CleanAngle_START_SEC_CODE_DEFAULT
#include "CpSaTas_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpTasService_Tas_CleanAngle
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtTas_Con Rte_CData_CptTas_Con();

 *  ***************************
 *  The server application errors:
 *   - TAS_TS_NOT_OK    2U
 *   - TAS_TS_OK    1U
 *   - TAS_TS_PENDING    3U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpTasService_Tas_CleanAngle(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpTasService_Tas_CleanAngle_STOP_SEC_CODE_DEFAULT
#include "CpSaTas_MemMap.h"

#define PpTasService_Tas_StudyAngle_START_SEC_CODE_DEFAULT
#include "CpSaTas_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpTasService_Tas_StudyAngle
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteSteeringAngle(sint16);
 *    ***************************
 *    Return application errors:
 *     - NVM_IS_NOT_OK    2U
 *     - NVM_IS_OK    1U
 *     - NVM_IS_PENDING    3U
 *    ***************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtTas_Con Rte_CData_CptTas_Con();

 *  ***************************
 *  The server application errors:
 *   - TAS_TS_NOT_OK    2U
 *   - TAS_TS_OK    1U
 *   - TAS_TS_PENDING    3U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpTasService_Tas_StudyAngle(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpTasService_Tas_StudyAngle_STOP_SEC_CODE_DEFAULT
#include "CpSaTas_MemMap.h"

#define RCtSaTas_1ms_START_SEC_CODE_DEFAULT
#include "CpSaTas_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtSaTas_1ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 1ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_SteeringAngle_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10(uint16 *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04(sint16 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpTasOutput_Tas_SteeringAngleRate_s16p3(sint16);
 *  Std_ReturnType Rte_Write_PpTasOutput_Tas_SteeringAngleSt_u16p0(uint16);
 *  Std_ReturnType Rte_Write_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4(sint16);
 *  Std_ReturnType Rte_Write_PpTasOutput_Tas_SteeringAngle_s16p4(sint16);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtTas_Con Rte_CData_CptTas_Con();

*************************************************************************************************************************/

void RCtSaTas_1ms(void)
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


#define RCtSaTas_1ms_STOP_SEC_CODE_DEFAULT
#include "CpSaTas_MemMap.h"

#define RCtSaTas_CheckDiag_START_SEC_CODE_DEFAULT
#include "CpSaTas_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtSaTas_CheckDiag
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
 *  Std_ReturnType Rte_Call_Event_ID_TAS_ANGLE_FOLLOW_ANGLE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_ANGLE_FOLLOW_T1XA_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_ANGLE_FOLLOW_T2XA_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_CUISOR_ANGLE_CALIBRATION_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_MECHANICAL_FAUITDIAG_FAULURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_MIDPOINT_CALIBRATION_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLECRCI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEFDI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEFRI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLENNI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLENVI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEWDI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SENT_ANGLEWSI_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALS_SYSTEM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALVALUE_ANGLE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALVALUE_T1XA_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SIGNALVALUE_T2XA_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SYNCHRONICITY_ERNIER_CHECK_FAULURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SYNCHRONIZATION_CURSOR_CHECK_FAULURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_TIMEOUT_ANGLE_FAULURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_TIMEOUT_T1XA_FAULURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_TIMEOUT_T2XA_FAULURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_UNKNOWN_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_TAS_SENSOR_VOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtTas_Con Rte_CData_CptTas_Con();

*************************************************************************************************************************/

void RCtSaTas_CheckDiag(void)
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


#define RCtSaTas_CheckDiag_STOP_SEC_CODE_DEFAULT
#include "CpSaTas_MemMap.h"

#define RCtSaTas_Init_START_SEC_CODE_DEFAULT
#include "CpSaTas_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtSaTas_Init
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on InitEvent run just once
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtTas_Con Rte_CData_CptTas_Con();

*************************************************************************************************************************/

void RCtSaTas_Init(void)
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


#define RCtSaTas_Init_STOP_SEC_CODE_DEFAULT
#include "CpSaTas_MemMap.h"

