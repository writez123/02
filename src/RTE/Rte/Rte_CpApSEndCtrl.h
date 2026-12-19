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
 * @file              : Rte_CpApSEndCtrl.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:11
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpApSEndCtrl
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPAPSENDCTRL_H
#define RTE_CPAPSENDCTRL_H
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
#include "Rte_CpApSEndCtrl_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10 1024U
#define Rte_InitValue_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10 0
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
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_BasicDampingTorqueTable_u16p10(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_BasicReductionFacTable_u16p10(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_BasicSpringTorqueTable_u16p10(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_CompToqueLowPassFilterTable_u16p10(void);
const IdtSEndCtrl_Con * Rte_CData_CtApSEndCtrl_CptSEndCtrl_Con(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_LimitDampToqueTable_u16p10(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_LimitSpringToqueTable_u16p10(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_SteeringAngleDampFac2CenTable_u16p10(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_SteeringAngleDampFac2EndTable_u16p10(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_SteeringAngleDistanceAxis_u16p4(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_SteeringAngleSpeedAxis_u16p3(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_SteeringAngleSpeedRedFacTable_u16p10(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_VehicleSpeedAxis_u16p6(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_VehicleSpeedDampingGainTable_u16p10(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_VehicleSpeedRedFacTable_u16p10(void);
const uint16 * Rte_CData_CtApSEndCtrl_CptSEndCtrl_VehicleSpeedSpringGainTable_u16p10(void);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CtApSEndCtrl(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSt_u16p0_CtApSEndCtrl(uint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CtApSEndCtrl(sint16 * data);
Std_ReturnType Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CtApSEndCtrl(uint16 * data);
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_CtApSEndCtrl(sint16 * data);
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_CtApSEndCtrl(uint8 * data);
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_CtApSEndCtrl(sint16 * data);
Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_CtApSEndCtrl(uint8 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApSEndCtrl(boolean * data);
Std_ReturnType Rte_Write_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_CtApSEndCtrl(uint16 data);
Std_ReturnType Rte_Write_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_CtApSEndCtrl(sint16 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE


/* Calibration API Mapping */
#define Rte_CData_CptSEndCtrl_BasicDampingTorqueTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_BasicDampingTorqueTable_u16p10
#define Rte_CData_CptSEndCtrl_BasicReductionFacTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_BasicReductionFacTable_u16p10
#define Rte_CData_CptSEndCtrl_BasicSpringTorqueTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_BasicSpringTorqueTable_u16p10
#define Rte_CData_CptSEndCtrl_CompToqueLowPassFilterTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_CompToqueLowPassFilterTable_u16p10
#define Rte_CData_CptSEndCtrl_Con Rte_CData_CtApSEndCtrl_CptSEndCtrl_Con
#define Rte_CData_CptSEndCtrl_LimitDampToqueTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_LimitDampToqueTable_u16p10
#define Rte_CData_CptSEndCtrl_LimitSpringToqueTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_LimitSpringToqueTable_u16p10
#define Rte_CData_CptSEndCtrl_SteeringAngleDampFac2CenTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_SteeringAngleDampFac2CenTable_u16p10
#define Rte_CData_CptSEndCtrl_SteeringAngleDampFac2EndTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_SteeringAngleDampFac2EndTable_u16p10
#define Rte_CData_CptSEndCtrl_SteeringAngleDistanceAxis_u16p4 Rte_CData_CtApSEndCtrl_CptSEndCtrl_SteeringAngleDistanceAxis_u16p4
#define Rte_CData_CptSEndCtrl_SteeringAngleSpeedAxis_u16p3 Rte_CData_CtApSEndCtrl_CptSEndCtrl_SteeringAngleSpeedAxis_u16p3
#define Rte_CData_CptSEndCtrl_SteeringAngleSpeedRedFacTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_SteeringAngleSpeedRedFacTable_u16p10
#define Rte_CData_CptSEndCtrl_VehicleSpeedAxis_u16p6 Rte_CData_CtApSEndCtrl_CptSEndCtrl_VehicleSpeedAxis_u16p6
#define Rte_CData_CptSEndCtrl_VehicleSpeedDampingGainTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_VehicleSpeedDampingGainTable_u16p10
#define Rte_CData_CptSEndCtrl_VehicleSpeedRedFacTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_VehicleSpeedRedFacTable_u16p10
#define Rte_CData_CptSEndCtrl_VehicleSpeedSpringGainTable_u16p10 Rte_CData_CtApSEndCtrl_CptSEndCtrl_VehicleSpeedSpringGainTable_u16p10

/* PIM API Mapping */
#define Rte_Write_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10 Rte_Write_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_CtApSEndCtrl
#define Rte_Write_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10 Rte_Write_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_CtApSEndCtrl
#define Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3 Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CtApSEndCtrl
#define Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSt_u16p0 Rte_Read_PpAppIfOutPut_AppIf_SteeringAngleSt_u16p0_CtApSEndCtrl
#define Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4 Rte_Read_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CtApSEndCtrl
#define Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6 Rte_Read_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CtApSEndCtrl
#define Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4 Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4_CtApSEndCtrl
#define Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0 Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0_CtApSEndCtrl
#define Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4 Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4_CtApSEndCtrl
#define Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0 Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0_CtApSEndCtrl
#define Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApSEndCtrl


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_RCtApSEndCtrl_Function RCtApSEndCtrl_Function   

void RCtApSEndCtrl_Function(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPAPSENDCTRL_H */
