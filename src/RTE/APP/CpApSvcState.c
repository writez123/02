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
 * @file              : CpApSvcState.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApSvcState implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApSvcState.h"
/* Start of user include file section */
/* End of user include file section */


#define CpApSvcState_Init_START_SEC_CODE_DEFAULT
#include "CpApSvcState_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: CpApSvcState_Init
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on InitEvent run just once
 *************************************************************************************************************************
 *
*************************************************************************************************************************/

void CpApSvcState_Init(void)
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


#define CpApSvcState_Init_STOP_SEC_CODE_DEFAULT
#include "CpApSvcState_MemMap.h"

#define RCtApSvcState_10ms_START_SEC_CODE_DEFAULT
#include "CpApSvcState_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApSvcState_10ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 10ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6(uint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VibrationCtrlRequst_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VibrationLevelRequst_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10(uint16 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpSvcStateOutput_SvcState_FunctionRampedIn_flag(boolean);
 *  Std_ReturnType Rte_Write_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0(uint16);
 *  Std_ReturnType Rte_Write_PpSvcStateOutput_SvcState_SvcState_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpSvcStateOutput_SvcState_VibrationElapsedTime_u16p0(uint16);
 *  Std_ReturnType Rte_Write_PpSvcStateOutput_SvcState_VibrationLevel_u8p0(uint8);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtSvcStateCon Rte_CData_CptSvcStateCon();

*************************************************************************************************************************/

void RCtApSvcState_10ms(void)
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


#define RCtApSvcState_10ms_STOP_SEC_CODE_DEFAULT
#include "CpApSvcState_MemMap.h"

