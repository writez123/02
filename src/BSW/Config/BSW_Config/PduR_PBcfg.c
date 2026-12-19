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
 *  @file               : PduR_PBcfg.c
 *  @author             : iSoft
 *  @date               : 2026-05-14 12:12:46
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "PduR.h"
#include "CanIf.h"
#include "CanTp.h"
#include "J1939Tp.h"
#include "Com_Cbk.h"
#include "Dcm.h"
#include "Dcm_Cbk.h"
#include "J1939Dcm_Cbk.h"
#include "SecOC.h"
#include "SecOC_Cbk.h"
#include "CanNm.h"
/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/

/*******************************************************************************
**                      Macros                                                **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
/* PRQA S 6520 EOF */ /* VL_MTR_PduR_STVAR */               

#define PDUR_START_SEC_PBCONFIG_DATA_16
#include "PduR_MemMap.h"
static CONST(PduIdType, PDUR_CONST) PduR_PduRSrcPduIdRef[] =
{
    PDUR_SRCPDU_CanNmEiraRx ,/*0-  PduRDestPdu_CANNM_EIRA_RX */

    PDUR_SRCPDU_CANTP_PHY_RX_CAN_0x708 ,/*1-  PduRDestPdu_RX_PHY_CAN_0 */

    PDUR_SRCPDU_DCM_TX_CAN_0x709 ,/*2-  PduRDestPdu_TX_CAN_0 */

    PDUR_SRCPDU_CANTP_FUN_RX_CAN_0x7DF ,/*3-  PduRDestPdu_RX_FUNC_CAN_0 */

    PDUR_SRCPDU_SecOC_CAN1_Rx_0x2E0_Rx_Authentic ,/*4-  PduRDestPdu_CAN1_Rx_0x2E0_SecOC_Authentic */

    PDUR_SRCPDU_CANIF_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx ,/*5-  PduRDestPdu_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx */

    PDUR_SRCPDU_CANIF_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx ,/*6-  PduRDestPdu_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx */

    PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx ,/*7-  PduRDestPdu_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx */

    PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx ,/*8-  PduRDestPdu_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx */

    PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx ,/*9-  PduRDestPdu_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx */

    PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx ,/*10-  PduRDestPdu_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx */

    PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx ,/*11-  PduRDestPdu_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx */

    PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx ,/*12-  PduRDestPdu_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx */

    PDUR_SRCPDU_COM_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx ,/*13-  PduRDestPdu_CAN1_Tx_0x3E0_SecOC_Authentic */

    PDUR_SRCPDU_COM_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx ,/*14-  PduRDestPdu_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx */

    PDUR_SRCPDU_COM_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx ,/*15-  PduRDestPdu_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx */

    PDUR_SRCPDU_COM_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx ,/*16-  PduRDestPdu_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx */

    PDUR_SRCPDU_COM_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx ,/*17-  PduRDestPdu_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx */

    PDUR_SRCPDU_COM_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx ,/*18-  PduRDestPdu_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx */

    PDUR_SRCPDU_COM_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx ,/*19-  PduRDestPdu_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx */

    PDUR_SRCPDU_COM_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx ,/*20-  PduRDestPdu_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx */

    PDUR_SRCPDU_COM_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx ,/*21-  PduRDestPdu_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx */

    PDUR_SRCPDU_CANIF_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx ,/*22-  PduRDestPdu_CAN1_Rx_0x2E0_SecOC_Secured */

    PDUR_SRCPDU_SecOC_CAN1_Tx_0x3E0_Tx_Secured ,/*23-  PduRDestPdu_CAN1_Tx_0x3E0_SecOC_Secured */

    PDUR_SRCPDU_J1939DCM_CAN1_Tx_0x18FECA32_DM1 ,/*24-  PduRDestPdu_CAN1_Tx_J1939TP_Tx_DM1 */

    PDUR_SRCPDU_J1939_COM_CAN1_Tx_18401032_LF ,/*25-  PduRDestPdu_CAN1_Tx_J1939Tp_Tx_0x18401032 */

    PDUR_SRCPDU_J1939_TP_CAN1_Rx_18501032_LF ,/*26-  PduRDestPdu_CAN1_Rx_J1939Com_Rx_0x18501032 */

};
#define PDUR_STOP_SEC_PBCONFIG_DATA_16
#include "PduR_MemMap.h"

#define PDUR_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "PduR_MemMap.h"
static CONST(PduRDestPduType,PDUR_CONST)
PduR_DestPduConfigData[PDUR_DEST_PDU_SUM] =
{
    {
        /* 0 PDUR_DESTPDU_ComCanNmEiraRx */ 
        PDUR_COM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[0],

        COM_RXPDU_ComCanNmEiraRx,
        6u,

        PDUR_ROUTE_IF_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 1 PDUR_DESTPDU_DCM_PHY_RX_CAN_0x708 */ 
        PDUR_DCM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[1],

        DCM_DCM_PHY_RX_CAN_0x708,
        1024u,

        PDUR_ROUTE_TP_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 2 PDUR_DESTPDU_CANTP_TX_CAN_0x709 */ 
        PDUR_CANTP,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[2],

        CANTP_CANTP_TX_CAN_0x709,
        64u,

        PDUR_ROUTE_TP_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 3 PDUR_DESTPDU_DCM_FUN_RX_CAN_0x7DF */ 
        PDUR_DCM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[3],

        DCM_DCM_FUN_RX_CAN_0x7DF,
        1024u,

        PDUR_ROUTE_TP_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 4 PDUR_DESTPDU_SecOC_CAN1_Rx_0x2E0_Rx_Secured */ 
        PDUR_SECOC,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[22],

        SECOC_RXSECU_SecOC_CAN1_Rx_0x2E0_Rx_Secured,
        24u,

        PDUR_ROUTE_IF_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 5 PDUR_DESTPDU_COM_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx */ 
        PDUR_COM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[5],

        COM_RXPDU_COM_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx,
        8u,

        PDUR_ROUTE_IF_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 6 PDUR_DESTPDU_COM_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx */ 
        PDUR_COM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[6],

        COM_RXPDU_COM_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,
        20u,

        PDUR_ROUTE_IF_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 7 PDUR_DESTPDU_COM_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx */ 
        PDUR_COM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[7],

        COM_RXPDU_COM_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx,
        16u,

        PDUR_ROUTE_IF_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 8 PDUR_DESTPDU_COM_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx */ 
        PDUR_COM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[8],

        COM_RXPDU_COM_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx,
        12u,

        PDUR_ROUTE_IF_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 9 PDUR_DESTPDU_COM_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx */ 
        PDUR_COM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[9],

        COM_RXPDU_COM_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx,
        24u,

        PDUR_ROUTE_IF_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 10 PDUR_DESTPDU_COM_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx */ 
        PDUR_COM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[10],

        COM_RXPDU_COM_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx,
        32u,

        PDUR_ROUTE_IF_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 11 PDUR_DESTPDU_COM_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx */ 
        PDUR_COM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[11],

        COM_RXPDU_COM_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx,
        48u,

        PDUR_ROUTE_IF_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 12 PDUR_DESTPDU_COM_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx */ 
        PDUR_COM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[12],

        COM_RXPDU_COM_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx,
        64u,

        PDUR_ROUTE_IF_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 13 PDUR_DESTPDU_SecOC_CAN1_Tx_0x3E0_Tx_Authentic */ 
        PDUR_SECOC,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[13],

        SECOC_TXAUTH_SecOC_CAN1_Tx_0x3E0_Tx_Authentic,
        6u,

        PDUR_ROUTE_IF_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 14 PDUR_DESTPDU_CANIF_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx */ 
        PDUR_CANIF,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[14],

        CANIF_TXPDU_CANIF_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx,
        8u,

        PDUR_ROUTE_IF_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 15 PDUR_DESTPDU_CANIF_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx */ 
        PDUR_CANIF,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[15],

        CANIF_TXPDU_CANIF_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,
        20u,

        PDUR_ROUTE_IF_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 16 PDUR_DESTPDU_CANIF_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx */ 
        PDUR_CANIF,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[16],

        CANIF_TXPDU_CANIF_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx,
        16u,

        PDUR_ROUTE_IF_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 17 PDUR_DESTPDU_CANIF_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx */ 
        PDUR_CANIF,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[17],

        CANIF_TXPDU_CANIF_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx,
        12u,

        PDUR_ROUTE_IF_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 18 PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx */ 
        PDUR_CANIF,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[18],

        CANIF_TXPDU_CANIF_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx,
        24u,

        PDUR_ROUTE_IF_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 19 PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx */ 
        PDUR_CANIF,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[19],

        CANIF_TXPDU_CANIF_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx,
        32u,

        PDUR_ROUTE_IF_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 20 PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx */ 
        PDUR_CANIF,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[20],

        CANIF_TXPDU_CANIF_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
        48u,

        PDUR_ROUTE_IF_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 21 PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx */ 
        PDUR_CANIF,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[21],

        CANIF_TXPDU_CANIF_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
        64u,

        PDUR_ROUTE_IF_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 22 PDUR_DESTPDU_COM_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx */ 
        PDUR_COM,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[4],

        COM_RXPDU_COM_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx,
        6u,

        PDUR_ROUTE_IF_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 23 PDUR_DESTPDU_CANIF_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx */ 
        PDUR_CANIF,
        0u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[23],

        CANIF_TXPDU_CANIF_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx,
        24u,

        PDUR_ROUTE_IF_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 24 PDUR_DESTPDU_J1939TP_CAN1_Tx_0x18FECA32_DM1 */ 
        PDUR_J1939TP,
        4u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[24],

        J1939TP_TXPG_SPDU_0,
        40u,

        PDUR_ROUTE_TP_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 25 PDUR_DESTPDU_J1939_TP_CAN1_Tx_18401032_LF */ 
        PDUR_J1939TP,
        4u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[25],

        J1939TP_TXPG_SPDU_1,
        40u,

        PDUR_ROUTE_TP_TX_NOBUFFERED,
        PDUR_DIRECT,

    },
    {
        /* 26 PDUR_DESTPDU_J1939_COM_CAN1_Rx_18501032_LF */ 
        PDUR_COM,
        4u,

        TRUE,

        1u,

        &PduR_PduRSrcPduIdRef[26],

        COM_RXPDU_J1939_COM_CAN1_Rx_18501032_LF,
        40u,

        PDUR_ROUTE_TP_RX_NOBUFFERED,
        PDUR_DIRECT,

    },
};
#define PDUR_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "PduR_MemMap.h"

#define PDUR_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "PduR_MemMap.h"
static CONST(PduRSrcPduType,PDUR_CONST)
PduR_SrcPduConfigData[PDUR_SRC_PDU_SUM] =
{
    {
        /* 0 PDUR_SRCPDU_CanNmEiraRx */             
        TRUE,
        PDUR_CANNM,
        0u,

        CANNM_PNEIRARXNSDU,
    },
    {
        /* 1 PDUR_SRCPDU_CANTP_PHY_RX_CAN_0x708 */              
        TRUE,
        PDUR_CANTP,
        0u,

        CANTP_CANTP_PHY_RX_CAN_0x708,
    },
    {
        /* 2 PDUR_SRCPDU_DCM_TX_CAN_0x709 */                
        TRUE,
        PDUR_DCM,
        0u,

        DCM_DCM_TX_CAN_0x709,
    },
    {
        /* 3 PDUR_SRCPDU_CANTP_FUN_RX_CAN_0x7DF */              
        TRUE,
        PDUR_CANTP,
        0u,

        CANTP_CANTP_FUN_RX_CAN_0x7DF,
    },
    {
        /* 4 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx */               
        TRUE,
        PDUR_CANIF,
        0u,

        CANIF_RXPDU_CANIF_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx,
    },
    {
        /* 5 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx */              
        TRUE,
        PDUR_CANIF,
        0u,

        CANIF_RXPDU_CANIF_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx,
    },
    {
        /* 6 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx */             
        TRUE,
        PDUR_CANIF,
        0u,

        CANIF_RXPDU_CANIF_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,
    },
    {
        /* 7 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx */             
        TRUE,
        PDUR_CANIF,
        0u,

        CANIF_RXPDU_CANIF_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx,
    },
    {
        /* 8 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx */             
        TRUE,
        PDUR_CANIF,
        0u,

        CANIF_RXPDU_CANIF_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx,
    },
    {
        /* 9 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx */              
        TRUE,
        PDUR_CANIF,
        0u,

        CANIF_RXPDU_CANIF_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx,
    },
    {
        /* 10 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx */              
        TRUE,
        PDUR_CANIF,
        0u,

        CANIF_RXPDU_CANIF_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx,
    },
    {
        /* 11 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx */              
        TRUE,
        PDUR_CANIF,
        0u,

        CANIF_RXPDU_CANIF_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx,
    },
    {
        /* 12 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx */             
        TRUE,
        PDUR_CANIF,
        0u,

        CANIF_RXPDU_CANIF_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx,
    },
    {
        /* 13 PDUR_SRCPDU_COM_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx */                
        TRUE,
        PDUR_COM,
        0u,

        COM_TXPDU_COM_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx,
    },
    {
        /* 14 PDUR_SRCPDU_COM_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx */              
        TRUE,
        PDUR_COM,
        0u,

        COM_TXPDU_COM_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx,
    },
    {
        /* 15 PDUR_SRCPDU_COM_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx */              
        TRUE,
        PDUR_COM,
        0u,

        COM_TXPDU_COM_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,
    },
    {
        /* 16 PDUR_SRCPDU_COM_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx */              
        TRUE,
        PDUR_COM,
        0u,

        COM_TXPDU_COM_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx,
    },
    {
        /* 17 PDUR_SRCPDU_COM_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx */              
        TRUE,
        PDUR_COM,
        0u,

        COM_TXPDU_COM_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx,
    },
    {
        /* 18 PDUR_SRCPDU_COM_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx */               
        TRUE,
        PDUR_COM,
        0u,

        COM_TXPDU_COM_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx,
    },
    {
        /* 19 PDUR_SRCPDU_COM_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx */                
        TRUE,
        PDUR_COM,
        0u,

        COM_TXPDU_COM_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx,
    },
    {
        /* 20 PDUR_SRCPDU_COM_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx */                
        TRUE,
        PDUR_COM,
        0u,

        COM_TXPDU_COM_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
    },
    {
        /* 21 PDUR_SRCPDU_COM_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx */               
        TRUE,
        PDUR_COM,
        0u,

        COM_TXPDU_COM_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
    },
    {
        /* 22 PDUR_SRCPDU_SecOC_CAN1_Rx_0x2E0_Rx_Authentic */               
        TRUE,
        PDUR_SECOC,
        0u,

        SECOC_RXAUTH_SecOC_CAN1_Rx_0x2E0_Rx_Authentic,
    },
    {
        /* 23 PDUR_SRCPDU_SecOC_CAN1_Tx_0x3E0_Tx_Secured */             
        TRUE,
        PDUR_SECOC,
        0u,

        SECOC_TXSECU_SecOC_CAN1_Tx_0x3E0_Tx_Secured,
    },
    {
        /* 24 PDUR_SRCPDU_J1939DCM_CAN1_Tx_0x18FECA32_DM1 */                
        TRUE,
        PDUR_J1939DCM,
        4u,

        J1939DCM_TX_PDU_0,
    },
    {
        /* 25 PDUR_SRCPDU_J1939_COM_CAN1_Tx_18401032_LF */              
        TRUE,
        PDUR_COM,
        4u,

        COM_TXPDU_J1939_COM_CAN1_Tx_18401032_LF,
    },
    {
        /* 26 PDUR_SRCPDU_J1939_TP_CAN1_Rx_18501032_LF */               
        TRUE,
        PDUR_J1939TP,
        4u,

        J1939TP_RXPG_SPDU_0,
    },
};
#define PDUR_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "PduR_MemMap.h"

#define PDUR_START_SEC_PBCONFIG_DATA_16
#include "PduR_MemMap.h"
static CONST(PduIdType, PDUR_CONST) PduR_PduRDestPduIdRef[27] =
{
    PDUR_DESTPDU_ComCanNmEiraRx,/* PDUR_SRCPDU_CanNmEiraRx */
    PDUR_DESTPDU_DCM_PHY_RX_CAN_0x708,/* PDUR_SRCPDU_CANTP_PHY_RX_CAN_0x708 */
    PDUR_DESTPDU_CANTP_TX_CAN_0x709,/* PDUR_SRCPDU_DCM_TX_CAN_0x709 */
    PDUR_DESTPDU_DCM_FUN_RX_CAN_0x7DF,/* PDUR_SRCPDU_CANTP_FUN_RX_CAN_0x7DF */
    PDUR_DESTPDU_COM_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx,/* PDUR_SRCPDU_SecOC_CAN1_Rx_0x2E0_Rx_Authentic */
    PDUR_DESTPDU_COM_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx,/* PDUR_SRCPDU_CANIF_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx */
    PDUR_DESTPDU_COM_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,/* PDUR_SRCPDU_CANIF_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx */
    PDUR_DESTPDU_COM_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx,/* PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx */
    PDUR_DESTPDU_COM_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx,/* PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx */
    PDUR_DESTPDU_COM_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx,/* PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx */
    PDUR_DESTPDU_COM_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx,/* PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx */
    PDUR_DESTPDU_COM_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx,/* PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx */
    PDUR_DESTPDU_COM_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx,/* PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx */
    PDUR_DESTPDU_SecOC_CAN1_Tx_0x3E0_Tx_Authentic,/* PDUR_SRCPDU_COM_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx */
    PDUR_DESTPDU_CANIF_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx,/* PDUR_SRCPDU_COM_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx */
    PDUR_DESTPDU_CANIF_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,/* PDUR_SRCPDU_COM_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx */
    PDUR_DESTPDU_CANIF_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx,/* PDUR_SRCPDU_COM_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx */
    PDUR_DESTPDU_CANIF_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx,/* PDUR_SRCPDU_COM_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx */
    PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx,/* PDUR_SRCPDU_COM_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx */
    PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx,/* PDUR_SRCPDU_COM_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx */
    PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,/* PDUR_SRCPDU_COM_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx */
    PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,/* PDUR_SRCPDU_COM_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx */
    PDUR_DESTPDU_SecOC_CAN1_Rx_0x2E0_Rx_Secured,/* PDUR_SRCPDU_CANIF_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx */
    PDUR_DESTPDU_CANIF_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx,/* PDUR_SRCPDU_SecOC_CAN1_Tx_0x3E0_Tx_Secured */
    PDUR_DESTPDU_J1939TP_CAN1_Tx_0x18FECA32_DM1,/* PDUR_SRCPDU_J1939DCM_CAN1_Tx_0x18FECA32_DM1 */
    PDUR_DESTPDU_J1939_TP_CAN1_Tx_18401032_LF,/* PDUR_SRCPDU_J1939_COM_CAN1_Tx_18401032_LF */
    PDUR_DESTPDU_J1939_COM_CAN1_Rx_18501032_LF,/* PDUR_SRCPDU_J1939_TP_CAN1_Rx_18501032_LF */
};
#define PDUR_STOP_SEC_PBCONFIG_DATA_16
#include "PduR_MemMap.h"

#define PDUR_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "PduR_MemMap.h"
static CONST(PduRRoutingPathType,PDUR_CONST)
PduR_RoutingPathConfigData0[PDUR_SRC_PDU_SUM] =
{
    {
        /* 0 PDUR_SRCPDU_CanNmEiraRx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[0]
    },
    {
        /* 1 PDUR_SRCPDU_CANTP_PHY_RX_CAN_0x708 */
        1u,
        TRUE,
        &PduR_PduRDestPduIdRef[1]
    },
    {
        /* 2 PDUR_SRCPDU_DCM_TX_CAN_0x709 */
        1u,
        TRUE,
        &PduR_PduRDestPduIdRef[2]
    },
    {
        /* 3 PDUR_SRCPDU_CANTP_FUN_RX_CAN_0x7DF */
        1u,
        TRUE,
        &PduR_PduRDestPduIdRef[3]
    },
    {
        /* 4 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[22]
    },
    {
        /* 5 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[5]
    },
    {
        /* 6 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[6]
    },
    {
        /* 7 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[7]
    },
    {
        /* 8 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[8]
    },
    {
        /* 9 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[9]
    },
    {
        /* 10 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[10]
    },
    {
        /* 11 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[11]
    },
    {
        /* 12 PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[12]
    },
    {
        /* 13 PDUR_SRCPDU_COM_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[13]
    },
    {
        /* 14 PDUR_SRCPDU_COM_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[14]
    },
    {
        /* 15 PDUR_SRCPDU_COM_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[15]
    },
    {
        /* 16 PDUR_SRCPDU_COM_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[16]
    },
    {
        /* 17 PDUR_SRCPDU_COM_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[17]
    },
    {
        /* 18 PDUR_SRCPDU_COM_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[18]
    },
    {
        /* 19 PDUR_SRCPDU_COM_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[19]
    },
    {
        /* 20 PDUR_SRCPDU_COM_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[20]
    },
    {
        /* 21 PDUR_SRCPDU_COM_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[21]
    },
    {
        /* 22 PDUR_SRCPDU_SecOC_CAN1_Rx_0x2E0_Rx_Authentic */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[4]
    },
    {
        /* 23 PDUR_SRCPDU_SecOC_CAN1_Tx_0x3E0_Tx_Secured */
        1u,
        FALSE,
        &PduR_PduRDestPduIdRef[23]
    },
    {
        /* 24 PDUR_SRCPDU_J1939DCM_CAN1_Tx_0x18FECA32_DM1 */
        1u,
        TRUE,
        &PduR_PduRDestPduIdRef[24]
    },
    {
        /* 25 PDUR_SRCPDU_J1939_COM_CAN1_Tx_18401032_LF */
        1u,
        TRUE,
        &PduR_PduRDestPduIdRef[25]
    },
    {
        /* 26 PDUR_SRCPDU_J1939_TP_CAN1_Rx_18501032_LF */
        1u,
        TRUE,
        &PduR_PduRDestPduIdRef[26]
    },
};
#define PDUR_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "PduR_MemMap.h"

#define PDUR_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "PduR_MemMap.h"
static CONST(PduRRoutingTableType,PDUR_CONST)
PduR_RoutingTableConfigData[1] =
{
    {
        PduR_RoutingPathConfigData0
    }
};
#define PDUR_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "PduR_MemMap.h"

#define PDUR_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "PduR_MemMap.h"
CONST(PduR_PBConfigType, PDUR_CONST_PBCFG) PduR_PBConfigData =
{
    0u,
    0u,
    27u,
    27u,
    NULL_PTR,
    PduR_RoutingTableConfigData,
    PduR_SrcPduConfigData,
    PduR_DestPduConfigData,
};
#define PDUR_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "PduR_MemMap.h"
/*******************************************************************************
**                      End of file                                           **
*******************************************************************************/

