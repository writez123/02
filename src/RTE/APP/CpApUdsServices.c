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
 * @file              : CpApUdsServices.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-11-02 15:16:16
 * @customer          : iSoft
 * @description       : CpApUdsServices implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApUdsServices.h"
/* Start of user include file section */
/* End of user include file section */


#define DcmReset_Runnable_START_SEC_CODE_DEFAULT
#include "CpApUdsServices_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: DcmReset_Runnable
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== Mode interfaces ========================================= *
 *  Mode Access
 *  --------------------------------
 *  UInt8 Rte_Mode_DcmEcuReset_DcmEcuReset();
 *    **************************
 *    Modes of DcmEcuReset:
 *     RTE_TRANSITION_DcmEcuReset 7U 
 *    - RTE_MODE_DcmEcuReset_NONE 0U
 *    - RTE_MODE_DcmEcuReset_HARD 1U
 *    - RTE_MODE_DcmEcuReset_KEYONOFF 2U
 *    - RTE_MODE_DcmEcuReset_SOFT 3U
 *    - RTE_MODE_DcmEcuReset_JUMPTOBOOTLOADER 4U
 *    - RTE_MODE_DcmEcuReset_JUMPTOSYSSUPPLIERBOOTLOADER 5U
 *    - RTE_MODE_DcmEcuReset_EXECUTE 6U
 *    ***************************

*************************************************************************************************************************/

void DcmReset_Runnable(void)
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


#define DcmReset_Runnable_STOP_SEC_CODE_DEFAULT
#include "CpApUdsServices_MemMap.h"

#define RCtApUdsServices_100ms_START_SEC_CODE_DEFAULT
#include "CpApUdsServices_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApUdsServices_100ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 100ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_Dcm_DcmEnableDTCSetting(UInt32, Dem_DTCKindType);
 *    ***************************
 *    Return application errors:
 *     - DEM_CONTROL_DTC_SETTING_N_OK    1U
 *     - DEM_CONTROL_DTC_WRONG_DTCGROUP    2U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EnableCond_DemCondition_0x85_Disable_SetEnableCondition(Boolean);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

*************************************************************************************************************************/

void RCtApUdsServices_100ms(void)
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


#define RCtApUdsServices_100ms_STOP_SEC_CODE_DEFAULT
#include "CpApUdsServices_MemMap.h"

#define Rte_DiagCondition_Rte_DiagPreConditionCheck_START_SEC_CODE_DEFAULT
#include "CpApUdsServices_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: Rte_DiagCondition_Rte_DiagPreConditionCheck
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6(uint16 *);

 *  ***************************
 *  The server application errors:
 *   - E_NOT_OK    1U
 *   - E_OK    0U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType Rte_DiagCondition_Rte_DiagPreConditionCheck(uint8 SID, uint8 SubFunction)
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


#define Rte_DiagCondition_Rte_DiagPreConditionCheck_STOP_SEC_CODE_DEFAULT
#include "CpApUdsServices_MemMap.h"

