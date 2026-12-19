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
 * @file              : CpApSvcCal.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApSvcCal implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApSvcCal.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtApSvcCal_1ms_START_SEC_CODE_DEFAULT
#include "CpApSvcCal_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApSvcCal_1ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 1ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6(uint16 *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_FunctionRampedIn_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_VibrationLevel_u8p0(uint8 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10(sint16);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtSvcCalCon Rte_CData_CptSvcCalCon();
 *  IdtSvcCal_FrequencyTable_u8p0 Rte_CData_CptSvcCal_FrequencyTable_Lv1_u8p0();
 *  IdtSvcCal_FrequencyTable_u8p0 Rte_CData_CptSvcCal_FrequencyTable_Lv2_u8p0();
 *  IdtSvcCal_FrequencyTable_u8p0 Rte_CData_CptSvcCal_FrequencyTable_Lv3_u8p0();
 *  CptSvcCal_PauseTime_u16p0 Rte_CData_CptSvcCal_PauseTime_Lv1_u16p0();
 *  CptSvcCal_PauseTime_u16p0 Rte_CData_CptSvcCal_PauseTime_Lv2_u16p0();
 *  CptSvcCal_PauseTime_u16p0 Rte_CData_CptSvcCal_PauseTime_Lv3_u16p0();
 *  IdtSvcCal_PulseAmpFactor_u16p10 Rte_CData_CptSvcCal_PulseAmpFactor_Lv1_u16p10();
 *  IdtSvcCal_PulseAmpFactor_u16p10 Rte_CData_CptSvcCal_PulseAmpFactor_Lv2_u16p10();
 *  IdtSvcCal_PulseAmpFactor_u16p10 Rte_CData_CptSvcCal_PulseAmpFactor_Lv3_u16p10();
 *  IdtSvcCal_PulseAmpTable_u16p10 Rte_CData_CptSvcCal_PulseAmpTable_u16p10();
 *  IdtSvcCal_PulseDuration_u16p0 Rte_CData_CptSvcCal_PulseDuration_Lv1_u16p0();
 *  IdtSvcCal_PulseDuration_u16p0 Rte_CData_CptSvcCal_PulseDuration_Lv2_u16p0();
 *  IdtSvcCal_PulseDuration_u16p0 Rte_CData_CptSvcCal_PulseDuration_Lv3_u16p0();
 *  IdtSvcCal_RampDownDuration_u16p0 Rte_CData_CptSvcCal_RampDownDuration_Lv1_u16p0();
 *  IdtSvcCal_RampDownDuration_u16p0 Rte_CData_CptSvcCal_RampDownDuration_Lv2_u16p0();
 *  IdtSvcCal_RampDownDuration_u16p0 Rte_CData_CptSvcCal_RampDownDuration_Lv3_u16p0();
 *  CptSvcCal_RampUpDuration_Lv1_u16p0 Rte_CData_CptSvcCal_RampUpDuration_Lv1_u16p0();
 *  CptSvcCal_RampUpDuration_Lv1_u16p0 Rte_CData_CptSvcCal_RampUpDuration_Lv2_u16p0();
 *  CptSvcCal_RampUpDuration_Lv1_u16p0 Rte_CData_CptSvcCal_RampUpDuration_Lv3_u16p0();
 *  IdtSvcCal_VehicleSpeedAxis_u16p6 Rte_CData_CptSvcCal_VehicleSpeedAxis_u16p6();

*************************************************************************************************************************/

void RCtApSvcCal_1ms(void)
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


#define RCtApSvcCal_1ms_STOP_SEC_CODE_DEFAULT
#include "CpApSvcCal_MemMap.h"

