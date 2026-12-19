/*==============================================================================*/
/**
 *
 * Copyright (C) iSOFT   (2023)
 *
 * All rights reserved.
 *
 * This document contains proprietary information belonging to iSOFT.
 * Passing on and copying of this document, and communication
 * of its contents is not permitted without prior written authorization.
 * 
 ********************************************************************************
 * 
 *  @MCU                : FC7240F2MDS
 *  @file               : Rte_Xf_Cfg.h
 *  @author             : iSoft
 *  @date               : 2026-04-23 16:01:33
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#ifndef XF_CFG_H_
#define XF_CFG_H_
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "TransformerTypes.h"
#include "Rte_E2EXf_LCfg.h"
/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
/* PRQA S 0791 ++ */ /* MISRA Rule 5.4 */
#define IN_PLACE_RX_0X2C0_E2E_P01_CAN1_RX_0X2C0_E2E_P01_CONTROLLER_0_ECU_RX        STD_OFF
#define IN_PLACE_TX_0X3C0_E2E_P01_CAN1_TX_0X3C0_E2E_P01_CONTROLLER_0_ECU_TX        STD_OFF
/* PRQA S 0791 -- */ /* MISRA Rule 5.4 */
/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
/*******************************************************************************
**                      Global Data Declaration                               **
*******************************************************************************/

extern CONST(TransformationTechnologyType_PROFILE_01, E2EXF_CONST) TransformationTechnology_P01;

/*******************************************************************************
**                      Global Functions                                      **
*******************************************************************************/
#endif/* XF_CFG_H_ */

