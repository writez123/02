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
 * @file              : CpCddPreDrive.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpCddPreDrive implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpCddPreDrive.h"
/* Start of user include file section */
#include "prdrv_sz9310.h"
/* End of user include file section */


#define PpPreDriveService_PreDrive_CfgInit_START_SEC_CODE_DEFAULT
#include "CpCddPreDrive_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpPreDriveService_PreDrive_CfgInit
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *   - PREDRIVE_FAIL    2U
 *   - PREDRIVE_OK    1U
 *   - PREDRIVE_PENDING    3U
 *   - PREDRIVE_UNKNOWM    4U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpPreDriveService_PreDrive_CfgInit(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    if (PREDRV_OK == PreDriver_Init())
    {
        retValue = RTE_E_PiPreDriveService_PREDRIVE_OK;
    }
    else
    {
        retValue = RTE_E_PiPreDriveService_PREDRIVE_FAIL;
    }

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpPreDriveService_PreDrive_CfgInit_STOP_SEC_CODE_DEFAULT
#include "CpCddPreDrive_MemMap.h"

#define PpPreDriveService_PreDrive_CheckSelfTest_START_SEC_CODE_DEFAULT
#include "CpCddPreDrive_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpPreDriveService_PreDrive_CheckSelfTest
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *   - PREDRIVE_FAIL    2U
 *   - PREDRIVE_OK    1U
 *   - PREDRIVE_PENDING    3U
 *   - PREDRIVE_UNKNOWM    4U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpPreDriveService_PreDrive_CheckSelfTest(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;
    /* 自检结果(逐项通过/失败) */
    PreDriver_SelfTestReport_t PreDrive_CheckSelfTest_Report;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    /* 仅执行不开关功率管的安全自检项(AllowPowerStage = 0) */
    if (PREDRV_OK == PreDriver_SelfTest(PREDRV_SELFTEST_SAFE_MASK, 0u, &PreDrive_CheckSelfTest_Report))
    {
        retValue = RTE_E_OK;
    }
    else
    {
        retValue = RTE_E_PiPreDriveService_PREDRIVE_FAIL;
    }

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpPreDriveService_PreDrive_CheckSelfTest_STOP_SEC_CODE_DEFAULT
#include "CpCddPreDrive_MemMap.h"

#define PpPreDriveService_PreDrive_ClearFault_START_SEC_CODE_DEFAULT
#include "CpCddPreDrive_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpPreDriveService_PreDrive_ClearFault
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *   - PREDRIVE_FAIL    2U
 *   - PREDRIVE_OK    1U
 *   - PREDRIVE_PENDING    3U
 *   - PREDRIVE_UNKNOWM    4U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpPreDriveService_PreDrive_ClearFault(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    if (PREDRV_OK == PreDriver_ResetFaultLatch())
    {
        retValue = RTE_E_OK;
    }
    else
    {
        retValue = RTE_E_PiPreDriveService_PREDRIVE_FAIL;
    }

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpPreDriveService_PreDrive_ClearFault_STOP_SEC_CODE_DEFAULT
#include "CpCddPreDrive_MemMap.h"

#define PpPreDriveService_PreDrive_InitVal_START_SEC_CODE_DEFAULT
#include "CpCddPreDrive_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpPreDriveService_PreDrive_InitVal
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpPreDriveService_PreDrive_InitVal(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    /* 确保预驱输出关断(未初始化时驱动内部返回 PREDRV_ERR_STATE，忽略) */
    (void)PreDriver_EnableOutput(0u);

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpPreDriveService_PreDrive_InitVal_STOP_SEC_CODE_DEFAULT
#include "CpCddPreDrive_MemMap.h"

#define RCtCddPreDrive_CheckDiag_START_SEC_CODE_DEFAULT
#include "CpCddPreDrive_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtCddPreDrive_CheckDiag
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
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_ALARM_DISABLE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_FREQ_OVERFREQ_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_FREQ_UNDERFREQ_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_UPHASE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_VPHASE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_INHIBITINPUT_WPHASE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_HIGH_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_U_LOW_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_HIGH_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_V_LOW_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_HIGH_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVDS_W_LOW_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_HIGH_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_U_LOW_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_HIGH_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_V_LOW_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_HIGH_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_MOSVGS_W_LOW_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_NDIAG_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_CHECKSUM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_MESSAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_SPI_WRITE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VB_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCCOP_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCCOP_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCC_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_VCPH_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_ONE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_PREDRIVE_UNKNOWN_TWO_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetDriverFaultSt();
 *    ***************************
 *    Return application errors:
 *     - IoHwAb_HIGH    1U
 *     - IoHwAb_LOW    2U
 *    ***************************

*************************************************************************************************************************/

void RCtCddPreDrive_CheckDiag(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    /* 诊断快照(状态、Diag0/1/2、Verify0/1、故障汇总与建议动作) */
    PreDriver_DiagInfo_t PreDrive_CheckDiag_Info;

    (void)PreDriver_Diag(&PreDrive_CheckDiag_Info);

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtCddPreDrive_CheckDiag_STOP_SEC_CODE_DEFAULT
#include "CpCddPreDrive_MemMap.h"

