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
 *  @file               : J1939Nm_Cfg.c
 *  @author             : iSoft
 *  @date               : 2026-05-11 13:36:28
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Nm.h"

/*******************************************************************************
**                      Global Constant Definitions                           **
*******************************************************************************/

#define J1939NM_START_SEC_CONFIG_DATA_BOOLEAN
#include "J1939Nm_MemMap.h"
/*Arbitrary Address Capable field of the NAME nodes*/
/* PRQA S 3408,1533++ */ /* VL_J1939Nm_3408, VL_QAC_OneRefSymbol */
CONST(boolean, J1939NM_CONST_BOOLEAN)
    J1939Nm_NodeArbAddrCapableField[J1939NM_NODE_NUMBER_MAX] =
{
    FALSE
};

/*NodeStartUpDelay:If enabled, the node will start communication after a delay
 * of 250ms after transmission of the initial AddressClaimed, depending on the
 * configured J1939NmNodePreferredAddress. If disabled, the node will start
 * communication immediately at network start-up.*/
CONST(boolean, J1939NM_CONST_BOOLEAN)
    J1939Nm_NodeStartUpDelay[J1939NM_NODE_NUMBER_MAX] =
{
    TRUE
};
/* PRQA S 3408,1533-- */ 
#define J1939NM_STOP_SEC_CONFIG_DATA_BOOLEAN
#include "J1939Nm_MemMap.h"

