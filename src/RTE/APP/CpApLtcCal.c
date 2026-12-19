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
 * @file              : CpApLtcCal.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApLtcCal implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApLtcCal.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtApLtcCal_10ms_START_SEC_CODE_DEFAULT
#include "CpApLtcCal_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApLtcCal_10ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 10ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6(uint16 *);
 *  Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_FunctionActive_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_FunctionRampedIn_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_TargetSteeringTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10(sint16);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtLtcCalCon Rte_CData_CptLtcCalCon();
 *  IdtLtcCal_AssisMotTorqueLimit_u16p10 Rte_CData_CptLtcCal_AssisMotTorqueLimit_u16p10();
 *  IdtLtcCal_AssisMotTorqueMap_s16p10 Rte_CData_CptLtcCal_AssisMotTorqueMap_s16p10();
 *  IdtLtcCal_BoostFactor_u16p10 Rte_CData_CptLtcCal_BoostFactor_u16p10();
 *  IdtLtcCal_BoostMotTorqueLimit_u16p10 Rte_CData_CptLtcCal_BoostMotTorqueLimit_u16p10();
 *  IdtLtcCal_RequestTorqueAxis_u16p10 Rte_CData_CptLtcCal_RequestTorqueAxis_u16p10();
 *  CptLtcCal_VehicleSpeedAxis_u16p6 Rte_CData_CptLtcCal_VehicleSpeedAxis_u16p6();

*************************************************************************************************************************/

void RCtApLtcCal_10ms(void)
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


#define RCtApLtcCal_10ms_STOP_SEC_CODE_DEFAULT
#include "CpApLtcCal_MemMap.h"

