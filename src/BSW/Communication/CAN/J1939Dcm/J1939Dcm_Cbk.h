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
**  FILENAME    : J1939Dcm_Cbk.h                                              **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : Callback declaration supplied by J1939DCM                   **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

#ifndef J1939DCM_CBK_H
#define J1939DCM_CBK_H

#include "J1939Dcm_Types.h"
#include "J1939Dcm_Cfg.h"
#if (STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM)
#include "J1939Rm.h"
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
/*Published information elements*/
#define J1939DCM_CBK_H_AR_RELEASE_MAJOR_VERSION    (uint8)4
#define J1939DCM_CBK_H_AR_RELEASE_MINOR_VERSION    (uint8)2
#define J1939DCM_CBK_H_AR_RELEASE_REVISION_VERSION (uint8)2

/******************************Public API Declarations************************/
#if (STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM)
/**
 * Indicates reception of a Request PG.
 * Service ID: 0x43
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): node, Node by which the request was received
 *     channel, Channel on which the request was received
 *     requestedPgn, PGN of the requested PG
 *     sourceAddress, Address of the node that sent the Request PG
 *     destAddress, Address of this node or 0xFF for broadcast
 *     priority, Priority of the Request PG
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_REQUESTINDICATION_CODE)
J1939Dcm_RequestIndication(
    uint8 node,
    NetworkHandleType channel,
    uint32 requestedPgn,
    P2CONST(J1939Rm_ExtIdInfoType, AUTOMATIC, J1939RM_APPL_DATA) extIdInfo,
    uint8 sourceAddress,
    uint8 destAddress,
    uint8 priority);
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */

/**
 * Indication of a received I-PDU from a lower layer communication interface
 * module.
 * Service ID: 0x42
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant for different PduIds. Non reentrant for the same PduId
 * Parameters(IN): RxPduId, ID of the received I-PDU
 *     PduInfoPtr, Contains the length (SduLength) of the received I-PDU and a
 *         pointer to a buffer (SduDataPtr) containing the I-PDU
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_RXINDICATION_CODE)
J1939Dcm_RxIndication(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939DCM_APPL_DATA) PduInfoPtr);

/**
 * The lower layer communication interface module confirms the transmission of
 * an I-PDU.
 * Service ID: 0x40
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant for different PduIds. Non reentrant for the same PduId
 * Parameters(IN): TxPduId, ID of the I-PDU that has been transmitted
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_TXCONFIRMATION_CODE)
J1939Dcm_TxConfirmation(PduIdType TxPduId);

/**
 * This function is called at the start of receiving an N-SDU.
 * The N-SDU might be fragmented into multiple N-PDUs (FF with one or more
 * following CFs) or might consist of a single N-PDU (SF).
 * Service ID: 0x46
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): id, Identification of the I-PDU
 *     info, Pointer to a PduInfoType structure containing the payload data
 *         (without protocol information) and payload length of the first frame
 *         or single frame of a transport protocol I-PDU reception. Depending on
 *         the global parameter MetaDataLength, additional bytes containing
 *         MetaData (e.g. the CAN ID) are appended after the payload data,
 *         increasing the length accordingly. If neither first/single frame data
 *         nor MetaData are available, this parameter is set to NULL
 *     TpSduLength, Total length of the N-SDU to be received
 * Parameters(INOUT): NA
 * Parameters(OUT): bufferSizePtr, Available receive buffer in the receiving
 *                    module. This parameter will be used to compute the Block
 *                    Size (BS) in the transport protocol module
 * Return value: BUFREQ_OK: Connection has been accepted. bufferSizePtr indicates
 *                  the available receive buffer; reception is continued. If no
 *                  buffer of the requested size is available, a receive buffer
 *                  size of 0 shall be indicated by bufferSizePtr.
 *               BUFREQ_E_NOT_OK: Connection has been rejected; reception is
 *                  aborted. bufferSizePtr remains unchanged.
 *               BUFREQ_E_OVFL: No buffer of the required length can be provided;
 *                  reception is aborted. bufferSizePtr remains unchanged.
 */
FUNC(BufReq_ReturnType, J1939DCM_STARTOFRECEPTION_CODE)
J1939Dcm_StartOfReception(
    PduIdType id,
    P2CONST(PduInfoType, AUTOMATIC, J1939DCM_APPL_DATA) info,
    PduLengthType TpSduLength,
    P2VAR(PduLengthType, AUTOMATIC, J1939DCM_APPL_DATA) bufferSizePtr);

/**
 * This function is called to provide the received data of an I-PDU segment (N-PDU)
 * to the upper layer.
 * Each call to this function provides the next part of the I-PDU data.
 * The size of the remaining data is written to the position indicated by
 * bufferSizePtr.
 * Service ID: 0x44
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): id, Identification of the received I-PDU
 *     info, Provides the source buffer (SduDataPtr) and the number of bytes to
 *         be copied (SduLength). An SduLength of 0 can be used to query the
 *         current amount of available buffer in the upper layer module. In
 *         this case, the SduDataPtr may be a NULL_PTR
 * Parameters(INOUT): NA
 * Parameters(OUT): bufferSizePtr, Available receive buffer after data has been
 *                          copied
 * Return value: BUFREQ_OK: Data copied successfully
 *     BUFREQ_E_NOT_OK: Data was not copied because an error occurred.
 */
FUNC(BufReq_ReturnType, J1939DCM_COPYRXDATA_CODE)
J1939Dcm_CopyRxData(
    PduIdType id,
    P2CONST(PduInfoType, AUTOMATIC, J1939DCM_APPL_DATA) info,
    P2VAR(PduLengthType, AUTOMATIC, J1939DCM_APPL_DATA) bufferSizePtr);

/**
 * Called after an I-PDU has been received via the TP API, the result indicates
 * whether the transmission was successful or not.
 * Service ID: 0x45
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): id, Identification of the received I-PDU
 *     result, Result of the reception.
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_TPRXINDICATION_CODE)
J1939Dcm_TpRxIndication(PduIdType id, Std_ReturnType result);

/**
 * This function is called to acquire the transmit data of an I-PDU segment (N-PDU).
 * Each call to this function provides the next part of the I-PDU data unless
 * retry->TpDataState is TP_DATARETRY.
 * In this case the function restarts to copy the data beginning at the offset
 * from the current position indicated by retry->TxTpDataCnt.
 * The size of the remaining data is written to the position indicated by
 * availableDataPtr.
 * Service ID: 0x43
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): id, Identification of the transmitted I-PDU
 *     info, Provides the destination buffer (SduDataPtr) and the number of bytes
 *         to be copied (SduLength). If not enough transmit data is available,
 *         no data is copied by the upper layer module and BUFREQ_E_BUSY is
 *         returned. The lower layer module may retry the call. An SduLength of
 *         0 can be used to indicate state changes in the retry parameter or to
 *         query the current amount of available data in the upper layer module.
 *         In this case, the SduDataPtr may be a NULL_PTR.
 *     retry, This parameter is used to acknowledge transmitted data or to
 *         retransmit data after transmission problems. If the retry parameter
 *         is a NULL_PTR, it indicates that the transmit data can be removed from
 *         the buffer immediately after it has been copied. Otherwise, the retry
 *         parameter must point to a valid RetryInfoType element. If TpDataState
 *         indicates TP_CONFPENDING, the previously copied data must remain in
 *         the TP buffer to be available for error recovery. TP_DATACONF indicates
 *         that all data that has been copied before this call is confirmed and
 *         can be removed from the TP buffer. Data copied by this API call is
 *         excluded and will be confirmed later. TP_DATARETRY indicates that this
 *         API call shall copy previously copied data in order to recover from
 *         an error. In this case TxTpDataCnt specifies the offset in bytes from
 *         the current data copy position.
 * Parameters(INOUT): NA
 * Parameters(OUT): availableDataPtr, Indicates the remaining number of bytes
 *       that are available in the upper layer module's Tx buffer
 * Return value: BUFREQ_OK: Data has been copied to the transmit buffer completely
 *                   as requested.
 *    BUFREQ_E_BUSY: Request could not be fulfilled, because the required amount
 *        of Tx data is not available. The lower layer module may retry this call
 *        later on. No data has been copied.
 *    BUFREQ_E_NOT_OK: Data has not been copied. Request failed.
 */
FUNC(BufReq_ReturnType, J1939DCM_COPYTXDATA_CODE)
J1939Dcm_CopyTxData(
    PduIdType id,
    P2CONST(PduInfoType, AUTOMATIC, J1939DCM_APPL_DATA) info,
    P2CONST(RetryInfoType, AUTOMATIC, J1939DCM_APPL_DATA) retry,
    P2VAR(PduLengthType, AUTOMATIC, J1939DCM_APPL_DATA) availableDataPtr);
/**
 * This function is called after the I-PDU has been transmitted on its network,
 * the result indicates whether the transmission was successful or not.
 * Service ID: 0x48
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): id, Identification of the transmitted I-PDU
 *     result, Result of the transmission of the I-PDU.
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_TPTXCONFIRMATION_CODE)
J1939Dcm_TpTxConfirmation(PduIdType id, Std_ReturnType result);

#if (J1939DCM_DM01_SUPPORT == STD_ON)
/**
 * Trigger for DM01 message that a DTC status change has happened.
 * Service ID: 0x0a
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): DTC, Diagnostic Trouble Code in UDS format
 *     node, Node at which the DTC status change has happened
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_DEMTRIGGERONDTCSTATUS_CODE)
J1939Dcm_DemTriggerOnDTCStatus(uint32 DTC, uint8 ClientId);

#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/

/******************************End of Public API Declarations*****************/

#endif /* J1939DCM_CBK_H */
