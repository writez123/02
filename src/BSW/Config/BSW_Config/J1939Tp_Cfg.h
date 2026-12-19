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
 *  @file               : J1939Tp_Cfg.h
 *  @author             : iSoft
 *  @date               : 2026-06-10 17:21:20
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/
#ifndef J1939TP_CFG_H
#define J1939TP_CFG_H

#include "Std_Types.h"

/*-----------------[generate version information]---------------------------- */
#if defined(J1939TP_CFG_MAJOR_VERSION)
#error J1939TP_CFG_MAJOR_VERSION already defined
#else
/** \brief AUTOSAR j1939tp configuration major version */
#define J1939TP_CFG_MAJOR_VERSION                  2u
#endif /* defined(J1939TP_CFG_MAJOR_VERSION) */

#if defined(J1939TP_CFG_MINOR_VERSION)
#error J1939TP_CFG_MINOR_VERSION already defined
#else
/** \brief AUTOSAR j1939tp configuration minor version */
#define J1939TP_CFG_MINOR_VERSION                  1u
#endif /* defined(J1939TP_SW_MINOR_VERSION) */

#if defined(J1939TP_CFG_PATCH_VERSION)
#error J1939TP_CFG_PATCH_VERSION already defined
#else
/** \brief AUTOSAR j1939tp configuration patch version */
#define J1939TP_CFG_PATCH_VERSION                  0u
#endif /* defined(J1939TP_CFG_PATCH_VERSION) */

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/

/*Enable transmit and receive cancellation.
 *The APIs J1939Tp_CancelTransmit() and J1939Tp_CancelReceive() will only be
 *available when this parameter is enabled.*/
#define J1939TP_CANCELLATION_SUPPORT   STD_OFF

/*Switches the DET detection and notification ON or OFF*/
#define J1939TP_DEV_ERROR_DETECT       STD_ON

/*The function J1939Tp_GetVersionInfo is configurable (On/Off) by this
 * configuration parameter*/
#define J1939TP_VERSION_INFO_API       STD_OFF

/*global switch for RX channel use dynamic calculation of "number of packets
 * that can be sent" value in TP.CM_CTS, based on the size of buffers in upper
 * layers reported via StartOfReception and PduR_J1939TpCopyRxData. If all
 * RX channels not use dynamic calculation, the switch is off*/
#define J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT   STD_OFF

/*global switch for TX channel use dynamic calculation of "maximum number of
 * packets that can be sent" value in TP.CM_RTS, based on the available amount
 * of data in upper layers reported via PduR_J1939TpCopyTxData. If all
 * TX channels not use dynamic calculation, the switch is off*/
#define J1939TP_TX_CHANNEL_DYNAMIC_BS_SUPPORT   STD_OFF

/*global switch for RX channel Enable support for triggering repetition of
 * failed transmission using TP.CM_CTS with a packet number that has already
 * been sent. If all RX channel not support retry, the switch is off*/
#define J1939TP_RX_CHANNEL_RETRY_SUPPORT        STD_ON

/*global switch for TX channel Enable support for triggering repetition of
 * failed transmission using TP.CM_CTS with a packet number that has already
 * been sent. If all TX channel not support retry, the switch is off*/
#define J1939TP_TX_CHANNEL_RETRY_SUPPORT        STD_ON

/*Timeout of the TX confirmation in cycle counter of main function.*/
#define J1939TP_TX_CONF_TIMEOUT  (uint16)70U

/*Timeout of the T1 in cycle counter of main function, 750ms.*/
#define J1939TP_TIMEOUT_T1       (uint16)75U

/*Timeout of the T2 in cycle counter of main function, 1250ms.*/
#define J1939TP_TIMEOUT_T2       (uint16)125U

/*Timeout of the T3 in cycle counter of main function, 1250ms.*/
#define J1939TP_TIMEOUT_T3       (uint16)125U

/*Timeout of the T4 in cycle counter of main function, 1050ms.*/
#define J1939TP_TIMEOUT_T4       (uint16)105U

/*Timeout of the TR in cycle counter of main function, 200ms.*/
#define J1939TP_TIMEOUT_TR       (uint16)20U

/*Timeout of the TH in cycle counter of main function, 500ms.*/
#define J1939TP_TIMEOUT_TH       (uint16)50U

/*time for 50ms, in cycle counter of main function*/
#define J1939TP_TIMEOUT_50MS     (uint16)5U

/*maximum number of RX channel in J1939TP*/
#define J1939TP_RX_CHANNEL_NUMBER_MAX         1u

/*maximum number of TX channel in J1939TP*/
#define J1939TP_TX_CHANNEL_NUMBER_MAX         2u

/*maximum number of RX CANIF PDU, including RX-CM-PDU, RX-FC-PDU, RX-DT-PDU,
 * RX-DIRECT-PDU*/
#define J1939TP_RX_NPDU_NUMBER_MAX            3u

/*maximum number of RX N-SDU*/
#define J1939TP_RX_SDU_NUMBER_MAX             1u

/*maximum number of TX CANIF PDU, including TX-CM-PDU, TX-FC-PDU, TX-DT-PDU,
 * TX-DIRECT-PDU*/
#define J1939TP_TX_NPDU_NUMBER_MAX            6u

/*maximum number of TX N-SDU*/
#define J1939TP_TX_SDU_NUMBER_MAX             2u

/*maximum number of concurrent RX connection*/
#if !defined(J1939TP_RX_CONNECTION_NUMBER_MAX)
#define J1939TP_RX_CONNECTION_NUMBER_MAX      8u
#endif/* !defined J1939TP_RX_CONNECTION_NUMBER_MAX */

/*maximum number of concurrent TX connection*/
#if !defined(J1939TP_TX_CONNECTION_NUMBER_MAX)
#define J1939TP_TX_CONNECTION_NUMBER_MAX      8u
#endif/* !defined J1939TP_TX_CONNECTION_NUMBER_MAX */

/*********generated symbols for PDU Ids*************/

#define J1939TP_RXCM_NPDU_0     0 /* J1939TpRxCmNPdu,J1939_CANIF_CAN1_Rx_18EC3210_VCU2ECU_CM_CTS_RTS */
#define J1939TP_RXDT_NPDU_0     1 /* J1939TpRxDtNPdu,J1939_CANIF_CAN1_Rx_18EB3210_VCU2ECU_DT */
#define J1939TP_RXDIRECT_NPDU_0 2 /* J1939TpRxDirectNPdu,J1939_CANIF_CAN1_Rx_18501032_SF */

#define J1939TP_TXCM_NPDU_0     0 /* J1939TpTxCmNPdu,J1939_CANIF_CAN1_Tx_0x18ECFF32_BAM_CM */
#define J1939TP_TXDT_NPDU_0     1 /* J1939TpTxDtNPdu,J1939_CANIF_CAN1_Tx_0x18EBFF32_BAM_DT */
#define J1939TP_TXDIRECT_NPDU_0     2 /* J1939TpTxDirectNPdu,J1939_CANIF_CAN1_Tx_0x18FECA32_DM1 */
#define J1939TP_TXCM_NPDU_1     3 /* J1939TpTxCmNPdu,J1939_CANIF_CAN1_Tx_18EC1032_ECU2VCU_CM_RTS_CTS */
#define J1939TP_TXDT_NPDU_1     4 /* J1939TpTxDtNPdu,J1939_CANIF_CAN1_Tx_18EB1032_ECU2VCU_DT */
#define J1939TP_TXDIRECT_NPDU_1     5 /* J1939TpTxDirectNPdu,J1939_CANIF_CAN1_Tx_18401032_SF */

#define J1939TP_RXPG_SPDU_0     0 /* J1939TpRxNSdu_0,J1939_TP_CAN1_Rx_18501032_LF */

#define J1939TP_TXPG_SPDU_0     0 /* J1939TpTxNSdu_0,J1939TP_CAN1_Tx_0x18FECA32_DM1 */
#define J1939TP_TXPG_SPDU_1     1 /* J1939TpTxNSdu_0,J1939_TP_CAN1_Tx_18401032_LF */

#define J1939TP_RXFC_NPDU_0     0 /* J1939TpRxFcNPdu,J1939_CANIF_CAN1_Rx_18EC3210_VCU2ECU_CM_CTS_RTS */

#define J1939TP_TXFC_NPDU_0     3 /* J1939TpTxFcNPdu,J1939_CANIF_CAN1_Tx_18EC1032_ECU2VCU_CM_RTS_CTS */

#endif /* J1939TP_CFG_H */

