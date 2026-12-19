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
 * @file              : CpApComInput.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApComInput implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApComInput.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtApComInput_10ms_START_SEC_CODE_DEFAULT
#include "CpApComInput_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApComInput_10ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 10ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_EPS_SG_SignalGroup_ACU_YRS_119_SG_SignalGroup_ACU_YRS_119(EPS_SG_SignalGroup_ACU_YRS_119_idt *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0(uint8 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstLevel_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4(sint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleRequst_s16p4(sint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_MSselect_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_SteeringTorqueRequst_s16p10(sint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationCtrlRequst_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VibrationLevelRequst_u8p0(uint8);

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_ALIVECOUNTER_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_CHECKSUM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_INVALID_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_SYSTEM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_CTRL_REQUST_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_ALIVECOUNTER_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_CHECKSUM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_INVALID_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_SYSTEM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ANGLE_REQUST_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_CHECKSUM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_INVALID_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_SYSTEM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_ENGINE_SPEED_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_CHECKSUM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_FRONT_WHEEL_SPEED_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_LEFT_FRONT_WHEEL_SPEED_INVALID_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_CHECKSUM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_INVALID_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_SYSTEM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_MODEL_REQUEST_SIGNAL_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_CHECKSUM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_REDUNDANDATA_SIGNAL_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_RIGHT_FRONT_WHEEL_SPEED_INVALID_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_ALIVECOUNTER_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_CHECKSUM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_INVALID_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_SYSTEM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_VEHICLE_SPEED_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_ALIVECOUNTER_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_CHECKSUM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_INVALID_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_SYSTEM_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_CAN_YAW_RATE_SIGNAL_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

*************************************************************************************************************************/

void RCtApComInput_10ms(void)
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


#define RCtApComInput_10ms_STOP_SEC_CODE_DEFAULT
#include "CpApComInput_MemMap.h"

#define RCtApComInput_1ms_START_SEC_CODE_DEFAULT
#include "CpApComInput_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApComInput_1ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 1ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_EPS_SG_EPS_Private_EPS2_Private_SG_EPS_Private_EPS2_Private(EPS_SG_EPS_Private_EPS2_Private_idt *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacState_u8p0(uint8 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_HandTorque_s16p10(sint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_LacState_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_RequestTorque_s16p10(sint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_SteeringAngle_s16p4(sint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_SystemMode_u8p0(uint8);

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_EnableCond_DemCondition_NoBusOff_Internal_SetEnableCondition(Boolean);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EventInfo_ID_CAN_INTERNAL_BUSOFF_FAILURE_GetEventFailed(Boolean*);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

*************************************************************************************************************************/

void RCtApComInput_1ms(void)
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


#define RCtApComInput_1ms_STOP_SEC_CODE_DEFAULT
#include "CpApComInput_MemMap.h"

#define RCtApComInput_50ms_START_SEC_CODE_DEFAULT
#include "CpApComInput_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApComInput_50ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 50ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_EPS_SG_SignalGroup_IBCM3_SG_SignalGroup_IBCM3(EPS_SG_SignalGroup_IBCM3_idt *);
 *  Std_ReturnType Rte_Read_EPS_SG_SignalGroup_IC1_SG_SignalGroup_IC1(EPS_SG_SignalGroup_IC1_idt *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_EngSpeed_u16p0(uint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_IGState_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_TotalOdmeter_u32p0(uint32);

*************************************************************************************************************************/

void RCtApComInput_50ms(void)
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


#define RCtApComInput_50ms_STOP_SEC_CODE_DEFAULT
#include "CpApComInput_MemMap.h"

#define RCtApComInput_5ms_START_SEC_CODE_DEFAULT
#include "CpApComInput_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApComInput_5ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 5ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_EPS_SG_SignalGroup_ESC2_SG_SignalGroup_ESC2(EPS_SG_SignalGroup_ESC2_idt *);
 *  Std_ReturnType Rte_Read_EPS_SG_SignalGroup_ESC_WheelSpd_SG_SignalGroup_ESC_WheelSpd(EPS_SG_SignalGroup_ESC_WheelSpd_idt *);
 *  Std_ReturnType Rte_Read_EPS_SG_SignalGroup_HAD_EPS1_SG_SignalGroup_HAD_EPS1(EPS_SG_SignalGroup_HAD_EPS1_idt *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0(uint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_EngSpeed_u16p0(uint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6(uint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_VehicleSpeed_u16p6(uint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_YawRate_InterCom_s16p7(sint16);
 *  Std_ReturnType Rte_Write_PpComInputOutput_ComInput_YawRate_s16p7(sint16);

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_EnableCond_DemCondition_NoBusOff_External_SetEnableCondition(Boolean);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EventInfo_ID_CAN_EXTERNAL_BUSOFF_FAILURE_GetEventFailed(Boolean*);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

*************************************************************************************************************************/

void RCtApComInput_5ms(void)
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


#define RCtApComInput_5ms_STOP_SEC_CODE_DEFAULT
#include "CpApComInput_MemMap.h"

