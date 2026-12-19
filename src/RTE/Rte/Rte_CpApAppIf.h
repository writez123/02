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
 * @file              : Rte_CpApAppIf.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:10
 * @customer          : iSoft
 * @description       : Application Header File for SWC-CpApAppIf
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef RTE_CPAPAPPIF_H
#define RTE_CPAPAPPIF_H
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
#include "Rte_CpApAppIf_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

#ifndef RTE_CORE
/* Initial Values */
#define Rte_InitValue_PpAppIfOutPut_AppIf_BatVolt_u16p10 12288U
#define Rte_InitValue_PpAppIfOutPut_AppIf_ClearFricStudy_flag 0
#define Rte_InitValue_PpAppIfOutPut_AppIf_ClearLongTermComp_flag 0
#define Rte_InitValue_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag 0
#define Rte_InitValue_PpAppIfOutPut_AppIf_DMSRequestSelcet_u8p0 0U
#define Rte_InitValue_PpAppIfOutPut_AppIf_HandTorque_s16p10 0
#define Rte_InitValue_PpAppIfOutPut_AppIf_McuPmsTemp_s16p3 200
#define Rte_InitValue_PpAppIfOutPut_AppIf_McuScuTemp_s16p3 200
#define Rte_InitValue_PpAppIfOutPut_AppIf_Mos1Temp_s16p3 200
#define Rte_InitValue_PpAppIfOutPut_AppIf_Mos2Temp_s16p3 200
#define Rte_InitValue_PpAppIfOutPut_AppIf_PdcFunctionAllowActive_flag 0
#define Rte_InitValue_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3 0
#define Rte_InitValue_PpAppIfOutPut_AppIf_SteeringAngleSt_u16p0 0U
#define Rte_InitValue_PpAppIfOutPut_AppIf_SteeringAngle_s16p4 0
#define Rte_InitValue_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10 0
#define Rte_InitValue_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6 0U
#define Rte_InitValue_PpAppIfOutPut_AppIf_YawRate_s16p7 0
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
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_CtApAppIF(uint8 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApAppIF(uint16 * data);
Std_ReturnType Rte_Read_PpComInputOutput_ComInput_YawRate_s16p7_CtApAppIF(sint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtApAppIF(uint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_CtApAppIF(sint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_CtApAppIF(sint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_CtApAppIF(sint16 * data);
Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_CtApAppIF(sint16 * data);
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_CtApAppIF(sint16 * data);
Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtApAppIF(sint16 * data);
Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApAppIF(boolean * data);
Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngleRate_s16p3_CtApAppIF(sint16 * data);
Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngleSt_u16p0_CtApAppIF(uint16 * data);
Std_ReturnType Rte_Read_PpTasOutput_Tas_SteeringAngle_s16p4_CtApAppIF(sint16 * data);
Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtApAppIF(sint16 * data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_BatVolt_u16p10_CtApAppIF(uint16 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_ClearFricStudy_flag_CtApAppIF(boolean data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_ClearLongTermComp_flag_CtApAppIF(boolean data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag_CtApAppIF(boolean data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_DMSRequestSelcet_u8p0_CtApAppIF(uint8 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_HandTorque_s16p10_CtApAppIF(sint16 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_McuPmsTemp_s16p3_CtApAppIF(sint16 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_McuScuTemp_s16p3_CtApAppIF(sint16 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_Mos1Temp_s16p3_CtApAppIF(sint16 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_Mos2Temp_s16p3_CtApAppIF(sint16 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_PdcFunctionAllowActive_flag_CtApAppIF(boolean data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CtApAppIF(sint16 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SteeringAngleSt_u16p0_CtApAppIF(uint16 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CtApAppIF(sint16 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10_CtApAppIF(sint16 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CtApAppIF(uint16 data);
Std_ReturnType Rte_Write_PpAppIfOutPut_AppIf_YawRate_s16p7_CtApAppIF(sint16 data);

/* RTE-Component Interface. */ 
#ifndef RTE_CORE


/* PIM API Mapping */
#define Rte_Write_PpAppIfOutPut_AppIf_BatVolt_u16p10 Rte_Write_PpAppIfOutPut_AppIf_BatVolt_u16p10_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_ClearFricStudy_flag Rte_Write_PpAppIfOutPut_AppIf_ClearFricStudy_flag_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_ClearLongTermComp_flag Rte_Write_PpAppIfOutPut_AppIf_ClearLongTermComp_flag_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag Rte_Write_PpAppIfOutPut_AppIf_ClearSoftEndStudy_flag_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_DMSRequestSelcet_u8p0 Rte_Write_PpAppIfOutPut_AppIf_DMSRequestSelcet_u8p0_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_HandTorque_s16p10 Rte_Write_PpAppIfOutPut_AppIf_HandTorque_s16p10_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_McuPmsTemp_s16p3 Rte_Write_PpAppIfOutPut_AppIf_McuPmsTemp_s16p3_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_McuScuTemp_s16p3 Rte_Write_PpAppIfOutPut_AppIf_McuScuTemp_s16p3_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_Mos1Temp_s16p3 Rte_Write_PpAppIfOutPut_AppIf_Mos1Temp_s16p3_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_Mos2Temp_s16p3 Rte_Write_PpAppIfOutPut_AppIf_Mos2Temp_s16p3_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_PdcFunctionAllowActive_flag Rte_Write_PpAppIfOutPut_AppIf_PdcFunctionAllowActive_flag_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3 Rte_Write_PpAppIfOutPut_AppIf_SteeringAngleSpeed_s16p3_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_SteeringAngleSt_u16p0 Rte_Write_PpAppIfOutPut_AppIf_SteeringAngleSt_u16p0_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_SteeringAngle_s16p4 Rte_Write_PpAppIfOutPut_AppIf_SteeringAngle_s16p4_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10 Rte_Write_PpAppIfOutPut_AppIf_SumMotorTorque_s16p10_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6 Rte_Write_PpAppIfOutPut_AppIf_VehicleSpeed_u16p6_CtApAppIF
#define Rte_Write_PpAppIfOutPut_AppIf_YawRate_s16p7 Rte_Write_PpAppIfOutPut_AppIf_YawRate_s16p7_CtApAppIF
#define Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0 Rte_Read_PpComInputOutput_ComInput_DMSRequestSelcet_u8p0_CtApAppIF
#define Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6 Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6_CtApAppIF
#define Rte_Read_PpComInputOutput_ComInput_YawRate_s16p7 Rte_Read_PpComInputOutput_ComInput_YawRate_s16p7_CtApAppIF
#define Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10 Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10_CtApAppIF
#define Rte_Read_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3 Rte_Read_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3_CtApAppIF
#define Rte_Read_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3 Rte_Read_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3_CtApAppIF
#define Rte_Read_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3 Rte_Read_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3_CtApAppIF
#define Rte_Read_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3 Rte_Read_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3_CtApAppIF
#define Rte_Read_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10 Rte_Read_PpMotCtrlOutput_MotCtrl_MotorTorque_s16p10_CtApAppIF
#define Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3 Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3_CtApAppIF
#define Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag Rte_Read_PpStateMachineOutput_StateMachine_AppEnable_flag_CtApAppIF
#define Rte_Read_PpTasOutput_Tas_SteeringAngleRate_s16p3 Rte_Read_PpTasOutput_Tas_SteeringAngleRate_s16p3_CtApAppIF
#define Rte_Read_PpTasOutput_Tas_SteeringAngleSt_u16p0 Rte_Read_PpTasOutput_Tas_SteeringAngleSt_u16p0_CtApAppIF
#define Rte_Read_PpTasOutput_Tas_SteeringAngle_s16p4 Rte_Read_PpTasOutput_Tas_SteeringAngle_s16p4_CtApAppIF
#define Rte_Read_PpTosOutput_Tos_HandTorque_s16p10 Rte_Read_PpTosOutput_Tos_HandTorque_s16p10_CtApAppIF


#endif /* RTE_CORE */

/* Runnable Entity Prototype. */ 
/* PRQA S 0624 ++ */ /* VL_Rte_DiffDataType */
#define RTE_RUNNABLE_RCtApAppIF_UpData RCtApAppIF_UpData   

void RCtApAppIF_UpData(void);
/* PRQA S 0624 -- */

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif /* RTE_CPAPAPPIF_H */
