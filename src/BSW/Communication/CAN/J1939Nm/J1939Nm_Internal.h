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
**  FILENAME    : J1939Nm_Internal.h                                          **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : Internal type definition and Data/API declaration           **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/

#ifndef J1939NM_INTERNAL_H
#define J1939NM_INTERNAL_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "J1939Nm.h"

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
/*NULL address: only permitted in the Source Address field of J1939 message
 *identifier and intended for use only within Network Management communications*/
#define J1939NM_NETWORK_ADDRESS_NULL (uint8)254

/*Global address: only permitted in the Destination Address field of the J1939
 * message identifier but never in the Source Address field.*/
#define J1939NM_NETWORK_ADDRESS_GLOBAL (uint8)255

/*PGN for Address Claimed */
#define J1939NM_ADDRESS_CLAIMED_PGN (uint32)60928

/*PGN for Commanded Address*/
#define J1939NM_COMMANDED_ADDRESS_PGN (uint32)65240

/*Bit mask for Arbitration Address Capable bit for node NAME*/
#define J1939NM_NODENAME_AAC_BIT_MASK (uint64)0x8000000000000000u

/*Upper limitation for random delay for response Cannnot Claim Address to
 * request Address Claimed, in MS*/
#define J1939NM_RESPONSE_DELAY_RANDOM_UPPER (uint8)153

#define J1939NM_CONST_NUMBER_250            (uint8)250

#define J1939NM_CONST_NUMBER_8              (uint8)8

#define J1939NM_META_DATA_LEN               (uint8)4

/*Default Meta data layout*/
#if (HIGH_BYTE_FIRST == CPU_BYTE_ORDER)
#define J1939NM_PDU_META_SA_OFFSET   (uint8)3
#define J1939NM_PDU_META_DA_OFFSET   (uint8)2
#define J1939NM_PDU_META_DONT_OFFSET (uint8)1
#define J1939NM_PDU_META_PRI_OFFSET  (uint8)0
#else /* HIGH_BYTE_FIRST != CPU_BYTE_ORDER */
#define J1939NM_PDU_META_SA_OFFSET   (uint8)0
#define J1939NM_PDU_META_DA_OFFSET   (uint8)1
#define J1939NM_PDU_META_DONT_OFFSET (uint8)2
#define J1939NM_PDU_META_PRI_OFFSET  (uint8)3
#endif /* HIGH_BYTE_FIRST == CPU_BYTE_ORDER */

#define J1939NM_CONST_NUMBER_255   (uint8)255

#define J1939NM_PDU_META_PRI_SHIFT (uint8)2

#define J1939NM_PDU_PRI_DEFUALT    (uint8)6
#define J1939NM_PDU_PRI_LOWEST     (uint8)7

/*End of transmitting buffer*/
#define J1939NM_TX_BUFFER_END           (uint8)255

#define J1939NM_CHANNEL_TX_BUFFER_EMPTY (uint8)0

/*J1939NM PDU data maximum length*/
#define J1939NM_PDU_LENGTH_MAX J1939NM_CONST_NUMBER_8

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
/*Call-out function type definition for random number for delaying for bus off
 * recovery and transmission of a CannotClaimAddress PG. The calculation shall
 * use the NAME of a node as seed, the result should be 1..153*/
FUNC(uint8, J1939NM_APPL_CODE)
J1939Nm_CalloutRandomDelay(uint64 nodeNAME);

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/**********PRE-COMPILE configuration parameter declarations***********/
/*Arbitrary Address Capable field of the NAME nodes*/
extern CONST(boolean, J1939NM_CONST_BOOLEAN) J1939Nm_NodeArbAddrCapableField[J1939NM_NODE_NUMBER_MAX];

/*NodeStartUpDelay:If enabled, the node will start communication after a delay
 * of 250ms after transmission of the initial AddressClaimed, depending on the
 * configured J1939NmNodePreferredAddress. If disabled, the node will start
 * communication immediately at network start-up.*/
extern CONST(boolean, J1939NM_CONST_BOOLEAN) J1939Nm_NodeStartUpDelay[J1939NM_NODE_NUMBER_MAX];

/*******************************************************************************
**                      Global Functions                                      **
*******************************************************************************/

#endif /* J1939NM_INTERNAL_H */
