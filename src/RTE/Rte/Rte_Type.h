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
 * @file              : Rte_Type.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:07
 * @customer          : iSoft
 * @description       : Header file containing user defined AUTOSAR types
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/
#ifndef RTE_TYPE_H
#define RTE_TYPE_H
/* PRQA S 1336 EOF */ /* VL_Rte_NoFuncParaIdentifier */
/* PRQA S 0631, 1508, 1506 EOF */ /* VL_Rte_Mutitypedef */
/* PRQA S 1710 EOF */ /* VL_Rte_SimilarIdentifier */
/* PRQA S 0750 EOF */ /* VL_Rte_UnionDefined */
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte.h"
#include "SchM_Type.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/
#define RTE_MODE_DcmControlDTCSetting ((uint8)0U)
#define RTE_MODE_DcmDiagnosticSessionControl ((uint8)1U)
#define RTE_MODE_DcmEcuReset ((uint8)2U)
#define RTE_MODE_EcuM_Mode ((uint8)3U)
#define RTE_MODE_WdgM_Mode ((uint8)4U)

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
typedef uint8 Rte_MetaData_IOCData_Type_1byte[1];
typedef uint8 Rte_MetaData_IOCData_Type_2byte[2];
typedef uint8 Rte_MetaData_IOCData_Type_4byte[4];
typedef uint8 Rte_MetaData_IOCData_Type_8byte[8];
typedef struct
{
    uint16 clientId;
    uint16 sequenceCounter;
} Rte_Cs_TransactionHandleType;
typedef uint8 * uint8_ptr;
typedef uint8 uint8_Cs;
typedef uint16 uint16_Cs;

typedef uint16 uint16_Mode;

typedef boolean Boolean;
typedef sint16 Dcm_DataElement_DcmDspData_0x0127_PrimitiveType;
typedef sint16 Dcm_DataElement_DcmDspData_0x0128_PrimitiveType;
typedef sint16 Dcm_DataElement_DcmDspData_0x012A_PrimitiveType;
typedef sint16 Dcm_DataElement_DcmDspData_0x012B_PrimitiveType;
typedef uint16 Dcm_DataElement_DcmDspData_0x0133_PrimitiveType;
typedef uint16 Dcm_DataElement_DcmDspData_0x0B03_PrimitiveType;
typedef uint16 Dcm_DataElement_DcmDspData_0x0B05_PrimitiveType;
typedef uint8 Dcm_NegativeResponseCodeType;
typedef uint8 Dcm_OpStatusType;
typedef uint8 Dcm_ProtocolType;
typedef uint8 Dcm_SecLevelType;
typedef uint8 Dcm_SesCtrlType;
typedef uint8 Dcm_StartDataOut_DcmDspRoutine_0x0203_DcmDspStartRoutineOutSignal_0PrimitiveType;
typedef uint8 Dcm_StartDataOut_DcmDspRoutine_0x5500_DcmDspStartRoutineOutSignal_0PrimitiveType;
typedef uint8 Dcm_StartDataOut_DcmDspRoutine_0x5501_DcmDspStartRoutineOutSignal_0PrimitiveType;
typedef uint8 Dem_DTCFormatType;
typedef uint8 Dem_DTCKindType;
typedef uint8 Dem_DTCOriginType;
typedef sint16 Dem_DataPrimitiveType_DemDataElementClass_012A;
typedef sint16 Dem_DataPrimitiveType_DemDataElementClass_012B;
typedef uint16 Dem_DataPrimitiveType_DemDataElementClass_0B03;
typedef uint16 Dem_DataPrimitiveType_DemDataElementClass_0B05;
typedef uint8 Dem_DebounceResetStatusType;
typedef uint8 Dem_DebouncingStateType;
typedef uint16 Dem_EventIdType;
typedef uint8 Dem_EventStatusType;
typedef uint8 Dem_IndicatorStatusType;
typedef uint8 Dem_InitMonitorReasonType;
typedef uint8 Dem_OperationCycleStateType;
typedef uint8 Dem_UdsStatusByteType;
typedef uint8 EcuM_BootTargetType;
typedef uint8 EcuM_ShutdownCauseType;
typedef uint16 EcuM_ShutdownModeType;
typedef uint8 EcuM_ShutdownTargetType;
typedef uint32 EcuM_TimeType;
typedef uint8 EcuM_UserType;
typedef uint16 FiM_FunctionIdType;
typedef uint16 NvM_BlockIdType;
typedef uint8 NvM_BlockRequestType;
typedef uint8 NvM_InitBlockRequestType;
typedef uint8 NvM_RequestResultType;
typedef sint8 SInt8;
typedef uint16 UInt16;
typedef uint32 UInt32;
typedef uint8 UInt8;
typedef uint16 WdgM_CheckpointIdType;
typedef uint8 WdgM_GlobalStatusType;
typedef uint8 WdgM_LocalStatusType;
typedef uint8 WdgM_ModeType;
typedef uint16 WdgM_SupervisedEntityIdType;
typedef const void * ConstVoidPtr;
typedef void * VoidPtr;
typedef uint16 ACU_YawRate_ACU_YRS_119;
typedef boolean ACU_YawrateValidity_ACU_YRS_119;
typedef uint16 BCM_BattVolt_IBCM6;
typedef uint8 BCM_IgnitionSt_IBCM3;
typedef uint8 CheckSum119_ACU_YRS_119;
typedef uint8 CheckSum_EPS1_TAS1;
typedef uint8 Checksum0D0_HAD_EPS1;
typedef uint8 Checksum0D1_EPS1_HAD;
typedef uint8 Checksum0D2_EPS1_Info3;
typedef uint8 Checksum30A_OTAInfo;
typedef uint8 EPS1_APA_Checksum_EPS1_APA;
typedef uint8 EPS1_APA_ProhibitedResaon_EPS1_APA;
typedef uint8 EPS1_APA_RollingCount_EPS1_APA;
typedef uint8 EPS1_APA_Status_EPS1_APA;
typedef uint8 EPS1_AbortFb_EPS1_HAD;
typedef uint8 EPS1_AdsReqErrorFb_EPS1_HAD;
typedef uint8 EPS1_AgCtrlAvl_EPS1_HAD;
typedef uint8 EPS1_AgCtrlSts_EPS1_HAD;
typedef boolean EPS1_AsscMotCrtTqVld_EPS1_Info3;
typedef uint16 EPS1_AsscMotCrtTq_EPS1_Info3;
typedef uint8 EPS1_CheckSum_EPS2_EPS1_TAS2;
typedef uint8 EPS1_CheckSum_EPS3_EPS1_Info1;
typedef boolean EPS1_DriverOverride_EPS1_Info1;
typedef uint8 EPS1_DualSideActEffSupr_EPS1_HAD;
typedef uint8 EPS1_ElectPowerConsumption_EPS1_Info2;
typedef boolean EPS1_HandsOnStsVld_EPS1_HAD;
typedef boolean EPS1_HandsOnSts_EPS1_HAD;
typedef sint16 EPS1_LKACurrentOverlay_EPS1_Info1;
typedef uint8 EPS1_LKAState_EPS1_Info1;
typedef uint8 EPS1_LdwWarnAvl_EPS1_HAD;
typedef uint8 EPS1_LdwWarnSts_EPS1_HAD;
typedef uint16 EPS1_Motor_Tq1_EPS1_Info3;
typedef uint16 EPS1_Motor_Tq2_EPS1_Info3;
typedef uint8 EPS1_MultiModeSt_EPS1_Info2;
typedef uint8 EPS1_Private_AngleCtrlRequstSt_EPS1_Private;
typedef uint8 EPS1_Private_AngleCtrlRequst_EPS1_Private;
typedef uint16 EPS1_Private_AngleRequst_EPS1_Private;
typedef uint8 EPS1_Private_CheckSum_EPS1_Private;
typedef uint8 EPS1_Private_Counter_EPS1_Private;
typedef uint16 EPS1_Private_EngSpd_EPS1_Private;
typedef uint16 EPS1_Private_HandTorque_EPS1_Private;
typedef uint8 EPS1_Private_LacState_EPS1_Private;
typedef uint8 EPS1_Private_LtcState_EPS1_Private;
typedef uint8 EPS1_Private_ModeRequest_EPS1_Private;
typedef uint16 EPS1_Private_RequestTorque_EPS1_Private;
typedef uint8 EPS1_Private_SteerTqEna_EPS1_Private;
typedef uint16 EPS1_Private_SteerTqReq_EPS1_Private;
typedef uint16 EPS1_Private_SteeringAngle_EPS1_Private;
typedef uint8 EPS1_Private_SvcState_EPS1_Private;
typedef uint8 EPS1_Private_SystemMode_EPS1_Private;
typedef uint8 EPS1_Private_TorqueCtrlRequstSt_EPS1_Private;
typedef uint16 EPS1_Private_VehSpd_EPS1_Private;
typedef uint8 EPS1_Private_VibrationCtrlRequst_EPS1_Private;
typedef uint8 EPS1_Private_VibrationLevelReq_EPS1_Private;
typedef uint16 EPS1_Private_YawRate_EPS1_Private;
typedef uint8 EPS1_RollingCount_EPS2_EPS1_TAS2;
typedef uint8 EPS1_RollingCount_EPS3_EPS1_Info1;
typedef boolean EPS1_SteerDrvrOvrdVld_EPS1_HAD;
typedef boolean EPS1_SteerDrvrOvrd_EPS1_HAD;
typedef uint8 EPS1_SteerMod_EPS1_HAD;
typedef boolean EPS1_SteerTqFltVld_EPS1_HAD;
typedef uint16 EPS1_SteerTqFlt_EPS1_HAD;
typedef boolean EPS1_SteeringHoldState_EPS1_TAS2;
typedef boolean EPS1_SteeringTorqueSensorSt_EPS1_TAS2;
typedef uint16 EPS1_SteeringTorqueValue_EPS1_TAS2;
typedef boolean EPS1_TAS_CalibratedStatus_EPS1_TAS1;
typedef boolean EPS1_TAS_FailureSts_EPS1_TAS1;
typedef sint16 EPS1_TAS_SteeringAngle_EPS1_TAS1;
typedef uint8 EPS1_TAS_SteeringRotSpd_EPS1_TAS1;
typedef boolean EPS1_TorqueLimitationState_EPS1_Info1;
typedef uint8 EPS1_TqCtrlAvl_EPS1_HAD;
typedef uint8 EPS1_TqCtrlSts_EPS1_HAD;
typedef uint8 EPS1_WarningLampSt_EPS1_Info2;
typedef uint8 EPS2_Private_AngleCtrlRequstSt_EPS2_Private;
typedef uint8 EPS2_Private_AngleCtrlRequst_EPS2_Private;
typedef uint16 EPS2_Private_AngleRequst_EPS2_Private;
typedef uint8 EPS2_Private_CheckSum_EPS2_Private;
typedef uint8 EPS2_Private_Counter_EPS2_Private;
typedef uint16 EPS2_Private_EngSpd_EPS2_Private;
typedef uint16 EPS2_Private_HandTorque_EPS2_Private;
typedef uint8 EPS2_Private_LacState_EPS2_Private;
typedef uint8 EPS2_Private_LtcState_EPS2_Private;
typedef uint8 EPS2_Private_ModeRequest_EPS2_Private;
typedef uint16 EPS2_Private_RequestTorque_EPS2_Private;
typedef uint8 EPS2_Private_SteerTqEna_EPS2_Private;
typedef uint16 EPS2_Private_SteerTqReq_EPS2_Private;
typedef uint16 EPS2_Private_SteeringAngle_EPS2_Private;
typedef uint8 EPS2_Private_SvcState_EPS2_Private;
typedef uint8 EPS2_Private_SystemMode_EPS2_Private;
typedef uint8 EPS2_Private_TorqueCtrlRequstSt_EPS2_Private;
typedef uint16 EPS2_Private_VehSpd_EPS2_Private;
typedef uint8 EPS2_Private_VibrationCtrlRequst_EPS2_Private;
typedef uint8 EPS2_Private_VibrationLevelReq_EPS2_Private;
typedef uint16 EPS2_Private_YawRate_EPS2_Private;
typedef uint8 ESC_CheckSumA0_ESC2;
typedef uint8 ESC_CheckSumA1_ESC_WheelSpd;
typedef boolean ESC_FLWHeelSpdFaultSignal_ESC_WheelSpd;
typedef boolean ESC_FRWHeelSpdFaultSignal_ESC_WheelSpd;
typedef uint16 ESC_FrontLeftWHeelSpd_ESC_WheelSpd;
typedef uint16 ESC_FrontRightWHeelSpd_ESC_WheelSpd;
typedef uint8 ESC_RollingCountA0_ESC2;
typedef uint8 ESC_RollingCountA1_ESC_WheelSpd;
typedef boolean ESC_VehSpdValidFlag_ESC2;
typedef uint16 ESC_VehSpd_ESC2;
typedef boolean HAD_LdwWarningCmdVld_HAD_EPS1;
typedef uint8 HAD_LdwWarningCmd_HAD_EPS1;
typedef uint8 HAD_SteerAgEna_HAD_EPS1;
typedef uint8 HAD_SteerAgModLevel_HAD_EPS1;
typedef uint8 HAD_SteerAgMod_HAD_EPS1;
typedef uint16 HAD_SteerAgReq_HAD_EPS1;
typedef boolean HAD_SteerAgVld_HAD_EPS1;
typedef uint8 HAD_SteerGainLevel_HAD_EPS1;
typedef uint8 HAD_SteerTqEna_HAD_EPS1;
typedef uint8 HAD_SteerTqMod_HAD_EPS1;
typedef uint16 HAD_SteerTqReq_HAD_EPS1;
typedef boolean HAD_SteerTqVld_HAD_EPS1;
typedef boolean HAD_SteerwheelWarnReqVld_HAD_EPS1;
typedef uint8 HAD_SteerwheelWarnReq_HAD_EPS1;
typedef uint32 IC_TotalOdmeter_IC1;
typedef uint8 MP5_EPSSelectedDrivingMode_MP5_8;
typedef uint8 MP5_TBOX_Time_Date_MP5_Time;
typedef uint8 MP5_TBOX_Time_Hour_MP5_Time;
typedef uint8 MP5_TBOX_Time_Minute_MP5_Time;
typedef uint8 MP5_TBOX_Time_Month_MP5_Time;
typedef uint8 MP5_TBOX_Time_Second_MP5_Time;
typedef boolean MP5_TBOX_Time_Valid_MP5_Time;
typedef boolean MP5_TBOX_Time_YearMark_MP5_Time;
typedef uint8 MP5_TBOX_Time_Year_MP5_Time;
typedef uint8 OTA_EstimatedUpgradeTime_OTAInfo;
typedef boolean OTA_ModeSt_OTAInfo;
typedef boolean PDCU_DrivingPermit_VCU5;
typedef uint8 RollingCount_EPS1_TAS1;
typedef uint8 RollingCounter0D0_HAD_EPS1;
typedef uint8 RollingCounter0D1_EPS1_HAD;
typedef uint8 RollingCounter0D2_EPS1_Info3;
typedef uint8 RollingCounter119_ACU_YRS_119;
typedef uint8 RollingCounter30A_OTAInfo;
struct Rte_struct_DateType
{
    uint16 Time_Year;
    uint8 Time_Month;
    uint8 Time_Date;
    uint8 Time_Hour;
    uint8 Time_Minute;
    uint8 Time_Second;
};
typedef struct Rte_struct_DateType DateType;
struct Rte_struct_EPS_SG_EPS_Private_EPS1_Private_idt
{
    EPS1_Private_AngleCtrlRequstSt_EPS1_Private EPS1_Private_AngleCtrlRequstSt_EPS1_Private;
    EPS1_Private_TorqueCtrlRequstSt_EPS1_Private EPS1_Private_TorqueCtrlRequstSt_EPS1_Private;
    EPS1_Private_VibrationCtrlRequst_EPS1_Private EPS1_Private_VibrationCtrlRequst_EPS1_Private;
    EPS1_Private_VibrationLevelReq_EPS1_Private EPS1_Private_VibrationLevelReq_EPS1_Private;
    EPS1_Private_SvcState_EPS1_Private EPS1_Private_SvcState_EPS1_Private;
    EPS1_Private_SteerTqReq_EPS1_Private EPS1_Private_SteerTqReq_EPS1_Private;
    EPS1_Private_SteerTqEna_EPS1_Private EPS1_Private_SteerTqEna_EPS1_Private;
    EPS1_Private_LtcState_EPS1_Private EPS1_Private_LtcState_EPS1_Private;
    EPS1_Private_LacState_EPS1_Private EPS1_Private_LacState_EPS1_Private;
    EPS1_Private_AngleRequst_EPS1_Private EPS1_Private_AngleRequst_EPS1_Private;
    EPS1_Private_HandTorque_EPS1_Private EPS1_Private_HandTorque_EPS1_Private;
    EPS1_Private_ModeRequest_EPS1_Private EPS1_Private_ModeRequest_EPS1_Private;
    EPS1_Private_RequestTorque_EPS1_Private EPS1_Private_RequestTorque_EPS1_Private;
    EPS1_Private_SteeringAngle_EPS1_Private EPS1_Private_SteeringAngle_EPS1_Private;
    EPS1_Private_YawRate_EPS1_Private EPS1_Private_YawRate_EPS1_Private;
    EPS1_Private_SystemMode_EPS1_Private EPS1_Private_SystemMode_EPS1_Private;
    EPS1_Private_AngleCtrlRequst_EPS1_Private EPS1_Private_AngleCtrlRequst_EPS1_Private;
    EPS1_Private_VehSpd_EPS1_Private EPS1_Private_VehSpd_EPS1_Private;
    EPS1_Private_EngSpd_EPS1_Private EPS1_Private_EngSpd_EPS1_Private;
    EPS1_Private_Counter_EPS1_Private EPS1_Private_Counter_EPS1_Private;
    EPS1_Private_CheckSum_EPS1_Private EPS1_Private_CheckSum_EPS1_Private;
};
typedef struct Rte_struct_EPS_SG_EPS_Private_EPS1_Private_idt EPS_SG_EPS_Private_EPS1_Private_idt;
struct Rte_struct_EPS_SG_EPS_Private_EPS2_Private_idt
{
    EPS2_Private_AngleCtrlRequstSt_EPS2_Private EPS2_Private_AngleCtrlRequstSt_EPS2_Private;
    EPS2_Private_TorqueCtrlRequstSt_EPS2_Private EPS2_Private_TorqueCtrlRequstSt_EPS2_Private;
    EPS2_Private_VibrationCtrlRequst_EPS2_Private EPS2_Private_VibrationCtrlRequst_EPS2_Private;
    EPS2_Private_VibrationLevelReq_EPS2_Private EPS2_Private_VibrationLevelReq_EPS2_Private;
    EPS2_Private_SvcState_EPS2_Private EPS2_Private_SvcState_EPS2_Private;
    EPS2_Private_SteerTqReq_EPS2_Private EPS2_Private_SteerTqReq_EPS2_Private;
    EPS2_Private_SteerTqEna_EPS2_Private EPS2_Private_SteerTqEna_EPS2_Private;
    EPS2_Private_LtcState_EPS2_Private EPS2_Private_LtcState_EPS2_Private;
    EPS2_Private_LacState_EPS2_Private EPS2_Private_LacState_EPS2_Private;
    EPS2_Private_AngleCtrlRequst_EPS2_Private EPS2_Private_AngleCtrlRequst_EPS2_Private;
    EPS2_Private_AngleRequst_EPS2_Private EPS2_Private_AngleRequst_EPS2_Private;
    EPS2_Private_HandTorque_EPS2_Private EPS2_Private_HandTorque_EPS2_Private;
    EPS2_Private_ModeRequest_EPS2_Private EPS2_Private_ModeRequest_EPS2_Private;
    EPS2_Private_RequestTorque_EPS2_Private EPS2_Private_RequestTorque_EPS2_Private;
    EPS2_Private_SteeringAngle_EPS2_Private EPS2_Private_SteeringAngle_EPS2_Private;
    EPS2_Private_SystemMode_EPS2_Private EPS2_Private_SystemMode_EPS2_Private;
    EPS2_Private_YawRate_EPS2_Private EPS2_Private_YawRate_EPS2_Private;
    EPS2_Private_CheckSum_EPS2_Private EPS2_Private_CheckSum_EPS2_Private;
    EPS2_Private_Counter_EPS2_Private EPS2_Private_Counter_EPS2_Private;
    EPS2_Private_EngSpd_EPS2_Private EPS2_Private_EngSpd_EPS2_Private;
    EPS2_Private_VehSpd_EPS2_Private EPS2_Private_VehSpd_EPS2_Private;
};
typedef struct Rte_struct_EPS_SG_EPS_Private_EPS2_Private_idt EPS_SG_EPS_Private_EPS2_Private_idt;
struct Rte_struct_EPS_SG_SignalGroup_ACU_YRS_119_idt
{
    ACU_YawRate_ACU_YRS_119 ACU_YawRate_ACU_YRS_119;
    ACU_YawrateValidity_ACU_YRS_119 ACU_YawrateValidity_ACU_YRS_119;
    RollingCounter119_ACU_YRS_119 RollingCounter119_ACU_YRS_119;
    CheckSum119_ACU_YRS_119 CheckSum119_ACU_YRS_119;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_ACU_YRS_119_idt EPS_SG_SignalGroup_ACU_YRS_119_idt;
struct Rte_struct_EPS_SG_SignalGroup_EPS1_APA_idt
{
    EPS1_APA_RollingCount_EPS1_APA EPS1_APA_RollingCount_EPS1_APA;
    EPS1_APA_Checksum_EPS1_APA EPS1_APA_Checksum_EPS1_APA;
    EPS1_APA_ProhibitedResaon_EPS1_APA EPS1_APA_ProhibitedResaon_EPS1_APA;
    EPS1_APA_Status_EPS1_APA EPS1_APA_Status_EPS1_APA;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_EPS1_APA_idt EPS_SG_SignalGroup_EPS1_APA_idt;
struct Rte_struct_EPS_SG_SignalGroup_EPS1_HAD_idt
{
    EPS1_SteerTqFlt_EPS1_HAD EPS1_SteerTqFlt_EPS1_HAD;
    EPS1_SteerTqFltVld_EPS1_HAD EPS1_SteerTqFltVld_EPS1_HAD;
    EPS1_AgCtrlAvl_EPS1_HAD EPS1_AgCtrlAvl_EPS1_HAD;
    EPS1_AgCtrlSts_EPS1_HAD EPS1_AgCtrlSts_EPS1_HAD;
    EPS1_TqCtrlAvl_EPS1_HAD EPS1_TqCtrlAvl_EPS1_HAD;
    EPS1_TqCtrlSts_EPS1_HAD EPS1_TqCtrlSts_EPS1_HAD;
    EPS1_LdwWarnAvl_EPS1_HAD EPS1_LdwWarnAvl_EPS1_HAD;
    EPS1_LdwWarnSts_EPS1_HAD EPS1_LdwWarnSts_EPS1_HAD;
    EPS1_SteerDrvrOvrd_EPS1_HAD EPS1_SteerDrvrOvrd_EPS1_HAD;
    EPS1_SteerDrvrOvrdVld_EPS1_HAD EPS1_SteerDrvrOvrdVld_EPS1_HAD;
    EPS1_HandsOnSts_EPS1_HAD EPS1_HandsOnSts_EPS1_HAD;
    EPS1_HandsOnStsVld_EPS1_HAD EPS1_HandsOnStsVld_EPS1_HAD;
    EPS1_AdsReqErrorFb_EPS1_HAD EPS1_AdsReqErrorFb_EPS1_HAD;
    EPS1_AbortFb_EPS1_HAD EPS1_AbortFb_EPS1_HAD;
    EPS1_DualSideActEffSupr_EPS1_HAD EPS1_DualSideActEffSupr_EPS1_HAD;
    EPS1_SteerMod_EPS1_HAD EPS1_SteerMod_EPS1_HAD;
    RollingCounter0D1_EPS1_HAD RollingCounter0D1_EPS1_HAD;
    Checksum0D1_EPS1_HAD Checksum0D1_EPS1_HAD;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_EPS1_HAD_idt EPS_SG_SignalGroup_EPS1_HAD_idt;
struct Rte_struct_EPS_SG_SignalGroup_EPS1_Info1_idt
{
    EPS1_DriverOverride_EPS1_Info1 EPS1_DriverOverride_EPS1_Info1;
    EPS1_TorqueLimitationState_EPS1_Info1 EPS1_TorqueLimitationState_EPS1_Info1;
    EPS1_LKAState_EPS1_Info1 EPS1_LKAState_EPS1_Info1;
    EPS1_LKACurrentOverlay_EPS1_Info1 EPS1_LKACurrentOverlay_EPS1_Info1;
    EPS1_RollingCount_EPS3_EPS1_Info1 EPS1_RollingCount_EPS3_EPS1_Info1;
    EPS1_CheckSum_EPS3_EPS1_Info1 EPS1_CheckSum_EPS3_EPS1_Info1;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_EPS1_Info1_idt EPS_SG_SignalGroup_EPS1_Info1_idt;
struct Rte_struct_EPS_SG_SignalGroup_EPS1_Info2_idt
{
    EPS1_WarningLampSt_EPS1_Info2 EPS1_WarningLampSt_EPS1_Info2;
    EPS1_MultiModeSt_EPS1_Info2 EPS1_MultiModeSt_EPS1_Info2;
    EPS1_ElectPowerConsumption_EPS1_Info2 EPS1_ElectPowerConsumption_EPS1_Info2;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_EPS1_Info2_idt EPS_SG_SignalGroup_EPS1_Info2_idt;
struct Rte_struct_EPS_SG_SignalGroup_EPS1_Info3_idt
{
    EPS1_AsscMotCrtTq_EPS1_Info3 EPS1_AsscMotCrtTq_EPS1_Info3;
    EPS1_AsscMotCrtTqVld_EPS1_Info3 EPS1_AsscMotCrtTqVld_EPS1_Info3;
    EPS1_Motor_Tq1_EPS1_Info3 EPS1_Motor_Tq1_EPS1_Info3;
    EPS1_Motor_Tq2_EPS1_Info3 EPS1_Motor_Tq2_EPS1_Info3;
    RollingCounter0D2_EPS1_Info3 RollingCounter0D2_EPS1_Info3;
    Checksum0D2_EPS1_Info3 Checksum0D2_EPS1_Info3;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_EPS1_Info3_idt EPS_SG_SignalGroup_EPS1_Info3_idt;
struct Rte_struct_EPS_SG_SignalGroup_EPS1_TAS1_idt
{
    EPS1_TAS_SteeringAngle_EPS1_TAS1 EPS1_TAS_SteeringAngle_EPS1_TAS1;
    EPS1_TAS_CalibratedStatus_EPS1_TAS1 EPS1_TAS_CalibratedStatus_EPS1_TAS1;
    EPS1_TAS_SteeringRotSpd_EPS1_TAS1 EPS1_TAS_SteeringRotSpd_EPS1_TAS1;
    EPS1_TAS_FailureSts_EPS1_TAS1 EPS1_TAS_FailureSts_EPS1_TAS1;
    CheckSum_EPS1_TAS1 CheckSum_EPS1_TAS1;
    RollingCount_EPS1_TAS1 RollingCount_EPS1_TAS1;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_EPS1_TAS1_idt EPS_SG_SignalGroup_EPS1_TAS1_idt;
struct Rte_struct_EPS_SG_SignalGroup_EPS1_TAS2_idt
{
    EPS1_SteeringTorqueSensorSt_EPS1_TAS2 EPS1_SteeringTorqueSensorSt_EPS1_TAS2;
    EPS1_SteeringTorqueValue_EPS1_TAS2 EPS1_SteeringTorqueValue_EPS1_TAS2;
    EPS1_SteeringHoldState_EPS1_TAS2 EPS1_SteeringHoldState_EPS1_TAS2;
    EPS1_RollingCount_EPS2_EPS1_TAS2 EPS1_RollingCount_EPS2_EPS1_TAS2;
    EPS1_CheckSum_EPS2_EPS1_TAS2 EPS1_CheckSum_EPS2_EPS1_TAS2;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_EPS1_TAS2_idt EPS_SG_SignalGroup_EPS1_TAS2_idt;
struct Rte_struct_EPS_SG_SignalGroup_ESC2_idt
{
    ESC_CheckSumA0_ESC2 ESC_CheckSumA0_ESC2;
    ESC_VehSpdValidFlag_ESC2 ESC_VehSpdValidFlag_ESC2;
    ESC_VehSpd_ESC2 ESC_VehSpd_ESC2;
    ESC_RollingCountA0_ESC2 ESC_RollingCountA0_ESC2;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_ESC2_idt EPS_SG_SignalGroup_ESC2_idt;
struct Rte_struct_EPS_SG_SignalGroup_ESC_WheelSpd_idt
{
    ESC_FLWHeelSpdFaultSignal_ESC_WheelSpd ESC_FLWHeelSpdFaultSignal_ESC_WheelSpd;
    ESC_FrontLeftWHeelSpd_ESC_WheelSpd ESC_FrontLeftWHeelSpd_ESC_WheelSpd;
    ESC_FrontRightWHeelSpd_ESC_WheelSpd ESC_FrontRightWHeelSpd_ESC_WheelSpd;
    ESC_FRWHeelSpdFaultSignal_ESC_WheelSpd ESC_FRWHeelSpdFaultSignal_ESC_WheelSpd;
    ESC_RollingCountA1_ESC_WheelSpd ESC_RollingCountA1_ESC_WheelSpd;
    ESC_CheckSumA1_ESC_WheelSpd ESC_CheckSumA1_ESC_WheelSpd;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_ESC_WheelSpd_idt EPS_SG_SignalGroup_ESC_WheelSpd_idt;
struct Rte_struct_EPS_SG_SignalGroup_HAD_EPS1_idt
{
    HAD_SteerAgReq_HAD_EPS1 HAD_SteerAgReq_HAD_EPS1;
    HAD_SteerAgModLevel_HAD_EPS1 HAD_SteerAgModLevel_HAD_EPS1;
    HAD_SteerAgMod_HAD_EPS1 HAD_SteerAgMod_HAD_EPS1;
    HAD_SteerAgVld_HAD_EPS1 HAD_SteerAgVld_HAD_EPS1;
    HAD_SteerAgEna_HAD_EPS1 HAD_SteerAgEna_HAD_EPS1;
    HAD_SteerGainLevel_HAD_EPS1 HAD_SteerGainLevel_HAD_EPS1;
    HAD_SteerTqReq_HAD_EPS1 HAD_SteerTqReq_HAD_EPS1;
    HAD_SteerTqVld_HAD_EPS1 HAD_SteerTqVld_HAD_EPS1;
    HAD_SteerTqMod_HAD_EPS1 HAD_SteerTqMod_HAD_EPS1;
    HAD_SteerTqEna_HAD_EPS1 HAD_SteerTqEna_HAD_EPS1;
    HAD_LdwWarningCmd_HAD_EPS1 HAD_LdwWarningCmd_HAD_EPS1;
    HAD_LdwWarningCmdVld_HAD_EPS1 HAD_LdwWarningCmdVld_HAD_EPS1;
    HAD_SteerwheelWarnReq_HAD_EPS1 HAD_SteerwheelWarnReq_HAD_EPS1;
    HAD_SteerwheelWarnReqVld_HAD_EPS1 HAD_SteerwheelWarnReqVld_HAD_EPS1;
    RollingCounter0D0_HAD_EPS1 RollingCounter0D0_HAD_EPS1;
    Checksum0D0_HAD_EPS1 Checksum0D0_HAD_EPS1;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_HAD_EPS1_idt EPS_SG_SignalGroup_HAD_EPS1_idt;
struct Rte_struct_EPS_SG_SignalGroup_IBCM3_idt
{
    BCM_IgnitionSt_IBCM3 BCM_IgnitionSt_IBCM3;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_IBCM3_idt EPS_SG_SignalGroup_IBCM3_idt;
struct Rte_struct_EPS_SG_SignalGroup_IBCM6_idt
{
    BCM_BattVolt_IBCM6 BCM_BattVolt_IBCM6;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_IBCM6_idt EPS_SG_SignalGroup_IBCM6_idt;
struct Rte_struct_EPS_SG_SignalGroup_IC1_idt
{
    IC_TotalOdmeter_IC1 IC_TotalOdmeter_IC1;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_IC1_idt EPS_SG_SignalGroup_IC1_idt;
struct Rte_struct_EPS_SG_SignalGroup_MP5_8_idt
{
    MP5_EPSSelectedDrivingMode_MP5_8 MP5_EPSSelectedDrivingMode_MP5_8;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_MP5_8_idt EPS_SG_SignalGroup_MP5_8_idt;
struct Rte_struct_EPS_SG_SignalGroup_MP5_Time_idt
{
    MP5_TBOX_Time_Date_MP5_Time MP5_TBOX_Time_Date_MP5_Time;
    MP5_TBOX_Time_Hour_MP5_Time MP5_TBOX_Time_Hour_MP5_Time;
    MP5_TBOX_Time_Minute_MP5_Time MP5_TBOX_Time_Minute_MP5_Time;
    MP5_TBOX_Time_Month_MP5_Time MP5_TBOX_Time_Month_MP5_Time;
    MP5_TBOX_Time_Second_MP5_Time MP5_TBOX_Time_Second_MP5_Time;
    MP5_TBOX_Time_Valid_MP5_Time MP5_TBOX_Time_Valid_MP5_Time;
    MP5_TBOX_Time_Year_MP5_Time MP5_TBOX_Time_Year_MP5_Time;
    MP5_TBOX_Time_YearMark_MP5_Time MP5_TBOX_Time_YearMark_MP5_Time;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_MP5_Time_idt EPS_SG_SignalGroup_MP5_Time_idt;
struct Rte_struct_EPS_SG_SignalGroup_OTAInfo_idt
{
    OTA_ModeSt_OTAInfo OTA_ModeSt_OTAInfo;
    OTA_EstimatedUpgradeTime_OTAInfo OTA_EstimatedUpgradeTime_OTAInfo;
    RollingCounter30A_OTAInfo RollingCounter30A_OTAInfo;
    Checksum30A_OTAInfo Checksum30A_OTAInfo;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_OTAInfo_idt EPS_SG_SignalGroup_OTAInfo_idt;
struct Rte_struct_EPS_SG_SignalGroup_VCU5_idt
{
    PDCU_DrivingPermit_VCU5 PDCU_DrivingPermit_VCU5;
};
typedef struct Rte_struct_EPS_SG_SignalGroup_VCU5_idt EPS_SG_SignalGroup_VCU5_idt;
struct Rte_struct_IdtActDmp_Con
{
    uint16 ActDmp_ExeCycleTime_u16p0;
    uint16 ActDmp_YawDampingLowPassFilter_u16p10;
    uint16 ActDmp_FadeOutRate_u16p10;
};
typedef struct Rte_struct_IdtActDmp_Con IdtActDmp_Con;
struct Rte_struct_IdtActRet_Con
{
    uint16 ActRet_ExeCycleTime_u16p0;
    uint16 ActRet_HandTorqueFilterFactor_u16p10;
    uint16 ActRet_SteeringAngleFilterFactor_u16p10;
    uint16 ActRet_SteeringAngleSpeedFilterFactor_u16p10;
    uint16 ActRet_AsDampSwitchRate_u16p10;
    uint16 ActRet_FadeOutRate_u16p10;
    uint16 ActRet_TargetReturnKd_u16p10_M1;
    uint16 ActRet_TargetReturnKd_u16p10_M2;
    uint16 ActRet_TargetReturnKd_u16p10_M3;
};
typedef struct Rte_struct_IdtActRet_Con IdtActRet_Con;
struct Rte_struct_IdtAssCtrl_Con
{
    uint16 AssCtrl_ExeCycleTime_u16p0;
    uint16 AssCtrl_FadeOutRate_u16p10;
};
typedef struct Rte_struct_IdtAssCtrl_Con IdtAssCtrl_Con;
struct Rte_struct_IdtBattVoltCtrl_Con
{
    uint16 BattVoltCtrl_ExeCycleTime_u16p0;
    uint16 BattVoltCtrl_BatVoltLowPassFilter_u16p10;
    uint16 BattVoltCtrl_ReductionRate_u16p10;
    uint16 BattVoltCtrl_RecoverRate_u16p10;
    uint16 BattVoltCtrl_OverVoltDelayTime_u16p0;
    uint16 BattVoltCtrl_LowVoltDelayTime_u16p0;
};
typedef struct Rte_struct_IdtBattVoltCtrl_Con IdtBattVoltCtrl_Con;
struct Rte_struct_IdtDms_Con
{
    uint16 DMS_ExeCycleTime_u16p0;
    uint16 DMS_HandTorqueInhibit_u16p10;
    uint16 DMS_HandTorqueRecover_u16p10;
    uint16 DMS_HandTorqueInhibitTime_u16p0;
    uint16 DMS_HandTorqueRecoverTime_u16p0;
    uint16 DMS_SteeringAngleInhibit_u16p4;
    uint16 DMS_SteeringAngleRecover_u16p4;
    uint16 DMS_SteeringAngleInhibitTime_u16p0;
    uint16 DMS_SteeringAngleRecoverTime_u16p0;
    uint16 DMS_SteeringAngleSpeedInhibit_u16p3;
    uint16 DMS_SteeringAngleSpeedRecover_u16p3;
    uint16 DMS_SteeringAngleSpeedInhibitTime_u16p0;
    uint16 DMS_SteeringAngleSpeedRecoverTime_u16p0;
    uint16 DMS_VehicleSpeedInhibit_u16p6;
    uint16 DMS_VehicleSpeedRecover_u16p6;
    uint16 DMS_VehicleSpeedInhibitTime_u16p0;
    uint16 DMS_VehicleSpeedRecoverTime_u16p0;
};
typedef struct Rte_struct_IdtDms_Con IdtDms_Con;
struct Rte_struct_IdtErrorReation_Con
{
    uint32 ErrorReation_Crc;
};
typedef struct Rte_struct_IdtErrorReation_Con IdtErrorReation_Con;
struct Rte_struct_IdtFricCon
{
    uint16 MinLearnedCompTorque_u16p10;
    uint16 MaxLearnedCompTorque_u16p10;
    uint16 FixLearnedCompTorque_u16p10;
    boolean FrictionLearnedEnable_flag;
    uint16 MotTrqFilterFactor4FricDete_u16p10;
    uint16 MinSteeringAngle4FricDete_u16p4;
    uint16 MaxSteeringAngle4FricDete_u16p4;
    uint16 MinSteeringAngleSpeed4FricDete_u16p3;
    uint16 MaxSteeringAngleSpeed4FricDete_u16p3;
    uint16 MinVehicleSpeed4FricDete_u16p6;
    uint16 MaxVehicleSpeed4FricDete_u16p6;
    uint16 TargetCompTorqueFilter_u16p16;
    uint16 ShortTermCompTorqueFilter_u16p10;
    uint16 HysteresisTorqueFilter_u16p10;
    uint16 CompensationTorqueFilter_u16p10;
    boolean FrictionCompFunEnable_flag;
};
typedef struct Rte_struct_IdtFricCon IdtFricCon;
struct Rte_struct_IdtLacCalCon
{
    uint16 StopIntegrationGrowFactor_u16p10;
    uint8 DiviRequestAngleSet_u8p0;
    boolean EnableTarAgnleDiviSolve_flag;
    uint8 ReqAngleDelayStepSet_u8p0;
    uint8 SharingDriveMode_u8p0;
    uint8 ExeCycleTime_u8p0;
    uint16 EnableFriCompAngleSpdDiffAbove_u16p3;
    uint16 DisableFriCompAngleSpdDiffBelow_u16p3;
    uint16 EnableFriCompTBTBelow_u16p10;
    uint16 DisableFriCompTBTAbove_u16p10;
    boolean TargetStrAngSpdHySetEnable_flag;
    uint16 MinDiffTarCurrStrAngHySet_u16p4;
    uint16 MaxDiffTarCurrStrAngHySet_u16p4;
    uint16 DeteDiffTarCurrStrAngHySet_u16p4;
    uint8 DeteStepHySet_u8p0;
};
typedef struct Rte_struct_IdtLacCalCon IdtLacCalCon;
struct Rte_struct_IdtLacStateCon
{
    uint8 ExeCycleTime_u8p0;
    uint16 DriverOverrideTorque_u16p10;
    uint16 DriverOverrideTime_u16p0;
    uint16 InterruptTorqueLevel_u16p10;
    uint16 RecoverTorqueLevel_u16p10;
    uint16 MinActiveVehicleSpeed_u16p6;
    uint16 MaxActiveVehicleSpeed_u16p6;
    uint16 MaxRequstSteeringAngleTime_u16p0;
    uint16 MaxRequstSteeringAngleGradTime_u16p0;
    uint8 RequestGradCalDelaySet_u8p0;
    boolean FunctionAllowActive_flag;
    uint16 HandsOnTorqueThreshold_u16p10;
    uint16 HandsOnTimer_u16p0;
    uint16 HandsOnLowFreqDivide_u16p10;
};
typedef struct Rte_struct_IdtLacStateCon IdtLacStateCon;
struct Rte_struct_IdtLtcCalCon
{
    uint16 ExeCycleTime_u16p0;
    uint16 FadeOutRate_u16p10;
};
typedef struct Rte_struct_IdtLtcCalCon IdtLtcCalCon;
struct Rte_struct_IdtLtcStateCon
{
    uint8 CptLtcStateCon_ExeCycleTime_u8p0;
    uint16 CptLtcStateCon_DriverOverrideTorque_u16p10;
    uint16 CptLtcStateCon_DriverOverrideTime_u16p0;
    uint16 CptLtcStateCon_InterruptTorqueLevel_u16p10;
    uint16 CptLtcStateCon_RecoverTorqueLevel_u16p10;
    uint16 CptLtcStateCon_MinActiveVehicleSpeed_u16p6;
    uint16 CptLtcStateCon_MaxActiveVehicleSpeed_u16p6;
    uint16 CptLtcStateCon_MaxRequstSteeringTorqueTimeu16p0;
    uint16 CptLtcStateCon_MaxRequstSteeringTorqueGradTime_u16p0;
    uint8 CptLtcStateCon_RequestGradCalDelaySet_u8p0;
    boolean CptLtcStateCon_FunctionAllowActive_flag;
};
typedef struct Rte_struct_IdtLtcStateCon IdtLtcStateCon;
struct Rte_struct_IdtMotCtrl_Con
{
    sint8 MotCtrl_MotorSpeedSign_s8p0;
};
typedef struct Rte_struct_IdtMotCtrl_Con IdtMotCtrl_Con;
struct Rte_struct_IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10
{
    uint16 PowerFactor1[20];
    uint16 PowerFactor2[20];
    uint16 PowerFactor3[20];
};
typedef struct Rte_struct_IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10;
struct Rte_struct_IdtMotCtrl_FluxWeakFspTableSpeed_u16p0
{
    uint16 Speed1[20];
    uint16 Speed2[20];
    uint16 Speed3[20];
};
typedef struct Rte_struct_IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 IdtMotCtrl_FluxWeakFspTableSpeed_u16p0;
struct Rte_struct_IdtMotCtrl_FocExportedData
{
    float32 IqRef_f32;
    float32 IqFbk_f32;
    float32 IqPIOut_f32;
    float32 IdRef_f32;
    float32 IdFbk_f32;
    float32 IdPIOut_f32;
};
typedef struct Rte_struct_IdtMotCtrl_FocExportedData IdtMotCtrl_FocExportedData;
struct Rte_struct_IdtMotCtrl_PidMotorType
{
    float32 Pid_iq_kp1_f32;
    float32 Pid_iq_ki1_f32;
    float32 Pid_id_kp1_f32;
    float32 Pid_id_ki1_f32;
    float32 Pid_iq_kp2_f32;
    float32 Pid_iq_ki2_f32;
    float32 Pid_id_kp2_f32;
    float32 Pid_id_ki2_f32;
    float32 Pid_iq_kp3_f32;
    float32 Pid_iq_ki3_f32;
    float32 Pid_id_kp3_f32;
    float32 Pid_id_ki3_f32;
    float32 Pid_iq_kp4_f32;
    float32 Pid_iq_ki4_f32;
    float32 Pid_id_kp4_f32;
    float32 Pid_id_ki4_f32;
    float32 Pid_iq_max_f32;
    float32 Pid_id_max_f32;
    float32 Iq_DeadZone_f32;
    float32 Id_DeadZone_f32;
};
typedef struct Rte_struct_IdtMotCtrl_PidMotorType IdtMotCtrl_PidMotorType;
struct Rte_struct_IdtMotCtrl_SvgExportedData
{
    float32 Pwm1Cmpa_f32;
    float32 Pwm2Cmpa_f32;
    float32 Pwm3Cmpa_f32;
};
typedef struct Rte_struct_IdtMotCtrl_SvgExportedData IdtMotCtrl_SvgExportedData;
struct Rte_struct_IdtMotorPosCalData
{
    uint16 MotPosChannelCosAOffset_u16p0;
    uint16 MotPosChannelSinAOffset_u16p0;
    uint16 MotPosChannelCosBOffset_u16p0;
    uint16 MotPosChannelSinBOffset_u16p0;
    float32 MotPosChannelCosAAmpInverse_f32p0;
    float32 MotPosChannelSinAAmpInverse_f32p0;
    float32 MotPosChannelCosBAmpInverse_f32p0;
    float32 MotPosChannelSinBAmpInverse_f32p0;
    float32 MotPosElectricAngleOffset_f32p0;
    uint8 MotPosCalibrationDoneFlag_u8p0;
};
typedef struct Rte_struct_IdtMotorPosCalData IdtMotorPosCalData;
struct Rte_struct_IdtPdcCon
{
    uint16 HandTorqueFilterFactor_u16p10;
    uint16 HandTorqueDeadZoneForLearn_u16p10;
    uint16 LongTermIntegrationFactor_u16p16;
    uint16 ShortTermIntegrationFactor_u16p16;
    uint16 MaxShortTermMotorTorque_u16p10;
    uint16 MaxLongTermMotorTorque_u16p10;
    uint16 MaxCompensationTorque_u16p10;
    uint16 RampOutRate_u16p10;
    uint16 ExeCycleTime_u16p0;
};
typedef struct Rte_struct_IdtPdcCon IdtPdcCon;
struct Rte_struct_IdtPdcEnablePdc
{
    uint16 MaxHandTorqueForLearn_u16p10;
    uint16 MaxSteeringAngleForLearn_u16p4;
    uint16 MaxSteeringAngleSpeedForLearn_u16p3;
    uint16 MinVehicleSpeedForLearn_u16p6;
    uint16 MaxVehicleSpeedForLearn_u16p6;
    uint16 MaxYawRateForLearn_u16p7;
    uint16 MaxLgtAccForLearn_u16p10;
    uint16 WaitingTimeForLearn_u16p0;
};
typedef struct Rte_struct_IdtPdcEnablePdc IdtPdcEnablePdc;
struct Rte_struct_IdtPdcLeadpullForStWrongDete
{
    uint16 MinHandTorqueForStWrongDete_u16p10;
    uint16 MinStMotTrqForStWrongDete_u16p10;
    uint16 MinVehicleSpeedForStWrongDete_u16p6;
    uint16 MaxVehicleSpeedForStWrongDete_u16p6;
    uint16 WaitingTimeForStWrongDete_u16p0;
};
typedef struct Rte_struct_IdtPdcLeadpullForStWrongDete IdtPdcLeadpullForStWrongDete;
struct Rte_struct_IdtPdcLeadpullForTurn
{
    uint16 MinHandTorqueForTurn_u16p10;
    uint16 MinSteeringAngleForTurn_u16p4;
    uint16 MinVehicleSpeedForTurn_u16p6;
    uint16 MaxVehicleSpeedForTurn_u16p6;
    uint16 MinYawRateForTurn_u16p7;
    uint16 WaitingTimeForTurn_u16p0;
};
typedef struct Rte_struct_IdtPdcLeadpullForTurn IdtPdcLeadpullForTurn;
struct Rte_struct_IdtPidHandTorqueDiff
{
    uint16 TorqueDiff_Threshold_u16p10;
    float32 TorqueDiff_Max_f32;
    float32 TorqueDiff_Kb_f32;
};
typedef struct Rte_struct_IdtPidHandTorqueDiff IdtPidHandTorqueDiff;
struct Rte_struct_IdtPosEndCtrlDisable
{
    uint16 PosEndCtrl_DisableHandTorqueMax_u16p10;
    uint16 PosEndCtrl_DisableSteeringAngleSpeedMin_u16p3;
    uint16 PosEndCtrl_DisableVehicleSpeedMin_u16p6;
    uint16 PosEndCtrl_DisablePreventionTime_u16p0;
};
typedef struct Rte_struct_IdtPosEndCtrlDisable IdtPosEndCtrlDisable;
struct Rte_struct_IdtPosEndCtrlEnable
{
    uint16 PosEndCtrl_EnableHandTorqueMin_u16p10;
    uint16 PosEndCtrl_EnableMotorTorqueMin_u16p10;
    uint16 PosEndCtrl_EnableSteeringAngleSpeedMax_u16p3;
    uint16 PosEndCtrl_EnableVehicleSpeedMax_u16p6;
    uint16 PosEndCtrl_EnablePreventionTime_u16p0;
};
typedef struct Rte_struct_IdtPosEndCtrlEnable IdtPosEndCtrlEnable;
struct Rte_struct_IdtPosEndCtrl_Con
{
    uint16 PosEndCtrl_ExeCycleTime_u16p0;
    uint16 PosEndCtrl_ReductionRate_u16p10;
    uint16 PosEndCtrl_RecoverRate_u16p10;
    uint16 PosEndCtrl_TargetReductionLevel_u16p10;
};
typedef struct Rte_struct_IdtPosEndCtrl_Con IdtPosEndCtrl_Con;
struct Rte_struct_IdtSEndCtrl_Con
{
    uint16 SEndCtrl_ExeCycleTime_u16p0;
    uint16 SEndCtrl_FadeOutRate_u16p10;
};
typedef struct Rte_struct_IdtSEndCtrl_Con IdtSEndCtrl_Con;
struct Rte_struct_IdtSEndSdy_Con
{
    uint16 SEndSdy_ExeCycleTime_u16p0;
    sint16 SEndSdy_InitSEAngle_s16p4;
    sint16 SEndSdy_SEStudyAngleLowTh_s16p4;
    sint16 SEndSdy_SEStudyAngleHighTh_s16p4;
    uint16 SEndSdy_SEStudySteeringAngleSpeed_u16p3;
    uint16 SEndSdy_SEStudyHandTorque_u16p10;
    uint16 SEndSdy_SEStudyMotorTorque_u16p10;
    uint16 SEndSdy_SEStudyVehicleSpeed_u16p6;
    uint16 SEndSdy_SEStudyFinishTime_u16p0;
};
typedef struct Rte_struct_IdtSEndSdy_Con IdtSEndSdy_Con;
struct Rte_struct_IdtSteerCtrlCon
{
    uint16 SteerCtrl_FunctionMode_u16p0;
};
typedef struct Rte_struct_IdtSteerCtrlCon IdtSteerCtrlCon;
struct Rte_struct_IdtSvcCalCon
{
    uint16 ExeCycleTime_u16p0;
    uint16 MaxLimitedMotorTorque_u16p10;
    uint16 VibStartAngle_u16p0;
    uint8 VibrationWaveform_u8p0;
    uint16 LacActiveFactor_u16p10;
    uint8 SvcCal_PulseSelection_Lv1_u8p0;
    uint8 SvcCal_PulseSelection_Lv2_u8p0;
    uint8 SvcCal_PulseSelection_Lv3_u8p0;
};
typedef struct Rte_struct_IdtSvcCalCon IdtSvcCalCon;
struct Rte_struct_IdtSvcStateCon
{
    uint8 ExeCycleTime_u8p0;
    uint16 DriverOverrideTorque_u16p10;
    uint16 DriverOverrideTime_u16p0;
    uint16 InterruptTorqueLevel_u16p10;
    uint16 RecoverTorqueLevel_u16p10;
    uint16 MinActiveVehicleSpeed_u16p6;
    uint16 MaxActiveVehicleSpeed_u16p6;
    uint16 MaxAllowedVibTime_u16p0;
    boolean FunctionAllowActive_flag;
};
typedef struct Rte_struct_IdtSvcStateCon IdtSvcStateCon;
struct Rte_struct_IdtTas_Con
{
    sint8 Tas_AngleSign_s8p0;
};
typedef struct Rte_struct_IdtTas_Con IdtTas_Con;
struct Rte_struct_IdtTempCtrl_Con
{
    uint16 TempCtrl_ExeCycleTime_u16p0;
    uint16 TempCtrl_TempLowPassFilter_u16p10;
    uint16 TempCtrl_ReductionRate_u16p10;
    uint16 TempCtrl_RecoverRate_u16p10;
};
typedef struct Rte_struct_IdtTempCtrl_Con IdtTempCtrl_Con;
struct Rte_struct_IdtTempCtrl_TempEst
{
    uint16 TempCtrl_TempEstConstH_u16p10;
    uint16 TempCtrl_TempEstConstR_u16p10;
    uint16 TempCtrl_TempEstConstCm_u16p10;
    uint16 TempCtrl_TempEstConstA_u16p10;
    uint16 TempCtrl_TempEstConstFe_u16p10;
    boolean TempCtrl_TempEstEnable_flag;
};
typedef struct Rte_struct_IdtTempCtrl_TempEst IdtTempCtrl_TempEst;
struct Rte_struct_IdtTos_Con
{
    sint8 Tos_HandTorqueSign_s8p0;
    sint16 Tos_HandTorqueOffest_s16p10;
};
typedef struct Rte_struct_IdtTos_Con IdtTos_Con;
struct Rte_struct_IdtTqSum_Con
{
    sint8 TqSum_MotorTorqueGearSign_s8p0;
    sint8 TqSum_MotorAngleGearSign_s8p0;
    uint16 TqSum_ExeCycleTime_u16p0;
    uint16 TqSum_MotorTorqueRampInRate_u16p10;
    uint16 TqSum_MotorTorqueRampOutRate_u16p10;
    uint16 TqSum_MotorTorqueMaxLimit_u16p10;
};
typedef struct Rte_struct_IdtTqSum_Con IdtTqSum_Con;
typedef UInt8 ArrayType_NvMBlock_AngleOffset[2];
typedef UInt8 ArrayType_NvMBlock_CtCddMotPos[32];
typedef UInt8 ArrayType_NvMBlock_DID_0xF190_VIN[17];
typedef uint16 CptLacCal_PowerAssistFactorTable_u16p10[12];
typedef uint16 CptLacCal_TBTOffestRampOutGainDepOnTBTTable_u16p10[12];
typedef uint16 CptLtcCal_VehicleSpeedAxis_u16p6[12];
typedef uint16 CptSvcCal_PauseTime_u16p0[6];
typedef uint16 CptSvcCal_RampUpDuration_Lv1_u16p0[7];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0110_ArrayType[4];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0122_ArrayType[1];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0123_ArrayType[2];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0124_ArrayType[1];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0125_ArrayType[1];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0126_ArrayType[1];
typedef SInt8 Dcm_DataElement_DcmDspData_0x012C_ArrayType[1];
typedef SInt8 Dcm_DataElement_DcmDspData_0x012E_ArrayType[1];
typedef UInt8 Dcm_DataElement_DcmDspData_0x012F_ArrayType[1];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0130_ArrayType[1];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0131_ArrayType[1];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0132_ArrayType[2];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0B00_ArrayType[1];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0B01_ArrayType[2];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0B02_ArrayType[3];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0B04_ArrayType[6];
typedef UInt8 Dcm_DataElement_DcmDspData_0x0B06_ArrayType[1];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF010_ArrayType[4];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF170_ArrayType[10];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF171_ArrayType[2];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF179_ArrayType[2];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF17F_ArrayType[32];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF182_ArrayType[10];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF184_ArrayType[9];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF187_ArrayType[14];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF188_ArrayType[14];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF189_ArrayType[2];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF18A_ArrayType[10];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF18B_ArrayType[3];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF18C_ArrayType[12];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF190_ArrayType[17];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF193_ArrayType[5];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF195_ArrayType[5];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF197_ArrayType[8];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF199_ArrayType[4];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF19C_ArrayType[2];
typedef UInt8 Dcm_DataElement_DcmDspData_0xF1A1_ArrayType[12];
typedef UInt8 Dcm_RequestDataOut_DcmDspRoutine_0x5500_DcmDspRequestRoutineResultsOutSignal_0TypeArrayType[1];
typedef UInt8 Dcm_RequestDataOut_DcmDspRoutine_0x5501_DcmDspRequestRoutineResultsOutSignal_0TypeArrayType[1];
typedef UInt8 Dcm_RequestDataOut_DcmDspRoutine_0x5502_DcmDspRequestRoutineResultsOutSignal_0TypeArrayType[1];
typedef UInt8 Dcm_StartDataOut_DcmDspRoutine_0x5502_DcmDspStartRoutineOutSignal_0ArrayType[1];
typedef sint8 Dem_DataArrayType_DemDataElementClass_0110[4];
typedef uint8 Dem_DataArrayType_DemDataElementClass_0122[1];
typedef sint8 Dem_DataArrayType_DemDataElementClass_012C[1];
typedef sint8 Dem_DataArrayType_DemDataElementClass_012E[1];
typedef uint8 Dem_DataArrayType_DemDataElementClass_012F[1];
typedef uint8 Dem_DataArrayType_DemDataElementClass_0B00[1];
typedef uint8 Dem_DataArrayType_DemDataElementClass_0B01[2];
typedef uint8 Dem_DataArrayType_DemDataElementClass_0B02[3];
typedef uint8 Dem_DataArrayType_DemDataElementClass_0B04[6];
typedef uint8 Dem_DataArrayType_DemDataElementClass_0B06[1];
typedef uint8 Dem_DataArrayType_DemDataElementClass_0B07[1];
typedef UInt8 Dem_MaxDataValueType[26];
typedef uint16 IDtLacCal_TBTOffestLimitTable_u16p10[12];
typedef sint16 IdtActDmp_HandTorqueAxis_s16p10[8];
typedef uint16 IdtActDmp_HandTorqueRedFactorTable_u16p10[8];
typedef sint16 IdtActDmp_IneriaDampingGainTable_s16p16[12];
typedef uint16 IdtActDmp_IneriaDampingLPFTable_u16p10[12];
typedef uint16 IdtActDmp_IneriaDampingLimitTable_u16p10[12];
typedef sint16 IdtActDmp_SteeringAngleAxis_s16p4[8];
typedef uint16 IdtActDmp_SteeringAngleRedFactorTable_2d_u16p10[8][12];
typedef uint16 IdtActDmp_SteeringAngleSpeedAxis_u16p3[12];
typedef uint16 IdtActDmp_SteeringAngleSpeedBlendAxis_u16p3[4];
typedef uint16 IdtActDmp_SteeringAngleSpeedBlendRateTable_u16p10[4];
typedef uint16 IdtActDmp_SteeringInYawDampingMap_2d_u16p10[12][12];
typedef uint16 IdtActDmp_SteeringOutYawDampingMap_2d_u16p10[12][12];
typedef sint16 IdtActDmp_SumDampCompTorqueTable_s16p10[12];
typedef uint16 IdtActDmp_VehicleSpeedAxis_u16p6[12];
typedef sint16 IdtActRet_HandTorqueAxis_s16p10[8];
typedef sint16 IdtActRet_HandTorqueRedFactorTable_s16p10[8];
typedef sint16 IdtActRet_LimitCompTorqueTable_s16p10[12];
typedef sint16 IdtActRet_SteeringAngleAxis_s16p4[8];
typedef uint16 IdtActRet_TargetReturnKpMap_2d_u16p10[8][12];
typedef uint16 IdtActRet_TargetReturnSpeedMap_2d_u16p3[8][12];
typedef uint16 IdtActRet_VehicleSpeedAxis_u16p6[12];
typedef uint16 IdtBattVoltCtrl_BatVoltAxis_u16p10[10];
typedef uint16 IdtBattVoltCtrl_TargetReductionFacTable_u16p10[10];
typedef uint16 IdtCptActDmp_IneriaDampingHPFTable_u16p10[12];
typedef sint16 IdtHandTorqueAxis_s16p10[18];
typedef uint16 IdtHighFreqAssLimit_u16p10[12];
typedef uint16 IdtHighFreqDivideAxis_u16p10[12];
typedef sint16 IdtHighFreqGainMap_2d_s16p10[18][12];
typedef uint16 IdtLacCal_ActiveDampingFactorTable_u16p10[12];
typedef uint16 IdtLacCal_ActiveReturnFactorTable_u16p10[12];
typedef uint16 IdtLacCal_AdvanceCtrlTorqDFactorTable_u16p16[12];
typedef uint16 IdtLacCal_AdvanceCtrlTorqPFactorTable_u16p16[12];
typedef uint16 IdtLacCal_BasicFrictionCompTable_u16p10[12];
typedef uint16 IdtLacCal_CalCtrlTorqDeadAeraTable_u16p10[12];
typedef uint16 IdtLacCal_CalCtrlTorqFilterTable_u16p10[12];
typedef uint16 IdtLacCal_CalCtrlTorqRampOutRateTable_u16p10[12];
typedef uint16 IdtLacCal_CurrentAngSpdDeadAreaTable_u16p3[12];
typedef uint16 IdtLacCal_CurrentAngSpdFliterTable_u16p10[12];
typedef uint16 IdtLacCal_FrictionCompFactorTable_u16p10[12];
typedef uint16 IdtLacCal_MainCtrlFactorDepOnAngDiffAxis_u16p4[8];
typedef uint16 IdtLacCal_MainCtrlIFactorDepOnAngDiffTable_u16p10[8];
typedef uint16 IdtLacCal_MainCtrlPFactorDepOnAngDiffTable_u16p10[8];
typedef uint16 IdtLacCal_MainCtrlTorqDFactorTable_u16p16[12];
typedef uint16 IdtLacCal_MainCtrlTorqIFactorTable_u16p16[12];
typedef uint16 IdtLacCal_MainCtrlTorqPFactorTable_u16p16[12];
typedef uint16 IdtLacCal_MaxAdvanceCtrlTorqTable_u16p10[12];
typedef uint16 IdtLacCal_MaxLimitCtrlTorqTable_u16p10[12];
typedef uint16 IdtLacCal_MaxMainCtrlTorqDPartTable_u16p10[12];
typedef uint16 IdtLacCal_MaxMainCtrlTorqIPartTable_u16p10[12];
typedef uint16 IdtLacCal_MaxMainCtrlTorqPPartTable_u16p10[12];
typedef uint16 IdtLacCal_MaxTargetAngSpdForwardTable_u16p3[12];
typedef uint16 IdtLacCal_MaxTargetAngleGradTable_u16p3[12];
typedef uint16 IdtLacCal_MaxTargetAngleLimitTable_u16p4[12];
typedef uint16 IdtLacCal_MaxTargetAngleSpeedTable_u16p3[12];
typedef uint16 IdtLacCal_SharingDriveHandTorqueAxis_u16p10[8];
typedef uint16 IdtLacCal_SharingDriveTargetCtrlLvlTable_u16p10[8];
typedef uint16 IdtLacCal_SharingDriveTargetRedRateTable_u16p10[8];
typedef uint16 IdtLacCal_SharingDriveTargetRiseRateTable_u16p10[8];
typedef uint16 IdtLacCal_TBTOffestRampOutRateTable_u16p10[12];
typedef uint16 IdtLacCal_TargetAngSpdDepOnAngDiffAxis_u16p4[12];
typedef uint16 IdtLacCal_TargetAngSpdDepOnAngDiffTable_2d_u16p3[12][12];
typedef uint16 IdtLacCal_TargetAngSpdForwardFilterTable_u16p10[12];
typedef uint16 IdtLacCal_TargetAngSpdForwardGainTable_u16p10[12];
typedef uint16 IdtLacCal_TargetAngleFliterTable_u16p10[12];
typedef uint16 IdtLacCal_TargetAngleSpeedFilterTable_u16p10[12];
typedef uint16 IdtLacCal_VehicleSpeedAxis_u16p6[12];
typedef uint16 IdtLacState_MaxDeviationAngleForHandShakeTable_u16p4[12];
typedef uint16 IdtLacState_MaxRequstSteeringAngleGradTable_u16p3[12];
typedef uint16 IdtLacState_MaxRequstSteeringAngleTable_u16p4[12];
typedef uint16 IdtLacState_VehicleSpeedAxis_u16p6[12];
typedef uint16 IdtLowFreqAssLimit_u16p10[12];
typedef sint16 IdtLowFreqAssisMap_2d_s16p10[18][12];
typedef uint16 IdtLowFreqDivideAxis_u16p10[12];
typedef uint16 IdtLtcCal_AssisMotTorqueLimit_u16p10[12];
typedef sint16 IdtLtcCal_AssisMotTorqueMap_s16p10[18][12];
typedef uint16 IdtLtcCal_BoostFactor_u16p10[12];
typedef uint16 IdtLtcCal_BoostMotTorqueLimit_u16p10[12];
typedef uint16 IdtLtcCal_RequestTorqueAxis_u16p10[18];
typedef uint16 IdtLtcState_MaxRequstSteeringTorqueGradTable_u16p10[12];
typedef uint16 IdtLtcState_MaxRequstSteeringTorqueTable_u16p10[12];
typedef uint16 IdtLtcState_VehicleSpeedAxis_u16p6[12];
typedef uint16 IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6[3];
typedef uint16 IdtMotCtrl_FluxWeakRIQTableIq_u16p10[20];
typedef uint16 IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10[20];
typedef IdtMotCtrl_PidMotorType IdtMotCtrl_Pid[4];
typedef uint16 IdtMotCtrl_PidMotorSpeedAxis_u16p0[4];
typedef uint16 IdtMotCtrl_PidVehicleSpeedAxis_u16p6[4];
typedef uint16 IdtPdcCompensationTorqueFactor_u16p10[4];
typedef uint16 IdtPdcVehicleSpeedAxis_u16p6[4];
typedef uint16 IdtSEndCtrl_BasicDampingTorqueTable_u16p10[8];
typedef uint16 IdtSEndCtrl_BasicReductionFacTable_u16p10[8];
typedef uint16 IdtSEndCtrl_BasicSpringTorqueTable_u16p10[8];
typedef uint16 IdtSEndCtrl_CompToqueLowPassFilterTable_u16p10[6];
typedef uint16 IdtSEndCtrl_LimitDampToqueTable_u16p10[6];
typedef uint16 IdtSEndCtrl_LimitSpringToqueTable_u16p10[6];
typedef uint16 IdtSEndCtrl_SteeringAngleDampFac2CenTable_u16p10[6];
typedef uint16 IdtSEndCtrl_SteeringAngleDampFac2EndTable_u16p10[6];
typedef uint16 IdtSEndCtrl_SteeringAngleDistanceAxis_u16p4[8];
typedef uint16 IdtSEndCtrl_SteeringAngleSpeedAxis_u16p3[6];
typedef uint16 IdtSEndCtrl_SteeringAngleSpeedRedFacTable_u16p10[6];
typedef uint16 IdtSEndCtrl_VehicleSpeedAxis_u16p6[6];
typedef uint16 IdtSEndCtrl_VehicleSpeedDampingGainTable_u16p10[6];
typedef uint16 IdtSEndCtrl_VehicleSpeedRedFacTable_u16p10[6];
typedef uint16 IdtSEndCtrl_VehicleSpeedSpringGainTable_u16p10[6];
typedef uint16 IdtSteerCtrlVehicleSpeedAxis[5];
typedef sint16 IdtSteerCtrl_LimitSteerTorqueTable_s16p10[5];
typedef uint8 IdtSvcCal_FrequencyTable_u8p0[12];
typedef uint16 IdtSvcCal_PulseAmpFactor_u16p10[7];
typedef uint16 IdtSvcCal_PulseAmpTable_u16p10[12];
typedef uint16 IdtSvcCal_PulseDuration_u16p0[7];
typedef uint16 IdtSvcCal_RampDownDuration_u16p0[7];
typedef uint16 IdtSvcCal_VehicleSpeedAxis_u16p6[12];
typedef uint16 IdtTempCtrl_EstTargetReductionFacTable_u16p10[8];
typedef sint16 IdtTempCtrl_EstTempAxis_s16p3[8];
typedef uint16 IdtTempCtrl_MCUTargetReductionFacTable_u16p10[8];
typedef sint16 IdtTempCtrl_MCUTempAxis_s16p3[8];
typedef sint16 IdtTempCtrl_MOSTargetReductionFacTable_u16p10[8];
typedef sint16 IdtTempCtrl_MOSTempAxis_s16p3[8];
typedef uint16 IdtVehicleSpeedAxis_u16p6[12];
typedef float32 MotCtrl_CurrentABC[3];

/* User defined Data Type */
#ifndef RTE_TRANSITION_EcuM_Mode
#define RTE_TRANSITION_EcuM_Mode 5U 
#endif    

#ifndef RTE_MODE_EcuM_Mode_POST_RUN
#define RTE_MODE_EcuM_Mode_POST_RUN 2U
#endif
#ifndef RTE_MODE_EcuM_Mode_RUN
#define RTE_MODE_EcuM_Mode_RUN 1U
#endif
#ifndef RTE_MODE_EcuM_Mode_SHUTDOWN
#define RTE_MODE_EcuM_Mode_SHUTDOWN 4U
#endif
#ifndef RTE_MODE_EcuM_Mode_SLEEP
#define RTE_MODE_EcuM_Mode_SLEEP 3U
#endif
#ifndef RTE_MODE_EcuM_Mode_STARTUP
#define RTE_MODE_EcuM_Mode_STARTUP 0U
#endif

#ifndef RTE_TRANSITION_DcmEcuReset
#define RTE_TRANSITION_DcmEcuReset 7U 
#endif    

#ifndef RTE_MODE_DcmEcuReset_EXECUTE
#define RTE_MODE_DcmEcuReset_EXECUTE 6U
#endif
#ifndef RTE_MODE_DcmEcuReset_HARD
#define RTE_MODE_DcmEcuReset_HARD 1U
#endif
#ifndef RTE_MODE_DcmEcuReset_JUMPTOBOOTLOADER
#define RTE_MODE_DcmEcuReset_JUMPTOBOOTLOADER 4U
#endif
#ifndef RTE_MODE_DcmEcuReset_JUMPTOSYSSUPPLIERBOOTLOADER
#define RTE_MODE_DcmEcuReset_JUMPTOSYSSUPPLIERBOOTLOADER 5U
#endif
#ifndef RTE_MODE_DcmEcuReset_KEYONOFF
#define RTE_MODE_DcmEcuReset_KEYONOFF 2U
#endif
#ifndef RTE_MODE_DcmEcuReset_NONE
#define RTE_MODE_DcmEcuReset_NONE 0U
#endif
#ifndef RTE_MODE_DcmEcuReset_SOFT
#define RTE_MODE_DcmEcuReset_SOFT 3U
#endif

#ifndef RTE_TRANSITION_DcmControlDTCSetting
#define RTE_TRANSITION_DcmControlDTCSetting 255U 
#endif    

#ifndef RTE_MODE_DcmControlDTCSetting_DISABLEDTCSETTING
#define RTE_MODE_DcmControlDTCSetting_DISABLEDTCSETTING 1U
#endif
#ifndef RTE_MODE_DcmControlDTCSetting_ENABLEDTCSETTING
#define RTE_MODE_DcmControlDTCSetting_ENABLEDTCSETTING 0U
#endif

#ifndef RTE_TRANSITION_DcmDiagnosticSessionControl
#define RTE_TRANSITION_DcmDiagnosticSessionControl 255U 
#endif    

#ifndef RTE_MODE_DcmDiagnosticSessionControl_DEFAULT_SESSION
#define RTE_MODE_DcmDiagnosticSessionControl_DEFAULT_SESSION 1U
#endif
#ifndef RTE_MODE_DcmDiagnosticSessionControl_EXTENDED_SESSION
#define RTE_MODE_DcmDiagnosticSessionControl_EXTENDED_SESSION 3U
#endif
#ifndef RTE_MODE_DcmDiagnosticSessionControl_PROGRAMMING_SESSION
#define RTE_MODE_DcmDiagnosticSessionControl_PROGRAMMING_SESSION 2U
#endif

#ifndef RTE_TRANSITION_WdgM_Mode
#define RTE_TRANSITION_WdgM_Mode 255U 
#endif    

#ifndef RTE_MODE_WdgM_Mode_SUPERVISION_DEACTIVATED
#define RTE_MODE_WdgM_Mode_SUPERVISION_DEACTIVATED 4U
#endif
#ifndef RTE_MODE_WdgM_Mode_SUPERVISION_EXPIRED
#define RTE_MODE_WdgM_Mode_SUPERVISION_EXPIRED 2U
#endif
#ifndef RTE_MODE_WdgM_Mode_SUPERVISION_FAILED
#define RTE_MODE_WdgM_Mode_SUPERVISION_FAILED 1U
#endif
#ifndef RTE_MODE_WdgM_Mode_SUPERVISION_OK
#define RTE_MODE_WdgM_Mode_SUPERVISION_OK 0U
#endif
#ifndef RTE_MODE_WdgM_Mode_SUPERVISION_STOPPED
#define RTE_MODE_WdgM_Mode_SUPERVISION_STOPPED 3U
#endif



typedef UInt8 Rte_ModeType_DcmControlDTCSetting;
typedef UInt8 Rte_ModeType_DcmDiagnosticSessionControl;
typedef UInt8 Rte_ModeType_DcmEcuReset;
typedef UInt8 Rte_ModeType_EcuM_Mode;
typedef WdgM_ModeType Rte_ModeType_WdgM_Mode;


typedef struct
{
    void* currentMode;
    void* nextMode;
    void* fromMode;
    uint8 qRear;
    uint8 qFront;
    uint8 inTransition;
    Std_ReturnType fbVar;
} Rte_ModeMachine_Type;





typedef const IdtMotCtrl_Con * (* Rte_CData_CpCddMotCtrl_CptMotCtrl_Con_FuncT) (void);

typedef const IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 * (* Rte_CData_CpCddMotCtrl_CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10_FuncT) (void);

typedef const IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 * (* Rte_CData_CpCddMotCtrl_CptMotCtrl_FluxWeakFspTableSpeed_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpCddMotCtrl_CptMotCtrl_FluxWeakFspTableVsLimit_u16p6_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpCddMotCtrl_CptMotCtrl_FluxWeakRIQTableIq_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpCddMotCtrl_CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10_FuncT) (void);

typedef const IdtMotCtrl_PidMotorType * (* Rte_CData_CpCddMotCtrl_CptMotCtrl_PidFactor_A_f32_FuncT) (void);

typedef const IdtMotCtrl_PidMotorType * (* Rte_CData_CpCddMotCtrl_CptMotCtrl_PidFactor_f32_FuncT) (void);

typedef const IdtPidHandTorqueDiff * (* Rte_CData_CpCddMotCtrl_CptMotCtrl_PidHandTorqueDiff_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpCddMotCtrl_CptMotCtrl_PidMotorSpeedAxis_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpCddMotCtrl_CptMotCtrl_PidVehicleSpeedAxis_u16p6_FuncT) (void);

typedef const IdtTas_Con * (* Rte_CData_CpSaTas_CptTas_Con_FuncT) (void);

typedef const IdtTos_Con * (* Rte_CData_CpSaTos_CptTos_Con_FuncT) (void);

typedef const IdtFricCon * (* Rte_CData_CpApFricComp_CptFricCon_FuncT) (void);

typedef const IdtLacCalCon * (* Rte_CData_CpApLacCal_CptLacCalCon_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_ActiveDampingFactorTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_ActiveReturnFactorTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_AdvanceCtrlTorqDFactorTable_u16p16_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_AdvanceCtrlTorqPFactorTable_u16p16_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_BasicFrictionCompTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqDeadAeraTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqFilterTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqRampOutRateTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_CurrentAngSpdDeadAreaTable_u16p3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_CurrentAngSpdFliterTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_FrictionCompFactorTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MainCtrlFactorDepOnAngDiffAxis_u16p4_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MainCtrlIFactorDepOnAngDiffTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MainCtrlPFactorDepOnAngDiffTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqDFactorTable_u16p16_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqIFactorTable_u16p16_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqPFactorTable_u16p16_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MaxAdvanceCtrlTorqTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MaxLimitCtrlTorqTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqDPartTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqIPartTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqPPartTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngSpdForwardTable_u16p3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleGradTable_u16p3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleLimitTable_u16p4_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleSpeedTable_u16p3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_PowerAssistFactorTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_SharingDriveHandTorqueAxis_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetCtrlLvlTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetRedRateTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetRiseRateTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_TBTOffestLimitTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_TBTOffestRampOutGainDepOnTBTTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_TBTOffestRampOutRateTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdDepOnAngDiffAxis_u16p4_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdDepOnAngDiffTable_u16p3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdForwardFilterTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdForwardGainTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_TargetAngleFliterTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_TargetAngleSpeedFilterTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacCal_CptLacCal_VehicleSpeedAxis_u16p6_FuncT) (void);

typedef const IdtLacStateCon * (* Rte_CData_CpApLacState_CptLacStateCon_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacState_CptLacState_MaxDeviationAngleForHandShakeTable_u16p4_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleGradTableUrgency_u16p3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleGradTable_u16p3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleTableUrgency_u16p4_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacState_CptLacState_MaxRequstSteeringAngleTable_u16p4_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLacState_CptLacState_VehicleSpeedAxis_u16p6_FuncT) (void);

typedef const IdtLtcCalCon * (* Rte_CData_CpApLtcCal_CptLtcCalCon_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLtcCal_CptLtcCal_AssisMotTorqueLimit_u16p10_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApLtcCal_CptLtcCal_AssisMotTorqueMap_s16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLtcCal_CptLtcCal_BoostFactor_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLtcCal_CptLtcCal_BoostMotTorqueLimit_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLtcCal_CptLtcCal_RequestTorqueAxis_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLtcCal_CptLtcCal_VehicleSpeedAxis_u16p6_FuncT) (void);

typedef const IdtLtcStateCon * (* Rte_CData_CpApLtcState_CptLtcStateCon_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLtcState_CptLtcState_MaxRequstSteeringTorqueGradTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLtcState_CptLtcState_MaxRequstSteeringTorqueTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApLtcState_CptLtcState_VehicleSpeedAxis_u16p6_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApPdc_CptPdcCompensationTorqueFactor_u16p10_FuncT) (void);

typedef const IdtPdcCon * (* Rte_CData_CpApPdc_CptPdcCon_FuncT) (void);

typedef const IdtPdcEnablePdc * (* Rte_CData_CpApPdc_CptPdcEnablePdcSdy_FuncT) (void);

typedef const IdtPdcLeadpullForStWrongDete * (* Rte_CData_CpApPdc_CptPdcLeadpullForStWrongDete_FuncT) (void);

typedef const IdtPdcLeadpullForTurn * (* Rte_CData_CpApPdc_CptPdcLeadpullForTurn_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApPdc_CptPdcVehicleSpeedAxis_u16p6_FuncT) (void);

typedef const IdtSvcCalCon * (* Rte_CData_CpApSvcCal_CptSvcCalCon_FuncT) (void);

typedef const uint8 * (* Rte_CData_CpApSvcCal_CptSvcCal_FrequencyTable_Lv1_u8p0_FuncT) (void);

typedef const uint8 * (* Rte_CData_CpApSvcCal_CptSvcCal_FrequencyTable_Lv2_u8p0_FuncT) (void);

typedef const uint8 * (* Rte_CData_CpApSvcCal_CptSvcCal_FrequencyTable_Lv3_u8p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_PauseTime_Lv1_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_PauseTime_Lv2_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_PauseTime_Lv3_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_PulseAmpFactor_Lv1_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_PulseAmpFactor_Lv2_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_PulseAmpFactor_Lv3_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_PulseAmpTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_PulseDuration_Lv1_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_PulseDuration_Lv2_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_PulseDuration_Lv3_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_RampDownDuration_Lv1_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_RampDownDuration_Lv2_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_RampDownDuration_Lv3_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_RampUpDuration_Lv1_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_RampUpDuration_Lv2_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_RampUpDuration_Lv3_u16p0_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSvcCal_CptSvcCal_VehicleSpeedAxis_u16p6_FuncT) (void);

typedef const IdtSvcStateCon * (* Rte_CData_CpApSvcState_CptSvcStateCon_FuncT) (void);

typedef const IdtActDmp_Con * (* Rte_CData_CpApActDmp_CptActDmp_Con_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApActDmp_CptActDmp_HandTorqueAxis_s16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_HandTorqueRedFactorTable_u16p10_M1_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_HandTorqueRedFactorTable_u16p10_M2_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_HandTorqueRedFactorTable_u16p10_M3_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApActDmp_CptActDmp_IneriaDampingGainTable_s16p16_M1_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApActDmp_CptActDmp_IneriaDampingGainTable_s16p16_M2_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApActDmp_CptActDmp_IneriaDampingGainTable_s16p16_M3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_IneriaDampingHPFTable_u16p10_M1_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_IneriaDampingHPFTable_u16p10_M2_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_IneriaDampingHPFTable_u16p10_M3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_IneriaDampingLPFTable_u16p10_M1_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_IneriaDampingLPFTable_u16p10_M2_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_IneriaDampingLPFTable_u16p10_M3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_IneriaDampingLimitTable_u16p10_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringAngleAxis_s16p4_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringAngleRedFactorTable_u16p10_M1_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringAngleRedFactorTable_u16p10_M2_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringAngleRedFactorTable_u16p10_M3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringAngleSpeedAxis_u16p3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringAngleSpeedBlendAxis_u16p3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringAngleSpeedBlendRateTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringInYawDampingMap_u16p10_M1_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringInYawDampingMap_u16p10_M2_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringInYawDampingMap_u16p10_M3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringOutYawDampingMap_u16p10_M1_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringOutYawDampingMap_u16p10_M2_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_SteeringOutYawDampingMap_u16p10_M3_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApActDmp_CptActDmp_SumDampCompTorqueTable_s16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActDmp_CptActDmp_VehicleSpeedAxis_u16p6_FuncT) (void);

typedef const IdtActRet_Con * (* Rte_CData_CpApActRet_CptActRet_Con_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApActRet_CptActRet_HandTorqueAxis_s16p10_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApActRet_CptActRet_HandTorqueRedFactorTable_s16p10_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApActRet_CptActRet_LimitCompTorqueTable_s16p10_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApActRet_CptActRet_SteeringAngleAxis_s16p4_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActRet_CptActRet_TargetReturnKpMap_u16p10_M1_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActRet_CptActRet_TargetReturnKpMap_u16p10_M2_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActRet_CptActRet_TargetReturnKpMap_u16p10_M3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActRet_CptActRet_TargetReturnSpeedMap_u16p3_M1_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActRet_CptActRet_TargetReturnSpeedMap_u16p3_M2_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActRet_CptActRet_TargetReturnSpeedMap_u16p3_M3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApActRet_CptActRet_VehicleSpeedAxis_u16p6_FuncT) (void);

typedef const IdtAssCtrl_Con * (* Rte_CData_CpApAssCtrl_CptAssCtrl_Con_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_HandTorqueAxis_s16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_HighFreqAssLimit_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_HighFreqDivideAxis_u16p10_M1_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_HighFreqDivideAxis_u16p10_M2_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_HighFreqDivideAxis_u16p10_M3_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_HighFreqGainMap_s16p10_M1_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_HighFreqGainMap_s16p10_M2_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_HighFreqGainMap_s16p10_M3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_LowFreqAssLimit_u16p10_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_LowFreqAssisMap_s16p10_M1_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_LowFreqAssisMap_s16p10_M2_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_LowFreqAssisMap_s16p10_M3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_LowFreqDivideAxis_u16p10_M1_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_LowFreqDivideAxis_u16p10_M2_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_LowFreqDivideAxis_u16p10_M3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApAssCtrl_CptAssCtrl_VehicleSpeedAxis_u16p6_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApBattVoltCtrl_CptBattVoltCtrl_BatVoltAxis_u16p10_FuncT) (void);

typedef const IdtBattVoltCtrl_Con * (* Rte_CData_CpApBattVoltCtrl_CptBattVoltCtrl_Con_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApBattVoltCtrl_CptBattVoltCtrl_TargetReductionFacTable_u16p10_FuncT) (void);

typedef const IdtDms_Con * (* Rte_CData_CpApDms_CptDms_Con_FuncT) (void);

typedef const IdtPosEndCtrlDisable * (* Rte_CData_CpApPosEndCtrl_CptPosEndCtrlDisable_FuncT) (void);

typedef const IdtPosEndCtrlEnable * (* Rte_CData_CpApPosEndCtrl_CptPosEndCtrlEnable_FuncT) (void);

typedef const IdtPosEndCtrl_Con * (* Rte_CData_CpApPosEndCtrl_CptPosEndCtrl_Con_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_BasicDampingTorqueTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_BasicReductionFacTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_BasicSpringTorqueTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_CompToqueLowPassFilterTable_u16p10_FuncT) (void);

typedef const IdtSEndCtrl_Con * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_Con_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_LimitDampToqueTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_LimitSpringToqueTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_SteeringAngleDampFac2CenTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_SteeringAngleDampFac2EndTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_SteeringAngleDistanceAxis_u16p4_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_SteeringAngleSpeedAxis_u16p3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_SteeringAngleSpeedRedFacTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_VehicleSpeedAxis_u16p6_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_VehicleSpeedDampingGainTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_VehicleSpeedRedFacTable_u16p10_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSEndCtrl_CptSEndCtrl_VehicleSpeedSpringGainTable_u16p10_FuncT) (void);

typedef const IdtSEndSdy_Con * (* Rte_CData_CpApSEndSdy_CptSEndSdy_Con_FuncT) (void);

typedef const IdtSteerCtrlCon * (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_Con_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_LimitSteerTorqueTable_s16p10_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseLFDen1_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseLFDen2_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseLFNum1_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseLFNum2_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseLeadDen1_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseLeadDen2_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseLeadDen3_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseLeadNum1_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseLeadNum2_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseLeadNum3_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseNotchDen1_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseNotchDen2_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseNotchDen3_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseNotchNum1_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseNotchNum2_s32p16_FuncT) (void);

typedef sint32 (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_PhaseNotchNum3_s32p16_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApSteerCtrl_CptSteerCtrl_VehicleSpeedAxis_u16p6_FuncT) (void);

typedef const IdtTempCtrl_Con * (* Rte_CData_CpApTempCtrl_CptTempCtrl_Con_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApTempCtrl_CptTempCtrl_EstTargetReductionFacTable_u16p10_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApTempCtrl_CptTempCtrl_EstTempAxis_s16p3_FuncT) (void);

typedef const uint16 * (* Rte_CData_CpApTempCtrl_CptTempCtrl_MCUTargetReductionFacTable_u16p10_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApTempCtrl_CptTempCtrl_MCUTempAxis_s16p3_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApTempCtrl_CptTempCtrl_MOSTargetReductionFacTable_u16p10_FuncT) (void);

typedef const sint16 * (* Rte_CData_CpApTempCtrl_CptTempCtrl_MOSTempAxis_s16p3_FuncT) (void);

typedef const IdtTempCtrl_TempEst * (* Rte_CData_CpApTempCtrl_CptTempCtrl_TempEst_FuncT) (void);

typedef const IdtTqSum_Con * (* Rte_CData_CpApTqSum_CptTqSum_Con_FuncT) (void);

typedef const IdtErrorReation_Con * (* Rte_CData_CpApErrorReaction_CptErrorReation_Con_FuncT) (void);


typedef struct
{
    IdtMotCtrl_Con CptMotCtrl_Con;
    IdtMotCtrl_FluxWeakFspTablePowerFactor_u16p10 CptMotCtrl_FluxWeakFspTablePowerFactor_u16p10;
    IdtMotCtrl_FluxWeakFspTableSpeed_u16p0 CptMotCtrl_FluxWeakFspTableSpeed_u16p0;
    IdtMotCtrl_FluxWeakFspTableVsLimit_u16p6 CptMotCtrl_FluxWeakFspTableVsLimit_u16p6;
    IdtMotCtrl_FluxWeakRIQTableIq_u16p10 CptMotCtrl_FluxWeakRIQTableIq_u16p10;
    IdtMotCtrl_FluxWeakRIQTablePowerFactor_u16p10 CptMotCtrl_FluxWeakRIQTablePowerFactor_u16p10;
    IdtMotCtrl_Pid CptMotCtrl_PidFactor_A_f32;
    IdtMotCtrl_Pid CptMotCtrl_PidFactor_f32;
    IdtPidHandTorqueDiff CptMotCtrl_PidHandTorqueDiff;
    IdtMotCtrl_PidMotorSpeedAxis_u16p0 CptMotCtrl_PidMotorSpeedAxis_u16p0;
    IdtMotCtrl_PidVehicleSpeedAxis_u16p6 CptMotCtrl_PidVehicleSpeedAxis_u16p6;
} Rte_PEGTypes_CpCddMotCtrl_Default;

typedef struct
{
    IdtTas_Con CptTas_Con;
} Rte_PEGTypes_CpSaTas_Default;

typedef struct
{
    IdtTos_Con CptTos_Con;
} Rte_PEGTypes_CpSaTos_Default;

typedef struct
{
    IdtFricCon CptFricCon;
} Rte_PEGTypes_CpApFricComp_Default;

typedef struct
{
    IdtLacCalCon CptLacCalCon;
    IdtLacCal_ActiveDampingFactorTable_u16p10 CptLacCal_ActiveDampingFactorTable_u16p10;
    IdtLacCal_ActiveReturnFactorTable_u16p10 CptLacCal_ActiveReturnFactorTable_u16p10;
    IdtLacCal_AdvanceCtrlTorqDFactorTable_u16p16 CptLacCal_AdvanceCtrlTorqDFactorTable_u16p16;
    IdtLacCal_AdvanceCtrlTorqPFactorTable_u16p16 CptLacCal_AdvanceCtrlTorqPFactorTable_u16p16;
    IdtLacCal_BasicFrictionCompTable_u16p10 CptLacCal_BasicFrictionCompTable_u16p10;
    IdtLacCal_CalCtrlTorqDeadAeraTable_u16p10 CptLacCal_CalCtrlTorqDeadAeraTable_u16p10;
    IdtLacCal_CalCtrlTorqFilterTable_u16p10 CptLacCal_CalCtrlTorqFilterTable_u16p10;
    IdtLacCal_CalCtrlTorqRampOutRateTable_u16p10 CptLacCal_CalCtrlTorqRampOutRateTable_u16p10;
    IdtLacCal_CurrentAngSpdDeadAreaTable_u16p3 CptLacCal_CurrentAngSpdDeadAreaTable_u16p3;
    IdtLacCal_CurrentAngSpdFliterTable_u16p10 CptLacCal_CurrentAngSpdFliterTable_u16p10;
    IdtLacCal_FrictionCompFactorTable_u16p10 CptLacCal_FrictionCompFactorTable_u16p10;
    IdtLacCal_MainCtrlFactorDepOnAngDiffAxis_u16p4 CptLacCal_MainCtrlFactorDepOnAngDiffAxis_u16p4;
    IdtLacCal_MainCtrlIFactorDepOnAngDiffTable_u16p10 CptLacCal_MainCtrlIFactorDepOnAngDiffTable_u16p10;
    IdtLacCal_MainCtrlPFactorDepOnAngDiffTable_u16p10 CptLacCal_MainCtrlPFactorDepOnAngDiffTable_u16p10;
    IdtLacCal_MainCtrlTorqDFactorTable_u16p16 CptLacCal_MainCtrlTorqDFactorTable_u16p16;
    IdtLacCal_MainCtrlTorqIFactorTable_u16p16 CptLacCal_MainCtrlTorqIFactorTable_u16p16;
    IdtLacCal_MainCtrlTorqPFactorTable_u16p16 CptLacCal_MainCtrlTorqPFactorTable_u16p16;
    IdtLacCal_MaxAdvanceCtrlTorqTable_u16p10 CptLacCal_MaxAdvanceCtrlTorqTable_u16p10;
    IdtLacCal_MaxLimitCtrlTorqTable_u16p10 CptLacCal_MaxLimitCtrlTorqTable_u16p10;
    IdtLacCal_MaxMainCtrlTorqDPartTable_u16p10 CptLacCal_MaxMainCtrlTorqDPartTable_u16p10;
    IdtLacCal_MaxMainCtrlTorqIPartTable_u16p10 CptLacCal_MaxMainCtrlTorqIPartTable_u16p10;
    IdtLacCal_MaxMainCtrlTorqPPartTable_u16p10 CptLacCal_MaxMainCtrlTorqPPartTable_u16p10;
    IdtLacCal_MaxTargetAngSpdForwardTable_u16p3 CptLacCal_MaxTargetAngSpdForwardTable_u16p3;
    IdtLacCal_MaxTargetAngleGradTable_u16p3 CptLacCal_MaxTargetAngleGradTable_u16p3;
    IdtLacCal_MaxTargetAngleLimitTable_u16p4 CptLacCal_MaxTargetAngleLimitTable_u16p4;
    IdtLacCal_MaxTargetAngleSpeedTable_u16p3 CptLacCal_MaxTargetAngleSpeedTable_u16p3;
    CptLacCal_PowerAssistFactorTable_u16p10 CptLacCal_PowerAssistFactorTable_u16p10;
    IdtLacCal_SharingDriveHandTorqueAxis_u16p10 CptLacCal_SharingDriveHandTorqueAxis_u16p10;
    IdtLacCal_SharingDriveTargetCtrlLvlTable_u16p10 CptLacCal_SharingDriveTargetCtrlLvlTable_u16p10;
    IdtLacCal_SharingDriveTargetRedRateTable_u16p10 CptLacCal_SharingDriveTargetRedRateTable_u16p10;
    IdtLacCal_SharingDriveTargetRiseRateTable_u16p10 CptLacCal_SharingDriveTargetRiseRateTable_u16p10;
    IDtLacCal_TBTOffestLimitTable_u16p10 CptLacCal_TBTOffestLimitTable_u16p10;
    CptLacCal_TBTOffestRampOutGainDepOnTBTTable_u16p10 CptLacCal_TBTOffestRampOutGainDepOnTBTTable_u16p10;
    IdtLacCal_TBTOffestRampOutRateTable_u16p10 CptLacCal_TBTOffestRampOutRateTable_u16p10;
    IdtLacCal_TargetAngSpdDepOnAngDiffAxis_u16p4 CptLacCal_TargetAngSpdDepOnAngDiffAxis_u16p4;
    IdtLacCal_TargetAngSpdDepOnAngDiffTable_2d_u16p3 CptLacCal_TargetAngSpdDepOnAngDiffTable_u16p3;
    IdtLacCal_TargetAngSpdForwardFilterTable_u16p10 CptLacCal_TargetAngSpdForwardFilterTable_u16p10;
    IdtLacCal_TargetAngSpdForwardGainTable_u16p10 CptLacCal_TargetAngSpdForwardGainTable_u16p10;
    IdtLacCal_TargetAngleFliterTable_u16p10 CptLacCal_TargetAngleFliterTable_u16p10;
    IdtLacCal_TargetAngleSpeedFilterTable_u16p10 CptLacCal_TargetAngleSpeedFilterTable_u16p10;
    IdtLacCal_VehicleSpeedAxis_u16p6 CptLacCal_VehicleSpeedAxis_u16p6;
} Rte_PEGTypes_CpApLacCal_Default;

typedef struct
{
    IdtLacStateCon CptLacStateCon;
    IdtLacState_MaxDeviationAngleForHandShakeTable_u16p4 CptLacState_MaxDeviationAngleForHandShakeTable_u16p4;
    IdtLacState_MaxRequstSteeringAngleGradTable_u16p3 CptLacState_MaxRequstSteeringAngleGradTableUrgency_u16p3;
    IdtLacState_MaxRequstSteeringAngleGradTable_u16p3 CptLacState_MaxRequstSteeringAngleGradTable_u16p3;
    IdtLacState_MaxRequstSteeringAngleTable_u16p4 CptLacState_MaxRequstSteeringAngleTableUrgency_u16p4;
    IdtLacState_MaxRequstSteeringAngleTable_u16p4 CptLacState_MaxRequstSteeringAngleTable_u16p4;
    IdtLacState_VehicleSpeedAxis_u16p6 CptLacState_VehicleSpeedAxis_u16p6;
} Rte_PEGTypes_CpApLacState_Default;

typedef struct
{
    IdtLtcCalCon CptLtcCalCon;
    IdtLtcCal_AssisMotTorqueLimit_u16p10 CptLtcCal_AssisMotTorqueLimit_u16p10;
    IdtLtcCal_AssisMotTorqueMap_s16p10 CptLtcCal_AssisMotTorqueMap_s16p10;
    IdtLtcCal_BoostFactor_u16p10 CptLtcCal_BoostFactor_u16p10;
    IdtLtcCal_BoostMotTorqueLimit_u16p10 CptLtcCal_BoostMotTorqueLimit_u16p10;
    IdtLtcCal_RequestTorqueAxis_u16p10 CptLtcCal_RequestTorqueAxis_u16p10;
    CptLtcCal_VehicleSpeedAxis_u16p6 CptLtcCal_VehicleSpeedAxis_u16p6;
} Rte_PEGTypes_CpApLtcCal_Default;

typedef struct
{
    IdtLtcStateCon CptLtcStateCon;
    IdtLtcState_MaxRequstSteeringTorqueGradTable_u16p10 CptLtcState_MaxRequstSteeringTorqueGradTable_u16p10;
    IdtLtcState_MaxRequstSteeringTorqueTable_u16p10 CptLtcState_MaxRequstSteeringTorqueTable_u16p10;
    IdtLtcState_VehicleSpeedAxis_u16p6 CptLtcState_VehicleSpeedAxis_u16p6;
} Rte_PEGTypes_CpApLtcState_Default;

typedef struct
{
    IdtPdcCompensationTorqueFactor_u16p10 CptPdcCompensationTorqueFactor_u16p10;
    IdtPdcCon CptPdcCon;
    IdtPdcEnablePdc CptPdcEnablePdcSdy;
    IdtPdcLeadpullForStWrongDete CptPdcLeadpullForStWrongDete;
    IdtPdcLeadpullForTurn CptPdcLeadpullForTurn;
    IdtPdcVehicleSpeedAxis_u16p6 CptPdcVehicleSpeedAxis_u16p6;
} Rte_PEGTypes_CpApPdc_Default;

typedef struct
{
    IdtSvcCalCon CptSvcCalCon;
    IdtSvcCal_FrequencyTable_u8p0 CptSvcCal_FrequencyTable_Lv1_u8p0;
    IdtSvcCal_FrequencyTable_u8p0 CptSvcCal_FrequencyTable_Lv2_u8p0;
    IdtSvcCal_FrequencyTable_u8p0 CptSvcCal_FrequencyTable_Lv3_u8p0;
    CptSvcCal_PauseTime_u16p0 CptSvcCal_PauseTime_Lv1_u16p0;
    CptSvcCal_PauseTime_u16p0 CptSvcCal_PauseTime_Lv2_u16p0;
    CptSvcCal_PauseTime_u16p0 CptSvcCal_PauseTime_Lv3_u16p0;
    IdtSvcCal_PulseAmpFactor_u16p10 CptSvcCal_PulseAmpFactor_Lv1_u16p10;
    IdtSvcCal_PulseAmpFactor_u16p10 CptSvcCal_PulseAmpFactor_Lv2_u16p10;
    IdtSvcCal_PulseAmpFactor_u16p10 CptSvcCal_PulseAmpFactor_Lv3_u16p10;
    IdtSvcCal_PulseAmpTable_u16p10 CptSvcCal_PulseAmpTable_u16p10;
    IdtSvcCal_PulseDuration_u16p0 CptSvcCal_PulseDuration_Lv1_u16p0;
    IdtSvcCal_PulseDuration_u16p0 CptSvcCal_PulseDuration_Lv2_u16p0;
    IdtSvcCal_PulseDuration_u16p0 CptSvcCal_PulseDuration_Lv3_u16p0;
    IdtSvcCal_RampDownDuration_u16p0 CptSvcCal_RampDownDuration_Lv1_u16p0;
    IdtSvcCal_RampDownDuration_u16p0 CptSvcCal_RampDownDuration_Lv2_u16p0;
    IdtSvcCal_RampDownDuration_u16p0 CptSvcCal_RampDownDuration_Lv3_u16p0;
    CptSvcCal_RampUpDuration_Lv1_u16p0 CptSvcCal_RampUpDuration_Lv1_u16p0;
    CptSvcCal_RampUpDuration_Lv1_u16p0 CptSvcCal_RampUpDuration_Lv2_u16p0;
    CptSvcCal_RampUpDuration_Lv1_u16p0 CptSvcCal_RampUpDuration_Lv3_u16p0;
    IdtSvcCal_VehicleSpeedAxis_u16p6 CptSvcCal_VehicleSpeedAxis_u16p6;
} Rte_PEGTypes_CpApSvcCal_Default;

typedef struct
{
    IdtSvcStateCon CptSvcStateCon;
} Rte_PEGTypes_CpApSvcState_Default;

typedef struct
{
    IdtActDmp_Con CptActDmp_Con;
    IdtActDmp_HandTorqueAxis_s16p10 CptActDmp_HandTorqueAxis_s16p10;
    IdtActDmp_HandTorqueRedFactorTable_u16p10 CptActDmp_HandTorqueRedFactorTable_u16p10_M1;
    IdtActDmp_HandTorqueRedFactorTable_u16p10 CptActDmp_HandTorqueRedFactorTable_u16p10_M2;
    IdtActDmp_HandTorqueRedFactorTable_u16p10 CptActDmp_HandTorqueRedFactorTable_u16p10_M3;
    IdtActDmp_IneriaDampingGainTable_s16p16 CptActDmp_IneriaDampingGainTable_s16p16_M1;
    IdtActDmp_IneriaDampingGainTable_s16p16 CptActDmp_IneriaDampingGainTable_s16p16_M2;
    IdtActDmp_IneriaDampingGainTable_s16p16 CptActDmp_IneriaDampingGainTable_s16p16_M3;
    IdtCptActDmp_IneriaDampingHPFTable_u16p10 CptActDmp_IneriaDampingHPFTable_u16p10_M1;
    IdtCptActDmp_IneriaDampingHPFTable_u16p10 CptActDmp_IneriaDampingHPFTable_u16p10_M2;
    IdtCptActDmp_IneriaDampingHPFTable_u16p10 CptActDmp_IneriaDampingHPFTable_u16p10_M3;
    IdtActDmp_IneriaDampingLPFTable_u16p10 CptActDmp_IneriaDampingLPFTable_u16p10_M1;
    IdtActDmp_IneriaDampingLPFTable_u16p10 CptActDmp_IneriaDampingLPFTable_u16p10_M2;
    IdtActDmp_IneriaDampingLPFTable_u16p10 CptActDmp_IneriaDampingLPFTable_u16p10_M3;
    IdtActDmp_IneriaDampingLimitTable_u16p10 CptActDmp_IneriaDampingLimitTable_u16p10;
    IdtActDmp_SteeringAngleAxis_s16p4 CptActDmp_SteeringAngleAxis_s16p4;
    IdtActDmp_SteeringAngleRedFactorTable_2d_u16p10 CptActDmp_SteeringAngleRedFactorTable_u16p10_M1;
    IdtActDmp_SteeringAngleRedFactorTable_2d_u16p10 CptActDmp_SteeringAngleRedFactorTable_u16p10_M2;
    IdtActDmp_SteeringAngleRedFactorTable_2d_u16p10 CptActDmp_SteeringAngleRedFactorTable_u16p10_M3;
    IdtActDmp_SteeringAngleSpeedAxis_u16p3 CptActDmp_SteeringAngleSpeedAxis_u16p3;
    IdtActDmp_SteeringAngleSpeedBlendAxis_u16p3 CptActDmp_SteeringAngleSpeedBlendAxis_u16p3;
    IdtActDmp_SteeringAngleSpeedBlendRateTable_u16p10 CptActDmp_SteeringAngleSpeedBlendRateTable_u16p10;
    IdtActDmp_SteeringInYawDampingMap_2d_u16p10 CptActDmp_SteeringInYawDampingMap_u16p10_M1;
    IdtActDmp_SteeringInYawDampingMap_2d_u16p10 CptActDmp_SteeringInYawDampingMap_u16p10_M2;
    IdtActDmp_SteeringInYawDampingMap_2d_u16p10 CptActDmp_SteeringInYawDampingMap_u16p10_M3;
    IdtActDmp_SteeringOutYawDampingMap_2d_u16p10 CptActDmp_SteeringOutYawDampingMap_u16p10_M1;
    IdtActDmp_SteeringOutYawDampingMap_2d_u16p10 CptActDmp_SteeringOutYawDampingMap_u16p10_M2;
    IdtActDmp_SteeringOutYawDampingMap_2d_u16p10 CptActDmp_SteeringOutYawDampingMap_u16p10_M3;
    IdtActDmp_SumDampCompTorqueTable_s16p10 CptActDmp_SumDampCompTorqueTable_s16p10;
    IdtActDmp_VehicleSpeedAxis_u16p6 CptActDmp_VehicleSpeedAxis_u16p6;
} Rte_PEGTypes_CpApActDmp_Default;

typedef struct
{
    IdtActRet_Con CptActRet_Con;
    IdtActRet_HandTorqueAxis_s16p10 CptActRet_HandTorqueAxis_s16p10;
    IdtActRet_HandTorqueRedFactorTable_s16p10 CptActRet_HandTorqueRedFactorTable_s16p10;
    IdtActRet_LimitCompTorqueTable_s16p10 CptActRet_LimitCompTorqueTable_s16p10;
    IdtActRet_SteeringAngleAxis_s16p4 CptActRet_SteeringAngleAxis_s16p4;
    IdtActRet_TargetReturnKpMap_2d_u16p10 CptActRet_TargetReturnKpMap_u16p10_M1;
    IdtActRet_TargetReturnKpMap_2d_u16p10 CptActRet_TargetReturnKpMap_u16p10_M2;
    IdtActRet_TargetReturnKpMap_2d_u16p10 CptActRet_TargetReturnKpMap_u16p10_M3;
    IdtActRet_TargetReturnSpeedMap_2d_u16p3 CptActRet_TargetReturnSpeedMap_u16p3_M1;
    IdtActRet_TargetReturnSpeedMap_2d_u16p3 CptActRet_TargetReturnSpeedMap_u16p3_M2;
    IdtActRet_TargetReturnSpeedMap_2d_u16p3 CptActRet_TargetReturnSpeedMap_u16p3_M3;
    IdtActRet_VehicleSpeedAxis_u16p6 CptActRet_VehicleSpeedAxis_u16p6;
} Rte_PEGTypes_CpApActRet_Default;

typedef struct
{
    IdtAssCtrl_Con CptAssCtrl_Con;
    IdtHandTorqueAxis_s16p10 CptAssCtrl_HandTorqueAxis_s16p10;
    IdtHighFreqAssLimit_u16p10 CptAssCtrl_HighFreqAssLimit_u16p10;
    IdtHighFreqDivideAxis_u16p10 CptAssCtrl_HighFreqDivideAxis_u16p10_M1;
    IdtHighFreqDivideAxis_u16p10 CptAssCtrl_HighFreqDivideAxis_u16p10_M2;
    IdtHighFreqDivideAxis_u16p10 CptAssCtrl_HighFreqDivideAxis_u16p10_M3;
    IdtHighFreqGainMap_2d_s16p10 CptAssCtrl_HighFreqGainMap_s16p10_M1;
    IdtHighFreqGainMap_2d_s16p10 CptAssCtrl_HighFreqGainMap_s16p10_M2;
    IdtHighFreqGainMap_2d_s16p10 CptAssCtrl_HighFreqGainMap_s16p10_M3;
    IdtLowFreqAssLimit_u16p10 CptAssCtrl_LowFreqAssLimit_u16p10;
    IdtLowFreqAssisMap_2d_s16p10 CptAssCtrl_LowFreqAssisMap_s16p10_M1;
    IdtLowFreqAssisMap_2d_s16p10 CptAssCtrl_LowFreqAssisMap_s16p10_M2;
    IdtLowFreqAssisMap_2d_s16p10 CptAssCtrl_LowFreqAssisMap_s16p10_M3;
    IdtLowFreqDivideAxis_u16p10 CptAssCtrl_LowFreqDivideAxis_u16p10_M1;
    IdtLowFreqDivideAxis_u16p10 CptAssCtrl_LowFreqDivideAxis_u16p10_M2;
    IdtLowFreqDivideAxis_u16p10 CptAssCtrl_LowFreqDivideAxis_u16p10_M3;
    IdtVehicleSpeedAxis_u16p6 CptAssCtrl_VehicleSpeedAxis_u16p6;
} Rte_PEGTypes_CpApAssCtrl_Default;

typedef struct
{
    IdtBattVoltCtrl_BatVoltAxis_u16p10 CptBattVoltCtrl_BatVoltAxis_u16p10;
    IdtBattVoltCtrl_Con CptBattVoltCtrl_Con;
    IdtBattVoltCtrl_TargetReductionFacTable_u16p10 CptBattVoltCtrl_TargetReductionFacTable_u16p10;
} Rte_PEGTypes_CpApBattVoltCtrl_Default;

typedef struct
{
    IdtDms_Con CptDms_Con;
} Rte_PEGTypes_CpApDms_Default;

typedef struct
{
    IdtPosEndCtrlDisable CptPosEndCtrlDisable;
    IdtPosEndCtrlEnable CptPosEndCtrlEnable;
    IdtPosEndCtrl_Con CptPosEndCtrl_Con;
} Rte_PEGTypes_CpApPosEndCtrl_Default;

typedef struct
{
    IdtSEndCtrl_BasicDampingTorqueTable_u16p10 CptSEndCtrl_BasicDampingTorqueTable_u16p10;
    IdtSEndCtrl_BasicReductionFacTable_u16p10 CptSEndCtrl_BasicReductionFacTable_u16p10;
    IdtSEndCtrl_BasicSpringTorqueTable_u16p10 CptSEndCtrl_BasicSpringTorqueTable_u16p10;
    IdtSEndCtrl_CompToqueLowPassFilterTable_u16p10 CptSEndCtrl_CompToqueLowPassFilterTable_u16p10;
    IdtSEndCtrl_Con CptSEndCtrl_Con;
    IdtSEndCtrl_LimitDampToqueTable_u16p10 CptSEndCtrl_LimitDampToqueTable_u16p10;
    IdtSEndCtrl_LimitSpringToqueTable_u16p10 CptSEndCtrl_LimitSpringToqueTable_u16p10;
    IdtSEndCtrl_SteeringAngleDampFac2CenTable_u16p10 CptSEndCtrl_SteeringAngleDampFac2CenTable_u16p10;
    IdtSEndCtrl_SteeringAngleDampFac2EndTable_u16p10 CptSEndCtrl_SteeringAngleDampFac2EndTable_u16p10;
    IdtSEndCtrl_SteeringAngleDistanceAxis_u16p4 CptSEndCtrl_SteeringAngleDistanceAxis_u16p4;
    IdtSEndCtrl_SteeringAngleSpeedAxis_u16p3 CptSEndCtrl_SteeringAngleSpeedAxis_u16p3;
    IdtSEndCtrl_SteeringAngleSpeedRedFacTable_u16p10 CptSEndCtrl_SteeringAngleSpeedRedFacTable_u16p10;
    IdtSEndCtrl_VehicleSpeedAxis_u16p6 CptSEndCtrl_VehicleSpeedAxis_u16p6;
    IdtSEndCtrl_VehicleSpeedDampingGainTable_u16p10 CptSEndCtrl_VehicleSpeedDampingGainTable_u16p10;
    IdtSEndCtrl_VehicleSpeedRedFacTable_u16p10 CptSEndCtrl_VehicleSpeedRedFacTable_u16p10;
    IdtSEndCtrl_VehicleSpeedSpringGainTable_u16p10 CptSEndCtrl_VehicleSpeedSpringGainTable_u16p10;
} Rte_PEGTypes_CpApSEndCtrl_Default;

typedef struct
{
    IdtSEndSdy_Con CptSEndSdy_Con;
} Rte_PEGTypes_CpApSEndSdy_Default;

typedef struct
{
    IdtSteerCtrlCon CptSteerCtrl_Con;
    IdtSteerCtrl_LimitSteerTorqueTable_s16p10 CptSteerCtrl_LimitSteerTorqueTable_s16p10;
    sint32 CptSteerCtrl_PhaseLFDen1_s32p16;
    sint32 CptSteerCtrl_PhaseLFDen2_s32p16;
    sint32 CptSteerCtrl_PhaseLFNum1_s32p16;
    sint32 CptSteerCtrl_PhaseLFNum2_s32p16;
    sint32 CptSteerCtrl_PhaseLeadDen1_s32p16;
    sint32 CptSteerCtrl_PhaseLeadDen2_s32p16;
    sint32 CptSteerCtrl_PhaseLeadDen3_s32p16;
    sint32 CptSteerCtrl_PhaseLeadNum1_s32p16;
    sint32 CptSteerCtrl_PhaseLeadNum2_s32p16;
    sint32 CptSteerCtrl_PhaseLeadNum3_s32p16;
    sint32 CptSteerCtrl_PhaseNotchDen1_s32p16;
    sint32 CptSteerCtrl_PhaseNotchDen2_s32p16;
    sint32 CptSteerCtrl_PhaseNotchDen3_s32p16;
    sint32 CptSteerCtrl_PhaseNotchNum1_s32p16;
    sint32 CptSteerCtrl_PhaseNotchNum2_s32p16;
    sint32 CptSteerCtrl_PhaseNotchNum3_s32p16;
    IdtSteerCtrlVehicleSpeedAxis CptSteerCtrl_VehicleSpeedAxis_u16p6;
} Rte_PEGTypes_CpApSteerCtrl_Default;

typedef struct
{
    IdtTempCtrl_Con CptTempCtrl_Con;
    IdtTempCtrl_EstTargetReductionFacTable_u16p10 CptTempCtrl_EstTargetReductionFacTable_u16p10;
    IdtTempCtrl_EstTempAxis_s16p3 CptTempCtrl_EstTempAxis_s16p3;
    IdtTempCtrl_MCUTargetReductionFacTable_u16p10 CptTempCtrl_MCUTargetReductionFacTable_u16p10;
    IdtTempCtrl_MCUTempAxis_s16p3 CptTempCtrl_MCUTempAxis_s16p3;
    IdtTempCtrl_MOSTargetReductionFacTable_u16p10 CptTempCtrl_MOSTargetReductionFacTable_u16p10;
    IdtTempCtrl_MOSTempAxis_s16p3 CptTempCtrl_MOSTempAxis_s16p3;
    IdtTempCtrl_TempEst CptTempCtrl_TempEst;
} Rte_PEGTypes_CpApTempCtrl_Default;

typedef struct
{
    IdtTqSum_Con CptTqSum_Con;
} Rte_PEGTypes_CpApTqSum_Default;

typedef struct
{
    IdtErrorReation_Con CptErrorReation_Con;
} Rte_PEGTypes_CpApErrorReaction_Default;


typedef struct
{
    Rte_PEGTypes_CpCddMotCtrl_Default PEGs_CpCddMotCtrl_Default;
    Rte_PEGTypes_CpSaTas_Default PEGs_CpSaTas_Default;
    Rte_PEGTypes_CpSaTos_Default PEGs_CpSaTos_Default;
    Rte_PEGTypes_CpApFricComp_Default PEGs_CpApFricComp_Default;
    Rte_PEGTypes_CpApLacCal_Default PEGs_CpApLacCal_Default;
    Rte_PEGTypes_CpApLacState_Default PEGs_CpApLacState_Default;
    Rte_PEGTypes_CpApLtcCal_Default PEGs_CpApLtcCal_Default;
    Rte_PEGTypes_CpApLtcState_Default PEGs_CpApLtcState_Default;
    Rte_PEGTypes_CpApPdc_Default PEGs_CpApPdc_Default;
    Rte_PEGTypes_CpApSvcCal_Default PEGs_CpApSvcCal_Default;
    Rte_PEGTypes_CpApSvcState_Default PEGs_CpApSvcState_Default;
    Rte_PEGTypes_CpApActDmp_Default PEGs_CpApActDmp_Default;
    Rte_PEGTypes_CpApActRet_Default PEGs_CpApActRet_Default;
    Rte_PEGTypes_CpApAssCtrl_Default PEGs_CpApAssCtrl_Default;
    Rte_PEGTypes_CpApBattVoltCtrl_Default PEGs_CpApBattVoltCtrl_Default;
    Rte_PEGTypes_CpApDms_Default PEGs_CpApDms_Default;
    Rte_PEGTypes_CpApPosEndCtrl_Default PEGs_CpApPosEndCtrl_Default;
    Rte_PEGTypes_CpApSEndCtrl_Default PEGs_CpApSEndCtrl_Default;
    Rte_PEGTypes_CpApSEndSdy_Default PEGs_CpApSEndSdy_Default;
    Rte_PEGTypes_CpApSteerCtrl_Default PEGs_CpApSteerCtrl_Default;
    Rte_PEGTypes_CpApTempCtrl_Default PEGs_CpApTempCtrl_Default;
    Rte_PEGTypes_CpApTqSum_Default PEGs_CpApTqSum_Default;
    Rte_PEGTypes_CpApErrorReaction_Default PEGs_CpApErrorReaction_Default;
} Rte_PEG_InitRamType_DEFAULT;






/*******************************************************************************
**                      Global Data Declaration                               **
*******************************************************************************/

/*******************************************************************************
**                      Global Functions                                      **
*******************************************************************************/

#endif /*RTE_TYPE_H*/
