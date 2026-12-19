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
 *  @file               : J1939Dcm_Cfg.c
 *  @author             : iSoft
 *  @date               : 2026-05-11 13:36:28
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/

#include "J1939Dcm.h"
#include "J1939Dcm_Internal.h"

/*******************************************************************************
**                      Private Constant Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Global Constant Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Dcm_MemMap.h"
/* PRQA S 1533++ */ /* VL_QAC_OneRefSymbol */
CONST(J1939Dcm_BusTypeType, J1939DCM_CONST_UNSPECIFIED)
J1939Dcm_channelBusType[J1939DCM_CHANNEL_NUMBER_MAX] =
/* PRQA S 1533-- */
{
    J1939DCM_J1939_NETWORK_1,
};
#define J1939DCM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Dcm_MemMap.h"

