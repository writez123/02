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
**  FILENAME    : J1939Nm_Types.h                                             **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : Type definitions of J1939NM                                 **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

#ifndef J1939NM_TYPES_H
#define J1939NM_TYPES_H

#include "ComStack_Types.h"
#include "J1939Nm_Cfg.h"
/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
/*Published information elements*/
#define J1939NM_TYPES_H_AR_RELEASE_MAJOR_VERSION    (uint8)4
#define J1939NM_TYPES_H_AR_RELEASE_MINOR_VERSION    (uint8)2
#define J1939NM_TYPES_H_AR_RELEASE_REVISION_VERSION (uint8)2

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
/**********Link time configuration parameter definitions**************/
/*This type collect parameters in communication*/
typedef struct
{
    uint8 nodeIdx;      /*J1939 node index*/
    uint8 chnlIdx;      /*J1939 channel index*/
    boolean acToSend;   /*TRUE: Send an AC PG; FALSE: Send a CCA PG*/
    uint8 delayCounter; /*Delay counter value to send the PG*/
    uint8 priority;     /*Priority in frame ID*/
} J1939Nm_CommuniParas;

/*link time configuration parameter for channel*/
typedef struct
{
    uint8 networkHandle;   /*unique index of ComMChannel in COMM*/
    PduIdType txPduRef;    /*index of TXPDU in CANIF, used for transmit*/
    uint8 txPduMetaLength; /*Meta length of the TX PDU, must >=1*/
    uint8 rxPduMetaLength; /*Meta length of the RX PDU, must >=1*/
} J1939Nm_ChannelLcfgType;

/***********POST-BUILD configuration parameter definitions*************/
/*POST-BUILD configure parameter definition for J1939NM node, the NAME, format
 *according to J1939-81 Table 1: 'NAME Fields'*/
typedef struct
{
    /* node NAME, 64bit, the fields of bit format from low to high as follows:
       idNumber         : 21; Identity Number field of the NAME
       manuCode         : 11; Manufacturer Code field of the NAME
       ecuInstance      : 3;  ECU Instance field of the NAME
       functionInstance : 5;  Function Instance field of the NAME
       function         : 8;  Function field of the NAME
       reserved         : 1; reserved
       vehicleSystem    : 7;  Vehicle System field of the NAME
       vehicleInstance  : 4;  Vehicle System Instance field of the NAME
       industryGrp      : 3;  Industry Group field of the NAME
       capabilities     : 1;  Arbitrary Address Capable, PC configured
    */
    uint64 nodeNAME;
    uint8 preferredAddress; /*Source address for address claiming*/
} J1939Nm_NodeNAMEAdressPBcfgType;

/*This is the base type for the configuration of the J1939 Network Management
 * module. A pointer to an instance of this structure will be used in the
 * initialization of the J1939 Network Management module.*/
typedef struct
{
    /*really used node-channel configured when POST-BUILD, which is also
     * restricted by link time node-channel relationship*/
    boolean nodeChnlUsed[J1939NM_NODE_NUMBER_MAX][J1939NM_CHANNEL_NUMBER_MAX];
    /*use an initial address claim or not*/
    boolean chnUseAddrArbitration[J1939NM_CHANNEL_NUMBER_MAX];
    CONSTP2CONST(J1939Nm_NodeNAMEAdressPBcfgType, TYPEDEF, J1939NM_APPL_DATA)
    pNodesNAMEAdress[J1939NM_NODE_NUMBER_MAX]; /*Node PB configuration*/
} J1939Nm_ConfigType;

#endif /* J1939NM_TYPES_H */
