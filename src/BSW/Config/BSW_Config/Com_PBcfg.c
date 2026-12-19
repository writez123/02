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
 *  @file               : Com_PBcfg.c
 *  @author             : iSoft
 *  @date               : 2026-10-26 17:51:57
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Com_Internal.h"
#include "Rte_Cbk.h"

#include "Com_Callout.h"

/*******************************************************************************
**                      Macros                                                **
*******************************************************************************/
/*******************************************************************************
**                      Global Functions Declarations                         **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
/* PRQA S 1531,1532,1533,1502 ++ */ /* VL_QAC_OneRefSymbol, VL_Com_ReferencedOnlyOne,VL_QAC_OneRefSymbol,VL_Com_1502 */
/* PRQA S 6530 EOF  */ /* VL_MTR_Com_STECT  */
#define COM_START_SEC_VAR_NO_INIT_8
#include "Com_MemMap.h"
VAR(uint8, COM_VAR) Com_TxIPduRuntimeBuff[COM_TXIPDUBUFF_SIZE];
#define COM_STOP_SEC_VAR_NO_INIT_8
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"
CONST(uint8,COM_CONST_PBCFG) Com_TxIPduInitValue[COM_TXIPDUBUFF_SIZE] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x32,
    0x10,
    0x40,
    0x18
};
#define COM_STOP_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"

#define COM_START_SEC_VAR_NO_INIT_8
#include "Com_MemMap.h"
VAR(uint8, COM_VAR) Com_RxIPduRuntimeBuff[COM_RXIPDUBUFF_SIZE];
#define COM_STOP_SEC_VAR_NO_INIT_8
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"
CONST(uint8,COM_CONST_PBCFG) Com_RxIPduInitValue[COM_RXIPDUBUFF_SIZE]= {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00
};
#define COM_STOP_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"

#define COM_START_SEC_VAR_NO_INIT_BOOLEAN
#include "Com_MemMap.h"
VAR(boolean, COM_VAR) Com_SignalBoolRuntimeBuff[COM_SIGNAL_BOOLBUFF_SIZE];
#define COM_STOP_SEC_VAR_NO_INIT_BOOLEAN
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_BOOLEAN
#include "Com_MemMap.h"
CONST(boolean,COM_CONST_PBCFG) Com_SignalBoolInitValue[COM_SIGNAL_BOOLBUFF_SIZE] = {
    /* CAN1_Rx_0x2C0_Sig_1_U1_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/
    FALSE,
    /* CAN1_Rx_0x2A0_Sig_1_U1_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    FALSE,
    /* CAN1_Rx_0x2A1_Sig_1_U1_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    FALSE,
    /* CAN1_Rx_0x2A2_Sig_1_U1_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    FALSE,
    /* CAN1_Tx_0x3A0_Sig_1_U1_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    FALSE,
    /* CAN1_Tx_0x3A1_Sig_1_U1_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    FALSE,
    /* CAN1_Tx_0x3A2_Sig_1_U1_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    FALSE,
    /* CAN1_Tx_0x3C0_Sig_1_U1_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
    FALSE
};
#define COM_STOP_SEC_PBCONFIG_DATA_BOOLEAN
#include "Com_MemMap.h"

#define COM_START_SEC_VAR_NO_INIT_8
#include "Com_MemMap.h"
VAR(uint8, COM_VAR) Com_Signal8BitRuntimeBuff[COM_SIGNAL_8BITBUFF_SIZE];
#define COM_STOP_SEC_VAR_NO_INIT_8
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"
CONST(uint8,COM_CONST_PBCFG) Com_Signal8BitInitValue[COM_SIGNAL_8BITBUFF_SIZE] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00
};
#define COM_STOP_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"

#define COM_START_SEC_VAR_NO_INIT_16
#include "Com_MemMap.h"
VAR(uint16, COM_VAR) Com_Signal16BitRuntimeBuff[COM_SIGNAL_16BITBUFF_SIZE];
#define COM_STOP_SEC_VAR_NO_INIT_16
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"
CONST(uint16,COM_CONST_PBCFG) Com_Signal16BitInitValue[COM_SIGNAL_16BITBUFF_SIZE] = {
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0
};
#define COM_STOP_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"

#define COM_START_SEC_VAR_NO_INIT_32
#include "Com_MemMap.h"
VAR(uint32, COM_VAR) Com_Signal32BitRuntimeBuff[COM_SIGNAL_32BITBUFF_SIZE];
#define COM_STOP_SEC_VAR_NO_INIT_32
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"
CONST(uint32,COM_CONST_PBCFG) Com_Signal32BitInitValue[COM_SIGNAL_32BITBUFF_SIZE] = {
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0
};
#define COM_STOP_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"

#define COM_START_SEC_VAR_NO_INIT_64
#include "Com_MemMap.h"
VAR(uint64, COM_VAR) Com_Signal64BitRuntimeBuff[COM_SIGNAL_64BITBUFF_SIZE];
#define COM_STOP_SEC_VAR_NO_INIT_64
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_64
#include "Com_MemMap.h"
CONST(uint64,COM_CONST_PBCFG) Com_Signal64BitInitValue[COM_SIGNAL_64BITBUFF_SIZE] = {
    0x0,
    0x0,
    0x0,
    0x0
};
#define COM_STOP_SEC_PBCONFIG_DATA_64
#include "Com_MemMap.h"

#define COM_START_SEC_VAR_NO_INIT_BOOLEAN
#include "Com_MemMap.h"
VAR(boolean, COM_VAR) Com_RxGroupSignalBoolShadowBuff[COM_RXGROUPSIGNAL_BOOLBUFF_SIZE];
#define COM_STOP_SEC_VAR_NO_INIT_BOOLEAN
#include "Com_MemMap.h"

#define COM_START_SEC_VAR_NO_INIT_8
#include "Com_MemMap.h"
VAR(uint8, COM_VAR) Com_RxGroupSignal8BitShadowBuff[COM_RXGROUPSIGNAL_8BITBUFF_SIZE];
#define COM_STOP_SEC_VAR_NO_INIT_8
#include "Com_MemMap.h"

#define COM_START_SEC_VAR_NO_INIT_16
#include "Com_MemMap.h"
VAR(uint16, COM_VAR) Com_RxGroupSignal16BitShadowBuff[COM_RXGROUPSIGNAL_16BITBUFF_SIZE];
#define COM_STOP_SEC_VAR_NO_INIT_16
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_BOOLEAN
#include "Com_MemMap.h"
CONST(boolean,COM_CONST_PBCFG) Com_SignalBoolInvalidValue[COM_SIGNAL_BOOL_INVALID_SIZE] = {
    FALSE,
    FALSE,
    FALSE,
    FALSE,
    FALSE,
    FALSE,
    FALSE
};
#define COM_STOP_SEC_PBCONFIG_DATA_BOOLEAN
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"
CONST(uint8,COM_CONST_PBCFG) Com_Signal8BitInvalidValue[COM_SIGNAL_8BIT_INVALID_SIZE] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0xFF,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00
};
#define COM_STOP_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"
CONST(uint16,COM_CONST_PBCFG) Com_Signal16BitInvalidValue[COM_SIGNAL_16BIT_INVALID_SIZE] = {
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0
};
#define COM_STOP_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"
CONST(uint32,COM_CONST_PBCFG) Com_Signal32BitInvalidValue[COM_SIGNAL_32BIT_INVALID_SIZE] = {
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0
};
#define COM_STOP_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_64
#include "Com_MemMap.h"
CONST(uint64,COM_CONST_PBCFG) Com_Signal64BitInvalidValue[COM_SIGNAL_64BIT_INVALID_SIZE] = {
    0x0,
    0x0,
    0x0,
    0x0
};
#define COM_STOP_SEC_PBCONFIG_DATA_64
#include "Com_MemMap.h"

#define COM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Com_MemMap.h"
VAR(Com_RxIPduRunTimeStateType, COM_VAR) Com_RxIPduRunTimeState[COM_RXIPDU_NUMBER];
#define COM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
CONST(Com_RxIPduRunTimeStateType, COM_CONST) Com_RxIPduInitState[COM_RXIPDU_NUMBER]=
{
    {
        /* ComIPdu_CanNmEiraRx */
        6u,
        0u,
        0u,
        1u,
        0u,

    },
    {
        /* CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx */
        6u,
        0u,
        0u,

        0u,
        0u,

    },
    {
        /* CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx */
        8u,
        0u,
        0u,

        0u,
        0u,

    },
    {
        /* CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx */
        20u,
        0u,
        0u,

        0u,
        0u,

    },
    {
        /* CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx */
        16u,
        0u,
        0u,

        0u,
        0u,

    },
    {
        /* CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx */
        12u,
        0u,
        0u,

        0u,
        0u,

    },
    {
        /* CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx */
        24u,
        0u,
        0u,

        0u,
        0u,

    },
    {
        /* CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx */
        32u,
        0u,
        0u,

        0u,
        0u,

    },
    {
        /* CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx */
        48u,
        0u,
        0u,

        0u,
        0u,

    },
    {
        /* CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx */
        64u,
        0u,
        0u,

        0u,
        0u,

    },
    {
        /* CAN1_Rx_0x18501032_J1939Rx01_CONTROLLER_0_ECU_Rx1 */
        1u,
        0u,
        0u,

        0u,
        0u,

    },
};
#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Com_MemMap.h"
VAR(Com_TxIPduRunTimeStateType, COM_VAR) Com_TxIPduRunTimeState[COM_TXIPDU_NUMBER];
#define COM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
CONST(Com_TxIPduRunTimeStateType, COM_CONST) Com_TxIPduInitState[COM_TXIPDU_NUMBER]=
{
    {
        /* CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx*/
        6u,

        0u,
        0u,
        0u,
        0u,
        1u,
        0u,

        4u,
        COM_TX_MODE_PERIODIC,
    },
    {
        /* CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx*/
        8u,

        0u,
        0u,
        0u,
        0u,
        1u,
        0u,

        4u,
        COM_TX_MODE_PERIODIC,
    },
    {
        /* CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
        20u,

        0u,
        0u,
        0u,
        0u,
        1u,
        0u,

        4u,
        COM_TX_MODE_PERIODIC,
    },
    {
        /* CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx*/
        16u,

        0u,
        0u,
        0u,
        0u,
        1u,
        0u,

        4u,
        COM_TX_MODE_PERIODIC,
    },
    {
        /* CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx*/
        12u,

        0u,
        0u,
        0u,
        0u,
        1u,
        0u,

        4u,
        COM_TX_MODE_PERIODIC,
    },
    {
        /* CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
        24u,

        0u,
        0u,
        0u,
        0u,
        1u,
        0u,

        4u,
        COM_TX_MODE_PERIODIC,
    },
    {
        /* CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
        32u,

        0u,
        0u,
        0u,
        0u,
        1u,
        0u,

        4u,
        COM_TX_MODE_DIRECT,
    },
    {
        /* CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        48u,

        0u,
        0u,
        0u,
        0u,
        1u,
        0u,

        4u,
        COM_TX_MODE_MIXED,
    },
    {
        /* CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        64u,

        0u,
        0u,
        0u,
        0u,
        1u,
        0u,

        4u,
        COM_TX_MODE_PERIODIC,
    },
    {
        /* CAN1_Tx_0x18401032_J1939tx02_CONTROLLER_0_ECU_Tx*/
        1u,

        0u,
        0u,
        0u,
        0u,
        1u,
        0u,

        4u,
        COM_TX_MODE_DIRECT_WITHOUT_REPETITION,
    },
};
#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"
CONST(uint16, COM_CONST) Com_RxSignalFirstTimeoutVal[COM_RXSIG_TIMEOUT_NUMBER] =
{
    /* CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/ 
    2500u,};
#define COM_STOP_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"
CONST(uint16, COM_CONST) Com_RxSignalTimeoutVal[COM_RXSIG_TIMEOUT_NUMBER] =
{
    /* CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/ 
    2500u,};
#define COM_STOP_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"
CONST(Com_SignalIdType, COM_CONST) Com_TimeoutRxSignalRef[COM_RXSIG_TIMEOUT_NUMBER] =
{
    /* CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    19u,};
#define COM_STOP_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"
CONST(Com_RxDataTimeoutActionType, COM_CONST) Com_RxSignalDataTimeoutActionCfg[COM_RXSIG_TIMEOUT_NUMBER] =
{
    /* CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_TIMEOUT_ACTION_NONE,
};
#define COM_STOP_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"
CONST(Com_RxTimeoutNotificationType, COM_CONST) Com_RxSignalTimeoutNotificationCfg[COM_RXSIG_TIMEOUT_NUMBER] =
{
    /* CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/

    &Rte_COMCbkRxTOut_CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx,
};
#define COM_STOP_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
static CONST(Com_RxIPduType, COM_CONST_PBCFG) Com_RxIPdu[COM_RXIPDU_NUMBER]=
{
    {
        /* ComIPdu_CanNmEiraRx*/

        NULL_PTR,  /* ComIPduCallout */
        6u, /* ComIpduLength */
        0u, /* ComMaxIpduLength */
        0u, /*ComFirstTimeout*/

        0u, /*ComTimeout*/

        0u, /*PduBufferId*/

        0u, /*ComIpduSignalRefStartId*/
        1u,

        COM_UNUSED_RXIPDUGROUPID,0u,

        COM_UNUSED_RXSIGTIMEOUTID,0u,
        COM_UNUSED_RXSIGNALGROUPID,0u,

        0u,

        COM_IMMEDIATE,
        COM_PDU_NORMAL,
    },
    {
        /* CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx*/

        NULL_PTR,  /* ComIPduCallout */
        6u, /* ComIpduLength */
        0u, /* ComMaxIpduLength */
        0u, /*ComFirstTimeout*/

        0u, /*ComTimeout*/

        6u, /*PduBufferId*/

        1u, /*ComIpduSignalRefStartId*/
        2u,

        0u, /*ComIPduGroupsRefStartId*/
        1u,

        COM_UNUSED_RXSIGTIMEOUTID,0u,
        COM_UNUSED_RXSIGNALGROUPID,0u,

        0u,

        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {
        /* CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx*/

        NULL_PTR,  /* ComIPduCallout */
        8u, /* ComIpduLength */
        0u, /* ComMaxIpduLength */
        0u, /*ComFirstTimeout*/

        0u, /*ComTimeout*/

        12u, /*PduBufferId*/

        2u, /*ComIpduSignalRefStartId*/
        3u,

        1u, /*ComIPduGroupsRefStartId*/
        2u,

        COM_UNUSED_RXSIGTIMEOUTID,0u,
        COM_UNUSED_RXSIGNALGROUPID,0u,

        0u,

        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {
        /* CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/

        &Rte_E2E_Rx_0x2C0_P01_IpduCallOut,  /* ComIPduCallout */
        20u, /* ComIpduLength */
        0u, /* ComMaxIpduLength */
        0u, /*ComFirstTimeout*/

        0u, /*ComTimeout*/

        20u, /*PduBufferId*/

        COM_UNUSED_RXSIGNALID,0u,

        2u, /*ComIPduGroupsRefStartId*/
        3u,

        COM_UNUSED_RXSIGTIMEOUTID,0u,

        0u, /*ComIPduSignalGroupsRefStartId*/
        1u,

        0u,

        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {
        /* CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx*/

        NULL_PTR,  /* ComIPduCallout */
        16u, /* ComIpduLength */
        0u, /* ComMaxIpduLength */
        0u, /*ComFirstTimeout*/

        0u, /*ComTimeout*/

        40u, /*PduBufferId*/

        3u, /*ComIpduSignalRefStartId*/
        4u,

        3u, /*ComIPduGroupsRefStartId*/
        4u,

        COM_UNUSED_RXSIGTIMEOUTID,0u,
        COM_UNUSED_RXSIGNALGROUPID,0u,

        0u,

        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {
        /* CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx*/

        NULL_PTR,  /* ComIPduCallout */
        12u, /* ComIpduLength */
        0u, /* ComMaxIpduLength */
        0u, /*ComFirstTimeout*/

        0u, /*ComTimeout*/

        56u, /*PduBufferId*/

        4u, /*ComIpduSignalRefStartId*/
        5u,

        4u, /*ComIPduGroupsRefStartId*/
        5u,

        COM_UNUSED_RXSIGTIMEOUTID,0u,
        COM_UNUSED_RXSIGNALGROUPID,0u,

        0u,

        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {
        /* CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/

        NULL_PTR,  /* ComIPduCallout */
        24u, /* ComIpduLength */
        0u, /* ComMaxIpduLength */
        0u, /*ComFirstTimeout*/

        0u, /*ComTimeout*/

        68u, /*PduBufferId*/

        5u, /*ComIpduSignalRefStartId*/
        12u,

        5u, /*ComIPduGroupsRefStartId*/
        6u,

        COM_UNUSED_RXSIGTIMEOUTID,0u,
        COM_UNUSED_RXSIGNALGROUPID,0u,

        0u,

        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {
        /* CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/

        &IPDU_COM_CAN1_Rx_0x2A1_Callout,  /* ComIPduCallout */
        32u, /* ComIpduLength */
        0u, /* ComMaxIpduLength */
        0u, /*ComFirstTimeout*/

        0u, /*ComTimeout*/

        92u, /*PduBufferId*/

        12u, /*ComIpduSignalRefStartId*/
        19u,

        6u, /*ComIPduGroupsRefStartId*/
        7u,

        COM_UNUSED_RXSIGTIMEOUTID,0u,
        COM_UNUSED_RXSIGNALGROUPID,0u,

        0u,

        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {
        /* CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/

        &IPDU_COM_CAN1_Rx_0x2A2_Mixed_Callout,  /* ComIPduCallout */
        48u, /* ComIpduLength */
        0u, /* ComMaxIpduLength */
        2500u, /*ComFirstTimeout*/

        2500u, /*ComTimeout*/

        124u, /*PduBufferId*/

        19u, /*ComIpduSignalRefStartId*/
        31u,

        7u, /*ComIPduGroupsRefStartId*/
        8u,

        0u, /*ComIPduSignalsTimeoutRefStartId*/
        1u,

        COM_UNUSED_RXSIGNALGROUPID,0u,

        0u,

        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {
        /* CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/

        NULL_PTR,  /* ComIPduCallout */
        64u, /* ComIpduLength */
        0u, /* ComMaxIpduLength */
        0u, /*ComFirstTimeout*/

        0u, /*ComTimeout*/

        172u, /*PduBufferId*/

        31u, /*ComIpduSignalRefStartId*/
        43u,

        8u, /*ComIPduGroupsRefStartId*/
        9u,

        COM_UNUSED_RXSIGTIMEOUTID,0u,
        COM_UNUSED_RXSIGNALGROUPID,0u,

        0u,

        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {
        /* CAN1_Rx_0x18501032_J1939Rx01_CONTROLLER_0_ECU_Rx1*/

        NULL_PTR,  /* ComIPduCallout */
        0u, /* ComIpduLength */
        40u, /* ComMaxIpduLength */
        0u, /*ComFirstTimeout*/

        0u, /*ComTimeout*/

        236u, /*PduBufferId*/

        43u, /*ComIpduSignalRefStartId*/
        44u,

        9u, /*ComIPduGroupsRefStartId*/
        10u,

        COM_UNUSED_RXSIGTIMEOUTID,0u,
        COM_UNUSED_RXSIGNALGROUPID,0u,

        4u,

        COM_DEFERRED,
        COM_PDU_TP,
    },
};
#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"
CONST(Com_RxIpduGroupIdType, COM_CONST) Com_RxIPduGroupsRef[COM_RXIPDUGROUP_NUMBER] =
{

    Com_RxPduGroup_CONTROLLER_0_ECU,
    Com_RxPduGroup_CONTROLLER_0_ECU,
    Com_RxPduGroup_CONTROLLER_0_ECU,
    ComIPduGroup_PN29_Rx,
    ComIPduGroup_PN17_Rx,
    Com_RxPduGroup_CONTROLLER_0_ECU,
    Com_RxPduGroup_CONTROLLER_0_ECU,
    Com_RxPduGroup_CONTROLLER_0_ECU,
    Com_RxPduGroup_CONTROLLER_0_ECU,
    Com_RxPduGroup_CONTROLLER_0_ECU,
};
#define COM_STOP_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"
CONST(Com_TxIpduGroupIdType, COM_CONST) Com_TxIPduGroupsRef[COM_TXIPDUGROUP_NUMBER] =
{

    Com_TxPduGroup_CONTROLLER_0_ECU,
    Com_TxPduGroup_CONTROLLER_0_ECU,
    Com_TxPduGroup_CONTROLLER_0_ECU,
    ComIPduGroup_PN29_Tx,
    ComIPduGroup_PN17_Tx,
    Com_TxPduGroup_CONTROLLER_0_ECU,
    Com_TxPduGroup_CONTROLLER_0_ECU,
    Com_TxPduGroup_CONTROLLER_0_ECU,
    Com_TxPduGroup_CONTROLLER_0_ECU,
    Com_TxPduGroup_CONTROLLER_0_ECU,
};
#define COM_STOP_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
CONST(Com_TxModePeriodType, COM_CONST) Com_TxModeTruePeriod[] =
{
    /* CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx*/
    {1u,
    100u,
    },

    /* CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx*/
    {1u,
    100u,
    },

    /* CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
    {1u,
    100u,
    },

    /* CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx*/
    {1u,
    100u,
    },

    /* CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx*/
    {1u,
    100u,
    },

    /* CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    {1u,
    100u,
    },

    /* CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    {1u,
    50u,
    },

};

CONST(Com_TxModeDirectRepetitionsType, COM_CONST) Com_TxModeTrueDirectRepetitions[] =
{
    {
    /* CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    4u,
    50u,
    },
};

CONST(Com_TxModeMixedRepetitionsType, COM_CONST) Com_TxModeTrueMixedRepetitions[] =
{
    {
    /* CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    1u,
    500u,
    50u,
    4u,
    },
};

#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
static CONST(Com_TxIPduType, COM_CONST_PBCFG) Com_TxIPdu[COM_TXIPDU_NUMBER]=
{
    {   /* CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx*/NULL_PTR, /* ComIPduCallout */

        6u,  /* ComIpduLength */
        0u,  /* ComMaxIpduLength */
        0u, /*ComTimeout*/
        0u, /*ComMinimumDelayTime*/

        0u, /*PduBufferId*/
        PDUR_SRCPDU_COM_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx, /*PduId*/
        0u, /*ComTxModeTrue*/
        COM_UNUSED_UINT8, /*ComTxModeFalse*/
        0u, /*ComIpduSignalRefStartId*/
        1u,

       COM_UNUSED_TXSIGNALGROUPID,0u,

        0u, /*ComIPduGroupsRefStartId*/
        1u,

        COM_TX_MODE_PERIODIC, /*ComTxModeModeTrue*/
        COM_TX_MODE_NONE, /*ComTxModeModeFalse*/
        0u, /*MetaDataItemLength*/

        COM_CONFIRMATION,

        /* COM_TXPDU_COM_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx - 0 + CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx */
        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {   /* CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx*/NULL_PTR, /* ComIPduCallout */

        8u,  /* ComIpduLength */
        0u,  /* ComMaxIpduLength */
        0u, /*ComTimeout*/
        0u, /*ComMinimumDelayTime*/

        6u, /*PduBufferId*/
        PDUR_SRCPDU_COM_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx, /*PduId*/
        1u, /*ComTxModeTrue*/
        COM_UNUSED_UINT8, /*ComTxModeFalse*/
        1u, /*ComIpduSignalRefStartId*/
        2u,

       COM_UNUSED_TXSIGNALGROUPID,0u,

        1u, /*ComIPduGroupsRefStartId*/
        2u,

        COM_TX_MODE_PERIODIC, /*ComTxModeModeTrue*/
        COM_TX_MODE_NONE, /*ComTxModeModeFalse*/
        0u, /*MetaDataItemLength*/

        COM_CONFIRMATION,

        /* COM_TXPDU_COM_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx - 1 + CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx */
        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {   /* CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/&Rte_E2E_Tx_0x3C0_P01_IpduCallOut, /* ComIPduCallout */

        20u,  /* ComIpduLength */
        0u,  /* ComMaxIpduLength */
        0u, /*ComTimeout*/
        0u, /*ComMinimumDelayTime*/

        14u, /*PduBufferId*/
        PDUR_SRCPDU_COM_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx, /*PduId*/
        2u, /*ComTxModeTrue*/
        COM_UNUSED_UINT8, /*ComTxModeFalse*/
        COM_UNUSED_TXSIGNALID,0u,

       0u, /*ComIPduSignalGroupsRefStartId*/
       1u,

        2u, /*ComIPduGroupsRefStartId*/
        3u,

        COM_TX_MODE_PERIODIC, /*ComTxModeModeTrue*/
        COM_TX_MODE_NONE, /*ComTxModeModeFalse*/
        0u, /*MetaDataItemLength*/

        COM_CONFIRMATION,

        /* COM_TXPDU_COM_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx - 2 + CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx */
        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {   /* CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx*/NULL_PTR, /* ComIPduCallout */

        16u,  /* ComIpduLength */
        0u,  /* ComMaxIpduLength */
        0u, /*ComTimeout*/
        0u, /*ComMinimumDelayTime*/

        34u, /*PduBufferId*/
        PDUR_SRCPDU_COM_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx, /*PduId*/
        3u, /*ComTxModeTrue*/
        COM_UNUSED_UINT8, /*ComTxModeFalse*/
        2u, /*ComIpduSignalRefStartId*/
        3u,

       COM_UNUSED_TXSIGNALGROUPID,0u,

        3u, /*ComIPduGroupsRefStartId*/
        4u,

        COM_TX_MODE_PERIODIC, /*ComTxModeModeTrue*/
        COM_TX_MODE_NONE, /*ComTxModeModeFalse*/
        0u, /*MetaDataItemLength*/

        COM_CONFIRMATION,

        /* COM_TXPDU_COM_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx - 3 + CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx */
        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {   /* CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx*/NULL_PTR, /* ComIPduCallout */

        12u,  /* ComIpduLength */
        0u,  /* ComMaxIpduLength */
        0u, /*ComTimeout*/
        0u, /*ComMinimumDelayTime*/

        50u, /*PduBufferId*/
        PDUR_SRCPDU_COM_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx, /*PduId*/
        4u, /*ComTxModeTrue*/
        COM_UNUSED_UINT8, /*ComTxModeFalse*/
        3u, /*ComIpduSignalRefStartId*/
        4u,

       COM_UNUSED_TXSIGNALGROUPID,0u,

        4u, /*ComIPduGroupsRefStartId*/
        5u,

        COM_TX_MODE_PERIODIC, /*ComTxModeModeTrue*/
        COM_TX_MODE_NONE, /*ComTxModeModeFalse*/
        0u, /*MetaDataItemLength*/

        COM_CONFIRMATION,

        /* COM_TXPDU_COM_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx - 4 + CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx */
        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {   /* CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/NULL_PTR, /* ComIPduCallout */

        24u,  /* ComIpduLength */
        0u,  /* ComMaxIpduLength */
        0u, /*ComTimeout*/
        0u, /*ComMinimumDelayTime*/

        62u, /*PduBufferId*/
        PDUR_SRCPDU_COM_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx, /*PduId*/
        5u, /*ComTxModeTrue*/
        COM_UNUSED_UINT8, /*ComTxModeFalse*/
        4u, /*ComIpduSignalRefStartId*/
        11u,

       COM_UNUSED_TXSIGNALGROUPID,0u,

        5u, /*ComIPduGroupsRefStartId*/
        6u,

        COM_TX_MODE_PERIODIC, /*ComTxModeModeTrue*/
        COM_TX_MODE_NONE, /*ComTxModeModeFalse*/
        0u, /*MetaDataItemLength*/

        COM_CONFIRMATION,

        /* COM_TXPDU_COM_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx - 5 + CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx */
        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {   /* CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/NULL_PTR, /* ComIPduCallout */

        32u,  /* ComIpduLength */
        0u,  /* ComMaxIpduLength */
        0u, /*ComTimeout*/
        10u, /*ComMinimumDelayTime*/

        86u, /*PduBufferId*/
        PDUR_SRCPDU_COM_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx, /*PduId*/
        0u, /*ComTxModeTrue*/
        COM_UNUSED_UINT8, /*ComTxModeFalse*/
        11u, /*ComIpduSignalRefStartId*/
        18u,

       COM_UNUSED_TXSIGNALGROUPID,0u,

        6u, /*ComIPduGroupsRefStartId*/
        7u,

        COM_TX_MODE_DIRECT, /*ComTxModeModeTrue*/
        COM_TX_MODE_NONE, /*ComTxModeModeFalse*/
        0u, /*MetaDataItemLength*/

        COM_CONFIRMATION,

        /* COM_TXPDU_COM_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx - 6 + CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx */
        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {   /* CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/NULL_PTR, /* ComIPduCallout */

        48u,  /* ComIpduLength */
        0u,  /* ComMaxIpduLength */
        0u, /*ComTimeout*/
        10u, /*ComMinimumDelayTime*/

        118u, /*PduBufferId*/
        PDUR_SRCPDU_COM_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx, /*PduId*/
        0u, /*ComTxModeTrue*/
        COM_UNUSED_UINT8, /*ComTxModeFalse*/
        18u, /*ComIpduSignalRefStartId*/
        30u,

       COM_UNUSED_TXSIGNALGROUPID,0u,

        7u, /*ComIPduGroupsRefStartId*/
        8u,

        COM_TX_MODE_MIXED, /*ComTxModeModeTrue*/
        COM_TX_MODE_NONE, /*ComTxModeModeFalse*/
        0u, /*MetaDataItemLength*/

        COM_CONFIRMATION,

        /* COM_TXPDU_COM_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx - 7 + CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx */
        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {   /* CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/NULL_PTR, /* ComIPduCallout */

        64u,  /* ComIpduLength */
        0u,  /* ComMaxIpduLength */
        0u, /*ComTimeout*/
        0u, /*ComMinimumDelayTime*/

        166u, /*PduBufferId*/
        PDUR_SRCPDU_COM_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx, /*PduId*/
        6u, /*ComTxModeTrue*/
        COM_UNUSED_UINT8, /*ComTxModeFalse*/
        30u, /*ComIpduSignalRefStartId*/
        42u,

       COM_UNUSED_TXSIGNALGROUPID,0u,

        8u, /*ComIPduGroupsRefStartId*/
        9u,

        COM_TX_MODE_PERIODIC, /*ComTxModeModeTrue*/
        COM_TX_MODE_NONE, /*ComTxModeModeFalse*/
        0u, /*MetaDataItemLength*/

        COM_CONFIRMATION,

        /* COM_TXPDU_COM_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx - 8 + CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx */
        COM_DEFERRED,
        COM_PDU_NORMAL,
    },
    {   /* CAN1_Tx_0x18401032_J1939tx02_CONTROLLER_0_ECU_Tx*/NULL_PTR, /* ComIPduCallout */

        0u,  /* ComIpduLength */
        40u,  /* ComMaxIpduLength */
        0u, /*ComTimeout*/
        0u, /*ComMinimumDelayTime*/

        230u, /*PduBufferId*/
        PDUR_SRCPDU_J1939_COM_CAN1_Tx_18401032_LF, /*PduId*/
        COM_UNUSED_UINT8, /*ComTxModeTrue*/
        COM_UNUSED_UINT8, /*ComTxModeFalse*/
        42u, /*ComIpduSignalRefStartId*/
        43u,

       COM_UNUSED_TXSIGNALGROUPID,0u,

        9u, /*ComIPduGroupsRefStartId*/
        10u,

        COM_TX_MODE_DIRECT_WITHOUT_REPETITION, /*ComTxModeModeTrue*/
        COM_TX_MODE_NONE, /*ComTxModeModeFalse*/
        4u, /*MetaDataItemLength*/

        COM_CONFIRMATION,

        /* COM_TXPDU_J1939_COM_CAN1_Tx_18401032_LF - 9 + CAN1_Tx_0x18401032_J1939tx02_CONTROLLER_0_ECU_Tx */
        COM_DEFERRED,
        COM_PDU_TP,
    },
};
#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"
CONST(uint16, COM_CONST) Com_RxSignalDataInvalidValueIdRef[COM_RXSIGNAL_INVALID_NUMBER] =
{
    /* CAN1_Rx_0x2E0_Sig_1_U48_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx*/
    0u,
    /* CAN_TSyn_Rx_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx*/
    1u,
    /* CAN1_Rx_0x2B1_Cyclic_PN29_Sig_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx*/
    0u,
    /* CAN1_Rx_0x2B0_Cyclic_PN17_Sig_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx*/
    1u,
    /* CAN1_Rx_0x2A0_Sig_2_U2_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    0u,
    /* CAN1_Rx_0x2A0_Sig_1_U1_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    0u,
    /* CAN1_Rx_0x2A0_Sig_7_U31_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    0u,
    /* CAN1_Rx_0x2A0_Sig_6_U23_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    1u,
    /* CAN1_Rx_0x2A0_Sig_5_U15_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    2u,
    /* CAN1_Rx_0x2A0_Sig_4_U6_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    1u,
    /* CAN1_Rx_0x2A0_Sig_3_U4_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    2u,
    /* CAN1_Rx_0x2A1_Sig_2_U2_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    3u,
    /* CAN1_Rx_0x2A1_Sig_1_U1_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    1u,
    /* CAN1_Rx_0x2A1_Sig_7_U32_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    2u,
    /* CAN1_Rx_0x2A1_Sig_6_U24_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    3u,
    /* CAN1_Rx_0x2A1_Sig_5_U16_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    3u,
    /* CAN1_Rx_0x2A1_Sig_4_U8_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    4u,
    /* CAN1_Rx_0x2A1_Sig_3_U4_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    5u,
    /* CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    6u,
    /* CAN1_Rx_0x2A2_Sig_7_U7_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    7u,
    /* CAN1_Rx_0x2A2_Sig_6_U6_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    8u,
    /* CAN1_Rx_0x2A2_Sig_3_U3_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    9u,
    /* CAN1_Rx_0x2A2_Sig_12_U32_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    4u,
    /* CAN1_Rx_0x2A2_Sig_11_U24_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    5u,
    /* CAN1_Rx_0x2A2_Sig_10_U16_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    4u,
    /* CAN1_Rx_0x2A2_Sig_5_U5_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    10u,
    /* CAN1_Rx_0x2A2_Sig_4_U4_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    11u,
    /* CAN1_Rx_0x2A2_Sig_2_U2_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    12u,
    /* CAN1_Rx_0x2A2_Sig_1_U1_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    2u,
    /* CAN1_Rx_0x2A2_Sig_9_U12_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    5u,
    /* CAN1_Rx_0x2A3_Sig_11_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    6u,
    /* CAN1_Rx_0x2A3_Sig_10_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    7u,
    /* CAN1_Rx_0x2A3_Sig_9_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    8u,
    /* CAN1_Rx_0x2A3_Sig_8_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    9u,
    /* CAN1_Rx_0x2A3_Sig_7_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    10u,
    /* CAN1_Rx_0x2A3_Sig_6_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    11u,
    /* CAN1_Rx_0x2A3_Sig_5_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    12u,
    /* CAN1_Rx_0x2A3_Sig_4_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    13u,
    /* CAN1_Rx_0x2A3_Sig_3_U16_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    6u,
    /* CAN1_Rx_0x2A3_Sig_2_U8_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    13u,
    /* CAN1_Rx_0x2A3_Sig_1_U4_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    14u,
    /* CAN1_Rx_0x2A3_Sig_RollingCounter_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    15u,
};
#define COM_STOP_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"
CONST(Com_DataInvalidActionType, COM_CONST) Com_RxSignalDataInvalidActionRef[COM_RXSIGNAL_INVALID_NUMBER] =
{
    /* CAN1_Rx_0x2E0_Sig_1_U48_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN_TSyn_Rx_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2B1_Cyclic_PN29_Sig_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2B0_Cyclic_PN17_Sig_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A0_Sig_2_U2_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A0_Sig_1_U1_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A0_Sig_7_U31_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A0_Sig_6_U23_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A0_Sig_5_U15_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A0_Sig_4_U6_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A0_Sig_3_U4_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A1_Sig_2_U2_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A1_Sig_1_U1_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A1_Sig_7_U32_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A1_Sig_6_U24_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A1_Sig_5_U16_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A1_Sig_4_U8_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A1_Sig_3_U4_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_7_U7_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_6_U6_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_3_U3_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_12_U32_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_11_U24_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_10_U16_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_5_U5_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_4_U4_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_2_U2_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_1_U1_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A2_Sig_9_U12_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_11_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_10_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_9_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_8_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_7_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_6_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_5_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_4_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_3_U16_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_2_U8_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_1_U4_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Rx_0x2A3_Sig_RollingCounter_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    COM_INVALID_ACTION_NOTIFY,
};
#define COM_STOP_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"
CONST(Com_RxInvalidNotificationType, COM_CONST) Com_RxInvalidNotificationCfg[COM_RXSIGNAL_INVALID_NUMBER] =
{
    /* CAN1_Rx_0x2E0_Sig_1_U48_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN_TSyn_Rx_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2B1_Cyclic_PN29_Sig_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2B0_Cyclic_PN17_Sig_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A0_Sig_2_U2_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A0_Sig_1_U1_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A0_Sig_7_U31_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A0_Sig_6_U23_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A0_Sig_5_U15_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A0_Sig_4_U6_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A0_Sig_3_U4_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A1_Sig_2_U2_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A1_Sig_1_U1_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A1_Sig_7_U32_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A1_Sig_6_U24_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A1_Sig_5_U16_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A1_Sig_4_U8_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A1_Sig_3_U4_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_7_U7_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_6_U6_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_3_U3_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_12_U32_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_11_U24_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_10_U16_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_5_U5_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_4_U4_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_2_U2_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_1_U1_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A2_Sig_9_U12_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_11_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_10_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_9_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_8_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_7_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_6_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_5_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_4_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_3_U16_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_2_U8_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_1_U4_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
    /* CAN1_Rx_0x2A3_Sig_RollingCounter_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
    NULL_PTR,
};
#define COM_STOP_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
static CONST(Com_RxSignalType, COM_CONST_PBCFG) Com_RxSignal[COM_RXSIGNAL_NUMBER]=
{
    {
        /* ComSignal_CanNmEira_Rx*/
        &Rte_COMCbk_ComSignal_CanNmEira_Rx, /*ComNotification*/

        8u, /*BufferId*/
        6u, /*ComSignalLength*/
        6u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        0u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        0u,  /*RxPduId*/
        COM_UNUSED_RXSIGNALINVALIDID, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        0u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8_N,
        COM_OPAQUE,

    },
    {
        /* CAN1_Rx_0x2E0_Sig_1_U48_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2E0_Sig_1_U48_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        0u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        5u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        1u,  /*RxPduId*/
        0u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        48u, /*ComBitSize*/
        6u, /* comBitSize & comBitPosition*/
        COM_UINT64,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN_TSyn_Rx_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN_TSyn_Rx_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        1u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        7u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        2u,  /*RxPduId*/
        1u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        64u, /*ComBitSize*/
        8u, /* comBitSize & comBitPosition*/
        COM_UINT64,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2B1_Cyclic_PN29_Sig_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2B1_Cyclic_PN29_Sig_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        1u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        1u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        4u,  /*RxPduId*/
        2u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        16u, /*ComBitSize*/
        2u, /* comBitSize & comBitPosition*/
        COM_UINT16,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2B0_Cyclic_PN17_Sig_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2B0_Cyclic_PN17_Sig_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        2u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        1u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        5u,  /*RxPduId*/
        3u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        16u, /*ComBitSize*/
        2u, /* comBitSize & comBitPosition*/
        COM_UINT16,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A0_Sig_2_U2_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A0_Sig_2_U2_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        14u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        2u, /*ComBitPosition*/

        2u, /*ComUpdateBitPosition*/

        6u,  /*RxPduId*/
        4u, /*ComRxSignalDataInvalidValueIdRefId*/

        0x20u, /*updateBitPosition*/

        6u, /*ComBitPosition*/
        2u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A0_Sig_1_U1_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A0_Sig_1_U1_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        1u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        0u, /*ComBitPosition*/

        0u, /*ComUpdateBitPosition*/

        6u,  /*RxPduId*/
        5u, /*ComRxSignalDataInvalidValueIdRefId*/

        0x40u, /*updateBitPosition*/

        7u, /*ComBitPosition*/
        1u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_BOOLEAN,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A0_Sig_7_U31_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A0_Sig_7_U31_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        0u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        18u, /*ComBitPosition*/

        18u, /*ComUpdateBitPosition*/

        6u,  /*RxPduId*/
        6u, /*ComRxSignalDataInvalidValueIdRefId*/

        0x1u, /*updateBitPosition*/

        1u, /*ComBitPosition*/
        31u, /*ComBitSize*/
        4u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A0_Sig_6_U23_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A0_Sig_6_U23_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        1u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        13u, /*ComBitPosition*/

        13u, /*ComUpdateBitPosition*/

        6u,  /*RxPduId*/
        7u, /*ComRxSignalDataInvalidValueIdRefId*/

        0x1u, /*updateBitPosition*/

        1u, /*ComBitPosition*/
        23u, /*ComBitSize*/
        3u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A0_Sig_5_U15_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A0_Sig_5_U15_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        3u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        9u, /*ComBitPosition*/

        9u, /*ComUpdateBitPosition*/

        6u,  /*RxPduId*/
        8u, /*ComRxSignalDataInvalidValueIdRefId*/

        0x1u, /*updateBitPosition*/

        1u, /*ComBitPosition*/
        15u, /*ComBitSize*/
        2u, /* comBitSize & comBitPosition*/
        COM_UINT16,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A0_Sig_4_U6_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A0_Sig_4_U6_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        15u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        6u, /*ComBitPosition*/

        6u, /*ComUpdateBitPosition*/

        6u,  /*RxPduId*/
        9u, /*ComRxSignalDataInvalidValueIdRefId*/

        0x2u, /*updateBitPosition*/

        2u, /*ComBitPosition*/
        6u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A0_Sig_3_U4_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A0_Sig_3_U4_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        16u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        4u, /*ComBitPosition*/

        4u, /*ComUpdateBitPosition*/

        6u,  /*RxPduId*/
        10u, /*ComRxSignalDataInvalidValueIdRefId*/

        0x8u, /*updateBitPosition*/

        4u, /*ComBitPosition*/
        4u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A1_Sig_2_U2_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A1_Sig_2_U2_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        17u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        2u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        7u,  /*RxPduId*/
        11u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        2u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A1_Sig_1_U1_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A1_Sig_1_U1_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        2u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        0u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        7u,  /*RxPduId*/
        12u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        1u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_BOOLEAN,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A1_Sig_7_U32_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A1_Sig_7_U32_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        2u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        22u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        7u,  /*RxPduId*/
        13u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        4u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A1_Sig_6_U24_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A1_Sig_6_U24_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        3u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        16u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        7u,  /*RxPduId*/
        14u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        4u, /*ComBitPosition*/
        24u, /*ComBitSize*/
        4u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A1_Sig_5_U16_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A1_Sig_5_U16_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        4u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        11u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        7u,  /*RxPduId*/
        15u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        4u, /*ComBitPosition*/
        16u, /*ComBitSize*/
        3u, /* comBitSize & comBitPosition*/
        COM_UINT16,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A1_Sig_4_U8_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A1_Sig_4_U8_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        18u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        7u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        7u,  /*RxPduId*/
        16u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        4u, /*ComBitPosition*/
        8u, /*ComBitSize*/
        2u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A1_Sig_3_U4_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A1_Sig_3_U4_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        19u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        4u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        7u,  /*RxPduId*/
        17u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        4u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        20u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        24u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        18u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        7u, /*ComBitPosition*/
        8u, /*ComBitSize*/
        2u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_7_U7_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_7_U7_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        21u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        20u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        19u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        6u, /*ComBitPosition*/
        7u, /*ComBitSize*/
        2u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_6_U6_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_6_U6_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        22u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        16u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        20u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        5u, /*ComBitPosition*/
        6u, /*ComBitSize*/
        2u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_3_U3_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_3_U3_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        23u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        6u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        21u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        2u, /*ComBitPosition*/
        3u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_12_U32_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_12_U32_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        4u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        47u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        22u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        4u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_11_U24_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_11_U24_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        5u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        40u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        23u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        24u, /*ComBitSize*/
        3u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_10_U16_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_10_U16_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        5u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        34u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        24u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        16u, /*ComBitSize*/
        2u, /* comBitSize & comBitPosition*/
        COM_UINT16,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_5_U5_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_5_U5_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        24u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        13u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        25u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        4u, /*ComBitPosition*/
        5u, /*ComBitSize*/
        2u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_4_U4_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_4_U4_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        25u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        9u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        26u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        3u, /*ComBitPosition*/
        4u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_2_U2_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_2_U2_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        26u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        3u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        27u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        1u, /*ComBitPosition*/
        2u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_1_U1_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_1_U1_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        3u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        0u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        28u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        1u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_BOOLEAN,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A2_Sig_9_U12_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A2_Sig_9_U12_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        6u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        29u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        8u,  /*RxPduId*/
        29u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        6u, /*ComBitPosition*/
        12u, /*ComBitSize*/
        3u, /* comBitSize & comBitPosition*/
        COM_UINT16,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_11_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_11_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        6u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        62u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        30u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        1u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_10_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_10_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        7u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        55u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        31u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        2u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_9_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_9_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        8u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        48u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        32u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        3u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_8_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_8_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        9u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        41u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        33u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        4u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_7_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_7_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        10u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        34u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        34u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        5u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_6_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_6_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        11u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        27u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        35u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        6u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_5_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_5_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        12u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        20u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        36u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        7u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_4_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_4_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        13u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        13u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        37u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        4u, /* comBitSize & comBitPosition*/
        COM_UINT32,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_3_U16_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_3_U16_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        7u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        7u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        38u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        16u, /*ComBitSize*/
        2u, /* comBitSize & comBitPosition*/
        COM_UINT16,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_2_U8_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_2_U8_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        27u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        3u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        39u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        8u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_1_U4_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_1_U4_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        28u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        0u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        40u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        4u, /*ComBitPosition*/
        4u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x2A3_Sig_RollingCounter_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x2A3_Sig_RollingCounter_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        29u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        0u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        9u,  /*RxPduId*/
        41u, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        4u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8,
        COM_BIG_ENDIAN,

    },
    {
        /* CAN1_Rx_0x18501032_J1939Rx01_Sig_1_U8_N40_CONTROLLER_0_ECU_Rx*/
        &Rte_COMCbk_CAN1_Rx_0x18501032_J1939Rx01_Sig_1_U8_N40_CONTROLLER_0_ECU_Rx, /*ComNotification*/

        86u, /*BufferId*/
        40u, /*ComSignalLength*/
        1u, /*ComSignalLength|ComSignalInitValue*/
        COM_UNUSED_UINT16, /*GwBufferId*/

        0u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/

        10u,  /*RxPduId*/
        COM_UNUSED_RXSIGNALINVALIDID, /*ComRxSignalDataInvalidValueIdRefId*/

        0u, /*updateBitPosition*/

        0u, /*ComBitPosition*/
        0u, /*ComBitSize*/
        1u, /* comBitSize & comBitPosition*/
        COM_UINT8_DYN,
        COM_OPAQUE,

    },
};
#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"
CONST(uint16, COM_CONST) Com_TxSignalDataInvalidValueIdRef[COM_TXSIGNAL_INVALID_NUMBER] =
{
    /* CAN1_Tx_0x3E0_Sig_1_U48_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx*/
    2u,
    /* CAN_TSyn_Tx_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx*/
    3u,
    /* CAN1_Tx_0x3B1_Cyclic_PN29_Sig_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx*/
    7u,
    /* CAN1_Tx_0x3B0_Cyclic_PN17_Sig_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx*/
    8u,
    /* CAN1_Tx_0x3A0_Sig_2_U2_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    16u,
    /* CAN1_Tx_0x3A0_Sig_1_U1_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    3u,
    /* CAN1_Tx_0x3A0_Sig_7_U31_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    14u,
    /* CAN1_Tx_0x3A0_Sig_6_U23_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    15u,
    /* CAN1_Tx_0x3A0_Sig_5_U15_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    9u,
    /* CAN1_Tx_0x3A0_Sig_4_U6_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    17u,
    /* CAN1_Tx_0x3A0_Sig_3_U4_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    18u,
    /* CAN1_Tx_0x3A1_Sig_2_U2_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    19u,
    /* CAN1_Tx_0x3A1_Sig_1_U1_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    4u,
    /* CAN1_Tx_0x3A1_Sig_7_U32_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    16u,
    /* CAN1_Tx_0x3A1_Sig_6_U24_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    17u,
    /* CAN1_Tx_0x3A1_Sig_5_U16_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    10u,
    /* CAN1_Tx_0x3A1_Sig_4_U8_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    20u,
    /* CAN1_Tx_0x3A1_Sig_3_U4_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    21u,
    /* CAN1_Tx_0x3A2_Sig_8_U8_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    22u,
    /* CAN1_Tx_0x3A2_Sig_7_U7_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    23u,
    /* CAN1_Tx_0x3A2_Sig_6_U6_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    24u,
    /* CAN1_Tx_0x3A2_Sig_5_U5_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    25u,
    /* CAN1_Tx_0x3A2_Sig_12_U32_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    18u,
    /* CAN1_Tx_0x3A2_Sig_11_U24_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    19u,
    /* CAN1_Tx_0x3A2_Sig_10_U16_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    11u,
    /* CAN1_Tx_0x3A2_Sig_4_U4_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    26u,
    /* CAN1_Tx_0x3A2_Sig_3_U3_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    27u,
    /* CAN1_Tx_0x3A2_Sig_2_U2_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    28u,
    /* CAN1_Tx_0x3A2_Sig_1_U1_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    5u,
    /* CAN1_Tx_0x3A2_Sig_9_U12_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    12u,
    /* CAN1_Tx_0x3A3_Sig_11_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    20u,
    /* CAN1_Tx_0x3A3_Sig_10_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    21u,
    /* CAN1_Tx_0x3A3_Sig_9_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    22u,
    /* CAN1_Tx_0x3A3_Sig_8_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    23u,
    /* CAN1_Tx_0x3A3_Sig_7_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    24u,
    /* CAN1_Tx_0x3A3_Sig_6_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    25u,
    /* CAN1_Tx_0x3A3_Sig_5_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    26u,
    /* CAN1_Tx_0x3A3_Sig_4_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    27u,
    /* CAN1_Tx_0x3A3_Sig_3_U16_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    13u,
    /* CAN1_Tx_0x3A3_Sig_2_U8_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    29u,
    /* CAN1_Tx_0x3A3_Sig_1_U4_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    30u,
    /* CAN1_Tx_0x3A3_Sig_RollingCounter_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    31u,
};
#define COM_STOP_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"
CONST(Com_DataInvalidActionType, COM_CONST) Com_TxSignalDataInvalidActionRef[COM_TXSIGNAL_INVALID_NUMBER] =
{
    /* CAN1_Tx_0x3E0_Sig_1_U48_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN_TSyn_Tx_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3B1_Cyclic_PN29_Sig_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3B0_Cyclic_PN17_Sig_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A0_Sig_2_U2_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A0_Sig_1_U1_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A0_Sig_7_U31_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A0_Sig_6_U23_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A0_Sig_5_U15_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A0_Sig_4_U6_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A0_Sig_3_U4_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A1_Sig_2_U2_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A1_Sig_1_U1_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A1_Sig_7_U32_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A1_Sig_6_U24_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A1_Sig_5_U16_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A1_Sig_4_U8_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A1_Sig_3_U4_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_8_U8_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_7_U7_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_6_U6_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_5_U5_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_12_U32_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_11_U24_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_10_U16_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_4_U4_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_3_U3_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_2_U2_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_1_U1_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A2_Sig_9_U12_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_11_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_10_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_9_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_8_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_7_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_6_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_5_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_4_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_3_U16_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_2_U8_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_1_U4_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
    /* CAN1_Tx_0x3A3_Sig_RollingCounter_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
    COM_INVALID_ACTION_NOTIFY,
};
#define COM_STOP_SEC_PBCONFIG_DATA_8
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"
CONST(Com_ErrorAndNotificationType, COM_CONST) Com_TxSignalErrorAndNotification[COM_TXSIG_ERROR_AND_NOTIFY_NUMBER] =
{
    /* CAN1_Tx_0x3E0_Sig_1_U48_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3E0_Sig_1_U48_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx,
    /* CAN_TSyn_Tx_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN_TSyn_Tx_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3B1_Cyclic_PN29_Sig_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3B1_Cyclic_PN29_Sig_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3B0_Cyclic_PN17_Sig_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3B0_Cyclic_PN17_Sig_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A0_Sig_2_U2_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_2_U2_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A0_Sig_1_U1_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_1_U1_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A0_Sig_7_U31_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_7_U31_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A0_Sig_6_U23_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_6_U23_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A0_Sig_5_U15_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_5_U15_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A0_Sig_4_U6_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_4_U6_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A0_Sig_3_U4_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_3_U4_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A1_Sig_2_U2_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_2_U2_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A1_Sig_1_U1_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_1_U1_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A1_Sig_7_U32_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_7_U32_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A1_Sig_6_U24_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_6_U24_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A1_Sig_5_U16_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_5_U16_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A1_Sig_4_U8_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_4_U8_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A1_Sig_3_U4_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_3_U4_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_8_U8_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_8_U8_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_7_U7_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_7_U7_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_6_U6_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_6_U6_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_5_U5_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_5_U5_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_12_U32_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_12_U32_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_11_U24_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_11_U24_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_10_U16_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_10_U16_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_4_U4_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_4_U4_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_3_U3_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_3_U3_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_2_U2_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_2_U2_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_1_U1_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_1_U1_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A2_Sig_9_U12_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_9_U12_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_11_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_11_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_10_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_10_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_9_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_9_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_8_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_8_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_7_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_7_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_6_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_6_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_5_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_5_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_4_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_4_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_3_U16_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_3_U16_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_2_U8_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_2_U8_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_1_U4_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_1_U4_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x3A3_Sig_RollingCounter_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_RollingCounter_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    /* CAN1_Tx_0x18401032_J1939tx01_Sig_1_U8_N40_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_CAN1_Tx_0x18401032_J1939tx01_Sig_1_U8_N40_CONTROLLER_0_ECU_Tx,
};
#define COM_STOP_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
static CONST(Com_TxSignalType, COM_CONST_PBCFG) Com_TxSignal[COM_TXSIGNAL_NUMBER]=
{
    {
        /* CAN1_Tx_0x3E0_Sig_1_U48_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx*/
        2u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        5u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        0u, /*TxPduId*/

        0u,  /*ComTxSignalDataInvalidValueIdRefId*/

        0u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        48u, /*ComBitSize*/
        6u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT64,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN_TSyn_Tx_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx*/
        3u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        7u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        1u, /*TxPduId*/

        1u,  /*ComTxSignalDataInvalidValueIdRefId*/

        1u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        64u, /*ComBitSize*/
        8u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT64,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3B1_Cyclic_PN29_Sig_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx*/
        8u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        1u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        3u, /*TxPduId*/

        2u,  /*ComTxSignalDataInvalidValueIdRefId*/

        2u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        16u, /*ComBitSize*/
        2u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT16,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3B0_Cyclic_PN17_Sig_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx*/
        9u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        1u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        4u, /*TxPduId*/

        3u,  /*ComTxSignalDataInvalidValueIdRefId*/

        3u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        16u, /*ComBitSize*/
        2u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT16,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A0_Sig_2_U2_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
        30u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        2u, /*ComBitPosition*/

        2u, /*ComUpdateBitPosition*/
        5u, /*TxPduId*/

        4u,  /*ComTxSignalDataInvalidValueIdRefId*/

        4u, /*ComTxSignalErrorAndNotificationId*/

        6u, /*ComBitPosition*/
        2u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0x20u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A0_Sig_1_U1_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
        4u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        0u, /*ComBitPosition*/

        0u, /*ComUpdateBitPosition*/
        5u, /*TxPduId*/

        5u,  /*ComTxSignalDataInvalidValueIdRefId*/

        5u, /*ComTxSignalErrorAndNotificationId*/

        7u, /*ComBitPosition*/
        1u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0x40u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_BOOLEAN,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A0_Sig_7_U31_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
        14u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        18u, /*ComBitPosition*/

        18u, /*ComUpdateBitPosition*/
        5u, /*TxPduId*/

        6u,  /*ComTxSignalDataInvalidValueIdRefId*/

        6u, /*ComTxSignalErrorAndNotificationId*/

        1u, /*ComBitPosition*/
        31u, /*ComBitSize*/
        4u,  /*ComBitSize & ComBitPosition*/

        0x1u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A0_Sig_6_U23_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
        15u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        13u, /*ComBitPosition*/

        13u, /*ComUpdateBitPosition*/
        5u, /*TxPduId*/

        7u,  /*ComTxSignalDataInvalidValueIdRefId*/

        7u, /*ComTxSignalErrorAndNotificationId*/

        1u, /*ComBitPosition*/
        23u, /*ComBitSize*/
        3u,  /*ComBitSize & ComBitPosition*/

        0x1u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A0_Sig_5_U15_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
        10u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        9u, /*ComBitPosition*/

        9u, /*ComUpdateBitPosition*/
        5u, /*TxPduId*/

        8u,  /*ComTxSignalDataInvalidValueIdRefId*/

        8u, /*ComTxSignalErrorAndNotificationId*/

        1u, /*ComBitPosition*/
        15u, /*ComBitSize*/
        2u,  /*ComBitSize & ComBitPosition*/

        0x1u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT16,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A0_Sig_4_U6_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
        31u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        6u, /*ComBitPosition*/

        6u, /*ComUpdateBitPosition*/
        5u, /*TxPduId*/

        9u,  /*ComTxSignalDataInvalidValueIdRefId*/

        9u, /*ComTxSignalErrorAndNotificationId*/

        2u, /*ComBitPosition*/
        6u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0x2u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A0_Sig_3_U4_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx*/
        32u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        4u, /*ComBitPosition*/

        4u, /*ComUpdateBitPosition*/
        5u, /*TxPduId*/

        10u,  /*ComTxSignalDataInvalidValueIdRefId*/

        10u, /*ComTxSignalErrorAndNotificationId*/

        4u, /*ComBitPosition*/
        4u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0x8u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A1_Sig_2_U2_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
        33u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        2u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        6u, /*TxPduId*/

        11u,  /*ComTxSignalDataInvalidValueIdRefId*/

        11u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        2u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_TRIGGERED,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A1_Sig_1_U1_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
        5u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        0u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        6u, /*TxPduId*/

        12u,  /*ComTxSignalDataInvalidValueIdRefId*/

        12u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        1u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_BOOLEAN,
        COM_TRIGGERED,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A1_Sig_7_U32_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
        16u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        22u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        6u, /*TxPduId*/

        13u,  /*ComTxSignalDataInvalidValueIdRefId*/

        13u, /*ComTxSignalErrorAndNotificationId*/

        4u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_TRIGGERED,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A1_Sig_6_U24_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
        17u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        16u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        6u, /*TxPduId*/

        14u,  /*ComTxSignalDataInvalidValueIdRefId*/

        14u, /*ComTxSignalErrorAndNotificationId*/

        4u, /*ComBitPosition*/
        24u, /*ComBitSize*/
        4u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_TRIGGERED,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A1_Sig_5_U16_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
        11u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        11u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        6u, /*TxPduId*/

        15u,  /*ComTxSignalDataInvalidValueIdRefId*/

        15u, /*ComTxSignalErrorAndNotificationId*/

        4u, /*ComBitPosition*/
        16u, /*ComBitSize*/
        3u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT16,
        COM_TRIGGERED,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A1_Sig_4_U8_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
        34u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        7u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        6u, /*TxPduId*/

        16u,  /*ComTxSignalDataInvalidValueIdRefId*/

        16u, /*ComTxSignalErrorAndNotificationId*/

        4u, /*ComBitPosition*/
        8u, /*ComBitSize*/
        2u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_TRIGGERED,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A1_Sig_3_U4_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx*/
        35u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        4u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        6u, /*TxPduId*/

        17u,  /*ComTxSignalDataInvalidValueIdRefId*/

        17u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        4u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_TRIGGERED,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_8_U8_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        36u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        25u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        18u,  /*ComTxSignalDataInvalidValueIdRefId*/

        18u, /*ComTxSignalErrorAndNotificationId*/

        7u, /*ComBitPosition*/
        8u, /*ComBitSize*/
        2u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_7_U7_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        37u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        21u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        19u,  /*ComTxSignalDataInvalidValueIdRefId*/

        19u, /*ComTxSignalErrorAndNotificationId*/

        6u, /*ComBitPosition*/
        7u, /*ComBitSize*/
        2u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_6_U6_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        38u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        17u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        20u,  /*ComTxSignalDataInvalidValueIdRefId*/

        20u, /*ComTxSignalErrorAndNotificationId*/

        5u, /*ComBitPosition*/
        6u, /*ComBitSize*/
        2u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_5_U5_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        39u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        13u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        21u,  /*ComTxSignalDataInvalidValueIdRefId*/

        21u, /*ComTxSignalErrorAndNotificationId*/

        4u, /*ComBitPosition*/
        5u, /*ComBitSize*/
        2u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_12_U32_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        18u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        47u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        22u,  /*ComTxSignalDataInvalidValueIdRefId*/

        22u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        4u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_11_U24_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        19u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        40u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        23u,  /*ComTxSignalDataInvalidValueIdRefId*/

        23u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        24u, /*ComBitSize*/
        3u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_10_U16_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        12u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        34u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        24u,  /*ComTxSignalDataInvalidValueIdRefId*/

        24u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        16u, /*ComBitSize*/
        2u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT16,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_4_U4_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        40u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        9u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        25u,  /*ComTxSignalDataInvalidValueIdRefId*/

        25u, /*ComTxSignalErrorAndNotificationId*/

        3u, /*ComBitPosition*/
        4u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_3_U3_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        41u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        6u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        26u,  /*ComTxSignalDataInvalidValueIdRefId*/

        26u, /*ComTxSignalErrorAndNotificationId*/

        2u, /*ComBitPosition*/
        3u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_2_U2_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        42u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        3u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        27u,  /*ComTxSignalDataInvalidValueIdRefId*/

        27u, /*ComTxSignalErrorAndNotificationId*/

        1u, /*ComBitPosition*/
        2u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_1_U1_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        6u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        0u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        28u,  /*ComTxSignalDataInvalidValueIdRefId*/

        28u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        1u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_BOOLEAN,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A2_Sig_9_U12_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx*/
        13u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        29u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        7u, /*TxPduId*/

        29u,  /*ComTxSignalDataInvalidValueIdRefId*/

        29u, /*ComTxSignalErrorAndNotificationId*/

        6u, /*ComBitPosition*/
        12u, /*ComBitSize*/
        3u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT16,
        COM_TRIGGERED_ON_CHANGE,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_11_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        20u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        62u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        30u,  /*ComTxSignalDataInvalidValueIdRefId*/

        30u, /*ComTxSignalErrorAndNotificationId*/

        1u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_10_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        21u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        55u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        31u,  /*ComTxSignalDataInvalidValueIdRefId*/

        31u, /*ComTxSignalErrorAndNotificationId*/

        2u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_9_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        22u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        48u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        32u,  /*ComTxSignalDataInvalidValueIdRefId*/

        32u, /*ComTxSignalErrorAndNotificationId*/

        3u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_8_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        23u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        41u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        33u,  /*ComTxSignalDataInvalidValueIdRefId*/

        33u, /*ComTxSignalErrorAndNotificationId*/

        4u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_7_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        24u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        34u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        34u,  /*ComTxSignalDataInvalidValueIdRefId*/

        34u, /*ComTxSignalErrorAndNotificationId*/

        5u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_6_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        25u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        27u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        35u,  /*ComTxSignalDataInvalidValueIdRefId*/

        35u, /*ComTxSignalErrorAndNotificationId*/

        6u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_5_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        26u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        20u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        36u,  /*ComTxSignalDataInvalidValueIdRefId*/

        36u, /*ComTxSignalErrorAndNotificationId*/

        7u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        5u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_4_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        27u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        13u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        37u,  /*ComTxSignalDataInvalidValueIdRefId*/

        37u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        32u, /*ComBitSize*/
        4u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT32,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_3_U16_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        14u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        7u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        38u,  /*ComTxSignalDataInvalidValueIdRefId*/

        38u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        16u, /*ComBitSize*/
        2u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT16,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_2_U8_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        43u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        3u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        39u,  /*ComTxSignalDataInvalidValueIdRefId*/

        39u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        8u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_1_U4_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        44u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        0u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        40u,  /*ComTxSignalDataInvalidValueIdRefId*/

        40u, /*ComTxSignalErrorAndNotificationId*/

        4u, /*ComBitPosition*/
        4u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x3A3_Sig_RollingCounter_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx*/
        45u, /*BufferId*/
        0u, /*ComSignalLength*/
        0u, /*ComSignalLength|ComSignalInitValue*/

        0u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        8u, /*TxPduId*/

        41u,  /*ComTxSignalDataInvalidValueIdRefId*/

        41u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        4u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_BIG_ENDIAN,
        COM_UINT8,
        COM_PENDING,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
    {
        /* CAN1_Tx_0x18401032_J1939tx01_Sig_1_U8_N40_CONTROLLER_0_ECU_Tx*/
        46u, /*BufferId*/
        40u, /*ComSignalLength*/
        1u, /*ComSignalLength|ComSignalInitValue*/

        0u, /*ComBitPosition*/

        COM_UNUSED_SIGNALPOSITION, /*ComUpdateBitPosition*/
        9u, /*TxPduId*/

        COM_UNUSED_TXSIGNALINVALIDID,  /*ComTxSignalDataInvalidValueIdRefId*/

        42u, /*ComTxSignalErrorAndNotificationId*/

        0u, /*ComBitPosition*/
        0u, /*ComBitSize*/
        1u,  /*ComBitSize & ComBitPosition*/

        0u,  /*ComUpdateBitPosition*/

        FALSE,
        COM_OPAQUE,
        COM_UINT8_DYN,
        COM_TRIGGERED,

        COM_TX_SIGNAL_NOTIFICATION_EN,  /*Notification*/

    },
};
#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
static CONST(Com_RxSignalGroupType, COM_CONST) Com_RxSignalGroup[COM_RXSIGNALGROUP_NUMBER]=
{
    {
        /* Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/

        &Rte_COMCbk_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,

        0u,
        10u,

        3u,

    },
};
#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"
CONST(Com_ErrorAndNotificationType, COM_CONST) Com_TxSignalGroupErrorAndNotification[COM_TXSIGGRP_ERROR_AND_NOTIFY_NUMBER] =
{
    /* Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/

    &Rte_COMCbkTAck_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,
};
#define COM_STOP_SEC_PBCONFIG_DATA_32
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
static CONST(Com_TxSignalGroupType, COM_CONST) Com_TxSignalGroup[COM_TXSIGNALGROUP_NUMBER]=
{
    {
    /* Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/

        0u,
        10u,

        2u,

        0u,

        COM_TX_SIGNAL_NOTIFICATION_EN,

        FALSE,
        COM_PENDING,
     },
};
#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
static CONST(Com_RxGroupSignalType, COM_CONST) Com_RxGroupSignal[COM_RXGROUPSIGNAL_NUMBER]=
{
    {
        /* CAN1_Rx_0x2C0_Sig_8_U8_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx  Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/
        0u,
        0u,0u,
        COM_UNUSED_UINT16,

        19u,
        Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,

        0u,
        8u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

    },
    {
        /* CAN1_Rx_0x2C0_Sig_7_U5_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx  Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/
        1u,
        0u,0u,
        COM_UNUSED_UINT16,

        15u,
        Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,

        2u,
        5u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

    },
    {
        /* CAN1_Rx_0x2C0_Sig_6_U2_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx  Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/
        2u,
        0u,0u,
        COM_UNUSED_UINT16,

        17u,
        Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,

        3u,
        2u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

    },
    {
        /* CAN1_Rx_0x2C0_Sig_5_U16_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx  Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/
        0u,
        0u,0u,
        COM_UNUSED_UINT16,

        13u,
        Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,

        3u,
        16u,
        3u,
        COM_BIG_ENDIAN,
        COM_UINT16,

    },
    {
        /* CAN1_Rx_0x2C0_Sig_4_U8_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx  Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/
        3u,
        0u,0u,
        COM_UNUSED_UINT16,

        9u,
        Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,

        5u,
        8u,
        2u,
        COM_BIG_ENDIAN,
        COM_UINT8,

    },
    {
        /* CAN1_Rx_0x2C0_Sig_2_U3_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx  Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/
        4u,
        0u,0u,
        COM_UNUSED_UINT16,

        6u,
        Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,

        1u,
        3u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

    },
    {
        /* CAN1_Rx_0x2C0_Sig_3_U4_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx  Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/
        5u,
        0u,0u,
        COM_UNUSED_UINT16,

        4u,
        Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,

        4u,
        4u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

    },
    {
        /* CAN1_Rx_0x2C0_Sig_1_U1_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx  Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/
        0u,
        0u,0u,
        COM_UNUSED_UINT16,

        2u,
        Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,

        0u,
        1u,
        1u,
        COM_BIG_ENDIAN,
        COM_BOOLEAN,

    },
    {
        /* CAN1_Rx_0x2C0_Counter_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx  Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/
        6u,
        0u,0u,
        COM_UNUSED_UINT16,

        1u,
        Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,

        0u,
        4u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

    },
    {
        /* CAN1_Rx_0x2C0_CRC_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx  Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx*/
        7u,
        0u,0u,
        COM_UNUSED_UINT16,

        0u,
        Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,

        0u,
        8u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

    },
};
#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
static CONST(Com_TxGroupSignalType, COM_CONST) Com_TxGroupSignal[COM_TXGROUPSIGNAL_NUMBER]=
{
    {
        /* CAN1_Tx_0x3C0_Sig_8_U8_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx  Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
        126u,
        0u,
        0u,

        0u,
        32u,

        19u,

        Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,

        0u,
        8u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

        COM_GROUPSIGNAL_TMC_NONE
    },
    {
        /* CAN1_Tx_0x3C0_Sig_7_U5_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx  Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
        127u,
        0u,
        0u,

        0u,
        33u,

        15u,

        Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,

        2u,
        5u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

        COM_GROUPSIGNAL_TMC_NONE
    },
    {
        /* CAN1_Tx_0x3C0_Sig_6_U2_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx  Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
        128u,
        0u,
        0u,

        0u,
        34u,

        17u,

        Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,

        3u,
        2u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

        COM_GROUPSIGNAL_TMC_NONE
    },
    {
        /* CAN1_Tx_0x3C0_Sig_5_U16_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx  Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
        15u,
        0u,
        0u,

        0u,
        14u,

        13u,

        Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,

        3u,
        16u,
        3u,
        COM_BIG_ENDIAN,
        COM_UINT16,

        COM_GROUPSIGNAL_TMC_NONE
    },
    {
        /* CAN1_Tx_0x3C0_Sig_4_U8_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx  Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
        129u,
        0u,
        0u,

        0u,
        35u,

        9u,

        Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,

        5u,
        8u,
        2u,
        COM_BIG_ENDIAN,
        COM_UINT8,

        COM_GROUPSIGNAL_TMC_NONE
    },
    {
        /* CAN1_Tx_0x3C0_Sig_2_U3_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx  Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
        130u,
        0u,
        0u,

        0u,
        36u,

        6u,

        Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,

        1u,
        3u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

        COM_GROUPSIGNAL_TMC_NONE
    },
    {
        /* CAN1_Tx_0x3C0_Sig_3_U4_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx  Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
        131u,
        0u,
        0u,

        0u,
        37u,

        4u,

        Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,

        4u,
        4u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

        COM_GROUPSIGNAL_TMC_NONE
    },
    {
        /* CAN1_Tx_0x3C0_Sig_1_U1_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx  Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
        7u,
        0u,
        0u,

        0u,
        6u,

        2u,

        Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,

        0u,
        1u,
        1u,
        COM_BIG_ENDIAN,
        COM_BOOLEAN,

        COM_GROUPSIGNAL_TMC_NONE
    },
    {
        /* CAN1_Tx_0x3C0_Counter_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx  Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
        132u,
        0u,
        0u,

        0u,
        38u,

        1u,

        Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,

        0u,
        4u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

        COM_GROUPSIGNAL_TMC_NONE
    },
    {
        /* CAN1_Tx_0x3C0_CRC_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx  Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx*/
        133u,
        0u,
        0u,

        0u,
        39u,

        0u,

        Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,

        0u,
        8u,
        1u,
        COM_BIG_ENDIAN,
        COM_UINT8,

        COM_GROUPSIGNAL_TMC_NONE
    },
};
#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"
static const uint16 Com_MainFunctionRxRange[COM_NUMBER_OF_MAIN_FUNCTION_RX] =
{

    11u,
};

static const uint16 Com_MainFunctionTxRange[COM_NUMBER_OF_MAIN_FUNCTION_TX] =
{

    10u,
};
#define COM_STOP_SEC_PBCONFIG_DATA_16
#include "Com_MemMap.h"

#define COM_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"
CONST(Com_ConfigType, COM_CONST_PBCFG) Com_PBConfigData =
{
    &Com_RxIPdu[0],
    &Com_TxIPdu[0],
    &Com_RxSignal[0],
    &Com_TxSignal[0],
    &Com_RxSignalGroup[0],
    &Com_TxSignalGroup[0],
    &Com_RxGroupSignal[0],
    &Com_TxGroupSignal[0],
    NULL_PTR,
    NULL_PTR,
    NULL_PTR,
    &Com_MainFunctionRxRange[0],
    &Com_MainFunctionTxRange[0],

    COM_TXSIGNAL_NUMBER,
    COM_RXSIGNAL_NUMBER,
    COM_TXIPDU_NUMBER,
    COM_RXIPDU_NUMBER,
    COM_TXGROUPSIGNAL_NUMBER,
    COM_RXGROUPSIGNAL_NUMBER,
    COM_TXSIGNALGROUP_NUMBER,
    COM_RXSIGNALGROUP_NUMBER,
    COM_IPDUGROUP_NUMBER,
    COM_NUMBER_OF_MAIN_FUNCTION_ROUTE_SIGNALS,
    COM_NUMBER_OF_MAIN_FUNCTION_RX,
    COM_NUMBER_OF_MAIN_FUNCTION_TX
};
#define COM_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "Com_MemMap.h"

/*******************************************************************************
**                    Global Configuration Function Definitions               **
*******************************************************************************/
void  Com_MainFunctionRx_ComMainFunctionRx(void)
{
    Com_MainFunctionRx(0u);
}

void Com_MainFunctionTx_ComMainFunctionTx(void)
{
    Com_MainFunctionTx(0u);
}

/* PRQA S 1531,1532,1533,1502 -- */
/*******************************************************************************
**                      End of file                                           **
*******************************************************************************/

