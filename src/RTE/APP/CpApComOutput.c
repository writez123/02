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
 * @file              : CpApComOutput.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApComOutput implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApComOutput.h"
/* Start of user include file section */
/* End of user include file section */


#define RCtApComOutput_100ms_START_SEC_CODE_DEFAULT
#include "CpApComOutput_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApComOutput_100ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 100ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10(uint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_HandsOnState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacAbortFeedback_u16p0(uint16 *);
 *  Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0(uint16 *);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_CurrentABC(MotCtrl_CurrentABC);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_FocExportedData(IdtMotCtrl_FocExportedData *);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_IbusCurr_f32(float32 *);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32(float32 *);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0(sint32 *);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemFault_flag(uint8 *);
 *  Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0(uint16 *);
 *  Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10(sint16 *);

*************************************************************************************************************************/

void RCtApComOutput_100ms(void)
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


#define RCtApComOutput_100ms_STOP_SEC_CODE_DEFAULT
#include "CpApComOutput_MemMap.h"

#define RCtApComOutput_10ms_START_SEC_CODE_DEFAULT
#include "CpApComOutput_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApComOutput_10ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 10ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_LacState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_MSselect_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_SystemMode_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacAbortFeedback_u16p0(uint16 *);
 *  Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_FunctionActive_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_FunctionRampedIn_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0(uint16 *);
 *  Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_LtcState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04(sint16 *);
 *  Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_FunctionRampedIn_flag(boolean *);
 *  Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0(uint16 *);
 *  Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_SvcState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_VibrationLevel_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngle_s16p4(sint16 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_APA_SG_SignalGroup_EPS1_APA(const EPS_SG_SignalGroup_EPS1_APA_idt *);
 *  Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_HAD_SG_SignalGroup_EPS1_HAD(const EPS_SG_SignalGroup_EPS1_HAD_idt *);
 *  Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_Info3_SG_SignalGroup_EPS1_Info3(const EPS_SG_SignalGroup_EPS1_Info3_idt *);
 *  Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_TAS1_SG_SignalGroup_EPS1_TAS1(const EPS_SG_SignalGroup_EPS1_TAS1_idt *);
 *  Std_ReturnType Rte_Write_PpComOutputOutput_EPS_AgCtrlSts_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpComOutputOutput_EPS_TqCtrlSts_u8p0(uint8);

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_EventInfo_ID_TAS_MIDPOINT_CALIBRATION_FAILURE_GetEventStatus(Dem_UdsStatusByteType*);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus(Dem_UdsStatusByteType*);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_CHECKSUM_FAILURE_GetEventStatus(Dem_UdsStatusByteType*);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus(Dem_UdsStatusByteType*);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_CHECKSUM_FAILURE_GetEventStatus(Dem_UdsStatusByteType*);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

*************************************************************************************************************************/

void RCtApComOutput_10ms(void)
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


#define RCtApComOutput_10ms_STOP_SEC_CODE_DEFAULT
#include "CpApComOutput_MemMap.h"

#define RCtApComOutput_20ms_START_SEC_CODE_DEFAULT
#include "CpApComOutput_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApComOutput_20ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 20ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemFault_flag(uint8 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_InterCom_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10(sint16 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_APA_SG_SignalGroup_EPS1_APA(const EPS_SG_SignalGroup_EPS1_APA_idt *);
 *  Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_Info1_SG_SignalGroup_EPS1_Info1(const EPS_SG_SignalGroup_EPS1_Info1_idt *);
 *  Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_TAS2_SG_SignalGroup_EPS1_TAS2(const EPS_SG_SignalGroup_EPS1_TAS2_idt *);

*************************************************************************************************************************/

void RCtApComOutput_20ms(void)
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


#define RCtApComOutput_20ms_STOP_SEC_CODE_DEFAULT
#include "CpApComOutput_MemMap.h"

#define RCtApComOutput_2ms_START_SEC_CODE_DEFAULT
#include "CpApComOutput_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApComOutput_2ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 2ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleRequst_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0(uint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EngSpeed_u16p0(uint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_SteeringTorqueRequst_InterCom_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6(uint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6(uint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_YawRate_InterCom_s16p7(sint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_YawRate_s16p7(sint16 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngle_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_InterCom_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10(sint16 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_EPS_SG_EPS_Private_EPS1_Private_SG_EPS_Private_EPS1_Private(const EPS_SG_EPS_Private_EPS1_Private_idt *);

*************************************************************************************************************************/

void RCtApComOutput_2ms(void)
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


#define RCtApComOutput_2ms_STOP_SEC_CODE_DEFAULT
#include "CpApComOutput_MemMap.h"

#define RCtApComOutput_5ms_START_SEC_CODE_DEFAULT
#include "CpApComOutput_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApComOutput_5ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 5ms
 *************************************************************************************************************************
 *
*************************************************************************************************************************/

void RCtApComOutput_5ms(void)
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


#define RCtApComOutput_5ms_STOP_SEC_CODE_DEFAULT
#include "CpApComOutput_MemMap.h"

