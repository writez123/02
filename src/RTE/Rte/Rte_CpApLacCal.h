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
 * @file              : Rte_CpApLacCal.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:10
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpApLacCal
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPAPLACCAL_H
#define RTE_CPAPLACCAL_H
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
#include "Rte_CpApLacCal_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpLacCalOutput_LacCal_ActiveDampingFactor_u16p10 1024U
#define Rte_InitValue_PpLacCalOutput_LacCal_ActiveReturnFactor_u16p10 1024U
#define Rte_InitValue_PpLacCalOutput_LacCal_FrictionCompFactor_u16p10 1024U
#define Rte_InitValue_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10 0
#define Rte_InitValue_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10 0
#define Rte_InitValue_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10 1024U
#endif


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
const IdtLacCalCon * Rte_CData_CpApLacCal_CptLacCalCon(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_ActiveDampingFactorTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_ActiveReturnFactorTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_AdvanceCtrlTorqDFactorTable_u16p16(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_AdvanceCtrlTorqPFactorTable_u16p16(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_BasicFrictionCompTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqDeadAeraTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqFilterTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqRampOutRateTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_CurrentAngSpdDeadAreaTable_u16p3(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_CurrentAngSpdFliterTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_FrictionCompFactorTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlFactorDepOnAngDiffAxis_u16p4(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlIFactorDepOnAngDiffTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlPFactorDepOnAngDiffTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqDFactorTable_u16p16(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqIFactorTable_u16p16(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqPFactorTable_u16p16(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxAdvanceCtrlTorqTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxLimitCtrlTorqTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqDPartTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqIPartTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqPPartTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngSpdForwardTable_u16p3(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleGradTable_u16p3(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleLimitTable_u16p4(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleSpeedTable_u16p3(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_PowerAssistFactorTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_SharingDriveHandTorqueAxis_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetCtrlLvlTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetRedRateTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetRiseRateTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TBTOffestLimitTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TBTOffestRampOutGainDepOnTBTTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TBTOffestRampOutRateTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdDepOnAngDiffAxis_u16p4(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdDepOnAngDiffTable_u16p3(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdForwardFilterTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdForwardGainTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngleFliterTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_TargetAngleSpeedFilterTable_u16p10(void);
const uint16 * Rte_CData_CpApLacCal_CptLacCal_VehicleSpeedAxis_u16p6(void);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10_CpApLacCal(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CpApLacCal(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CpApLacCal(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CpApLacCal(uint16 * data);
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag_CpApLacCal(boolean * data);
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag_CpApLacCal(boolean * data);
Std_ReturnType Rte_Read_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4_CpApLacCal(sint16 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CpApLacCal(boolean * data);
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_ActiveDampingFactor_u16p10_CpApLacCal(uint16 data);
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_ActiveReturnFactor_u16p10_CpApLacCal(uint16 data);
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_FrictionCompFactor_u16p10_CpApLacCal(uint16 data);
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10_CpApLacCal(sint16 data);
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_CpApLacCal(sint16 data);
Std_ReturnType Rte_Write_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10_CpApLacCal(uint16 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE


/* Calibration API Mapping */
#define Rte_CData_CptLacCalCon Rte_CData_CpApLacCal_CptLacCalCon
#define Rte_CData_CptLacCal_ActiveDampingFactorTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_ActiveDampingFactorTable_u16p10
#define Rte_CData_CptLacCal_ActiveReturnFactorTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_ActiveReturnFactorTable_u16p10
#define Rte_CData_CptLacCal_AdvanceCtrlTorqDFactorTable_u16p16 Rte_CData_CpApLacCal_CptLacCal_AdvanceCtrlTorqDFactorTable_u16p16
#define Rte_CData_CptLacCal_AdvanceCtrlTorqPFactorTable_u16p16 Rte_CData_CpApLacCal_CptLacCal_AdvanceCtrlTorqPFactorTable_u16p16
#define Rte_CData_CptLacCal_BasicFrictionCompTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_BasicFrictionCompTable_u16p10
#define Rte_CData_CptLacCal_CalCtrlTorqDeadAeraTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqDeadAeraTable_u16p10
#define Rte_CData_CptLacCal_CalCtrlTorqFilterTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqFilterTable_u16p10
#define Rte_CData_CptLacCal_CalCtrlTorqRampOutRateTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_CalCtrlTorqRampOutRateTable_u16p10
#define Rte_CData_CptLacCal_CurrentAngSpdDeadAreaTable_u16p3 Rte_CData_CpApLacCal_CptLacCal_CurrentAngSpdDeadAreaTable_u16p3
#define Rte_CData_CptLacCal_CurrentAngSpdFliterTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_CurrentAngSpdFliterTable_u16p10
#define Rte_CData_CptLacCal_FrictionCompFactorTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_FrictionCompFactorTable_u16p10
#define Rte_CData_CptLacCal_MainCtrlFactorDepOnAngDiffAxis_u16p4 Rte_CData_CpApLacCal_CptLacCal_MainCtrlFactorDepOnAngDiffAxis_u16p4
#define Rte_CData_CptLacCal_MainCtrlIFactorDepOnAngDiffTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_MainCtrlIFactorDepOnAngDiffTable_u16p10
#define Rte_CData_CptLacCal_MainCtrlPFactorDepOnAngDiffTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_MainCtrlPFactorDepOnAngDiffTable_u16p10
#define Rte_CData_CptLacCal_MainCtrlTorqDFactorTable_u16p16 Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqDFactorTable_u16p16
#define Rte_CData_CptLacCal_MainCtrlTorqIFactorTable_u16p16 Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqIFactorTable_u16p16
#define Rte_CData_CptLacCal_MainCtrlTorqPFactorTable_u16p16 Rte_CData_CpApLacCal_CptLacCal_MainCtrlTorqPFactorTable_u16p16
#define Rte_CData_CptLacCal_MaxAdvanceCtrlTorqTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_MaxAdvanceCtrlTorqTable_u16p10
#define Rte_CData_CptLacCal_MaxLimitCtrlTorqTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_MaxLimitCtrlTorqTable_u16p10
#define Rte_CData_CptLacCal_MaxMainCtrlTorqDPartTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqDPartTable_u16p10
#define Rte_CData_CptLacCal_MaxMainCtrlTorqIPartTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqIPartTable_u16p10
#define Rte_CData_CptLacCal_MaxMainCtrlTorqPPartTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_MaxMainCtrlTorqPPartTable_u16p10
#define Rte_CData_CptLacCal_MaxTargetAngSpdForwardTable_u16p3 Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngSpdForwardTable_u16p3
#define Rte_CData_CptLacCal_MaxTargetAngleGradTable_u16p3 Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleGradTable_u16p3
#define Rte_CData_CptLacCal_MaxTargetAngleLimitTable_u16p4 Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleLimitTable_u16p4
#define Rte_CData_CptLacCal_MaxTargetAngleSpeedTable_u16p3 Rte_CData_CpApLacCal_CptLacCal_MaxTargetAngleSpeedTable_u16p3
#define Rte_CData_CptLacCal_PowerAssistFactorTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_PowerAssistFactorTable_u16p10
#define Rte_CData_CptLacCal_SharingDriveHandTorqueAxis_u16p10 Rte_CData_CpApLacCal_CptLacCal_SharingDriveHandTorqueAxis_u16p10
#define Rte_CData_CptLacCal_SharingDriveTargetCtrlLvlTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetCtrlLvlTable_u16p10
#define Rte_CData_CptLacCal_SharingDriveTargetRedRateTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetRedRateTable_u16p10
#define Rte_CData_CptLacCal_SharingDriveTargetRiseRateTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_SharingDriveTargetRiseRateTable_u16p10
#define Rte_CData_CptLacCal_TBTOffestLimitTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_TBTOffestLimitTable_u16p10
#define Rte_CData_CptLacCal_TBTOffestRampOutGainDepOnTBTTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_TBTOffestRampOutGainDepOnTBTTable_u16p10
#define Rte_CData_CptLacCal_TBTOffestRampOutRateTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_TBTOffestRampOutRateTable_u16p10
#define Rte_CData_CptLacCal_TargetAngSpdDepOnAngDiffAxis_u16p4 Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdDepOnAngDiffAxis_u16p4
#define Rte_CData_CptLacCal_TargetAngSpdDepOnAngDiffTable_u16p3 Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdDepOnAngDiffTable_u16p3
#define Rte_CData_CptLacCal_TargetAngSpdForwardFilterTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdForwardFilterTable_u16p10
#define Rte_CData_CptLacCal_TargetAngSpdForwardGainTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_TargetAngSpdForwardGainTable_u16p10
#define Rte_CData_CptLacCal_TargetAngleFliterTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_TargetAngleFliterTable_u16p10
#define Rte_CData_CptLacCal_TargetAngleSpeedFilterTable_u16p10 Rte_CData_CpApLacCal_CptLacCal_TargetAngleSpeedFilterTable_u16p10
#define Rte_CData_CptLacCal_VehicleSpeedAxis_u16p6 Rte_CData_CpApLacCal_CptLacCal_VehicleSpeedAxis_u16p6

/* PIM API Mapping */
#define Rte_Write_PpLacCalOutput_LacCal_ActiveDampingFactor_u16p10 Rte_Write_PpLacCalOutput_LacCal_ActiveDampingFactor_u16p10_CpApLacCal
#define Rte_Write_PpLacCalOutput_LacCal_ActiveReturnFactor_u16p10 Rte_Write_PpLacCalOutput_LacCal_ActiveReturnFactor_u16p10_CpApLacCal
#define Rte_Write_PpLacCalOutput_LacCal_FrictionCompFactor_u16p10 Rte_Write_PpLacCalOutput_LacCal_FrictionCompFactor_u16p10_CpApLacCal
#define Rte_Write_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10 Rte_Write_PpLacCalOutput_LacCal_HandTorqueOffset_s16p10_CpApLacCal
#define Rte_Write_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10 Rte_Write_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_CpApLacCal
#define Rte_Write_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10 Rte_Write_PpLacCalOutput_LacCal_PowerAssistFactor_u16p10_CpApLacCal
#define Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10 Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10_CpApLacCal
#define Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3 Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CpApLacCal
#define Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4 Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CpApLacCal
#define Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6 Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CpApLacCal
#define Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag Rte_Read_PpLacStateOutput_LacState_FunctionActive_flag_CpApLacCal
#define Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag Rte_Read_PpLacStateOutput_LacState_FunctionRampedIn_flag_CpApLacCal
#define Rte_Read_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4 Rte_Read_PpLacStateOutput_LacState_TargetSteeringAngle_s16p4_CpApLacCal
#define Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CpApLacCal


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_RCtApLacCal_2ms RCtApLacCal_2ms   

void RCtApLacCal_2ms(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPAPLACCAL_H */
