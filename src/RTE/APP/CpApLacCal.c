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
 * @file              : CpApLacCal.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApLacCal implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApLacCal.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtApLacCal_2ms_START_SEC_CODE_DEFAULT
#include "CpApLacCal_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApLacCal_2ms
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
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_ActiveDampingFactor_u16p10(uint16);
 *  Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_ActiveReturnFactor_u16p10(uint16);
 *  Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_FrictionCompFactor_u16p10(uint16);
 *  Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10(sint16);
 *  Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10(sint16);
 *  Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10(uint16);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtLacCalCon Rte_CData_CptLacCalCon();
 *  IdtLacCal_ActiveDampingFactorTable_u16p10 Rte_CData_CptLacCal_ActiveDampingFactorTable_u16p10();
 *  IdtLacCal_ActiveReturnFactorTable_u16p10 Rte_CData_CptLacCal_ActiveReturnFactorTable_u16p10();
 *  IdtLacCal_AdvanceCtrlTorqDFactorTable_u16p16 Rte_CData_CptLacCal_AdvanceCtrlTorqDFactorTable_u16p16();
 *  IdtLacCal_AdvanceCtrlTorqPFactorTable_u16p16 Rte_CData_CptLacCal_AdvanceCtrlTorqPFactorTable_u16p16();
 *  IdtLacCal_BasicFrictionCompTable_u16p10 Rte_CData_CptLacCal_BasicFrictionCompTable_u16p10();
 *  IdtLacCal_CalCtrlTorqDeadAeraTable_u16p10 Rte_CData_CptLacCal_CalCtrlTorqDeadAeraTable_u16p10();
 *  IdtLacCal_CalCtrlTorqFilterTable_u16p10 Rte_CData_CptLacCal_CalCtrlTorqFilterTable_u16p10();
 *  IdtLacCal_CalCtrlTorqRampOutRateTable_u16p10 Rte_CData_CptLacCal_CalCtrlTorqRampOutRateTable_u16p10();
 *  IdtLacCal_CurrentAngSpdDeadAreaTable_u16p3 Rte_CData_CptLacCal_CurrentAngSpdDeadAreaTable_u16p3();
 *  IdtLacCal_CurrentAngSpdFliterTable_u16p10 Rte_CData_CptLacCal_CurrentAngSpdFliterTable_u16p10();
 *  IdtLacCal_FrictionCompFactorTable_u16p10 Rte_CData_CptLacCal_FrictionCompFactorTable_u16p10();
 *  IdtLacCal_MainCtrlFactorDepOnAngDiffAxis_u16p4 Rte_CData_CptLacCal_MainCtrlFactorDepOnAngDiffAxis_u16p4();
 *  IdtLacCal_MainCtrlIFactorDepOnAngDiffTable_u16p10 Rte_CData_CptLacCal_MainCtrlIFactorDepOnAngDiffTable_u16p10();
 *  IdtLacCal_MainCtrlPFactorDepOnAngDiffTable_u16p10 Rte_CData_CptLacCal_MainCtrlPFactorDepOnAngDiffTable_u16p10();
 *  IdtLacCal_MainCtrlTorqDFactorTable_u16p16 Rte_CData_CptLacCal_MainCtrlTorqDFactorTable_u16p16();
 *  IdtLacCal_MainCtrlTorqIFactorTable_u16p16 Rte_CData_CptLacCal_MainCtrlTorqIFactorTable_u16p16();
 *  IdtLacCal_MainCtrlTorqPFactorTable_u16p16 Rte_CData_CptLacCal_MainCtrlTorqPFactorTable_u16p16();
 *  IdtLacCal_MaxAdvanceCtrlTorqTable_u16p10 Rte_CData_CptLacCal_MaxAdvanceCtrlTorqTable_u16p10();
 *  IdtLacCal_MaxLimitCtrlTorqTable_u16p10 Rte_CData_CptLacCal_MaxLimitCtrlTorqTable_u16p10();
 *  IdtLacCal_MaxMainCtrlTorqDPartTable_u16p10 Rte_CData_CptLacCal_MaxMainCtrlTorqDPartTable_u16p10();
 *  IdtLacCal_MaxMainCtrlTorqIPartTable_u16p10 Rte_CData_CptLacCal_MaxMainCtrlTorqIPartTable_u16p10();
 *  IdtLacCal_MaxMainCtrlTorqPPartTable_u16p10 Rte_CData_CptLacCal_MaxMainCtrlTorqPPartTable_u16p10();
 *  IdtLacCal_MaxTargetAngSpdForwardTable_u16p3 Rte_CData_CptLacCal_MaxTargetAngSpdForwardTable_u16p3();
 *  IdtLacCal_MaxTargetAngleGradTable_u16p3 Rte_CData_CptLacCal_MaxTargetAngleGradTable_u16p3();
 *  IdtLacCal_MaxTargetAngleLimitTable_u16p4 Rte_CData_CptLacCal_MaxTargetAngleLimitTable_u16p4();
 *  IdtLacCal_MaxTargetAngleSpeedTable_u16p3 Rte_CData_CptLacCal_MaxTargetAngleSpeedTable_u16p3();
 *  CptLacCal_PowerAssistFactorTable_u16p10 Rte_CData_CptLacCal_PowerAssistFactorTable_u16p10();
 *  IdtLacCal_SharingDriveHandTorqueAxis_u16p10 Rte_CData_CptLacCal_SharingDriveHandTorqueAxis_u16p10();
 *  IdtLacCal_SharingDriveTargetCtrlLvlTable_u16p10 Rte_CData_CptLacCal_SharingDriveTargetCtrlLvlTable_u16p10();
 *  IdtLacCal_SharingDriveTargetRedRateTable_u16p10 Rte_CData_CptLacCal_SharingDriveTargetRedRateTable_u16p10();
 *  IdtLacCal_SharingDriveTargetRiseRateTable_u16p10 Rte_CData_CptLacCal_SharingDriveTargetRiseRateTable_u16p10();
 *  IDtLacCal_TBTOffestLimitTable_u16p10 Rte_CData_CptLacCal_TBTOffestLimitTable_u16p10();
 *  CptLacCal_TBTOffestRampOutGainDepOnTBTTable_u16p10 Rte_CData_CptLacCal_TBTOffestRampOutGainDepOnTBTTable_u16p10();
 *  IdtLacCal_TBTOffestRampOutRateTable_u16p10 Rte_CData_CptLacCal_TBTOffestRampOutRateTable_u16p10();
 *  IdtLacCal_TargetAngSpdDepOnAngDiffAxis_u16p4 Rte_CData_CptLacCal_TargetAngSpdDepOnAngDiffAxis_u16p4();
 *  IdtLacCal_TargetAngSpdDepOnAngDiffTable_2d_u16p3 Rte_CData_CptLacCal_TargetAngSpdDepOnAngDiffTable_u16p3();
 *  IdtLacCal_TargetAngSpdForwardFilterTable_u16p10 Rte_CData_CptLacCal_TargetAngSpdForwardFilterTable_u16p10();
 *  IdtLacCal_TargetAngSpdForwardGainTable_u16p10 Rte_CData_CptLacCal_TargetAngSpdForwardGainTable_u16p10();
 *  IdtLacCal_TargetAngleFliterTable_u16p10 Rte_CData_CptLacCal_TargetAngleFliterTable_u16p10();
 *  IdtLacCal_TargetAngleSpeedFilterTable_u16p10 Rte_CData_CptLacCal_TargetAngleSpeedFilterTable_u16p10();
 *  IdtLacCal_VehicleSpeedAxis_u16p6 Rte_CData_CptLacCal_VehicleSpeedAxis_u16p6();

*************************************************************************************************************************/

void RCtApLacCal_2ms(void)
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


#define RCtApLacCal_2ms_STOP_SEC_CODE_DEFAULT
#include "CpApLacCal_MemMap.h"

