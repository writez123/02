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
 * @file              : Rte_CpApComOutput.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:10
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpApComOutput
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPAPCOMOUTPUT_H
#define RTE_CPAPCOMOUTPUT_H
/* PRQA S 1335, 1336, 3001 EOF */ /* VL_Rte_NoFuncParaIdentifier */
/* PRQA S 3451, 3449, 1513, 1510, 1707, 1758, 1756 EOF */ /* VL_Rte_Redeclaration */
/* PRQA S 0787, 1710, 1712, 0786 EOF */ /* VL_Rte_SimilarIdentifier */
/* PRQA S 1753 EOF */ /* VL_Rte_NoDefination */
/* PRQA S 1507, 1506 EOF */ /* VL_Rte_Mutitypedef */
/* PRQA S 3472 EOF */ /* VL_Rte_MaCroDefExpression */
/* PRQA S 0844 EOF */ /* VL_Rte_UniqueDefinition */
#ifndef RTE_CORE
#ifdef RTE_APPLICATION_HEADER_FILE
#error "Multiple application header files included."
#endif
#define RTE_APPLICATION_HEADER_FILE
#endif

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApComOutput_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

/* Application Errors */
#define RTE_E_DiagnosticInfo_DEM_E_NODATAAVAILABLE 48U
#define RTE_E_DiagnosticInfo_DEM_E_NO_DTC_AVAILABLE 2U
#define RTE_E_DiagnosticInfo_DEM_E_NO_FDC_AVAILABLE 3U
#define RTE_E_DiagnosticInfo_DEM_E_WRONG_BUFFERSIZE 21U
#define RTE_E_DiagnosticInfo_DEM_E_WRONG_DIDNUMBER 50U
#define RTE_E_DiagnosticInfo_DEM_E_WRONG_RECORDNUMBER 49U
#define RTE_E_DiagnosticInfo_E_NOT_OK 1U
#define RTE_E_DiagnosticInfo_E_OK 0U


/*******************************************************************************
**                      External Variable                                     **
*******************************************************************************/


/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/



/*******************************************************************************
**                      Global Data Declaration                               **
*******************************************************************************/



/*******************************************************************************
**                      Global Functions                                      **
*******************************************************************************/
Std_ReturnType Rte_Call_EventInfo_ID_TAS_MIDPOINT_CALIBRATION_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte);
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte);
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_CHECKSUM_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte);
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte);
Std_ReturnType Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_CHECKSUM_FAILURE_GetEventStatus_CtApComOutput(Dem_UdsStatusByteType* EventStatusByte);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_AngleRequst_s16p4_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0_CtApComOutput(uint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EngSpeed_u16p0_CtApComOutput(uint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_LacState_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_MSselect_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_SteeringTorqueRequst_InterCom_s16p10_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_SystemMode_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_CtApComOutput(uint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApComOutput(uint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_YawRate_InterCom_s16p7_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_YawRate_s16p7_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtApComOutput(uint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag_CtApComOutput(boolean * data);
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag_CtApComOutput(boolean * data);
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_HandsOnState_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacAbortFeedback_u16p0_CtApComOutput(uint16 * data);
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_LacState_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_FunctionActive_flag_CtApComOutput(boolean * data);
Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_FunctionRampedIn_flag_CtApComOutput(boolean * data);
Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_CtApComOutput(uint16 * data);
Std_ReturnType Rte_Read_PpLtcStateOutput_LtcState_LtcState_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_CurrentABC_CtApComOutput(MotCtrl_CurrentABC data);
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_FocExportedData_CtApComOutput(IdtMotCtrl_FocExportedData * data);
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_IbusCurr_f32_CtApComOutput(float32 * data);
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_CtApComOutput(float32 * data);
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_CtApComOutput(sint32 * data);
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemFault_flag_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_CtApComOutput(boolean * data);
Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0_CtApComOutput(uint16 * data);
Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_SvcState_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_CtApComOutput(uint8 * data);
Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngle_s16p4_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_InterCom_s16p10_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtApComOutput(sint16 * data);
Std_ReturnType Rte_Write_EPS_SG_EPS_Private_EPS1_Private_SG_EPS_Private_EPS1_Private_CtApComOutput(const EPS_SG_EPS_Private_EPS1_Private_idt * data);
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_APA_SG_SignalGroup_EPS1_APA_CtApComOutput(const EPS_SG_SignalGroup_EPS1_APA_idt * data);
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_HAD_SG_SignalGroup_EPS1_HAD_CtApComOutput(const EPS_SG_SignalGroup_EPS1_HAD_idt * data);
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_Info1_SG_SignalGroup_EPS1_Info1_CtApComOutput(const EPS_SG_SignalGroup_EPS1_Info1_idt * data);
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_Info3_SG_SignalGroup_EPS1_Info3_CtApComOutput(const EPS_SG_SignalGroup_EPS1_Info3_idt * data);
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_TAS1_SG_SignalGroup_EPS1_TAS1_CtApComOutput(const EPS_SG_SignalGroup_EPS1_TAS1_idt * data);
Std_ReturnType Rte_Write_EPS_SG_SignalGroup_EPS1_TAS2_SG_SignalGroup_EPS1_TAS2_CtApComOutput(const EPS_SG_SignalGroup_EPS1_TAS2_idt * data);
Std_ReturnType Rte_Write_PpComOutputOutput_EPS_AgCtrlSts_u8p0_CtApComOutput(uint8 data);
Std_ReturnType Rte_Write_PpComOutputOutput_EPS_TqCtrlSts_u8p0_CtApComOutput(uint8 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE
/* Client-Server API Mapping */
#define Rte_Call_EventInfo_ID_TAS_MIDPOINT_CALIBRATION_FAILURE_GetEventStatus Rte_Call_EventInfo_ID_TAS_MIDPOINT_CALIBRATION_FAILURE_GetEventStatus_CtApComOutput
#define Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus_CtApComOutput
#define Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_CHECKSUM_FAILURE_GetEventStatus Rte_Call_EventInfo_ID_CAN_ANGLE_CTRL_REQUST_CHECKSUM_FAILURE_GetEventStatus_CtApComOutput
#define Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_ALIVECOUNTER_FAILURE_GetEventStatus_CtApComOutput
#define Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_CHECKSUM_FAILURE_GetEventStatus Rte_Call_EventInfo_ID_CAN_ANGLE_REQUST_CHECKSUM_FAILURE_GetEventStatus_CtApComOutput

/* PIM API Mapping */
#define Rte_Write_EPS_SG_EPS_Private_EPS1_Private_SG_EPS_Private_EPS1_Private Rte_Write_EPS_SG_EPS_Private_EPS1_Private_SG_EPS_Private_EPS1_Private_CtApComOutput
#define Rte_Write_EPS_SG_SignalGroup_EPS1_APA_SG_SignalGroup_EPS1_APA Rte_Write_EPS_SG_SignalGroup_EPS1_APA_SG_SignalGroup_EPS1_APA_CtApComOutput
#define Rte_Write_EPS_SG_SignalGroup_EPS1_HAD_SG_SignalGroup_EPS1_HAD Rte_Write_EPS_SG_SignalGroup_EPS1_HAD_SG_SignalGroup_EPS1_HAD_CtApComOutput
#define Rte_Write_EPS_SG_SignalGroup_EPS1_Info1_SG_SignalGroup_EPS1_Info1 Rte_Write_EPS_SG_SignalGroup_EPS1_Info1_SG_SignalGroup_EPS1_Info1_CtApComOutput
#define Rte_Write_EPS_SG_SignalGroup_EPS1_Info3_SG_SignalGroup_EPS1_Info3 Rte_Write_EPS_SG_SignalGroup_EPS1_Info3_SG_SignalGroup_EPS1_Info3_CtApComOutput
#define Rte_Write_EPS_SG_SignalGroup_EPS1_TAS1_SG_SignalGroup_EPS1_TAS1 Rte_Write_EPS_SG_SignalGroup_EPS1_TAS1_SG_SignalGroup_EPS1_TAS1_CtApComOutput
#define Rte_Write_EPS_SG_SignalGroup_EPS1_TAS2_SG_SignalGroup_EPS1_TAS2 Rte_Write_EPS_SG_SignalGroup_EPS1_TAS2_SG_SignalGroup_EPS1_TAS2_CtApComOutput
#define Rte_Write_PpComOutputOutput_EPS_AgCtrlSts_u8p0 Rte_Write_PpComOutputOutput_EPS_AgCtrlSts_u8p0_CtApComOutput
#define Rte_Write_PpComOutputOutput_EPS_TqCtrlSts_u8p0 Rte_Write_PpComOutputOutput_EPS_TqCtrlSts_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0 Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_InterCom_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0 Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequstSt_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0 Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_InterCom_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0 Rte_Read_PpComInputOutput_ComInput_AngleCtrlRequst_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4 Rte_Read_PpComInputOutput_ComInput_AngleRequst_InterCom_s16p4_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_AngleRequst_s16p4 Rte_Read_PpComInputOutput_ComInput_AngleRequst_s16p4_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0 Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_InterCom_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0 Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0 Rte_Read_PpComInputOutput_ComInput_EPS1_HAD_AngleCtrlReqSts_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0 Rte_Read_PpComInputOutput_ComInput_EngSpeed_InterCom_u16p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_EngSpeed_u16p0 Rte_Read_PpComInputOutput_ComInput_EngSpeed_u16p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_LacState_u8p0 Rte_Read_PpComInputOutput_ComInput_LacState_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_MSselect_u8p0 Rte_Read_PpComInputOutput_ComInput_MSselect_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_SteeringTorqueRequst_InterCom_s16p10 Rte_Read_PpComInputOutput_ComInput_SteeringTorqueRequst_InterCom_s16p10_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_SystemMode_u8p0 Rte_Read_PpComInputOutput_ComInput_SystemMode_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0 Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_InterCom_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0 Rte_Read_PpComInputOutput_ComInput_TorqueCtrlRequst_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6 Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_InterCom_u16p6_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6 Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0 Rte_Read_PpComInputOutput_ComInput_VibrationCtrlRequst_InterCom_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0 Rte_Read_PpComInputOutput_ComInput_VibrationLevelRequst_InterCom_u8p0_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_YawRate_InterCom_s16p7 Rte_Read_PpComInputOutput_ComInput_YawRate_InterCom_s16p7_CtApComOutput
#define Rte_Read_PpComInputOutput_ComInput_YawRate_s16p7 Rte_Read_PpComInputOutput_ComInput_YawRate_s16p7_CtApComOutput
#define Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10 Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtApComOutput
#define Rte_Read_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3 Rte_Read_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_CtApComOutput
#define Rte_Read_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3 Rte_Read_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_CtApComOutput
#define Rte_Read_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10 Rte_Read_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_CtApComOutput
#define Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag_CtApComOutput
#define Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag_CtApComOutput
#define Rte_Read_PpLacStateOutput_LacState_HandsOnState_u8p0 Rte_Read_PpLacStateOutput_LacState_HandsOnState_u8p0_CtApComOutput
#define Rte_Read_PpLacStateOutput_LacState_LacAbortFeedback_u16p0 Rte_Read_PpLacStateOutput_LacState_LacAbortFeedback_u16p0_CtApComOutput
#define Rte_Read_PpLacStateOutput_LacState_LacState_u8p0 Rte_Read_PpLacStateOutput_LacState_LacState_u8p0_CtApComOutput
#define Rte_Read_PpLtcStateOutput_LtcState_FunctionActive_flag Rte_Read_PpLtcStateOutput_LtcState_FunctionActive_flag_CtApComOutput
#define Rte_Read_PpLtcStateOutput_LtcState_FunctionRampedIn_flag Rte_Read_PpLtcStateOutput_LtcState_FunctionRampedIn_flag_CtApComOutput
#define Rte_Read_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0 Rte_Read_PpLtcStateOutput_LtcState_LtcAbortFeedback_u16p0_CtApComOutput
#define Rte_Read_PpLtcStateOutput_LtcState_LtcState_u8p0 Rte_Read_PpLtcStateOutput_LtcState_LtcState_u8p0_CtApComOutput
#define Rte_Read_PpMotCtrlOutput_MotCtrl_CurrentABC Rte_Read_PpMotCtrlOutput_MotCtrl_CurrentABC_CtApComOutput
#define Rte_Read_PpMotCtrlOutput_MotCtrl_FocExportedData Rte_Read_PpMotCtrlOutput_MotCtrl_FocExportedData_CtApComOutput
#define Rte_Read_PpMotCtrlOutput_MotCtrl_IbusCurr_f32 Rte_Read_PpMotCtrlOutput_MotCtrl_IbusCurr_f32_CtApComOutput
#define Rte_Read_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32 Rte_Read_PpMotCtrlOutput_MotCtrl_MotorElectricAngle_f32_CtApComOutput
#define Rte_Read_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0 Rte_Read_PpMotCtrlOutput_MotCtrl_MotorSpeed_s32p0_CtApComOutput
#define Rte_Read_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10 Rte_Read_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_CtApComOutput
#define Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3 Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtApComOutput
#define Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04 Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04_CtApComOutput
#define Rte_Read_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0 Rte_Read_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0_CtApComOutput
#define Rte_Read_PpStateMachineOutput_StateMachine_SystemFault_flag Rte_Read_PpStateMachineOutput_StateMachine_SystemFault_flag_CtApComOutput
#define Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0 Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0_CtApComOutput
#define Rte_Read_PpSvcStateOutput_SvcState_FunctionRampedIn_flag Rte_Read_PpSvcStateOutput_SvcState_FunctionRampedIn_flag_CtApComOutput
#define Rte_Read_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0 Rte_Read_PpSvcStateOutput_SvcState_SvcAbortFeedback_u16p0_CtApComOutput
#define Rte_Read_PpSvcStateOutput_SvcState_SvcState_u8p0 Rte_Read_PpSvcStateOutput_SvcState_SvcState_u8p0_CtApComOutput
#define Rte_Read_PpSvcStateOutput_SvcState_VibrationLevel_u8p0 Rte_Read_PpSvcStateOutput_SvcState_VibrationLevel_u8p0_CtApComOutput
#define Rte_Read_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4 Rte_Read_PpTasOutput_Tas_SteeringAngle_InterCom_s16p4_CtApComOutput
#define Rte_Read_PpTasOutput_Tas_SteeringAngle_s16p4 Rte_Read_PpTasOutput_Tas_SteeringAngle_s16p4_CtApComOutput
#define Rte_Read_PpTosOutput_Tos_HandTorque_InterCom_s16p10 Rte_Read_PpTosOutput_Tos_HandTorque_InterCom_s16p10_CtApComOutput
#define Rte_Read_PpTosOutput_Tos_HandTorque_s16p10 Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtApComOutput
#define Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10 Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtApComOutput


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_RCtApComOutput_100ms RCtApComOutput_100ms   
#define RTE_RUNNABLE_RCtApComOutput_10ms RCtApComOutput_10ms   
#define RTE_RUNNABLE_RCtApComOutput_20ms RCtApComOutput_20ms   
#define RTE_RUNNABLE_RCtApComOutput_2ms RCtApComOutput_2ms   
#define RTE_RUNNABLE_RCtApComOutput_5ms RCtApComOutput_5ms   

void RCtApComOutput_100ms(void);
void RCtApComOutput_10ms(void);
void RCtApComOutput_20ms(void);
void RCtApComOutput_2ms(void);
void RCtApComOutput_5ms(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPAPCOMOUTPUT_H */
