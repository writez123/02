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
 * @file              : CpCddPmic.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpCddPmic implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpCddPmic.h"
/* Start of user include file section */
#include "pmic.h"
/* End of user include file section */


#define PpPmicService_Pmic_CfgInit_START_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpPmicService_Pmic_CfgInit
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *   - PMIC_FAIL    2U
 *   - PMIC_OK    1U
 *   - PMIC_PENDING    3U
 *   - PMIC_UNKNOWN    4U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpPmicService_Pmic_CfgInit(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/
#if 0
    Pmic_Init();
#else
    retValue = (Std_ReturnType)Pmic_CfgInit();
#endif


    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpPmicService_Pmic_CfgInit_STOP_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"

#define PpPmicService_Pmic_CheckSelfTest_START_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpPmicService_Pmic_CheckSelfTest
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *   - PMIC_FAIL    2U
 *   - PMIC_OK    1U
 *   - PMIC_PENDING    3U
 *   - PMIC_UNKNOWN    4U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpPmicService_Pmic_CheckSelfTest(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/
#if 0
    retValue = Check_Byself();
#else
    retValue = (Std_ReturnType)Pmic_CheckSelfTest();
#endif

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpPmicService_Pmic_CheckSelfTest_STOP_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"

#define PpPmicService_Pmic_ClearFault_START_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpPmicService_Pmic_ClearFault
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *   - PMIC_FAIL    2U
 *   - PMIC_OK    1U
 *   - PMIC_PENDING    3U
 *   - PMIC_UNKNOWN    4U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpPmicService_Pmic_ClearFault(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/
#if 0
    retValue = Clear_ABIST();
#else
    retValue = (Std_ReturnType)Pmic_ClearFault();
#endif

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpPmicService_Pmic_ClearFault_STOP_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"

#define PpPmicService_Pmic_InitVal_START_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpPmicService_Pmic_InitVal
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpPmicService_Pmic_InitVal(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/
#if 0
    Pmic_Initval();
#else
    Pmic_InitVal();
#endif



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpPmicService_Pmic_InitVal_STOP_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"

#define PpPmicService_Pmic_SetFlashMode_START_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpPmicService_Pmic_SetFlashMode
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpPmicService_Pmic_SetFlashMode(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/
    Go_to_test();



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpPmicService_Pmic_SetFlashMode_STOP_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"

#define PpPmicService_Pmic_SetNormalMode_START_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpPmicService_Pmic_SetNormalMode
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_FlipWdtIn();
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_WriteWdtInLow();

 *  ***************************
 *  The server application errors:
 *   - PMIC_FAIL    2U
 *   - PMIC_OK    1U
 *   - PMIC_PENDING    3U
 *   - PMIC_UNKNOWN    4U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpPmicService_Pmic_SetNormalMode(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/
#if 0
    retValue = Pmic_Work();
#else
    retValue = (Std_ReturnType)Pmic_SetNormalMode();
#endif



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpPmicService_Pmic_SetNormalMode_STOP_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"

#define RCtCddPmic_CheckDiag_START_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtCddPmic_CheckDiag
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 5ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0(uint8 *);

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_3V3_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_3V3_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_CHIP_LOCKOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_CHIP_SELFTEST_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_NPOR_PIN_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_POE_PIN_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_PORT_OUTPUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_CHECKSUM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_MESSAG_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_SPI_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_VSYNC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_UNKNOWN_ONE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_UNKNOWN_TWO_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_V5A_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_V5A_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_V5B_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_V5B_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_V5CAN_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_V5P_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_V5P_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_VCC_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_VCC_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_VCP_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_VCP_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_VDD_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_VDD_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_VREG_OUTPUT_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_VREG_OUTPUT_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_WATCHDOG_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_WDIN_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PMIC_WDIN_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicDiagSt();
 *    ***************************
 *    Return application errors:
 *     - IoHwAb_HIGH    1U
 *     - IoHwAb_LOW    2U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPmicFFnSt();
 *    ***************************
 *    Return application errors:
 *     - IoHwAb_HIGH    1U
 *     - IoHwAb_LOW    2U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt();
 *    ***************************
 *    Return application errors:
 *     - IoHwAb_HIGH    1U
 *     - IoHwAb_LOW    2U
 *    ***************************

*************************************************************************************************************************/

void RCtCddPmic_CheckDiag(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/
    Pmic_CheckDiag();


    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtCddPmic_CheckDiag_STOP_SEC_CODE_DEFAULT
#include "CpCddPmic_MemMap.h"

