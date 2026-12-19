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
 *  @file               : PduR_PBcfg.h
 *  @author             : iSoft
 *  @date               : 2026-05-14 12:12:46
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#ifndef  PDUR_PBCFG_H
#define  PDUR_PBCFG_H

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/
#define PDUR_CFG_H_AR_RELEASE_MAJOR_VERSION    4u
#define PDUR_CFG_H_AR_RELEASE_MINOR_VERSION    5u
#define PDUR_CFG_H_AR_RELEASE_REVISION_VERSION 0u
#define PDUR_CFG_H_SW_MAJOR_VERSION            2u
#define PDUR_CFG_H_SW_MINOR_VERSION            3u
#define PDUR_CFG_H_SW_PATCH_VERSION            1u

/*******************************************************************************
**                      Macros                                                **
*******************************************************************************/
#define PDUR_SRC_PDU_SUM           27u

#define PDUR_SRCPDU_CanNmEiraRx          0u
#define PDUR_SRCPDU_CANTP_PHY_RX_CAN_0x708          1u
#define PDUR_SRCPDU_DCM_TX_CAN_0x709          2u
#define PDUR_SRCPDU_CANTP_FUN_RX_CAN_0x7DF          3u
#define PDUR_SRCPDU_CANIF_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx          4u
#define PDUR_SRCPDU_CANIF_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx          5u
#define PDUR_SRCPDU_CANIF_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          6u
#define PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx          7u
#define PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx          8u
#define PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx          9u
#define PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx          10u
#define PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx          11u
#define PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx          12u
#define PDUR_SRCPDU_COM_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx          13u
#define PDUR_SRCPDU_COM_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx          14u
#define PDUR_SRCPDU_COM_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          15u
#define PDUR_SRCPDU_COM_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx          16u
#define PDUR_SRCPDU_COM_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx          17u
#define PDUR_SRCPDU_COM_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx          18u
#define PDUR_SRCPDU_COM_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx          19u
#define PDUR_SRCPDU_COM_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx          20u
#define PDUR_SRCPDU_COM_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx          21u
#define PDUR_SRCPDU_SecOC_CAN1_Rx_0x2E0_Rx_Authentic          22u
#define PDUR_SRCPDU_SecOC_CAN1_Tx_0x3E0_Tx_Secured          23u
#define PDUR_SRCPDU_J1939DCM_CAN1_Tx_0x18FECA32_DM1          24u
#define PDUR_SRCPDU_J1939_COM_CAN1_Tx_18401032_LF          25u
#define PDUR_SRCPDU_J1939_TP_CAN1_Rx_18501032_LF          26u

#define PDUR_DEST_PDU_SUM              27u

#define PDUR_DESTPDU_ComCanNmEiraRx          0u
#define PDUR_DESTPDU_DCM_PHY_RX_CAN_0x708          1u
#define PDUR_DESTPDU_CANTP_TX_CAN_0x709          2u
#define PDUR_DESTPDU_DCM_FUN_RX_CAN_0x7DF          3u
#define PDUR_DESTPDU_SecOC_CAN1_Rx_0x2E0_Rx_Secured          4u
#define PDUR_DESTPDU_COM_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx          5u
#define PDUR_DESTPDU_COM_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          6u
#define PDUR_DESTPDU_COM_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx          7u
#define PDUR_DESTPDU_COM_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx          8u
#define PDUR_DESTPDU_COM_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx          9u
#define PDUR_DESTPDU_COM_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx          10u
#define PDUR_DESTPDU_COM_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx          11u
#define PDUR_DESTPDU_COM_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx          12u
#define PDUR_DESTPDU_SecOC_CAN1_Tx_0x3E0_Tx_Authentic          13u
#define PDUR_DESTPDU_CANIF_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx          14u
#define PDUR_DESTPDU_CANIF_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          15u
#define PDUR_DESTPDU_CANIF_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx          16u
#define PDUR_DESTPDU_CANIF_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx          17u
#define PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx          18u
#define PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx          19u
#define PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx          20u
#define PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx          21u
#define PDUR_DESTPDU_COM_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx          22u
#define PDUR_DESTPDU_CANIF_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx          23u
#define PDUR_DESTPDU_J1939TP_CAN1_Tx_0x18FECA32_DM1          24u
#define PDUR_DESTPDU_J1939_TP_CAN1_Tx_18401032_LF          25u
#define PDUR_DESTPDU_J1939_COM_CAN1_Rx_18501032_LF          26u

#define PDUR_ROUTING_PATH_GROUP_SUM        0u

#define PDUR_DEFAULT_VALUE_LENGTH           0u
#define PDUR_DEFAULT_VALUE_PDU                  0u

#define PDUR_COMMUNICATION_INTERFACE_FORWARDING_ENABLED       STD_ON
#define PDUR_COMMUNICATION_INTERFACE_GATEWAYING_ENABLED       STD_OFF
#define PDUR_TRANSPORT_PROTOCOL_FORWARDING_NOBUFFERED_ENABLED STD_ON
#define PDUR_TRANSPORT_PROTOCOL_FORWARDING_BUFFERED_ENABLED   STD_OFF
#define PDUR_TRANSPORT_PROTOCOL_GATEWAYING_ENABLED            STD_OFF

#endif  /* end of PDUR_CFG_H */

/*******************************************************************************
**                      End of file                                           **
*******************************************************************************/

