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
 * @file              : CpApTempCtrl.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApTempCtrl implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApTempCtrl.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtApTempCtrl_Function_START_SEC_CODE_DEFAULT
#include "CpApTempCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApTempCtrl_Function
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 10ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_McuPmsTemp_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_McuScuTemp_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_Mos1Temp_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_Mos2Temp_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10(uint16);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtTempCtrl_Con Rte_CData_CptTempCtrl_Con();
 *  IdtTempCtrl_EstTargetReductionFacTable_u16p10 Rte_CData_CptTempCtrl_EstTargetReductionFacTable_u16p10();
 *  IdtTempCtrl_EstTempAxis_s16p3 Rte_CData_CptTempCtrl_EstTempAxis_s16p3();
 *  IdtTempCtrl_MCUTargetReductionFacTable_u16p10 Rte_CData_CptTempCtrl_MCUTargetReductionFacTable_u16p10();
 *  IdtTempCtrl_MCUTempAxis_s16p3 Rte_CData_CptTempCtrl_MCUTempAxis_s16p3();
 *  IdtTempCtrl_MOSTargetReductionFacTable_u16p10 Rte_CData_CptTempCtrl_MOSTargetReductionFacTable_u16p10();
 *  IdtTempCtrl_MOSTempAxis_s16p3 Rte_CData_CptTempCtrl_MOSTempAxis_s16p3();
 *  IdtTempCtrl_TempEst Rte_CData_CptTempCtrl_TempEst();

*************************************************************************************************************************/

void RCtApTempCtrl_Function(void)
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


#define RCtApTempCtrl_Function_STOP_SEC_CODE_DEFAULT
#include "CpApTempCtrl_MemMap.h"

