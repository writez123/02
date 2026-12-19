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
 *  @file               : Com_Cfg.h
 *  @author             : iSoft
 *  @date               : 2026-05-14 12:12:44
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#ifndef  COM_CFG_H
#define  COM_CFG_H
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/

/*******************************************************************************
**                      Published information                                 **
*******************************************************************************/
/* Published information */
#if !defined(COM_PUBLISHED_INFORMATION)
#define COM_PUBLISHED_INFORMATION
#define COM_MODULE_ID                   50u
#define COM_VENDOR_ID                   62u
#define COM_AR_RELEASE_MAJOR_VERSION    4u
#define COM_AR_RELEASE_MINOR_VERSION    5u
#define COM_AR_RELEASE_REVISION_VERSION 0u
#define COM_SW_MAJOR_VERSION            2u
#define COM_SW_MINOR_VERSION            1u
#define COM_SW_PATCH_VERSION            3u
#elif ((COM_SW_MAJOR_VERSION != 2u) || (COM_SW_MINOR_VERSION != 1u) || (COM_SW_PATCH_VERSION != 3u))
#error "Com: Mismatch in Software Version"
#endif

/*******************************************************************************
**                      Macros                                                **
*******************************************************************************/

#define COM_CANCELLATION_SUPPORT                     STD_OFF

#define COM_DEV_ERROR_DETECT                         STD_OFF

#define COM_ENABLE_SIGNAL_GROUP_ARRAY_API            STD_OFF

#define COM_VERSION_INFO_API                         STD_OFF

#define COM_ENABLE_MDT_FOR_CYCLIC_TRANSMISSION       STD_ON

#define COM_METADATA_SUPPORT                         STD_ON

#define COM_RETRY_FAILED_TRANSMIT_REQUESTS           STD_OFF

#define COM_MULTIPLE_PARTITION_USED                     STD_OFF

#define COM_IPDUGROUP_MAX                            6u

#define COM_RXIPDUGROUP_NUMBER                 10u

#define COM_TXIPDUGROUP_NUMBER                 10u

#define COM_IPDUGROUP_NUMBER                       6u

#define COM_RXIPDU_CALLOUT_NUMBER   3u

#define COM_RXIPDU_COUNTER_NUMBER   0u

#define COM_TXIPDU_COUNTER_NUMBER   0u

#define COM_TX_MODE_TRUE_PERIOD_NUMBER   7u

#define COM_TX_MODE_FALSE_PERIOD_NUMBER    0u

#define COM_TX_MODE_TRUE_DIRECT_NUMBER   1u

#define COM_TX_MODE_FALSE_DIRECT_NUMBER   0u

#define COM_TX_MODE_TRUE_MIXED_NUMBER    1u

#define COM_TX_MODE_FALSE_MIXED_NUMBER    0u

#define COM_TX_MODE_TRUE_DIRECT_NOREPETITION_NUMBER   1u

#define COM_TX_MODE_FALSE_DIRECT_NOREPETITION_NUMBER   0u

#define COM_TX_MODE_TRUE_MIXED_NOREPETITION_NUMBER    0u

#define COM_TX_MODE_FALSE_MIXED_NOREPETITION_NUMBER    0u

#define COM_SIGNALGROUPARRY_NUMBER  0u

#define COM_RXSIG_TIMEOUT_NUMBER                       1u

#define COM_RXSIGGRP_TIMEOUT_NUMBER                    0u

#define  COM_RXSIGNAL_INVALID_NUMBER        42u

#define  COM_TXSIGNAL_INVALID_NUMBER        42u

#define  COM_RXGRPSIG_INVALID_NUMBER        0u

#define  COM_TXGRPSIG_INVALID_NUMBER        10u

#define COM_RX_SIGNAL_8BIT_INVALIDVALUE_NUMBER    0u

#define COM_TX_SIGNAL_8BIT_INVALIDVALUE_NUMBER   0u

#define COM_RXSIGNAL_FILTERTYPE_MAX_NUMBER  0u

#define COM_TXSIGNAL_FILTERTYPE_MAX_NUMBER  0u

#define COM_RXGRPSIG_FILTERTYPE_MAX_NUMBER  0u

#define COM_TXGRPSIG_FILTERTYPE_MAX_NUMBER  0u

#define COM_DESTSIG_FILTERTYPE_MAX_NUMBER    0u

#define COM_TMCTXSIGNAL_NUMBER              0u

#define COM_TXSIG_ERROR_AND_NOTIFY_NUMBER  43u

#define COM_TXSIGGRP_ERROR_AND_NOTIFY_NUMBER  1u

#define COM_ONEEVERYNFILTERSIGNAL_NUMBER           0u
#define COM_RXMASKNEWDIFFERMASKOLD_NUMBER    0u

#define COM_RXMASKNEWDIFFERX_NUMBER   0u

#define COM_RXMASKNEWEQUALSX_NUMBER   0u

#define COM_RXNEWISOUTSIDE_NUMBER   0u

#define COM_RXNEWISWITHIN_NUMBER   0u

#define COM_TXMASKNEWDIFFERMASKOLD_NUMBER   0u

#define COM_TXMASKNEWDIFFERX_NUMBER   0u

#define COM_TXMASKNEWEQUALSX_NUMBER   0u

#define COM_TXNEWISOUTSIDE_NUMBER   0u

#define COM_TXNEWISWITHIN_NUMBER   0u

#define COM_TXSIGNAL_TIMEOUT_NUMBER    0u

#define COM_TXSIGGRP_TIMEOUT_NUMBER    0u

#define COM_RXGRPSIG_SUBSTITUTE_NUMBER     0u

#define Com_RxPduGroup_CONTROLLER_0_ECU                             0u
#define Com_TxPduGroup_CONTROLLER_0_ECU                             1u
#define ComIPduGroup_PN17_Tx                             2u
#define ComIPduGroup_PN29_Tx                             3u
#define ComIPduGroup_PN17_Rx                             4u
#define ComIPduGroup_PN29_Rx                             5u

#define COM_RXIPDU_NUMBER                          11u
/* ComIPduHandleId of RXPDU */
#define COM_RXPDU_ComCanNmEiraRx                         0u /* 0 ComIPdu_CanNmEiraRx */
#define COM_RXPDU_COM_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx                         1u /* 1 CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx */
#define COM_RXPDU_COM_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx                         2u /* 2 CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx */
#define COM_RXPDU_COM_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx                         3u /* 3 CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx */
#define COM_RXPDU_COM_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx                         4u /* 4 CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx */
#define COM_RXPDU_COM_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx                         5u /* 5 CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx */
#define COM_RXPDU_COM_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx                         6u /* 6 CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx */
#define COM_RXPDU_COM_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx                         7u /* 7 CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx */
#define COM_RXPDU_COM_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                         8u /* 8 CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx */
#define COM_RXPDU_COM_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                         9u /* 9 CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx */
#define COM_RXPDU_J1939_COM_CAN1_Rx_18501032_LF                         10u /* 10 CAN1_Rx_0x18501032_J1939Rx01_CONTROLLER_0_ECU_Rx1 */

#define COM_TXIPDU_NUMBER                          10u

/* ComIPduHandleId of TXPDU */
#define COM_TXPDU_COM_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx                         11u /* 0 CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx */
#define COM_TXPDU_COM_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx                         12u /* 1 CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx */
#define COM_TXPDU_COM_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx                         13u /* 2 CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx */
#define COM_TXPDU_COM_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx                         14u /* 3 CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx */
#define COM_TXPDU_COM_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx                         15u /* 4 CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx */
#define COM_TXPDU_COM_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx                         16u /* 5 CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx */
#define COM_TXPDU_COM_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx                         17u /* 6 CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx */
#define COM_TXPDU_COM_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                         18u /* 7 CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx */
#define COM_TXPDU_COM_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                         19u /* 8 CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx */
#define COM_TXPDU_J1939_COM_CAN1_Tx_18401032_LF                         20u /* 9 CAN1_Tx_0x18401032_J1939tx02_CONTROLLER_0_ECU_Tx */

#define COM_TXSIGNALGROUP_NUMBER                   1u
#define Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx                           0u
#define COM_RXSIGNALGROUP_NUMBER                   1u
#define Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx                           0u

#define COM_TXSIGNAL_NUMBER                        43u

#define CAN1_Tx_0x3E0_Sig_1_U48_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx                               0u
#define CAN_TSyn_Tx_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx                               1u
#define CAN1_Tx_0x3B1_Cyclic_PN29_Sig_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx                               2u
#define CAN1_Tx_0x3B0_Cyclic_PN17_Sig_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx                               3u
#define CAN1_Tx_0x3A0_Sig_2_U2_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx                               4u
#define CAN1_Tx_0x3A0_Sig_1_U1_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx                               5u
#define CAN1_Tx_0x3A0_Sig_7_U31_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx                               6u
#define CAN1_Tx_0x3A0_Sig_6_U23_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx                               7u
#define CAN1_Tx_0x3A0_Sig_5_U15_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx                               8u
#define CAN1_Tx_0x3A0_Sig_4_U6_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx                               9u
#define CAN1_Tx_0x3A0_Sig_3_U4_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx                               10u
#define CAN1_Tx_0x3A1_Sig_2_U2_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx                               11u
#define CAN1_Tx_0x3A1_Sig_1_U1_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx                               12u
#define CAN1_Tx_0x3A1_Sig_7_U32_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx                               13u
#define CAN1_Tx_0x3A1_Sig_6_U24_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx                               14u
#define CAN1_Tx_0x3A1_Sig_5_U16_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx                               15u
#define CAN1_Tx_0x3A1_Sig_4_U8_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx                               16u
#define CAN1_Tx_0x3A1_Sig_3_U4_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx                               17u
#define CAN1_Tx_0x3A2_Sig_8_U8_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               18u
#define CAN1_Tx_0x3A2_Sig_7_U7_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               19u
#define CAN1_Tx_0x3A2_Sig_6_U6_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               20u
#define CAN1_Tx_0x3A2_Sig_5_U5_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               21u
#define CAN1_Tx_0x3A2_Sig_12_U32_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               22u
#define CAN1_Tx_0x3A2_Sig_11_U24_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               23u
#define CAN1_Tx_0x3A2_Sig_10_U16_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               24u
#define CAN1_Tx_0x3A2_Sig_4_U4_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               25u
#define CAN1_Tx_0x3A2_Sig_3_U3_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               26u
#define CAN1_Tx_0x3A2_Sig_2_U2_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               27u
#define CAN1_Tx_0x3A2_Sig_1_U1_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               28u
#define CAN1_Tx_0x3A2_Sig_9_U12_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx                               29u
#define CAN1_Tx_0x3A3_Sig_11_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               30u
#define CAN1_Tx_0x3A3_Sig_10_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               31u
#define CAN1_Tx_0x3A3_Sig_9_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               32u
#define CAN1_Tx_0x3A3_Sig_8_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               33u
#define CAN1_Tx_0x3A3_Sig_7_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               34u
#define CAN1_Tx_0x3A3_Sig_6_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               35u
#define CAN1_Tx_0x3A3_Sig_5_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               36u
#define CAN1_Tx_0x3A3_Sig_4_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               37u
#define CAN1_Tx_0x3A3_Sig_3_U16_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               38u
#define CAN1_Tx_0x3A3_Sig_2_U8_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               39u
#define CAN1_Tx_0x3A3_Sig_1_U4_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               40u
#define CAN1_Tx_0x3A3_Sig_RollingCounter_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx                               41u
#define CAN1_Tx_0x18401032_J1939tx01_Sig_1_U8_N40_CONTROLLER_0_ECU_Tx                               42u

#define COM_RXSIGNAL_NUMBER                        44u

#define ComSignal_CanNmEira_Rx                               0u
#define CAN1_Rx_0x2E0_Sig_1_U48_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx                               1u
#define CAN_TSyn_Rx_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx                               2u
#define CAN1_Rx_0x2B1_Cyclic_PN29_Sig_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx                               3u
#define CAN1_Rx_0x2B0_Cyclic_PN17_Sig_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx                               4u
#define CAN1_Rx_0x2A0_Sig_2_U2_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx                               5u
#define CAN1_Rx_0x2A0_Sig_1_U1_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx                               6u
#define CAN1_Rx_0x2A0_Sig_7_U31_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx                               7u
#define CAN1_Rx_0x2A0_Sig_6_U23_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx                               8u
#define CAN1_Rx_0x2A0_Sig_5_U15_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx                               9u
#define CAN1_Rx_0x2A0_Sig_4_U6_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx                               10u
#define CAN1_Rx_0x2A0_Sig_3_U4_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx                               11u
#define CAN1_Rx_0x2A1_Sig_2_U2_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx                               12u
#define CAN1_Rx_0x2A1_Sig_1_U1_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx                               13u
#define CAN1_Rx_0x2A1_Sig_7_U32_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx                               14u
#define CAN1_Rx_0x2A1_Sig_6_U24_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx                               15u
#define CAN1_Rx_0x2A1_Sig_5_U16_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx                               16u
#define CAN1_Rx_0x2A1_Sig_4_U8_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx                               17u
#define CAN1_Rx_0x2A1_Sig_3_U4_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx                               18u
#define CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               19u
#define CAN1_Rx_0x2A2_Sig_7_U7_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               20u
#define CAN1_Rx_0x2A2_Sig_6_U6_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               21u
#define CAN1_Rx_0x2A2_Sig_3_U3_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               22u
#define CAN1_Rx_0x2A2_Sig_12_U32_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               23u
#define CAN1_Rx_0x2A2_Sig_11_U24_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               24u
#define CAN1_Rx_0x2A2_Sig_10_U16_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               25u
#define CAN1_Rx_0x2A2_Sig_5_U5_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               26u
#define CAN1_Rx_0x2A2_Sig_4_U4_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               27u
#define CAN1_Rx_0x2A2_Sig_2_U2_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               28u
#define CAN1_Rx_0x2A2_Sig_1_U1_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               29u
#define CAN1_Rx_0x2A2_Sig_9_U12_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx                               30u
#define CAN1_Rx_0x2A3_Sig_11_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               31u
#define CAN1_Rx_0x2A3_Sig_10_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               32u
#define CAN1_Rx_0x2A3_Sig_9_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               33u
#define CAN1_Rx_0x2A3_Sig_8_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               34u
#define CAN1_Rx_0x2A3_Sig_7_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               35u
#define CAN1_Rx_0x2A3_Sig_6_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               36u
#define CAN1_Rx_0x2A3_Sig_5_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               37u
#define CAN1_Rx_0x2A3_Sig_4_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               38u
#define CAN1_Rx_0x2A3_Sig_3_U16_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               39u
#define CAN1_Rx_0x2A3_Sig_2_U8_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               40u
#define CAN1_Rx_0x2A3_Sig_1_U4_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               41u
#define CAN1_Rx_0x2A3_Sig_RollingCounter_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx                               42u
#define CAN1_Rx_0x18501032_J1939Rx01_Sig_1_U8_N40_CONTROLLER_0_ECU_Rx                               43u

#define COM_GW_DESTINATION_NUM                     0u

#define COM_TXGROUPSIGNAL_NUMBER                   10u

#define Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx_CAN1_Tx_0x3C0_Sig_8_U8_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          43u
#define Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx_CAN1_Tx_0x3C0_Sig_7_U5_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          44u
#define Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx_CAN1_Tx_0x3C0_Sig_6_U2_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          45u
#define Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx_CAN1_Tx_0x3C0_Sig_5_U16_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          46u
#define Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx_CAN1_Tx_0x3C0_Sig_4_U8_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          47u
#define Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx_CAN1_Tx_0x3C0_Sig_2_U3_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          48u
#define Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx_CAN1_Tx_0x3C0_Sig_3_U4_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          49u
#define Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx_CAN1_Tx_0x3C0_Sig_1_U1_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          50u
#define Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx_CAN1_Tx_0x3C0_Counter_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          51u
#define Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx_CAN1_Tx_0x3C0_CRC_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx          52u
#define COM_RXGROUPSIGNAL_NUMBER                   10u
#define Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx_CAN1_Rx_0x2C0_Sig_8_U8_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          44u
#define Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx_CAN1_Rx_0x2C0_Sig_7_U5_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          45u
#define Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx_CAN1_Rx_0x2C0_Sig_6_U2_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          46u
#define Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx_CAN1_Rx_0x2C0_Sig_5_U16_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          47u
#define Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx_CAN1_Rx_0x2C0_Sig_4_U8_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          48u
#define Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx_CAN1_Rx_0x2C0_Sig_2_U3_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          49u
#define Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx_CAN1_Rx_0x2C0_Sig_3_U4_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          50u
#define Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx_CAN1_Rx_0x2C0_Sig_1_U1_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          51u
#define Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx_CAN1_Rx_0x2C0_Counter_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          52u
#define Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx_CAN1_Rx_0x2C0_CRC_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx          53u

#define COM_NUMBER_OF_MAIN_FUNCTION_ROUTE_SIGNALS  0u
#define COM_NUMBER_OF_MAIN_FUNCTION_RX             1u
#define COM_NUMBER_OF_MAIN_FUNCTION_TX             1u
#endif
/*******************************************************************************
**                      End of file                                           **
*******************************************************************************/
