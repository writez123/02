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
 * @file              : CpCddMotPos.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpCddMotPos implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpCddMotPos.h"
/* Start of user include file section */
#include "CpCddMotPos.h"
/* End of user include file section */


#define PpMotPosService_MotPos_CalibrationDataReadFromE2Prom_START_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotPosService_MotPos_CalibrationDataReadFromE2Prom
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpMotPosService_MotPos_CalibrationDataReadFromE2Prom(IdtMotorPosCalData* MotPosCalData)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotPos_CalibrationDataReadFromE2Prom(MotPosCalData);

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpMotPosService_MotPos_CalibrationDataReadFromE2Prom_STOP_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"

#define PpMotPosService_MotPos_CalibrationPositionOffset_START_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotPosService_MotPos_CalibrationPositionOffset
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteMotorPosition(const IdtMotorPosCalData*);
 *    ***************************
 *    Return application errors:
 *     - NVM_IS_NOT_OK    2U
 *     - NVM_IS_OK    1U
 *     - NVM_IS_PENDING    3U
 *    ***************************

 *  ***************************
 *  The server application errors:
 *   - MotPos_Failure    2U
 *   - MotPos_Ok    1U
 *   - MotPos_Pending    3U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpMotPosService_MotPos_CalibrationPositionOffset(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    retValue = CpCddMotPos_CalibrationPositionOffset();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpMotPosService_MotPos_CalibrationPositionOffset_STOP_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"

#define PpMotPosService_MotPos_CalibrationPositionSensor_START_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotPosService_MotPos_CalibrationPositionSensor
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *   - MotPos_Failure    2U
 *   - MotPos_Ok    1U
 *   - MotPos_Pending    3U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpMotPosService_MotPos_CalibrationPositionSensor(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    retValue = CpCddMotPos_CalibrationPositionSensor();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpMotPosService_MotPos_CalibrationPositionSensor_STOP_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"

#define PpMotPosService_MotPos_GetFilteredSpeedRpm_START_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotPosService_MotPos_GetFilteredSpeedRpm
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpMotPosService_MotPos_GetFilteredSpeedRpm(sint16* SpeedRpm)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotPos_GetFilteredSpeedRpm(SpeedRpm);

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpMotPosService_MotPos_GetFilteredSpeedRpm_STOP_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"

#define PpMotPosService_MotPos_GetPosition_START_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotPosService_MotPos_GetPosition
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpMotPosService_MotPos_GetPosition(float32* ElectricAngle)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotPos_GetPosition(ElectricAngle);

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpMotPosService_MotPos_GetPosition_STOP_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"

#define PpMotPosService_MotPos_SamplePosition_START_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotPosService_MotPos_SamplePosition
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpMotPosService_MotPos_SamplePosition(float32* ElectricAngleFocPtr)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotPos_SamplePosition(ElectricAngleFocPtr);

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpMotPosService_MotPos_SamplePosition_STOP_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"

#define RCtCddMotPos_CheckDiag_START_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtCddMotPos_CheckDiag
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 2ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_ALL_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_ALL_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_A_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_A_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_B_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTPOS_CHANNEL_B_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_NOT_OK_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTPOS_POSITION_STUDY_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTPOS_TIMEOUT_SYNC_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTPOS_UNKNOWN_ONE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTPOS_UNKNOWN_TWO_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

*************************************************************************************************************************/

void RCtCddMotPos_CheckDiag(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotPos_CheckDiag();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtCddMotPos_CheckDiag_STOP_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"

#define RCtCddMotPos_Init_START_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtCddMotPos_Init
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on InitEvent run just once
 *************************************************************************************************************************
 *
*************************************************************************************************************************/

void RCtCddMotPos_Init(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotPos_Init();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtCddMotPos_Init_STOP_SEC_CODE_DEFAULT
#include "CpCddMotPos_MemMap.h"

