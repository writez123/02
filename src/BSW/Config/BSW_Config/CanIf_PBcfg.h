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
 *  @file               : CanIf_PBcfg.h
 *  @author             : iSoft
 *  @date               : 2026-05-14 12:32:39
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#ifndef CANIF_PBCFG_H
#define CANIF_PBCFG_H

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

#define CANIF_CFG_H_AR_RELEASE_MAJOR_VERSION    4u
#define CANIF_CFG_H_AR_RELEASE_MINOR_VERSION    5u
#define CANIF_CFG_H_AR_RELEASE_REVISION_VERSION 0u
#define CANIF_CFG_H_SW_MAJOR_VERSION            2u
#define CANIF_CFG_H_SW_MINOR_VERSION            2u
#define CANIF_CFG_H_SW_PATCH_VERSION            2u

/*******************************************************************************
**                      Macros                                                **
*******************************************************************************/

#define CANIF_RXPDU_NUMBER              16u
#define CANIF_RXPDU_CANIF_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx         0u
#define CANIF_RXPDU_CANIF_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx         1u
#define CANIF_RXPDU_CANIF_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx         2u
#define CANIF_RXPDU_CANIF_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx         3u
#define CANIF_RXPDU_CANIF_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx         4u
#define CANIF_RXPDU_CANIF_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx         5u
#define CANIF_RXPDU_CANIF_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx         6u
#define CANIF_RXPDU_CANIF_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx         7u
#define CANIF_RXPDU_CANIF_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx         8u
#define CANIF_RXPDU_CAN0_NM_Rx_ECU         9u
#define CANIF_RXPDU_XCP_RX_CAN1_Rx_0x601_XCP_Master_0x601         10u
#define CANIF_RXPDU_CANIF_FUN_RX_CAN_0x7DF         11u
#define CANIF_RXPDU_CANIF_PHY_RX_CAN_0x708         12u
#define CANIF_RXPDU_J1939_CANIF_CAN1_Rx_18EC3210_VCU2ECU_CM_CTS_RTS         13u
#define CANIF_RXPDU_J1939_CANIF_CAN1_Rx_18EB3210_VCU2ECU_DT         14u
#define CANIF_RXPDU_J1939_CANIF_CAN1_Rx_18501032_SF         15u
#define CANIF_TXPDU_NUMBER              18u
#define CANIF_DYNAMIC_TXPDU_NUMBER      17u
#define CANIF_TXPDU_CAN0_NM_Tx_ECU         0u
#define CANIF_TXPDU_CANIF_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx         1u
#define CANIF_TXPDU_CANIF_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx         2u
#define CANIF_TXPDU_CANIF_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx         3u
#define CANIF_TXPDU_CANIF_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx         4u
#define CANIF_TXPDU_CANIF_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx         5u
#define CANIF_TXPDU_CANIF_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx         6u
#define CANIF_TXPDU_CANIF_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx         7u
#define CANIF_TXPDU_CANIF_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx         8u
#define CANIF_TXPDU_CANIF_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx         9u
#define CANIF_TXPDU_XCP_TX_CAN1_Tx_0x60F_XCP_Slave_0x60F         10u
#define CANIF_TXPDU_CANIF_TX_CAN_0x709         11u
#define CANIF_TXPDU_J1939_CANIF_CAN1_Tx_0x18FECA32_DM1         12u
#define CANIF_TXPDU_J1939_CANIF_CAN1_Tx_0x18ECFF32_BAM_CM         13u
#define CANIF_TXPDU_J1939_CANIF_CAN1_Tx_0x18EBFF32_BAM_DT         14u
#define CANIF_TXPDU_J1939_CANIF_CAN1_Tx_18401032_SF         15u
#define CANIF_TXPDU_J1939_CANIF_CAN1_Tx_18EC1032_ECU2VCU_CM_RTS_CTS         16u
#define CANIF_TXPDU_J1939_CANIF_CAN1_Tx_18EB1032_ECU2VCU_DT         17u

#define CANIF_HRH_NUMBER           4u
#define CANIF_HOH0_HRH_0           0u
#define CANIF_HOH0_HRH_1           1u
#define CANIF_HOH0_HRH_2           2u
#define CANIF_HOH0_HRH_3           3u

#define CANIF_HTH_NUMBER           2u
#define CANIF_HOH0_HTH_0           0u
#define CANIF_HOH0_HTH_1           1u

#define CANIF_TXBUFFER_NUMBER          2u
#define CANIF_RXBUFFER_NUMBER          0u

#define CANIF_RXNOTIFYSTATUS_BUFFER    0u
#define CANIF_TXNOTIFYSTATUS_BUFFER    0u

#define CANIF_RXINDICATION_FUNC_NUMBER     6u

#define CANIF_TXCONFIRMATION_FUNC_NUMBER     5u

#endif
/*******************************************************************************
**                      End of file                                           **
*******************************************************************************/
