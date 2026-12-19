/**
 * Copyright (C) 2008-2025 isoft Infrastructure Software Co., Ltd.
 * SPDX-License-Identifier: LGPL-2.1-only-with-exception
 *
 * This library is free software; you can redistribute it and/or modify it under the terms of the
 * GNU Lesser General Public License as published by the Free Software Foundation; version 2.1.
 * This library is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Lesser General Public License for more details.
 * You should have received a copy of the GNU Lesser General Public License along with this library;
 * if not, write to the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 * or see <https://www.gnu.org/licenses/>.
 */
/*
********************************************************************************
**                                                                            **
**  FILENAME    : J1939Tp.h                                                   **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : API declaration and type definitions of J1939TP             **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/* ================================================ misar justifications ============================================ */
/**
  \page ISOFT_MISRA_Exceptions  MISRA-C:2012 Compliance Exceptions
    ModeName:J1939Tp<br>
  RuleSorce:puhua_rules-2024.12.rcf

    \li VL_J1939Tp_1502
      Reason: Configuration variables design needs
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_J1939Tp_1504
      Reason: Configuration variables design needs
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_J1939Tp_2469
      Reason: Necessary variable information update, does not lead to a dead loop.
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_J1939Tp_3408
      Reason: Configuration variables design needs
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_MTR_J1939Tp_STPAR
      Reason: The external API of J1939Rm is defined by the AUTOSAR standard, resulting in its metric being above the
  threshold
      Risk: For the target uC, the stack usage and runtime are too high
      Prevention: When testing the result code on the target uC, the user must check the stack usage in the project
  context

    \li VL_MTR_J1939Tp_STCYC
      Reason: Due to the implementation requirements of some J1939 diagnostic event manager functions, the functions
  were not separated into sub-functions
      Risk: Understandability and testability become overly complex
      Prevention: Design and code review, and have a clear structure and annotated code.

 */

#ifndef J1939TP_H
#define J1939TP_H

#include "ComStack_Types.h"
#include "J1939Tp_Cfg.h"
/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
/*Published information elements*/
#define J1939TP_VENDOR_ID                     (uint16)62
#define J1939TP_MODULE_ID                     (uint16)37
#define J1939TP_H_AR_RELEASE_MAJOR_VERSION    (uint8)4
#define J1939TP_H_AR_RELEASE_MINOR_VERSION    (uint8)2
#define J1939TP_H_AR_RELEASE_REVISION_VERSION (uint8)2

/*Development errors used by the J1939TP module*/
#define J1939TP_E_UNINIT             (uint8)0x01
#define J1939TP_E_REINIT             (uint8)0x02
#define J1939TP_E_INIT_FAILED        (uint8)0x03
#define J1939TP_E_PARAM_POINTER      (uint8)0x10
#define J1939TP_E_INVALID_PDU_SDU_ID (uint8)0x11
#define J1939TP_E_TIMEOUT_T1         (uint8)0x30
#define J1939TP_E_TIMEOUT_T2         (uint8)0x31
#define J1939TP_E_TIMEOUT_T3         (uint8)0x32
#define J1939TP_E_TIMEOUT_T4         (uint8)0x33
#define J1939TP_E_TIMEOUT_TR         (uint8)0x34
#define J1939TP_E_TIMEOUT_TH         (uint8)0x35
#define J1939TP_E_INVALID_TMS        (uint8)0x40
#define J1939TP_E_INVALID_TNOP       (uint8)0x41
#define J1939TP_E_INVALID_MNOP       (uint8)0x42
#define J1939TP_E_INVALID_PGN        (uint8)0x43
#define J1939TP_E_INVALID_NOP        (uint8)0x44
#define J1939TP_E_INVALID_NPN        (uint8)0x45
#define J1939TP_E_INVALID_CAR        (uint8)0x46
#define J1939TP_E_INVALID_SN         (uint8)0x47

/*service id*/
#define J1939TP_SERVICE_ID_INIT             (uint8)0x01
#define J1939TP_SERVICE_ID_SHUTDOWN         (uint8)0x02
#define J1939TP_SERVICE_ID_MAIN_FUNCTION    (uint8)0x04
#define J1939TP_SERVICE_ID_GET_VERSIONINFO  (uint8)0x03
#define J1939TP_SERVICE_ID_TRANSMIT         (uint8)0x05
#define J1939TP_SERVICE_ID_CHANGE_PARAMETER (uint8)0x08
#define J1939TP_SERVICE_ID_CANCEL_TRANSMIT  (uint8)0x09
#define J1939TP_SERVICE_ID_CANCEL_RECEIVE   (uint8)0x0A
#define J1939TP_SERVICE_ID_RXINDICATION     (uint8)0x42
#define J1939TP_SERVICE_ID_TXCONFIRMATION   (uint8)0x40

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
/*PB configuration definition for PG-SDU configure*/
typedef struct
{
    uint8 numOfSdu; /*SDU number of the PG in the channel*/
    P2CONST(PduIdType, TYPEDEF, J1939TP_CONST_UNSPECIFIED) sduIdxs;
} J1939Tp_PgPBCfgType;

/*type definition for RX channel PB configuration*/
typedef struct
{
    boolean isGeneric;     /*channel uses PDUs with meta data, and SA or/and DA is
                             variable*/
    uint8 rxDa;            /*DA of this channel, NULL address as not configured. only
                            required for channels with fixed DA which use N-PDUs with
                            MetaData containing the DA*/
    uint8 rxSa;            /*SA of this channel. This parameter is only required for
                            channels with fixed SA which use N-PDUs with MetaData*/
    PduIdType txCmNpduIdx; /*index used for FC NPDU in TX NPDU*/
    P2CONST(J1939Tp_PgPBCfgType, TYPEDEF, J1939TP_CONST_UNSPECIFIED)
    rxPgSdus; /*PB configure for the PG in this channel*/
} J1939Tp_RxChannelPBCfgType;

/*type definition for TX channel PB configuration*/
typedef struct
{
    boolean isGeneric;     /*channel uses PDUs with meta data, and SA or/and DA is
                             variable*/
    uint8 txDa;            /*DA of this channel, NULL address as not configured. only
                            required for channels with fixed DA which use N-PDUs with
                            MetaData containing the DA*/
    uint8 txSa;            /*SA of this channel. This parameter is only required for
                            channels with fixed SA which use N-PDUs with MetaData*/
    PduIdType txCmNpduIdx; /*index used for TM.CM NPDU in TX NPDU*/
    PduIdType txDtNpduIdx; /*index used for TM_CM.DT NPDU in TX NPDU*/
    P2CONST(J1939Tp_PgPBCfgType, TYPEDEF, J1939TP_CONST_UNSPECIFIED)
    txPgSdus; /*PB configure for the PG in this channel*/
} J1939Tp_TxChannelPBCfgType;

/*type definition for RX/TX SDU PB configuration*/
typedef struct
{
    uint8 metaLen;       /*meta data length for SDU*/
    uint8 sa;            /*SA of the SDU*/
    uint8 da;            /*DA of the SDU*/
    uint8 pgnIdx;        /*PGN of this SDU*/
    uint8 chnlIdx;       /*RX/TX channel index this SDU belongs to*/
    PduIdType sduUperId; /*SDU PDU ID in upper module*/
} J1939Tp_SduPBCfgType;

/*type definition for TX NPDU configure*/
typedef struct
{
    PduIdType txCanIfPduId; /*CANIF ID for TX NPDU*/
    uint8 metaLen;          /*meta data length*/
} J1939Tp_TxNPduPBCfgType;

/*Data structure containing post-build configuration data of J1939-TP.*/
typedef struct
{
#if (J1939TP_RX_NPDU_NUMBER_MAX > 0)
    uint8 rxNPduMetaLen[J1939TP_RX_NPDU_NUMBER_MAX]; /*meta data length*/
#endif
#if (J1939TP_TX_NPDU_NUMBER_MAX > 0)
    J1939Tp_TxNPduPBCfgType txNPduInfo[J1939TP_TX_NPDU_NUMBER_MAX]; /*TX NPDU PB information*/
#endif
#if (J1939TP_RX_CHANNEL_NUMBER_MAX > 0)
    J1939Tp_RxChannelPBCfgType rxChannels[J1939TP_RX_CHANNEL_NUMBER_MAX];
#endif
#if (J1939TP_TX_CHANNEL_NUMBER_MAX > 0)
    J1939Tp_TxChannelPBCfgType txChannels[J1939TP_TX_CHANNEL_NUMBER_MAX];
#endif
#if (J1939TP_RX_SDU_NUMBER_MAX > 0)
    J1939Tp_SduPBCfgType rxSdus[J1939TP_RX_SDU_NUMBER_MAX];
#endif
#if (J1939TP_TX_SDU_NUMBER_MAX > 0)
    J1939Tp_SduPBCfgType txSdus[J1939TP_TX_SDU_NUMBER_MAX];
#endif
} J1939Tp_ConfigType;

/*********End of PB configuration type definitions*****************/

/*****************************End of Type Definitions*************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
extern const J1939Tp_ConfigType J1939Tp_Config;

/****************************Public API Declarations**************************/
/**
 * This function initializes the J1939Tp module.
 * Service ID: 0x01
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): configPtr, Pointer to configuration data structure
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939TP_CODE)
J1939Tp_Init(P2CONST(J1939Tp_ConfigType, AUTOMATIC, J1939TP_APPL_DATA) ConfigPtr);

/**
 * This function is used to shutdown the J1939Tp module.
 * Service ID: 0x02
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939TP_CODE)
J1939Tp_Shutdown(void);

#if (J1939TP_VERSION_INFO_API == STD_ON)
/**
 * Returns the version information of J1939Tp
 * Service ID: 0x03
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): VersionInfo, Pointer to the location where the version
 *            information of J1939Tp shall be stored
 * Return value: NA
 */
FUNC(void, J1939TP_CODE)
J1939Tp_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, J1939TP_APPL_DATA) VersionInfo);
#endif /*J1939TP_VERSION_INFO_API == STD_ON*/

/**
 * This service function is used to request the transfer of a J1939Tp N-SDU.
 * Service ID: 0x05
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): TxSduId, ID of the J1939Tp N-SDU to be transmitted. The
 *             available IDs are configured via J1939TpTxNSduId.
 *                 TxInfoPtr, Pointer to structure with length and content of
 *             the J1939Tp N-SDU that shall be transmitted. The content of this
 *             structure is only used to transfer addressing information and
 *             priority of N-SDUs with MetaData, and shall be NULL otherwise
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: The request has been accepted.
 *     E_NOT_OK: The request failed. This happens when a resource could not be
 *         allocated, e. g. when the requested transmission would use a channel
 *         that is currently active.
 */
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_Transmit(PduIdType TxSduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) TxInfoPtr);

#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
/**
 * This service function is used to cancel the ongoing transmission of a J1939Tp
 * N-SDU.
 * Service ID: 0x09
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): TxSduId, ID of the J1939Tp N-SDU to be canceled. The available
 *     IDs are configured via J1939TpTxNSduId
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: The request has been accepted.
 *     E_NOT_OK: The request failed. This happens when the provided N-SDU is
 *     currently not transmitted
 */
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CancelTransmit(PduIdType TxSduId);

/**
 * This service function is used to cancel the ongoing reception of a J1939Tp
 * N-SDU.
 * Service ID: 0x0a
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): RxSduId, ID of the J1939Tp N-SDU to be canceled. The
 *     available IDs are configured via J1939TpRxNSduId
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: The request has been accepted.
 *     E_NOT_OK: The request failed. This happens when the provided I-PDU does
 *         not refer to an N-SDU that is currently received.
 */
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CancelReceive(PduIdType RxSduId);
#endif

/**
 * This service function is used to change reception parameters of J1939Tp for
 * a specific N-SDU.
 * Service ID: 0x08
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): RxSduId, ID of the N-SDU for which parameters should be
 *     changed. The available IDs are configured via J1939TpRxNSduId
 *                 Parameter, ID of parameter that should be changed
 *                 Value, New value for changed parameter
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: The request has been accepted.
 *     E_NOT_OK: The request failed. This happens when the provided parameter
 *         does not exist
 */
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_ChangeParameter(PduIdType id, TPParameterType Parameter, uint16 Value);

/*************************End of Public API Declarations**********************/

#endif /* J1939TP_H */
