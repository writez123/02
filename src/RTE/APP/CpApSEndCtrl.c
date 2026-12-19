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
 * @file              : CpApSEndCtrl.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApSEndCtrl implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApSEndCtrl.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtApSEndCtrl_Function_START_SEC_CODE_DEFAULT
#include "CpApSEndCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApSEndCtrl_Function
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 2ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6(uint16 *);
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSt_u16p0(uint16 *);
 *  Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10(uint16);
 *  Std_ReturnType Rte_Write_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10(sint16);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtSEndCtrl_BasicDampingTorqueTable_u16p10 Rte_CData_CptSEndCtrl_BasicDampingTorqueTable_u16p10();
 *  IdtSEndCtrl_BasicReductionFacTable_u16p10 Rte_CData_CptSEndCtrl_BasicReductionFacTable_u16p10();
 *  IdtSEndCtrl_BasicSpringTorqueTable_u16p10 Rte_CData_CptSEndCtrl_BasicSpringTorqueTable_u16p10();
 *  IdtSEndCtrl_CompToqueLowPassFilterTable_u16p10 Rte_CData_CptSEndCtrl_CompToqueLowPassFilterTable_u16p10();
 *  IdtSEndCtrl_Con Rte_CData_CptSEndCtrl_Con();
 *  IdtSEndCtrl_LimitDampToqueTable_u16p10 Rte_CData_CptSEndCtrl_LimitDampToqueTable_u16p10();
 *  IdtSEndCtrl_LimitSpringToqueTable_u16p10 Rte_CData_CptSEndCtrl_LimitSpringToqueTable_u16p10();
 *  IdtSEndCtrl_SteeringAngleDampFac2CenTable_u16p10 Rte_CData_CptSEndCtrl_SteeringAngleDampFac2CenTable_u16p10();
 *  IdtSEndCtrl_SteeringAngleDampFac2EndTable_u16p10 Rte_CData_CptSEndCtrl_SteeringAngleDampFac2EndTable_u16p10();
 *  IdtSEndCtrl_SteeringAngleDistanceAxis_u16p4 Rte_CData_CptSEndCtrl_SteeringAngleDistanceAxis_u16p4();
 *  IdtSEndCtrl_SteeringAngleSpeedAxis_u16p3 Rte_CData_CptSEndCtrl_SteeringAngleSpeedAxis_u16p3();
 *  IdtSEndCtrl_SteeringAngleSpeedRedFacTable_u16p10 Rte_CData_CptSEndCtrl_SteeringAngleSpeedRedFacTable_u16p10();
 *  IdtSEndCtrl_VehicleSpeedAxis_u16p6 Rte_CData_CptSEndCtrl_VehicleSpeedAxis_u16p6();
 *  IdtSEndCtrl_VehicleSpeedDampingGainTable_u16p10 Rte_CData_CptSEndCtrl_VehicleSpeedDampingGainTable_u16p10();
 *  IdtSEndCtrl_VehicleSpeedRedFacTable_u16p10 Rte_CData_CptSEndCtrl_VehicleSpeedRedFacTable_u16p10();
 *  IdtSEndCtrl_VehicleSpeedSpringGainTable_u16p10 Rte_CData_CptSEndCtrl_VehicleSpeedSpringGainTable_u16p10();

*************************************************************************************************************************/

void RCtApSEndCtrl_Function(void)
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


#define RCtApSEndCtrl_Function_STOP_SEC_CODE_DEFAULT
#include "CpApSEndCtrl_MemMap.h"

