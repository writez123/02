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
 * @file              : CpCddMotCtrl.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpCddMotCtrl implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpCddMotCtrl.h"
/* Start of user include file section */
#include "CpCddMotCtrl.h"
/* End of user include file section */


#define PpMotCtrlService_MotCtrl_CurrentMidpointDetection_START_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotCtrlService_MotCtrl_CurrentMidpointDetection
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtMotCtrl_Con Rte_CData_CptMotCtrl_Con();
 *  IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10();
 *  IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0();
 *  IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6 Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6();
 *  IdtMotCtrl_FluxWeakRIQTableIq_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTableIq_u16p10();
 *  IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10();
 *  IdtMotCtrl_Pid Rte_CData_CptMotCtrl_PidFactor_f32();
 *  IdtPidHandTorqueDiff Rte_CData_CptMotCtrl_PidHandTorqueDiff();
 *  IdtMotCtrl_PidMotorSpeedAxis_u16p0 Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0();
 *  IdtMotCtrl_PidVehicleSpeedAxis_u16p6 Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6();

 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpMotCtrlService_MotCtrl_CurrentMidpointDetection(uint8 CurrentChannel, uint16* CalibrationStatus, uint16* CurMid)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotCtrl_CurrentMidpointDetection(CurrentChannel, CalibrationStatus, CurMid);

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpMotCtrlService_MotCtrl_CurrentMidpointDetection_STOP_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"

#define PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput_START_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtMotCtrl_Con Rte_CData_CptMotCtrl_Con();
 *  IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10();
 *  IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0();
 *  IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6 Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6();
 *  IdtMotCtrl_FluxWeakRIQTableIq_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTableIq_u16p10();
 *  IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10();
 *  IdtMotCtrl_Pid Rte_CData_CptMotCtrl_PidFactor_f32();
 *  IdtPidHandTorqueDiff Rte_CData_CptMotCtrl_PidHandTorqueDiff();
 *  IdtMotCtrl_PidMotorSpeedAxis_u16p0 Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0();
 *  IdtMotCtrl_PidVehicleSpeedAxis_u16p6 Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6();

 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotCtrl_DisableSvgenUpdateOutput();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput_STOP_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"

#define PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput_START_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtMotCtrl_Con Rte_CData_CptMotCtrl_Con();
 *  IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10();
 *  IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0();
 *  IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6 Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6();
 *  IdtMotCtrl_FluxWeakRIQTableIq_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTableIq_u16p10();
 *  IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10();
 *  IdtMotCtrl_Pid Rte_CData_CptMotCtrl_PidFactor_f32();
 *  IdtPidHandTorqueDiff Rte_CData_CptMotCtrl_PidHandTorqueDiff();
 *  IdtMotCtrl_PidMotorSpeedAxis_u16p0 Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0();
 *  IdtMotCtrl_PidVehicleSpeedAxis_u16p6 Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6();

 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotCtrl_EnableSvgenUpdateOutput();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput_STOP_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"

#define PpMotCtrlService_MotCtrl_MainFunction_START_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotCtrlService_MotCtrl_MainFunction
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_PpMotPosService_MotPos_GetPosition(float32*);
 *  Std_ReturnType Rte_Call_PpMotPosService_MotPos_SamplePosition(float32*);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtMotCtrl_Con Rte_CData_CptMotCtrl_Con();
 *  IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10();
 *  IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0();
 *  IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6 Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6();
 *  IdtMotCtrl_FluxWeakRIQTableIq_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTableIq_u16p10();
 *  IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10();
 *  IdtMotCtrl_Pid Rte_CData_CptMotCtrl_PidFactor_f32();
 *  IdtPidHandTorqueDiff Rte_CData_CptMotCtrl_PidHandTorqueDiff();
 *  IdtMotCtrl_PidMotorSpeedAxis_u16p0 Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0();
 *  IdtMotCtrl_PidVehicleSpeedAxis_u16p6 Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6();

 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpMotCtrlService_MotCtrl_MainFunction(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotCtrl_MainFunction();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpMotCtrlService_MotCtrl_MainFunction_STOP_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"

#define PpMotCtrlService_MotCtrl_MotorOff_START_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotCtrlService_MotCtrl_MotorOff
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtMotCtrl_Con Rte_CData_CptMotCtrl_Con();
 *  IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10();
 *  IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0();
 *  IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6 Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6();
 *  IdtMotCtrl_FluxWeakRIQTableIq_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTableIq_u16p10();
 *  IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10();
 *  IdtMotCtrl_Pid Rte_CData_CptMotCtrl_PidFactor_f32();
 *  IdtPidHandTorqueDiff Rte_CData_CptMotCtrl_PidHandTorqueDiff();
 *  IdtMotCtrl_PidMotorSpeedAxis_u16p0 Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0();
 *  IdtMotCtrl_PidVehicleSpeedAxis_u16p6 Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6();

 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpMotCtrlService_MotCtrl_MotorOff(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotCtrl_MotorOff();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpMotCtrlService_MotCtrl_MotorOff_STOP_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"

#define PpMotCtrlService_MotCtrl_MotorOn_START_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotCtrlService_MotCtrl_MotorOn
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtMotCtrl_Con Rte_CData_CptMotCtrl_Con();
 *  IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10();
 *  IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0();
 *  IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6 Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6();
 *  IdtMotCtrl_FluxWeakRIQTableIq_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTableIq_u16p10();
 *  IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10();
 *  IdtMotCtrl_Pid Rte_CData_CptMotCtrl_PidFactor_f32();
 *  IdtPidHandTorqueDiff Rte_CData_CptMotCtrl_PidHandTorqueDiff();
 *  IdtMotCtrl_PidMotorSpeedAxis_u16p0 Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0();
 *  IdtMotCtrl_PidVehicleSpeedAxis_u16p6 Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6();

 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpMotCtrlService_MotCtrl_MotorOn(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotCtrl_MotorOn();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpMotCtrlService_MotCtrl_MotorOn_STOP_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"

#define PpMotCtrlService_MotCtrl_ResetSvgenOutput_START_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpMotCtrlService_MotCtrl_ResetSvgenOutput
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtMotCtrl_Con Rte_CData_CptMotCtrl_Con();
 *  IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10();
 *  IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0();
 *  IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6 Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6();
 *  IdtMotCtrl_FluxWeakRIQTableIq_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTableIq_u16p10();
 *  IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10();
 *  IdtMotCtrl_Pid Rte_CData_CptMotCtrl_PidFactor_f32();
 *  IdtPidHandTorqueDiff Rte_CData_CptMotCtrl_PidHandTorqueDiff();
 *  IdtMotCtrl_PidMotorSpeedAxis_u16p0 Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0();
 *  IdtMotCtrl_PidVehicleSpeedAxis_u16p6 Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6();

 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpMotCtrlService_MotCtrl_ResetSvgenOutput(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotCtrl_ResetSvgenOutput();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpMotCtrlService_MotCtrl_ResetSvgenOutput_STOP_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"

#define RCtCddMotCtrl_CheckDiag_START_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtCddMotCtrl_CheckDiag
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 1ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0(uint8 *);

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_Event_ID_MOTCTRL_CURRENTMID_OFFSET_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTCTRL_CURRENT_LOST_FOLLOW_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTCTRL_INVERSE_OUTPUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTCTRL_OVERCURRENT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_MOTCTRL_UNINTEDED_OUTPUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

 * ======================================= CDATA interfaces ========================================= *
 *  IdtMotCtrl_Con Rte_CData_CptMotCtrl_Con();
 *  IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10();
 *  IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0();
 *  IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6 Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6();
 *  IdtMotCtrl_FluxWeakRIQTableIq_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTableIq_u16p10();
 *  IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10();
 *  IdtMotCtrl_Pid Rte_CData_CptMotCtrl_PidFactor_f32();
 *  IdtPidHandTorqueDiff Rte_CData_CptMotCtrl_PidHandTorqueDiff();
 *  IdtMotCtrl_PidMotorSpeedAxis_u16p0 Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0();
 *  IdtMotCtrl_PidVehicleSpeedAxis_u16p6 Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6();

*************************************************************************************************************************/

void RCtCddMotCtrl_CheckDiag(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotCtrl_CheckDiag();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtCddMotCtrl_CheckDiag_STOP_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"

#define RCtCddMotCtrl_InputUpData_START_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtCddMotCtrl_InputUpData
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 1ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6(uint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10(uint16 *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpSysMediationOutput_SysRequestTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10(sint16 *);

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_PpMotPosService_MotPos_GetFilteredSpeedRpm(sint16*);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtMotCtrl_Con Rte_CData_CptMotCtrl_Con();
 *  IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10();
 *  IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0();
 *  IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6 Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6();
 *  IdtMotCtrl_FluxWeakRIQTableIq_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTableIq_u16p10();
 *  IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10();
 *  IdtMotCtrl_Pid Rte_CData_CptMotCtrl_PidFactor_A_f32();
 *  IdtMotCtrl_Pid Rte_CData_CptMotCtrl_PidFactor_f32();
 *  IdtPidHandTorqueDiff Rte_CData_CptMotCtrl_PidHandTorqueDiff();
 *  IdtMotCtrl_PidMotorSpeedAxis_u16p0 Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0();
 *  IdtMotCtrl_PidVehicleSpeedAxis_u16p6 Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6();

 * ========================================= IRV interfaces ========================================== *
 *  Read explicit InterRunnableVariable
 *  ---------------------------------------
    sint16 Rte_IrvRead_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10();

 *  Write explicit InterRunnableVariable
 *  ------------------------------------
 *  void Rte_IrvWrite_RCtCddMotCtrl_InputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32(float32);

*************************************************************************************************************************/

void RCtCddMotCtrl_InputUpData(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotCtrl_InputUpData();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtCddMotCtrl_InputUpData_STOP_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"

#define RCtCddMotCtrl_OutputUpData_START_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtCddMotCtrl_OutputUpData
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 2ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_CurrentABC(const MotCtrl_CurrentABC);
 *  Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_FocExportedData(const IdtMotCtrl_FocExportedData *);
 *  Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_IbusCurr_f32(float32);
 *  Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32(float32);
 *  Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0(sint32);
 *  Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10(sint16);
 *  Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3(sint16);
 *  Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_SteeringAngles_16p4(sint16);
 *  Std_ReturnType Rte_Write_PpMotCtrlOutput_MotCtrl_SvgExportedData(const IdtMotCtrl_SvgExportedData *);

 * ======================================= CDATA interfaces ========================================= *
 *  IdtMotCtrl_Con Rte_CData_CptMotCtrl_Con();
 *  IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10();
 *  IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 Rte_CData_CptMotCtrl_FluxWeakFspTableSpeed_u16p0();
 *  IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6 Rte_CData_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6();
 *  IdtMotCtrl_FluxWeakRIQTableIq_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTableIq_u16p10();
 *  IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 Rte_CData_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10();
 *  IdtMotCtrl_Pid Rte_CData_CptMotCtrl_PidFactor_f32();
 *  IdtPidHandTorqueDiff Rte_CData_CptMotCtrl_PidHandTorqueDiff();
 *  IdtMotCtrl_PidMotorSpeedAxis_u16p0 Rte_CData_CptMotCtrl_PidMotorSpeedAxis_u16p0();
 *  IdtMotCtrl_PidVehicleSpeedAxis_u16p6 Rte_CData_CptMotCtrl_PidVehicleSpeedAxis_u16p6();

 * ========================================= IRV interfaces ========================================== *
 *  Read explicit InterRunnableVariable
 *  ---------------------------------------
    float32 Rte_IrvRead_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_MotorElectricAngle_f32();

 *  Write explicit InterRunnableVariable
 *  ------------------------------------
 *  void Rte_IrvWrite_RCtCddMotCtrl_OutputUpData_IrvCtCddMotCtrl_TorqueDiffPhase_s16p10(sint16);

*************************************************************************************************************************/

void RCtCddMotCtrl_OutputUpData(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    CpCddMotCtrl_OutputUpData();

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtCddMotCtrl_OutputUpData_STOP_SEC_CODE_DEFAULT
#include "CpCddMotCtrl_MemMap.h"

