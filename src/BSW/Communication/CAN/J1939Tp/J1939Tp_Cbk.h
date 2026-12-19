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
**  FILENAME    : J1939Tp_Cbk.h                                               **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : Callback declaration supplied by J1939TP                    **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

#ifndef J1939TP_CBK_H
#define J1939TP_CBK_H

#include "ComStack_Types.h"
#include "J1939Tp_Cfg.h"
/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
/*Published information elements*/
#define J1939TP_CBK_H_AR_RELEASE_MAJOR_VERSION    (uint8)4
#define J1939TP_CBK_H_AR_RELEASE_MINOR_VERSION    (uint8)2
#define J1939TP_CBK_H_AR_RELEASE_REVISION_VERSION (uint8)2

/******************************Public API Declarations************************/

/**
 * Indication of a received I-PDU from a lower layer communication interface module.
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
FUNC(void, J1939TP_RXINDICATION_CODE)
J1939Tp_RxIndication(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) PduInfoPtr);

/**
 * The lower layer communication interface module confirms the transmission of an I-PDU.
 * Service ID: 0x40
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant for different PduIds. Non reentrant for the same PduId
 * Parameters(IN): TxPduId, ID of the I-PDU that has been transmitted
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939TP_TXCONFIRMATION_CODE)
J1939Tp_TxConfirmation(PduIdType TxPduId);

#endif /* J1939TP_CBK_H */
