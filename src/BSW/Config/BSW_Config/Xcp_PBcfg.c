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
 *  @file               : Xcp_PBcfg.c
 *  @author             : iSoft
 *  @date               : 2026-04-29 14:12:56
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#include "Xcp.h"
#include "CanIf_PBcfg.h"

/*
 *  Tx & Rx Pdu Config
 */
#define XCP_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "Xcp_MemMap.h"
static const Xcp_TxPduType Xcp_TxPdu[XCP_TX_PDU_NUMBER_MAX] =
{
    {
        XCP_XCP_TX_CAN1_Tx_0x60F_XCP_Slave_0x60F,    /* XcpLocalTxPduId */
        CANIF_TXPDU_XCP_TX_CAN1_Tx_0x60F_XCP_Slave_0x60F                /* LowLayerTxPduId */
    }
};
#define XCP_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONST_PBCFG_16
#include "Xcp_MemMap.h"
static const Xcp_RxPduType Xcp_RxPdu[XCP_RX_PDU_NUMBER_MAX] =
{
    {
        XCP_XCP_RX_CAN1_Rx_0x601_XCP_Master_0x601    /* XcpLocalRxPduId */
    }
};
#define XCP_STOP_SEC_CONST_PBCFG_16
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "Xcp_MemMap.h"
static const Xcp_PduType Xcp_Pdu =
{
    &Xcp_RxPdu[0],
    &Xcp_TxPdu[0]
};
#define XCP_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "Xcp_MemMap.h"
const Xcp_PduType Xcp_Daq_Pdu[XCP_MAX_DAQ] =
{
    {
        NULL_PTR,
        &Xcp_TxPdu[0]
    },
};
#define XCP_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "Xcp_MemMap.h"
const Xcp_ConfigType Xcp_PBConfig =
{
    XCP_RX_PDU_NUMBER_MAX,
    XCP_TX_PDU_NUMBER_MAX,
    &Xcp_Pdu
};
/* PRQA S 6610 EOF */ /* VL_MTR_Xcp_STCDN */
#define XCP_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "Xcp_MemMap.h"
