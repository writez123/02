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
 *  @file               : J1939Nm_Cfg.h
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

#ifndef J1939NM_CFG_H
#define J1939NM_CFG_H
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Std_Types.h"

/*-----------------[generate version information]---------------------------- */
#if defined(J1939NM_CFG_MAJOR_VERSION)
#error J1939NM_CFG_MAJOR_VERSION already defined
#else
/** \brief AUTOSAR j1939nm configuration major version */
#define J1939NM_CFG_MAJOR_VERSION                  2u
#endif /* defined(J1939NM_CFG_MAJOR_VERSION) */

#if defined(J1939NM_CFG_MINOR_VERSION)
#error J1939NM_CFG_MINOR_VERSION already defined
#else
/** \brief AUTOSAR j1939nm configuration minor version */
#define J1939NM_CFG_MINOR_VERSION                  1u
#endif /* defined(J1939NM_SW_MINOR_VERSION) */

#if defined(J1939NM_CFG_PATCH_VERSION)
#error J1939NM_CFG_PATCH_VERSION already defined
#else
/** \brief AUTOSAR j1939nm configuration patch version */
#define J1939NM_CFG_PATCH_VERSION                  0u
#endif /* defined(J1939NM_CFG_PATCH_VERSION) */

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/

/* Check if the J1939RM module exists in the configuration project */
#define J1939NM_ASSOCIATED_WITH_J1939RM            STD_OFF

/*Switches the Default Error Tracer (Det) detection and notification ON or OFF*/
#define J1939NM_DEV_ERROR_DETECT                 STD_ON

/*Pre-processor switch for enabling version info API support.*/
#define J1939NM_VERSIONINFO_API                 STD_OFF

/* Duration of ticks that are used to time BusOff delays after
conflicting address claims.  */
#define J1939NM_BUSOFF_DELAY_TICK_PERIOD        STD_OFF

/*Maximum number of J1939NM channels*/
#define J1939NM_CHANNEL_NUMBER_MAX               1u

/*symbols for PDUIDs for all channels, generated*/
#define J1939NM_RX_PDU_J1939NM_CAN1_Rx_BAM        0 /* J1939NmRxPdu,J1939NM_CAN1_Rx_BAM */
#define J1939NM_TX_PDU_J1939NM_CAN1_Tx_BAM        0 /* J1939NmTxPdu,J1939NM_CAN1_Tx_BAM */

/*Maximum number of J1939NM nodes*/
#define J1939NM_NODE_NUMBER_MAX                 1u

/*symbols for NODEIDs for all nodes, generated*/
#define J1939NmNode_BAM                           0

/*maximum PDU meta-data length used in J1939NM module, must >= 1*/
#define J1939NM_PDU_META_LEN_MAX                 4u

#endif /* J1939NM_CFG_H */

