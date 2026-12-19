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
 * @file              : CpApActDmp.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApActDmp implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApActDmp.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtApActDmp_Function_START_SEC_CODE_DEFAULT
#include "CpApActDmp_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApActDmp_Function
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
 *  Std_ReturnType Rte_Read_PpLacCalOutput_LacCal_ActiveDampingFactor_u16p10(uint16 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpActDmpOutput_ActDmp_CompTorque_s16p10(sint16);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtActDmp_Con Rte_CData_CptActDmp_Con();
 *  IdtActDmp_HandTorqueAxis_s16p10 Rte_CData_CptActDmp_HandTorqueAxis_s16p10();
 *  IdtActDmp_HandTorqueRedFactorTable_u16p10 Rte_CData_CptActDmp_HandTorqueRedFactorTable_u16p10_M1();
 *  IdtActDmp_HandTorqueRedFactorTable_u16p10 Rte_CData_CptActDmp_HandTorqueRedFactorTable_u16p10_M2();
 *  IdtActDmp_HandTorqueRedFactorTable_u16p10 Rte_CData_CptActDmp_HandTorqueRedFactorTable_u16p10_M3();
 *  IdtActDmp_IneriaDampingGainTable_s16p16 Rte_CData_CptActDmp_IneriaDampingGainTable_s16p16_M1();
 *  IdtActDmp_IneriaDampingGainTable_s16p16 Rte_CData_CptActDmp_IneriaDampingGainTable_s16p16_M2();
 *  IdtActDmp_IneriaDampingGainTable_s16p16 Rte_CData_CptActDmp_IneriaDampingGainTable_s16p16_M3();
 *  IdtCptActDmp_IneriaDampingHPFTable_u16p10 Rte_CData_CptActDmp_IneriaDampingHPFTable_u16p10_M1();
 *  IdtCptActDmp_IneriaDampingHPFTable_u16p10 Rte_CData_CptActDmp_IneriaDampingHPFTable_u16p10_M2();
 *  IdtCptActDmp_IneriaDampingHPFTable_u16p10 Rte_CData_CptActDmp_IneriaDampingHPFTable_u16p10_M3();
 *  IdtActDmp_IneriaDampingLPFTable_u16p10 Rte_CData_CptActDmp_IneriaDampingLPFTable_u16p10_M1();
 *  IdtActDmp_IneriaDampingLPFTable_u16p10 Rte_CData_CptActDmp_IneriaDampingLPFTable_u16p10_M2();
 *  IdtActDmp_IneriaDampingLPFTable_u16p10 Rte_CData_CptActDmp_IneriaDampingLPFTable_u16p10_M3();
 *  IdtActDmp_IneriaDampingLimitTable_u16p10 Rte_CData_CptActDmp_IneriaDampingLimitTable_u16p10();
 *  IdtActDmp_SteeringAngleAxis_s16p4 Rte_CData_CptActDmp_SteeringAngleAxis_s16p4();
 *  IdtActDmp_SteeringAngleRedFactorTable_2d_u16p10 Rte_CData_CptActDmp_SteeringAngleRedFactorTable_u16p10_M1();
 *  IdtActDmp_SteeringAngleRedFactorTable_2d_u16p10 Rte_CData_CptActDmp_SteeringAngleRedFactorTable_u16p10_M2();
 *  IdtActDmp_SteeringAngleRedFactorTable_2d_u16p10 Rte_CData_CptActDmp_SteeringAngleRedFactorTable_u16p10_M3();
 *  IdtActDmp_SteeringAngleSpeedAxis_u16p3 Rte_CData_CptActDmp_SteeringAngleSpeedAxis_u16p3();
 *  IdtActDmp_SteeringAngleSpeedBlendAxis_u16p3 Rte_CData_CptActDmp_SteeringAngleSpeedBlendAxis_u16p3();
 *  IdtActDmp_SteeringAngleSpeedBlendRateTable_u16p10 Rte_CData_CptActDmp_SteeringAngleSpeedBlendRateTable_u16p10();
 *  IdtActDmp_SteeringInYawDampingMap_2d_u16p10 Rte_CData_CptActDmp_SteeringInYawDampingMap_u16p10_M1();
 *  IdtActDmp_SteeringInYawDampingMap_2d_u16p10 Rte_CData_CptActDmp_SteeringInYawDampingMap_u16p10_M2();
 *  IdtActDmp_SteeringInYawDampingMap_2d_u16p10 Rte_CData_CptActDmp_SteeringInYawDampingMap_u16p10_M3();
 *  IdtActDmp_SteeringOutYawDampingMap_2d_u16p10 Rte_CData_CptActDmp_SteeringOutYawDampingMap_u16p10_M1();
 *  IdtActDmp_SteeringOutYawDampingMap_2d_u16p10 Rte_CData_CptActDmp_SteeringOutYawDampingMap_u16p10_M2();
 *  IdtActDmp_SteeringOutYawDampingMap_2d_u16p10 Rte_CData_CptActDmp_SteeringOutYawDampingMap_u16p10_M3();
 *  IdtActDmp_SumDampCompTorqueTable_s16p10 Rte_CData_CptActDmp_SumDampCompTorqueTable_s16p10();
 *  IdtActDmp_VehicleSpeedAxis_u16p6 Rte_CData_CptActDmp_VehicleSpeedAxis_u16p6();

*************************************************************************************************************************/

void RCtApActDmp_Function(void)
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


#define RCtApActDmp_Function_STOP_SEC_CODE_DEFAULT
#include "CpApActDmp_MemMap.h"

