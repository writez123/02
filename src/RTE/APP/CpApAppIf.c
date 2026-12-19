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
 * @file              : CpApAppIf.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApAppIf implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApAppIf.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtApAppIF_UpData_START_SEC_CODE_DEFAULT
#include "CpApAppIf_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApAppIF_UpData
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 2ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_YawRate_s16p7(sint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6(uint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10(uint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngleRate_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngleSt_u16p0(uint16 *);
 *  Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngle_s16p4(sint16 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_BatVolt_u16p10(uint16);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_ClearFricStudy_flag(boolean);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_ClearLongTermComp_flag(boolean);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag(boolean);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_DMSRequestSelcet_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_HandTorque_s16p10(sint16);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_McuPmsTemp_s16p3(sint16);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_McuScuTemp_s16p3(sint16);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_Mos1Temp_s16p3(sint16);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_Mos2Temp_s16p3(sint16);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_PdcFunctionAllowActive_flag(boolean);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3(sint16);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SteeringAngleSt_u16p0(uint16);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SteeringAngle_s16p4(sint16);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10(sint16);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6(uint16);
 *  Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_YawRate_s16p7(sint16);

*************************************************************************************************************************/

void RCtApAppIF_UpData(void)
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


#define RCtApAppIF_UpData_STOP_SEC_CODE_DEFAULT
#include "CpApAppIf_MemMap.h"

