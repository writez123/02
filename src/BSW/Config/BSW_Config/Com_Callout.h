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
 *  @file               : Com_Callout.h
 *  @author             : iSoft
 *  @date               : 2026-10-26 17:51:57
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#ifndef  COM_CALLOUT_H
#define  COM_CALLOUT_H
/* PRQA S 1753 EOF */ /* VL_Com_1753 */

#include "ComStack_Types.h"

boolean Rte_E2E_Tx_0x3C0_P01_IpduCallOut(PduIdType PduId, PduInfoType* PduInfoPtr);

boolean Rte_E2E_Rx_0x2C0_P01_IpduCallOut(PduIdType PduId, const PduInfoType* PduInfoPtr);

boolean IPDU_COM_CAN1_Rx_0x2A1_Callout(PduIdType PduId, const PduInfoType* PduInfoPtr);

boolean IPDU_COM_CAN1_Rx_0x2A2_Mixed_Callout(PduIdType PduId, const PduInfoType* PduInfoPtr);

#endif
/*******************************************************************************
**                      End of file                                           **
*******************************************************************************/
