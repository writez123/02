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
 * @file              : CpApActRet.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApActRet implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApActRet.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtApActRet_Function_START_SEC_CODE_DEFAULT
#include "CpApActRet_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApActRet_Function
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 2ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6(uint16 *);
 *  Std_ReturnType Rte_Read_PpDMSOutput_DMS_StyleSelect_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpLacCalOutput_LacCal_ActiveReturnFactor_u16p10(uint16 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpActRetOutput_ActRet_CompTorque_s16p10(sint16);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtActRet_Con Rte_CData_CptActRet_Con();
 *  IdtActRet_HandTorqueAxis_s16p10 Rte_CData_CptActRet_HandTorqueAxis_s16p10();
 *  IdtActRet_HandTorqueRedFactorTable_s16p10 Rte_CData_CptActRet_HandTorqueRedFactorTable_s16p10();
 *  IdtActRet_LimitCompTorqueTable_s16p10 Rte_CData_CptActRet_LimitCompTorqueTable_s16p10();
 *  IdtActRet_SteeringAngleAxis_s16p4 Rte_CData_CptActRet_SteeringAngleAxis_s16p4();
 *  IdtActRet_TargetReturnKpMap_2d_u16p10 Rte_CData_CptActRet_TargetReturnKpMap_u16p10_M1();
 *  IdtActRet_TargetReturnKpMap_2d_u16p10 Rte_CData_CptActRet_TargetReturnKpMap_u16p10_M2();
 *  IdtActRet_TargetReturnKpMap_2d_u16p10 Rte_CData_CptActRet_TargetReturnKpMap_u16p10_M3();
 *  IdtActRet_TargetReturnSpeedMap_2d_u16p3 Rte_CData_CptActRet_TargetReturnSpeedMap_u16p3_M1();
 *  IdtActRet_TargetReturnSpeedMap_2d_u16p3 Rte_CData_CptActRet_TargetReturnSpeedMap_u16p3_M2();
 *  IdtActRet_TargetReturnSpeedMap_2d_u16p3 Rte_CData_CptActRet_TargetReturnSpeedMap_u16p3_M3();
 *  IdtActRet_VehicleSpeedAxis_u16p6 Rte_CData_CptActRet_VehicleSpeedAxis_u16p6();

*************************************************************************************************************************/

void RCtApActRet_Function(void)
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


#define RCtApActRet_Function_STOP_SEC_CODE_DEFAULT
#include "CpApActRet_MemMap.h"

