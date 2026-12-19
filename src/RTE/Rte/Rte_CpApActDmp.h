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
 * @file              : Rte_CpApActDmp.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:08
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpApActDmp
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPAPACTDMP_H
#define RTE_CPAPACTDMP_H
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
#include "Rte_CpApActDmp_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpActDmpOutput_ActDmp_CompTorque_s16p10 0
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
const IdtActDmp_Con * Rte_CData_CtApActDmp_CptActDmp_Con(void);
const sint16 * Rte_CData_CtApActDmp_CptActDmp_HandTorqueAxis_s16p10(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_HandTorqueRedFactorTable_u16p10_M1(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_HandTorqueRedFactorTable_u16p10_M2(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_HandTorqueRedFactorTable_u16p10_M3(void);
const sint16 * Rte_CData_CtApActDmp_CptActDmp_IneriaDampingGainTable_s16p16_M1(void);
const sint16 * Rte_CData_CtApActDmp_CptActDmp_IneriaDampingGainTable_s16p16_M2(void);
const sint16 * Rte_CData_CtApActDmp_CptActDmp_IneriaDampingGainTable_s16p16_M3(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_IneriaDampingHPFTable_u16p10_M1(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_IneriaDampingHPFTable_u16p10_M2(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_IneriaDampingHPFTable_u16p10_M3(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_IneriaDampingLPFTable_u16p10_M1(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_IneriaDampingLPFTable_u16p10_M2(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_IneriaDampingLPFTable_u16p10_M3(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_IneriaDampingLimitTable_u16p10(void);
const sint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringAngleAxis_s16p4(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringAngleRedFactorTable_u16p10_M1(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringAngleRedFactorTable_u16p10_M2(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringAngleRedFactorTable_u16p10_M3(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringAngleSpeedAxis_u16p3(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringAngleSpeedBlendAxis_u16p3(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringAngleSpeedBlendRateTable_u16p10(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringInYawDampingMap_u16p10_M1(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringInYawDampingMap_u16p10_M2(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringInYawDampingMap_u16p10_M3(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringOutYawDampingMap_u16p10_M1(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringOutYawDampingMap_u16p10_M2(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_SteeringOutYawDampingMap_u16p10_M3(void);
const sint16 * Rte_CData_CtApActDmp_CptActDmp_SumDampCompTorqueTable_s16p10(void);
const uint16 * Rte_CData_CtApActDmp_CptActDmp_VehicleSpeedAxis_u16p6(void);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10_CtApActDmp(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CtApActDmp(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CtApActDmp(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CtApActDmp(uint16 * data);
Std_ReturnType Rte_Read_PpDMSOutput_DMS_StyleSelect_u8p0_CtApActDmp(uint8 * data);
Std_ReturnType Rte_Read_PpLacCalOutput_LacCal_ActiveDampingFactor_u16p10_CtApActDmp(uint16 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApActDmp(boolean * data);
Std_ReturnType Rte_Write_PpActDmpOutput_ActDmp_CompTorque_s16p10_CtApActDmp(sint16 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE


/* Calibration API Mapping */
#define Rte_CData_CptActDmp_Con Rte_CData_CtApActDmp_CptActDmp_Con
#define Rte_CData_CptActDmp_HandTorqueAxis_s16p10 Rte_CData_CtApActDmp_CptActDmp_HandTorqueAxis_s16p10
#define Rte_CData_CptActDmp_HandTorqueRedFactorTable_u16p10_M1 Rte_CData_CtApActDmp_CptActDmp_HandTorqueRedFactorTable_u16p10_M1
#define Rte_CData_CptActDmp_HandTorqueRedFactorTable_u16p10_M2 Rte_CData_CtApActDmp_CptActDmp_HandTorqueRedFactorTable_u16p10_M2
#define Rte_CData_CptActDmp_HandTorqueRedFactorTable_u16p10_M3 Rte_CData_CtApActDmp_CptActDmp_HandTorqueRedFactorTable_u16p10_M3
#define Rte_CData_CptActDmp_IneriaDampingGainTable_s16p16_M1 Rte_CData_CtApActDmp_CptActDmp_IneriaDampingGainTable_s16p16_M1
#define Rte_CData_CptActDmp_IneriaDampingGainTable_s16p16_M2 Rte_CData_CtApActDmp_CptActDmp_IneriaDampingGainTable_s16p16_M2
#define Rte_CData_CptActDmp_IneriaDampingGainTable_s16p16_M3 Rte_CData_CtApActDmp_CptActDmp_IneriaDampingGainTable_s16p16_M3
#define Rte_CData_CptActDmp_IneriaDampingHPFTable_u16p10_M1 Rte_CData_CtApActDmp_CptActDmp_IneriaDampingHPFTable_u16p10_M1
#define Rte_CData_CptActDmp_IneriaDampingHPFTable_u16p10_M2 Rte_CData_CtApActDmp_CptActDmp_IneriaDampingHPFTable_u16p10_M2
#define Rte_CData_CptActDmp_IneriaDampingHPFTable_u16p10_M3 Rte_CData_CtApActDmp_CptActDmp_IneriaDampingHPFTable_u16p10_M3
#define Rte_CData_CptActDmp_IneriaDampingLPFTable_u16p10_M1 Rte_CData_CtApActDmp_CptActDmp_IneriaDampingLPFTable_u16p10_M1
#define Rte_CData_CptActDmp_IneriaDampingLPFTable_u16p10_M2 Rte_CData_CtApActDmp_CptActDmp_IneriaDampingLPFTable_u16p10_M2
#define Rte_CData_CptActDmp_IneriaDampingLPFTable_u16p10_M3 Rte_CData_CtApActDmp_CptActDmp_IneriaDampingLPFTable_u16p10_M3
#define Rte_CData_CptActDmp_IneriaDampingLimitTable_u16p10 Rte_CData_CtApActDmp_CptActDmp_IneriaDampingLimitTable_u16p10
#define Rte_CData_CptActDmp_SteeringAngleAxis_s16p4 Rte_CData_CtApActDmp_CptActDmp_SteeringAngleAxis_s16p4
#define Rte_CData_CptActDmp_SteeringAngleRedFactorTable_u16p10_M1 Rte_CData_CtApActDmp_CptActDmp_SteeringAngleRedFactorTable_u16p10_M1
#define Rte_CData_CptActDmp_SteeringAngleRedFactorTable_u16p10_M2 Rte_CData_CtApActDmp_CptActDmp_SteeringAngleRedFactorTable_u16p10_M2
#define Rte_CData_CptActDmp_SteeringAngleRedFactorTable_u16p10_M3 Rte_CData_CtApActDmp_CptActDmp_SteeringAngleRedFactorTable_u16p10_M3
#define Rte_CData_CptActDmp_SteeringAngleSpeedAxis_u16p3 Rte_CData_CtApActDmp_CptActDmp_SteeringAngleSpeedAxis_u16p3
#define Rte_CData_CptActDmp_SteeringAngleSpeedBlendAxis_u16p3 Rte_CData_CtApActDmp_CptActDmp_SteeringAngleSpeedBlendAxis_u16p3
#define Rte_CData_CptActDmp_SteeringAngleSpeedBlendRateTable_u16p10 Rte_CData_CtApActDmp_CptActDmp_SteeringAngleSpeedBlendRateTable_u16p10
#define Rte_CData_CptActDmp_SteeringInYawDampingMap_u16p10_M1 Rte_CData_CtApActDmp_CptActDmp_SteeringInYawDampingMap_u16p10_M1
#define Rte_CData_CptActDmp_SteeringInYawDampingMap_u16p10_M2 Rte_CData_CtApActDmp_CptActDmp_SteeringInYawDampingMap_u16p10_M2
#define Rte_CData_CptActDmp_SteeringInYawDampingMap_u16p10_M3 Rte_CData_CtApActDmp_CptActDmp_SteeringInYawDampingMap_u16p10_M3
#define Rte_CData_CptActDmp_SteeringOutYawDampingMap_u16p10_M1 Rte_CData_CtApActDmp_CptActDmp_SteeringOutYawDampingMap_u16p10_M1
#define Rte_CData_CptActDmp_SteeringOutYawDampingMap_u16p10_M2 Rte_CData_CtApActDmp_CptActDmp_SteeringOutYawDampingMap_u16p10_M2
#define Rte_CData_CptActDmp_SteeringOutYawDampingMap_u16p10_M3 Rte_CData_CtApActDmp_CptActDmp_SteeringOutYawDampingMap_u16p10_M3
#define Rte_CData_CptActDmp_SumDampCompTorqueTable_s16p10 Rte_CData_CtApActDmp_CptActDmp_SumDampCompTorqueTable_s16p10
#define Rte_CData_CptActDmp_VehicleSpeedAxis_u16p6 Rte_CData_CtApActDmp_CptActDmp_VehicleSpeedAxis_u16p6

/* PIM API Mapping */
#define Rte_Write_PpActDmpOutput_ActDmp_CompTorque_s16p10 Rte_Write_PpActDmpOutput_ActDmp_CompTorque_s16p10_CtApActDmp
#define Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10 Rte_Read_PpAppIfOutPut_AppIf_HandTorque_s16p10_CtApActDmp
#define Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3 Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CtApActDmp
#define Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4 Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CtApActDmp
#define Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6 Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CtApActDmp
#define Rte_Read_PpDMSOutput_DMS_StyleSelect_u8p0 Rte_Read_PpDMSOutput_DMS_StyleSelect_u8p0_CtApActDmp
#define Rte_Read_PpLacCalOutput_LacCal_ActiveDampingFactor_u16p10 Rte_Read_PpLacCalOutput_LacCal_ActiveDampingFactor_u16p10_CtApActDmp
#define Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApActDmp


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_RCtApActDmp_Function RCtApActDmp_Function   

void RCtApActDmp_Function(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPAPACTDMP_H */
