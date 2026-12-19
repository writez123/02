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
 * @file              : Rte_CpApTqSum.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:12
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpApTqSum
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPAPTQSUM_H
#define RTE_CPAPTQSUM_H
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
#include "Rte_CpApTqSum_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0 0U
#define Rte_InitValue_PpTqSumOutput_TqSum_RequestTorque_s16p10 0
#define Rte_InitValue_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10 1024U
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
const IdtTqSum_Con * Rte_CData_CtApTqSum_CptTqSum_Con(void);
Std_ReturnType Rte_Read_PpActDmpOutput_ActDmp_CompTorque_s16p10_CtApTqSum(sint16 * data);
Std_ReturnType Rte_Read_PpActRetOutput_ActRet_CompTorque_s16p10_CtApTqSum(sint16 * data);
Std_ReturnType Rte_Read_PpBattVoltCtrlOutput_BattVoltCtrl_AssisTorqueRedFac_u16p10_CtApTqSum(uint16 * data);
Std_ReturnType Rte_Read_PpFricCompOutput_FricComp_CompTorque_s16p10_CtApTqSum(sint16 * data);
Std_ReturnType Rte_Read_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_CtApTqSum(sint16 * data);
Std_ReturnType Rte_Read_PpLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10_CtApTqSum(sint16 * data);
Std_ReturnType Rte_Read_PpPdcOutput_Pdc_CompTorque_s16p10_CtApTqSum(sint16 * data);
Std_ReturnType Rte_Read_PpPosEndCtrlOutput_PosEndCtrl_AssisTorqueRedFac_u16p10_CtApTqSum(uint16 * data);
Std_ReturnType Rte_Read_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_CtApTqSum(uint16 * data);
Std_ReturnType Rte_Read_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_CtApTqSum(sint16 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApTqSum(boolean * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_UpDown_flag_CtApTqSum(boolean * data);
Std_ReturnType Rte_Read_PpSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_CtApTqSum(sint16 * data);
Std_ReturnType Rte_Read_PpSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_CtApTqSum(sint16 * data);
Std_ReturnType Rte_Read_PpTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10_CtApTqSum(uint16 * data);
Std_ReturnType Rte_Write_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0_CtApTqSum(uint8 data);
Std_ReturnType Rte_Write_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtApTqSum(sint16 data);
Std_ReturnType Rte_Write_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_CtApTqSum(uint16 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE


/* Calibration API Mapping */
#define Rte_CData_CptTqSum_Con Rte_CData_CtApTqSum_CptTqSum_Con

/* PIM API Mapping */
#define Rte_Write_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0 Rte_Write_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0_CtApTqSum
#define Rte_Write_PpTqSumOutput_TqSum_RequestTorque_s16p10 Rte_Write_PpTqSumOutput_TqSum_RequestTorque_s16p10_CtApTqSum
#define Rte_Write_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10 Rte_Write_PpTqSumOutput_TqSum_TotalTorqueRedLevel_u16p10_CtApTqSum
#define Rte_Read_PpActDmpOutput_ActDmp_CompTorque_s16p10 Rte_Read_PpActDmpOutput_ActDmp_CompTorque_s16p10_CtApTqSum
#define Rte_Read_PpActRetOutput_ActRet_CompTorque_s16p10 Rte_Read_PpActRetOutput_ActRet_CompTorque_s16p10_CtApTqSum
#define Rte_Read_PpBattVoltCtrlOutput_BattVoltCtrl_AssisTorqueRedFac_u16p10 Rte_Read_PpBattVoltCtrlOutput_BattVoltCtrl_AssisTorqueRedFac_u16p10_CtApTqSum
#define Rte_Read_PpFricCompOutput_FricComp_CompTorque_s16p10 Rte_Read_PpFricCompOutput_FricComp_CompTorque_s16p10_CtApTqSum
#define Rte_Read_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10 Rte_Read_PpLacCalOutput_LacCal_MotorTorqueOffest_s16p10_CtApTqSum
#define Rte_Read_PpLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10 Rte_Read_PpLtcCalOutput_LtcCal_MotorTorqueOffest_s16p10_CtApTqSum
#define Rte_Read_PpPdcOutput_Pdc_CompTorque_s16p10 Rte_Read_PpPdcOutput_Pdc_CompTorque_s16p10_CtApTqSum
#define Rte_Read_PpPosEndCtrlOutput_PosEndCtrl_AssisTorqueRedFac_u16p10 Rte_Read_PpPosEndCtrlOutput_PosEndCtrl_AssisTorqueRedFac_u16p10_CtApTqSum
#define Rte_Read_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10 Rte_Read_PpSoftEndCtrlOutput_SoftEndCtrl_AssisTorqueRedFac_u16p10_CtApTqSum
#define Rte_Read_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10 Rte_Read_PpSoftEndCtrlOutput_SoftEndCtrl_CompTorque_s16p10_CtApTqSum
#define Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApTqSum
#define Rte_Read_PpStateMachineOutput_StateMachine_UpDown_flag Rte_Read_PpStateMachineOutput_StateMachine_UpDown_flag_CtApTqSum
#define Rte_Read_PpSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10 Rte_Read_PpSteerCtrlOutput_SteerCtrl_AssistTorque_s16p10_CtApTqSum
#define Rte_Read_PpSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10 Rte_Read_PpSvcCalOutput_SvcCal_MotorTorqueOffest_s16p10_CtApTqSum
#define Rte_Read_PpTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10 Rte_Read_PpTempCtrlOutput_TempCtrl_AssisTorqueRedFac_u16p10_CtApTqSum


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_RCtApTqSum_Function RCtApTqSum_Function   

void RCtApTqSum_Function(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPAPTQSUM_H */
