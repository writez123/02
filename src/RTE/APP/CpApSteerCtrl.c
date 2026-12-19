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
 * @file              : CpApSteerCtrl.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApSteerCtrl implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApSteerCtrl.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtApSteerCtrl_Function_START_SEC_CODE_DEFAULT
#include "CpApSteerCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApSteerCtrl_Function
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 2ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6(uint16 *);
 *  Std_ReturnType Rte_Read_PpAssCtrlOutput_AssCtrl_HighFreqAssist_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpAssCtrlOutput_AssCtrl_LowFreqAssist_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10(sint16);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtSteerCtrlCon Rte_CData_CptSteerCtrl_Con();
 *  IdtSteerCtrl_LimitSteerTorqueTable_s16p10 Rte_CData_CptSteerCtrl_LimitSteerTorqueTable_s16p10();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseLFDen1_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseLFDen2_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseLFNum1_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseLFNum2_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseLeadDen1_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseLeadDen2_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseLeadDen3_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseLeadNum1_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseLeadNum2_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseLeadNum3_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseNotchDen1_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseNotchDen2_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseNotchDen3_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseNotchNum1_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseNotchNum2_s32p16();
 *  sint32 Rte_CData_CptSteerCtrl_PhaseNotchNum3_s32p16();
 *  IdtSteerCtrlVehicleSpeedAxis Rte_CData_CptSteerCtrl_VehicleSpeedAxis_u16p6();

*************************************************************************************************************************/

void RCtApSteerCtrl_Function(void)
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


#define RCtApSteerCtrl_Function_STOP_SEC_CODE_DEFAULT
#include "CpApSteerCtrl_MemMap.h"

