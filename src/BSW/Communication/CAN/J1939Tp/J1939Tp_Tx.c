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
**  FILENAME    : J1939Tp_Tx.c                                                **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : internal implementation for J1939TP transmitting            **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision Control History                              **
**                                                                            **
**      <VERSION>     <DATE>     <AUTHOR>     <REVISION LOG>                  **
**      V2.0.0       2020-7-8     tai.zou      First version                  **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Tp_Internal.h"

#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_TX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/

/*******************************************************************************
**                      Private Type Definitions                              **
*******************************************************************************/

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
#define J1939TP_START_SEC_CODE
#include "J1939Tp_MemMap.h"
/*release TX connection*/
static FUNC(void, J1939TP_CODE) J1939Tp_ReleaseTxConnection(uint8 connectionIdx);
#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
/*get the TX connection of SDU*/
static FUNC(uint8, J1939TP_CODE) J1939Tp_GetTxConnByChnlSdu(uint8 chnlIdx, PduIdType txSduId);
#endif

/*Get TX connection of channel with meta data information and PGN*/
static FUNC(uint8, J1939TP_CODE)
    J1939Tp_GetTxTpConnByRxMetaPgn(uint8 chnlIdx, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr, uint32 pgn);

/*stop the TX connection, release the connection and disconnect from channel*/
static FUNC(void, J1939TP_CODE) J1939Tp_StopTxConnection(uint8 connIdx);

/*Abort the transmission processing in the specific TX connection*/
static FUNC(void, J1939TP_CODE) J1939Tp_AbortTransmission(uint8 connIdx, uint8 reason);

/*get the TX PGN by the direct NPDU ID*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_GetPgnByChnlTxDirectNPduId(PduIdType txPduId, P2VAR(uint32, AUTOMATIC, AUTOMATIC) pgnPtr);

/*handle TX connection for channel*/
static FUNC(void, J1939TP_CODE) J1939Tp_HandleTxChnlTxConnection(uint8 chnlIdx);

/*handle accepted transmitting request*/
static FUNC(void, J1939TP_CODE) J1939Tp_TxStart(uint8 connIdx);

/*start transmitting direct PDU*/
static FUNC(void, J1939TP_CODE) J1939Tp_TxStartDirect(uint8 connIdx);

/*start BAM transmitting */
static FUNC(void, J1939TP_CODE) J1939Tp_TxStartBAM(uint8 connIdx);

/*start CMDT transmitting*/
static FUNC(void, J1939TP_CODE) J1939Tp_TxStartCMDT(uint8 connIdx);

/*request buffer for data transmitting*/
static FUNC(void, J1939TP_CODE) J1939Tp_RequestTxBuffer(uint8 connIdx);

/*transmitting DT packet for block*/
static FUNC(void, J1939TP_CODE) J1939Tp_TransmitDt(uint8 connIdx);

/*transmitting complete*/
static FUNC(void, J1939TP_CODE) J1939Tp_TransmitEndOrPreEnd(uint8 connIdx);

/*acknowledgment received for CMDT transmitting*/
static FUNC(void, J1939TP_CODE) J1939Tp_TransmitCmdtFinish(uint8 connIdx);

#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*check PB configuration validation for generic TX channel*/
static FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckGenericTxChannelPBCfg(
    P2CONST(J1939Tp_ConfigType, AUTOMATIC, J1939TP_APPL_DATA) configPtr,
    uint8 chnlIdx);
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/

#define J1939TP_STOP_SEC_CODE
#include "J1939Tp_MemMap.h"
/*******************************************************************************
**                      Global Constant Definitions                           **
*******************************************************************************/

/*******************************************************************************
**                      Global Variable Definitions                           **
*******************************************************************************/

/*******************************************************************************
**                      Private Constant Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/
#define J1939TP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Tp_MemMap.h"
/*TX connection list elements and status*/
static VAR(J1939Tp_ListElementType, J1939TP_VAR_NO_INIT_UNSPECIFIED)
    J1939Tp_TxConnectionList[J1939TP_TX_CONNECTION_NUMBER_MAX];
/*TX connection runtime status*/
static VAR(J1939Tp_TxConnectionStatusType, J1939TP_VAR_NO_INIT_UNSPECIFIED)
    J1939Tp_TxConnectionStatus[J1939TP_TX_CONNECTION_NUMBER_MAX];
#define J1939TP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Tp_MemMap.h"

/*TX channel status*/
#define J1939TP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Tp_MemMap.h"
static VAR(J1939Tp_ChannelStatusType, J1939TP_VAR_NO_INIT_UNSPECIFIED)
    J1939Tp_TxChnlStatus[J1939TP_TX_CHANNEL_NUMBER_MAX];
#define J1939TP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Tp_MemMap.h"

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939TP_START_SEC_CODE
#include "J1939Tp_MemMap.h"
/*module initialize for TX*/
FUNC(void, J1939TP_CODE) J1939Tp_TxInit(void)
{
    uint8 index;
    /*initialize TX channel status*/
    for (index = 0; index < J1939TP_TX_CHANNEL_NUMBER_MAX; index++)
    {
        J1939Tp_TxChnlStatus[index].connectListHead = J1939TP_CONST_NUMBER_255;
        J1939Tp_TxChnlStatus[index].directConnNum = 0;
        J1939Tp_TxChnlStatus[index].tpConnNum = 0;
    }
    /*initialize TX connections*/
    for (index = 0; index < J1939TP_TX_CONNECTION_NUMBER_MAX; index++)
    {
        J1939Tp_ReleaseTxConnection(index);
    }
}

/*check if the same SDU is processing in the channel*/
FUNC(boolean, J1939TP_CODE) J1939Tp_IsTxSduProcessing(uint8 chnlIdx, PduIdType txSduId)
{
    boolean result = FALSE;
    uint8 connIdx;
    connIdx = J1939Tp_TxChnlStatus[chnlIdx].connectListHead;
    while (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        if (txSduId == J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx)
        {
            result = TRUE;
            connIdx = J1939TP_CONST_NUMBER_255;
        }
        else
        {
            connIdx = J1939Tp_TxConnectionList[connIdx].next;
        }
    }
    return result;
}

/*check the channel full or not*/
FUNC(boolean, J1939TP_CODE) J1939Tp_IsTxChannelFull(uint8 chnlIdx, PduLengthType sduLen)
{
    boolean result;
    if ((boolean)TRUE == J1939Tp_PBCfgPtr->txChannels[chnlIdx].isGeneric)
    {
        /*generic channel can have multiple connection*/
        result = FALSE;
    }
    else
    {
        /*non-generic channel can have only one TP connection and
         * one direct connection*/
        if ((sduLen > J1939TP_CONST_NUMBER_8) && (0u == J1939Tp_TxChnlStatus[chnlIdx].tpConnNum))
        {
            result = FALSE;
        }
        else if (sduLen <= J1939TP_CONST_NUMBER_8)
        {
            /*direct */
            result = FALSE;
        }
        else
        {
            result = TRUE;
        }
    }
    return result;
}

/*get a new free TX connection to accept transmit request*/
FUNC(uint8, J1939TP_CODE)
J1939Tp_GetFreeTxConnection(
    uint8 J1939Tp_TxChanelIndex,
    P2CONST(J1939Tp_AddrInfoType, AUTOMATIC, J1939TP_APPL_DATA) addrInfoPtr)
{
    uint8 result = J1939TP_CONST_NUMBER_255;
    uint8 index;
    /* first check addr is exit */
    uint8 connIdx = J1939Tp_TxChnlStatus[J1939Tp_TxChanelIndex].connectListHead;
    boolean found = FALSE;
    for (index = 0; ((boolean)FALSE == found) && (connIdx < J1939TP_TX_CONNECTION_NUMBER_MAX)
                    && (index < J1939TP_TX_CONNECTION_NUMBER_MAX);
         index++)
    {
        if ((J1939TP_TX_CONNECTION_IDLE != J1939Tp_TxConnectionStatus[connIdx].state)
            && ((J1939TP_CONNECTION_BAM == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
                || (J1939TP_CONNECTION_CMDT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)))
        {
            /*Found a IDLE connection*/
            found = TRUE;
        }
        else
        {
            connIdx = J1939Tp_TxConnectionList[connIdx].next;
        }
        if (((boolean)TRUE == found)
            && ((J1939Tp_TxConnectionStatus[connIdx].commInfo.sa != addrInfoPtr->J1939Tp_Sa)
                || (J1939Tp_TxConnectionStatus[connIdx].commInfo.da != addrInfoPtr->J1939Tp_Da)
                || (J1939Tp_TxConnectionStatus[connIdx].commInfo.runType != addrInfoPtr->J1939Tp_runType)))
        {
            /*This is not the target connection. Search next connection*/
            found = FALSE;
        }
    }
    /*Cannot found the same connection. Return a free connection*/
    for (index = 0; (J1939TP_CONST_NUMBER_255 == result) && ((boolean)FALSE == found)
                    && (index < J1939TP_TX_CONNECTION_NUMBER_MAX);
         index++)
    {
        if ((J1939TP_CONST_NUMBER_255 == J1939Tp_TxConnectionList[index].next)
            && (J1939TP_CONST_NUMBER_255 == J1939Tp_TxConnectionList[index].previous)
            && (J1939TP_TX_CONNECTION_IDLE == J1939Tp_TxConnectionStatus[index].state))
        {
            result = index;
        }
    }
    /*Return 255 when no more free connection or same connection being found.*/
    /*In other cases, return a free connection*/
    return result;
}

/*Get address information through txSduId and SduLength*/
FUNC(void, J1939TP_CODE)
J1939Tp_TxCalcInfo(
    PduIdType txSduId,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) txInfoPtr,
    P2VAR(J1939Tp_AddrInfoType, AUTOMATIC, J1939TP_APPL_DATA) addrInfoPtr)
{
    uint8 chnlIdx = J1939Tp_PBCfgPtr->txSdus[txSduId].chnlIdx;
    addrInfoPtr->J1939Tp_Sa = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txSa;
    addrInfoPtr->J1939Tp_Da = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txDa;
    addrInfoPtr->J1939Tp_SduLen = (uint16)txInfoPtr->SduLength;
    if ((boolean)TRUE == J1939Tp_PBCfgPtr->txChannels[chnlIdx].isGeneric)
    {
        /*generic channel*/
        if (J1939Tp_PBCfgPtr->txSdus[txSduId].metaLen > J1939TP_META_SA_OFFSET)
        {
            /*get SA*/
            if (J1939TP_ADDRESS_NULL == addrInfoPtr->J1939Tp_Sa)
            {
                /*SA variable*/
                addrInfoPtr->J1939Tp_Sa = txInfoPtr->MetaDataPtr[J1939TP_META_SA_OFFSET];
            }
        }
        if (J1939Tp_PBCfgPtr->txSdus[txSduId].metaLen > J1939TP_META_DA_OFFSET)
        {
            /*get DA*/
            if (J1939TP_ADDRESS_NULL == addrInfoPtr->J1939Tp_Da)
            {
                /*DA variable*/
                addrInfoPtr->J1939Tp_Da = txInfoPtr->MetaDataPtr[J1939TP_META_DA_OFFSET];
            }
        }
        if (J1939Tp_PBCfgPtr->txSdus[txSduId].metaLen > J1939TP_META_PRI_OFFSET)
        {
            /*get priority*/
            addrInfoPtr->J1939Tp_Pri =
                (uint8)(txInfoPtr->MetaDataPtr[J1939TP_META_PRI_OFFSET] >> J1939TP_META_PRI_BIT_OFFSET);
        }
        /*processing type*/
        if (txInfoPtr->SduLength > J1939TP_CONST_NUMBER_8)
        {
            if (J1939TP_ADDRESS_GLOBAL == addrInfoPtr->J1939Tp_Da)
            {
                addrInfoPtr->J1939Tp_runType = J1939TP_CONNECTION_BAM;
            }
            else
            {
                addrInfoPtr->J1939Tp_runType = J1939TP_CONNECTION_CMDT;
            }
        }
        else
        {
            addrInfoPtr->J1939Tp_runType = J1939TP_CONNECTION_DIRECT;
        }
    }
    else
    {
        /*non-generic channel*/
        if (txInfoPtr->SduLength > J1939TP_CONST_NUMBER_8)
        {
            if (J1939TP_PROTOCOL_CMDT == J1939Tp_TxChnnelPCCfgs[chnlIdx].protocol)
            {
                addrInfoPtr->J1939Tp_runType = J1939TP_CONNECTION_CMDT;
            }
            else if (J1939TP_PROTOCOL_BAM == J1939Tp_TxChnnelPCCfgs[chnlIdx].protocol)
            {
                addrInfoPtr->J1939Tp_runType = J1939TP_CONNECTION_BAM;
            }
            else
            {
                /*error configuration*/
            }
        }
        else
        {
            addrInfoPtr->J1939Tp_runType = J1939TP_CONNECTION_DIRECT;
        }
    }
}
/*accept the transmit request by a specific TX connection*/
FUNC(void, J1939TP_CODE)
J1939Tp_AcceptTxRequest(
    PduIdType txSduId,
    uint8 connIdx,
    P2CONST(J1939Tp_AddrInfoType, AUTOMATIC, J1939TP_APPL_DATA) addrInfoPtr)
{
    uint8 chnlIdx;
    uint8 oldHead;
    uint8 pgnIdx;
    PduLengthType sduLen = addrInfoPtr->J1939Tp_SduLen;
    chnlIdx = J1939Tp_PBCfgPtr->txSdus[txSduId].chnlIdx;
    SchM_Enter_J1939Tp_TxConnectionStatus();
    /*put the connection into the channel*/
    oldHead = J1939Tp_TxChnlStatus[chnlIdx].connectListHead;
    J1939Tp_TxConnectionList[connIdx].next = oldHead;
    J1939Tp_TxChnlStatus[chnlIdx].connectListHead = connIdx;
    if (J1939TP_CONST_NUMBER_255 != oldHead)
    {
        J1939Tp_TxConnectionList[oldHead].previous = connIdx;
    }
    if ((J1939TP_CONNECTION_BAM == addrInfoPtr->J1939Tp_runType)
        || (J1939TP_CONNECTION_CMDT == addrInfoPtr->J1939Tp_runType))
    {
        /*connection for TP processing*/
        J1939Tp_TxChnlStatus[chnlIdx].tpConnNum++;
    }
    else
    {
        /*connection for direct processing*/
        J1939Tp_TxChnlStatus[chnlIdx].directConnNum++;
    }
    /*fill the connection status information*/
    J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_START;
    J1939Tp_TxConnectionStatus[connIdx].commInfo.chnlIdx = chnlIdx;
    J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo = J1939TP_CONST_NUMBER_1;
    pgnIdx = J1939Tp_PBCfgPtr->txSdus[txSduId].pgnIdx;
    J1939Tp_TxConnectionStatus[connIdx].commInfo.pgn = J1939Tp_TxChnnelPCCfgs[chnlIdx].txPgs[pgnIdx].pgn;
    J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx = txSduId;
    J1939Tp_TxConnectionStatus[connIdx].commInfo.totalLen = sduLen;
    J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket =
        (uint8)((sduLen + J1939TP_DT_PACKET_LEN - J1939TP_CONST_NUMBER_1) / J1939TP_DT_PACKET_LEN);
    J1939Tp_TxConnectionStatus[connIdx].commInfo.maxPackets = J1939Tp_TxChnnelPCCfgs[chnlIdx].txMaxBlockPackets;
    if (J1939Tp_TxConnectionStatus[connIdx].commInfo.maxPackets
        > J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket)
    {
        J1939Tp_TxConnectionStatus[connIdx].commInfo.maxPackets =
            J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket;
    }
    J1939Tp_TxConnectionStatus[connIdx].commInfo.sa = addrInfoPtr->J1939Tp_Sa;
    J1939Tp_TxConnectionStatus[connIdx].commInfo.da = addrInfoPtr->J1939Tp_Da;
    J1939Tp_TxConnectionStatus[connIdx].commInfo.prio = addrInfoPtr->J1939Tp_Pri;
    J1939Tp_TxConnectionStatus[connIdx].commInfo.runType = addrInfoPtr->J1939Tp_runType;
    SchM_Exit_J1939Tp_TxConnectionStatus();
}

#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
/*cancel the transmitting SDU in channel*/
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CancelTransmittingChnlSdu(uint8 chnlIdx, PduIdType txSduId)
{
    Std_ReturnType result = E_OK;
    uint8 connIdx;
    /*get the TX connection of SDU*/
    connIdx = J1939Tp_GetTxConnByChnlSdu(chnlIdx, txSduId);
    if (J1939TP_CONST_NUMBER_255 == connIdx)
    {
        result = E_NOT_OK;
    }
    else if (J1939TP_CONNECTION_DIRECT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
    {
        /*currently a direct frame is transmitted*/
        result = E_NOT_OK;
    }
    else if (
        (J1939TP_TX_CONNECTION_END == J1939Tp_TxConnectionStatus[connIdx].state)
        && (J1939TP_CONNECTION_BAM == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType))
    {
        /*last TP.DT frame has already been transmitted during BAM transmission*/
        result = E_NOT_OK;
    }
    else if (
        (J1939TP_TX_CONNECTION_ACK_RECEIVED == J1939Tp_TxConnectionStatus[connIdx].state)
        && (J1939TP_CONNECTION_CMDT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType))
    {
        /*TP.CM_EOMAck frame has already been received during CMDT transmission*/
        result = E_NOT_OK;
    }
    else
    {
        /*cancel the transmitting and release the connection*/
        J1939Tp_AbortTransmission(connIdx, J1939TP_CM_ABRT_REASON_2);
    }
    return result;
}
#endif

/*check and filter the received TP.CM_XXX of CMDT connection for TX channel*/
FUNC(boolean, J1939TP_CODE)
J1939Tp_FilterRxCmTxChnl(uint8 chnlIdx, P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr)
{
    boolean toContinue = FALSE;
    if (chnlIdx < J1939TP_TX_CHANNEL_NUMBER_MAX)
    {
        toContinue = TRUE;
#if (0U < J1939TP_META_SA_OFFSET)
        if (metaInfoPtr->SduLength > J1939TP_META_SA_OFFSET)
#endif /* 0U < J1939TP_META_SA_OFFSET */
        {
            if (metaInfoPtr->SduLength <= J1939TP_META_DA_OFFSET)
            {
                /*no DA information in PDU data, set meta as the  channel SA Address
                 * for CMDT transmitting*/
                metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txSa;
                metaInfoPtr->SduLength = J1939TP_META_DA_OFFSET + J1939TP_CONST_NUMBER_1;
            }
        }
#if (0U < J1939TP_META_SA_OFFSET)
        else
        {
            /*no meta data for PDU, set meta data with channel's DA/SA*/
            metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txDa;
            metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txSa;
            metaInfoPtr->SduLength = J1939TP_META_DA_OFFSET + J1939TP_CONST_NUMBER_1;
        }
#endif /* 0U < J1939TP_META_SA_OFFSET */
        /*check address and channel configuration*/
        if (J1939TP_ADDRESS_GLOBAL == metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET])
        {
            /*DA of PDU must not be global for CMDT transmitting*/
            toContinue = FALSE;
        }
        else if ((boolean)FALSE == J1939Tp_PBCfgPtr->txChannels[chnlIdx].isGeneric)
        {
            if (J1939TP_PROTOCOL_CMDT == J1939Tp_TxChnnelPCCfgs[chnlIdx].protocol)
            {
                if ((J1939Tp_PBCfgPtr->txChannels[chnlIdx].txSa != metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET])
                    || (J1939Tp_PBCfgPtr->txChannels[chnlIdx].txDa != metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET]))
                {
                    /*address not match*/
                    toContinue = FALSE;
                }
            }
            else
            {
                /*not a CMDT TX channel*/
                toContinue = FALSE;
            }
        }
        else
        { /*generic TX channel*/
            if (J1939TP_PROTOCOL_BAM == J1939Tp_TxChnnelPCCfgs[chnlIdx].protocol)
            {
                /*not a CMDT support TX channel*/
                toContinue = FALSE;
            }
            else
            {
                /*check address matching*/
                if (((J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->txChannels[chnlIdx].txSa)
                     && (metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] != J1939Tp_PBCfgPtr->txChannels[chnlIdx].txSa))
                    || ((J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->txChannels[chnlIdx].txDa)
                        && (metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET]
                            != J1939Tp_PBCfgPtr->txChannels[chnlIdx].txDa)))
                {
                    /*address not match*/
                    toContinue = FALSE;
                }
            }
        }
    }
    return toContinue;
}

/*handle TP.CM_CTS reception for TX channel*/
FUNC(void, J1939TP_CODE)
J1939Tp_HandleCmCtsReception(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr)
{
    uint8 rxBS;
    uint8 nextPacket;
    uint32 pgn;
    uint8 connIdx;
    PduIdType txSduIdx;
#if (J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON)
    uint8 retryPkNum;
#endif
    /*get PGN from TP.CM_CTS PDU data*/
    pgn = dataInfoPtr->SduDataPtr[J1939TP_CM_CTS_PGN_LSB];
    pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_CTS_PGN_MID]) << J1939TP_CONST_NUMBER_8) | pgn);
    pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_CTS_PGN_MSB]) << J1939TP_CONST_NUMBER_16) | pgn);
    /*try to get the connection of channel with meta data information and PGN*/
    connIdx = J1939Tp_GetTxTpConnByRxMetaPgn(chnlIdx, metaInfoPtr, pgn);
    if ((J1939TP_CONST_NUMBER_255 != connIdx)
        && (J1939TP_CONNECTION_CMDT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
        && (J1939TP_TX_CONNECTION_BLOCK_V4FC == J1939Tp_TxConnectionStatus[connIdx].state))
    {
        /*connection found, check and handle CTS*/
        nextPacket = dataInfoPtr->SduDataPtr[J1939TP_CM_CTS_NEXT_PACKET_NUM];
        txSduIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx;
        /*get the BS in CTS*/
        rxBS = dataInfoPtr->SduDataPtr[J1939TP_CM_CTS_MSG_PACKET_NUM];
        if (0u == rxBS)
        {
            SchM_Enter_J1939Tp_TxConnectionStatus();
            /*a CTS request to wait for another CTS before sending data*/
            /*start the timer T4 for the first CTS received*/
            if ((boolean)FALSE == J1939Tp_TxConnectionStatus[connIdx].commInfo.ctsWTUsed)
            {
                /*start timer T4*/
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_T4;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_T4;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.ctsWTUsed = TRUE;
            }
            SchM_Exit_J1939Tp_TxConnectionStatus();
        }
        else if (
            (rxBS <= J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket)
            && (nextPacket == J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo))
        {
            SchM_Enter_J1939Tp_TxConnectionStatus();
            /*set connection state to continue a new block for
             * transmitting DT packets*/
            J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_RQST_BUF;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.currrentBS = rxBS;
            if (rxBS > J1939Tp_TxConnectionStatus[connIdx].commInfo.maxPackets)
            {
                J1939Tp_TxConnectionStatus[connIdx].commInfo.maxPackets = rxBS;
            }
            J1939Tp_TxConnectionStatus[connIdx].commInfo.pkCntInBlock = 0;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TR;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_TR;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.ctsWTUsed = FALSE;
            J1939Tp_TxConnectionStatus[connIdx].retryCnt = 0;
            SchM_Exit_J1939Tp_TxConnectionStatus();
        }
#if (J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON)
        else if (
            ((boolean)TRUE == J1939Tp_TxChnnelPCCfgs[chnlIdx].txRetrySupport)
            && (nextPacket < J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo)
            && (nextPacket
                >= (J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo
                    - J1939Tp_TxConnectionStatus[connIdx].commInfo.pkCntInBlock)))
        {
            SchM_Enter_J1939Tp_TxConnectionStatus();
            /*retry supported, and the request packet number is valid*/
            /*update the next packet to send, and re-start time TR*/
            J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_BLOCK_TRANSMITTING;
            retryPkNum = J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo - nextPacket;
            J1939Tp_TxConnectionStatus[connIdx].retryCnt = (PduLengthType)(retryPkNum * J1939TP_DT_PACKET_LEN);
            J1939Tp_TxConnectionStatus[connIdx].commInfo.pkCntInBlock =
                J1939Tp_TxConnectionStatus[connIdx].commInfo.pkCntInBlock - retryPkNum;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo = nextPacket;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TR;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_TR;
            SchM_Exit_J1939Tp_TxConnectionStatus();
        }
#endif /*J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON*/
        else
        {
            /*retry not supported, or the retry packet number is not valid,
             * abort the transmitting with reason FF*/
            J1939Tp_AbortTransmission(connIdx, J1939TP_CM_ABRT_REASON_FF);
            /*notify upper module*/
            PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
        }
    } /*J1939TP_CONST_NUMBER_255 != connIdx and is an expected CTS*/
    else if (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        /*an unexpected CTS for the current PG transmitting*/
        txSduIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx;
        J1939Tp_AbortTransmission(connIdx, J1939TP_CM_ABRT_REASON_4);
        /*notify upper module*/
        PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
    }
    else
    {
        /*not matched CTS*/
    }
}

/*handle TP.CM_EndOfMsgAck for TX channel*/
FUNC(void, J1939TP_CODE)
J1939Tp_HandleCmEndAckReception(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr)
{
    uint8 connIdx;
    uint8 totalPacket;
    uint16 totalLen;
    uint32 pgn;
    PduIdType txSduIdx;
    P2VAR(J1939Tp_TxConnectionStatusType, AUTOMATIC, AUTOMATIC) TxConnectionStatusPtr;
    /*get PGN from TM.CM_ENDOfMsgACK packet*/
    pgn = dataInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_PGN_LSB];
    pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_PGN_MID]) << J1939TP_CONST_NUMBER_8) | pgn);
    pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_PGN_MSB]) << J1939TP_CONST_NUMBER_16) | pgn);
    /*try to find whether there is connection transmitting the same PGN with
     * the same SA/DA address*/
    connIdx = J1939Tp_GetTxTpConnByRxMetaPgn(chnlIdx, metaInfoPtr, pgn);
    if (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        TxConnectionStatusPtr = &(J1939Tp_TxConnectionStatus[connIdx]);
        if (J1939TP_CONNECTION_CMDT == TxConnectionStatusPtr->commInfo.runType)
        {
            /*a connection is transmitting the same PGN*/
            /*get the information in END of MSG ACK packet*/
            totalPacket = dataInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_MSG_PACKET_NUM];
            totalLen = dataInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_MSG_SIZE_LSB];
            totalLen =
                (uint16)((uint16)(dataInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_MSG_SIZE_MSB]) << J1939TP_CONST_NUMBER_8)
                | totalLen;
            if ((J1939TP_TX_CONNECTION_END == TxConnectionStatusPtr->state)
                && (totalLen == TxConnectionStatusPtr->commInfo.totalLen)
                && (totalPacket == TxConnectionStatusPtr->commInfo.totalPacket))
            {
                SchM_Enter_J1939Tp_TxConnectionStatus();
                /*update connection state*/
                /*stop timer T3*/
                TxConnectionStatusPtr->commInfo.timerCnt = 0;
                TxConnectionStatusPtr->state = J1939TP_TX_CONNECTION_ACK_RECEIVED;
                SchM_Exit_J1939Tp_TxConnectionStatus();
            }
            else
            {
                /* If the TP.CM_ENDACK message is detected during CMDT transmission, it is ignored */
                if ((J1939TP_TX_CONNECTION_BLOCK_V4FC != J1939Tp_TxConnectionStatus[connIdx].state)
                    && (J1939TP_TX_CONNECTION_BLOCK_TRANSMITTING != J1939Tp_TxConnectionStatus[connIdx].state)
                    && (J1939TP_TX_CONNECTION_RQST_BUF != J1939Tp_TxConnectionStatus[connIdx].state))
                {
                    /*invalid END of MSG ACK, stop connection and notify upper module*/
                    txSduIdx = TxConnectionStatusPtr->commInfo.sduIdx;
                    /*stop the connection*/
                    J1939Tp_StopTxConnection(connIdx);
                    /*notify upper module*/
                    PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
                }
            }
        }
    }
}

/*handle TP.CM_ABRT reception for TX channel*/
FUNC(boolean, J1939TP_CODE)
J1939Tp_HandleRxCmAbrtTxChnl(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr)
{
    boolean toContinue = TRUE;
    uint8 connIdx;
    uint32 pgn;
    PduIdType txSduIdx;
    /*get the pgn from Tp.CM_ABRT packet*/
    pgn = dataInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_LSB];
    pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_MID]) << J1939TP_CONST_NUMBER_8) | pgn);
    pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_MSB]) << J1939TP_CONST_NUMBER_16) | pgn);
    /*try to find whether there is a connection in processing for transmitting
     * the same PGN with the same SA/DA*/
    connIdx = J1939Tp_GetTxTpConnByRxMetaPgn(chnlIdx, metaInfoPtr, pgn);
    if ((J1939TP_CONST_NUMBER_255 != connIdx)
        && (J1939TP_CONNECTION_CMDT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType))
    {
        /*connection for the PGN transmitting found, stop the transmitting and
         * notify upper module*/
        txSduIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx;
        /*stop the connection*/
        J1939Tp_StopTxConnection(connIdx);
        /*notify upper layer*/
        PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
        toContinue = FALSE;
    }
    return toContinue;
}

/*try to handle TX channel TP.CM_XX confirmation*/
FUNC(boolean, J1939TP_CODE) J1939Tp_HandleCmCfmTxChnl(uint8 chnlIdx)
{
    boolean toContinue = TRUE;
    uint8 connIdx;
    boolean found = FALSE;
    /*iterate the connection for channel to check if it is waiting for a
     * confirmation for TP.CM_XX, TP.CM_RTS for CMDT, TP.CM_BAM for BAM*/
    connIdx = J1939Tp_TxChnlStatus[chnlIdx].connectListHead;
    while (((boolean)FALSE == found) && (J1939TP_CONST_NUMBER_255 != connIdx))
    {
        /*confirmation for CMDT connection, TP.CM_RTS*/
        if (J1939TP_TX_CONNECTION_V4_RTS_BAM_CFM == J1939Tp_TxConnectionStatus[connIdx].state)
        {
            found = TRUE;
        }
        else
        {
            connIdx = J1939Tp_TxConnectionList[connIdx].next;
        }
    }
    if ((boolean)TRUE == found)
    {
        SchM_Enter_J1939Tp_TxConnectionStatus();
        toContinue = FALSE;
        /*a connection found, handle the confirmation for it*/
        if (J1939TP_CONNECTION_CMDT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
        {
            /*confirmation for CMDT connection, TP.CM_RTS*/
            /*set connection state to waiting for TP.CM_CTS from receiver,
             * start timer T3*/
            J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_BLOCK_V4FC;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_T3;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_T3;
        }
        else
        {
            /*confirmation for BAM connection, TP.CM_BAM*/
            /*set connection state to transmitting DT, start timer TR*/
            J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_BLOCK_TRANSMITTING;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TR;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_TR;
        }
        SchM_Exit_J1939Tp_TxConnectionStatus();
    }
    return toContinue;
}

/*try to handle TX channel TP.DT confirmation*/
FUNC(boolean, J1939TP_CODE) J1939Tp_HandleDtCfmTxChnl(uint8 chnlIdx)
{
    boolean toContinue = TRUE;
    uint8 connIdx;
    boolean found = FALSE;
    /*iterate the connection list of the channel, check if there is a connection
     * waiting for confirmation of TP.DT packet*/
    connIdx = J1939Tp_TxChnlStatus[chnlIdx].connectListHead;
    while (((boolean)FALSE == found) && (J1939TP_CONST_NUMBER_255 != connIdx))
    {
        if ((J1939TP_TX_CONNECTION_BLOCK_V4CFM == J1939Tp_TxConnectionStatus[connIdx].state)
            && ((J1939TP_CONNECTION_BAM == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
                || (J1939TP_CONNECTION_CMDT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)))
        {
            found = TRUE;
        }
        else
        {
            connIdx = J1939Tp_TxConnectionList[connIdx].next;
        }
    }
    if ((boolean)TRUE == found)
    {
        SchM_Enter_J1939Tp_TxConnectionStatus();
        toContinue = FALSE;
        /*stop timer and increase the packet number counter in current block*/
        J1939Tp_TxConnectionStatus[connIdx].commInfo.pkCntInBlock++;
        J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = 0;
        /*a connection found, handle the confirmation for it*/
        if (J1939TP_CONNECTION_CMDT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
        {
            /*confirmation of TP.DT for CMDT connection*/
            if (J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo
                == J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket)
            {
                /*the last packet of all the data confirmed*/
                /*set the state of connection to waiting for TP.CM_ENDOfMsgACK,
                 * start timer T3*/
                J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_END;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_T3;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_T3;
            }
            else if (
                J1939Tp_TxConnectionStatus[connIdx].commInfo.pkCntInBlock
                == J1939Tp_TxConnectionStatus[connIdx].commInfo.currrentBS)
            {
                /*the last packet of the current block confirmed*/
                /*set the state of connection to waiting for another TP.CTS,
                 * start timer T3*/
                J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_BLOCK_V4FC;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_T3;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_T3;
            }
            else
            {
                /*the other DT packet confirmed*/
                /*start another DT transmitting*/
                J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_BLOCK_TRANSMITTING;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TR;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_TR;
            }
        } /*CMDT connection*/
        else
        {
            /*confirmation of TP.DT for BAM connection*/
            if (J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo
                == J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket)
            {
                /*whole SDU transmitted*/
                J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_END;
            }
            else
            {
                /*start another DT transmitting*/
                J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_BLOCK_TRANSMITTING;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TR;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_TR;
            }
        }
        /*update next packet number to send*/
        J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo++;
        SchM_Exit_J1939Tp_TxConnectionStatus();
    }
    return toContinue;
}

/*try to handle TX channel direct NPDU confirmation*/
FUNC(boolean, J1939TP_CODE) J1939Tp_HandleDirectCfmTxChnl(uint8 chnlIdx, PduIdType txNPduId)
{
    boolean toContinue = TRUE;
    uint8 connIdx;
    uint32 pgn;
    Std_ReturnType ret;
    boolean found = FALSE;
    /*get PGN of the direct NPDU*/
    ret = J1939Tp_GetPgnByChnlTxDirectNPduId(txNPduId, &pgn);
    if (E_OK == ret)
    {
        /*iterate the connection list of channel for checking if a direct
         * connection waiting for Direct confirmation*/
        connIdx = J1939Tp_TxChnlStatus[chnlIdx].connectListHead;
        while (((boolean)FALSE == found) && (J1939TP_CONST_NUMBER_255 != connIdx))
        {
            if ((J1939TP_TX_CONNECTION_BLOCK_V4CFM == J1939Tp_TxConnectionStatus[connIdx].state)
                && (J1939TP_CONNECTION_DIRECT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
                && (pgn == J1939Tp_TxConnectionStatus[connIdx].commInfo.pgn))
            {
                found = TRUE;
            }
            else
            {
                connIdx = J1939Tp_TxConnectionList[connIdx].next;
            }
        }
        if ((boolean)TRUE == found)
        {
            /*a connection found, handle the confirmation for it*/
            toContinue = FALSE;
            SchM_Enter_J1939Tp_TxConnectionStatus();
            /*stop timer and set state to END*/
            J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_END;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = 0;
            SchM_Exit_J1939Tp_TxConnectionStatus();
        }
    }
    return toContinue;
}

/*main function for transmitting of channels*/
FUNC(void, J1939TP_CODE) J1939Tp_MainFunctionTx(void)
{
    uint8 chnlIdx;
    /*iteration and handle every transmitting channel*/
    for (chnlIdx = 0; chnlIdx < J1939TP_TX_CHANNEL_NUMBER_MAX; chnlIdx++)
    {
        if (J1939TP_CONST_NUMBER_255 != J1939Tp_TxChnlStatus[chnlIdx].connectListHead)
        {
            /*there is connection in processing state*/
            J1939Tp_HandleTxChnlTxConnection(chnlIdx);
        }
    }
}

/************development checking functions*************/
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*check PB configuration validation for TX channel*/
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CheckTxChannelPBCfg(P2CONST(J1939Tp_ConfigType, AUTOMATIC, J1939TP_APPL_DATA) configPtr)
{
    Std_ReturnType result = E_OK;
    uint8 chnlIdx;
    uint8 index;
    for (chnlIdx = 0; (chnlIdx < J1939TP_TX_CHANNEL_NUMBER_MAX) && (E_OK == result); chnlIdx++)
    {
        if ((boolean)FALSE == configPtr->txChannels[chnlIdx].isGeneric)
        {
            /*non-generic channel, SA/DA both must be specific address value*/
            if ((J1939TP_ADDRESS_NULL == configPtr->txChannels[chnlIdx].txDa)
                || (J1939TP_ADDRESS_NULL == configPtr->txChannels[chnlIdx].txSa)
                || (J1939TP_PROTOCOL_NONE == J1939Tp_TxChnnelPCCfgs[chnlIdx].protocol))
            {
                result = E_NOT_OK;
            }
            else
            {
                /*check NPDU and SDU configuration of this channel*/
                for (index = 0; (index < J1939TP_TX_SDU_NUMBER_MAX) && (E_OK == result); index++)
                {
                    if (configPtr->txSdus[index].chnlIdx == chnlIdx)
                    {
                        if ((configPtr->txSdus[index].metaLen > J1939TP_META_SA_OFFSET)
                            && (J1939TP_ADDRESS_NULL != configPtr->txSdus[index].sa)
                            && (configPtr->txChannels[chnlIdx].txSa != configPtr->txSdus[index].sa))
                        {
                            result = E_NOT_OK;
                        }
                        if ((configPtr->txSdus[index].metaLen > J1939TP_META_DA_OFFSET)
                            && (J1939TP_ADDRESS_NULL != configPtr->txSdus[index].da)
                            && (configPtr->txChannels[chnlIdx].txDa != configPtr->txSdus[index].da))
                        {
                            result = E_NOT_OK;
                        }
                    }
                }
            }
        }
        else
        {
            /*check PB configuration validation for generic TX channel*/
            result = J1939Tp_CheckGenericTxChannelPBCfg(configPtr, chnlIdx);
        }
    }
    return result;
}

/*check parameter of API J1939Tp_Transmit*/
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CheckTransmitParameter(PduIdType txSduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) txInfoPtr)
{
    Std_ReturnType result = E_OK;
    uint8 chnlIdx;
    uint8 pgnIdx;
    if (J1939TP_OFF == J1939Tp_ModuleState)
    {
        /*report DET error*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_TRANSMIT,
            J1939TP_E_UNINIT);
        result = E_NOT_OK;
    }
    else if (
        (txSduId >= J1939TP_TX_SDU_NUMBER_MAX)
        || (J1939Tp_PBCfgPtr->txSdus[txSduId].chnlIdx >= J1939TP_TX_CHANNEL_NUMBER_MAX))
    {
        /*report DET error*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_TRANSMIT,
            J1939TP_E_INVALID_PDU_SDU_ID);
        result = E_NOT_OK;
    }
    else if (
        (NULL_PTR == txInfoPtr)
        || ((J1939Tp_PBCfgPtr->txSdus[txSduId].metaLen > 0u) && (NULL_PTR == txInfoPtr->MetaDataPtr)))
    {
        /*report DET error*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_TRANSMIT,
            J1939TP_E_PARAM_POINTER);
        result = E_NOT_OK;
    }
    else
    {
        /*check meta data match or not*/
        /*SA check*/
        if ((J1939Tp_PBCfgPtr->txSdus[txSduId].metaLen > J1939TP_META_SA_OFFSET)
            && (J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->txSdus[txSduId].sa)
            && (J1939Tp_PBCfgPtr->txSdus[txSduId].sa != txInfoPtr->MetaDataPtr[J1939TP_META_SA_OFFSET]))
        {
            result = E_NOT_OK;
        }
        /*DA check*/
        if ((J1939Tp_PBCfgPtr->txSdus[txSduId].metaLen > J1939TP_META_DA_OFFSET)
            && (J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->txSdus[txSduId].da)
            && (J1939Tp_PBCfgPtr->txSdus[txSduId].da != txInfoPtr->MetaDataPtr[J1939TP_META_DA_OFFSET]))
        {
            result = E_NOT_OK;
        }
        /*check transmitting length and configuration*/
        pgnIdx = J1939Tp_PBCfgPtr->txSdus[txSduId].pgnIdx;
        chnlIdx = J1939Tp_PBCfgPtr->txSdus[txSduId].chnlIdx;
        if (((boolean)FALSE == J1939Tp_TxChnnelPCCfgs[chnlIdx].txPgs[pgnIdx].dynLen)
            && (txInfoPtr->SduLength <= J1939TP_CONST_NUMBER_8))
        {
            result = E_NOT_OK;
        }
        if (E_OK != result)
        {
            /*report DET error*/
            (void)Det_ReportRuntimeError(
                J1939TP_MODULE_ID,
                J1939TP_INSTANCE_ID,
                J1939TP_SERVICE_ID_TRANSMIT,
                J1939TP_E_INVALID_PDU_SDU_ID);
        }
    }
    return result;
}

#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
/*check parameter of API J1939Tp_CancelTransmit*/
FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckCancelTransmitParameter(PduIdType txSduId)
{
    Std_ReturnType result = E_OK;
    if (J1939TP_OFF == J1939Tp_ModuleState)
    {
        /*report DET error*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_CANCEL_TRANSMIT,
            J1939TP_E_UNINIT);
        result = E_NOT_OK;
    }
    else if (
        (txSduId >= J1939TP_TX_SDU_NUMBER_MAX)
        || (J1939Tp_PBCfgPtr->txSdus[txSduId].chnlIdx >= J1939TP_TX_CHANNEL_NUMBER_MAX))
    {
        /*report DET error*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_CANCEL_TRANSMIT,
            J1939TP_E_INVALID_PDU_SDU_ID);
        result = E_NOT_OK;
    }
    else if ((boolean)FALSE == J1939Tp_TxChnnelPCCfgs[J1939Tp_PBCfgPtr->txSdus[txSduId].chnlIdx].txCanCellSupport)
    {
        /*report DET error*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_CANCEL_TRANSMIT,
            J1939TP_E_INVALID_PDU_SDU_ID);
        result = E_NOT_OK;
    }
    else
    {
        /*ok*/
    }
    return result;
}
#endif

/*check received TP.CM_CTS*/
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CheckTpCmCTS(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    Std_ReturnType result = E_OK;
    uint8 chnlIdx;
    uint32 pgn;
    boolean found;
    /*get pgn from frame data*/
    pgn = pduInfoPtr->SduDataPtr[J1939TP_CM_CTS_PGN_LSB];
    pgn = (uint32)(((uint32)(pduInfoPtr->SduDataPtr[J1939TP_CM_CTS_PGN_MID]) << J1939TP_CONST_NUMBER_8) | pgn);
    pgn = (uint32)(((uint32)(pduInfoPtr->SduDataPtr[J1939TP_CM_CTS_PGN_MSB]) << J1939TP_CONST_NUMBER_16) | pgn);
    
    /*TP.CM_CTS received by TX channel*/
    #if (J1939TP_RX_NPDU_NUMBER_MAX > 0)
    chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].txChannel;
    if (chnlIdx >= J1939TP_TX_CHANNEL_NUMBER_MAX)
    {
        /*invalid channel NPDU relate configure*/
        result = E_NOT_OK;
    }
    else
    #endif
    {
        /*check the PGN support by channel or not*/
        found = J1939Tp_TxPgnSupportByChnl(chnlIdx, pgn);
        if ((boolean)FALSE == found)
        {
            /*unexpected PGN in TP.CM_CTS*/
            (void)Det_ReportRuntimeError(
                J1939TP_MODULE_ID,
                J1939TP_INSTANCE_ID,
                J1939TP_SERVICE_ID_RXINDICATION,
                J1939TP_E_INVALID_PGN);
            result = E_NOT_OK;
        }
    }
    return result;
}

/*check received TP.CM_ENDACK*/
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CheckTpCmACK(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    Std_ReturnType result = E_OK;
    uint8 chnlIdx;
    uint32 pgn;
    uint16 totalLen;
    uint8 totalPacket;
    boolean found;
    /*END ACK received by TX channel*/
    #if (J1939TP_RX_NPDU_NUMBER_MAX > 0)
    chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].txChannel;
    if (chnlIdx >= J1939TP_TX_CHANNEL_NUMBER_MAX)
    {
        /*invalid NPDU channel relation configure*/
        result = E_NOT_OK;
    }
    else
    #endif
    {
        /*get pgn from frame data*/
        pgn = pduInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_PGN_LSB];
        pgn = (uint32)(((uint32)(pduInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_PGN_MID]) << J1939TP_CONST_NUMBER_8) | pgn);
        pgn = (uint32)(((uint32)(pduInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_PGN_MSB]) << J1939TP_CONST_NUMBER_16) | pgn);
        /*get total message length*/
        totalLen = pduInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_MSG_SIZE_LSB];
        totalLen = (uint16)((uint16)(pduInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_MSG_SIZE_MSB]) << J1939TP_CONST_NUMBER_8)
                   | totalLen;
        /*get total packets*/
        totalPacket = pduInfoPtr->SduDataPtr[J1939TP_CM_ENDACK_MSG_PACKET_NUM];
        if ((totalLen <= J1939TP_CONST_NUMBER_8) || (totalLen > J1939TP_PG_LEN_MAX))
        {
            /*invalid message length*/
            result = E_NOT_OK;
        }
        else if (
            totalPacket != (uint8)((totalLen + J1939TP_DT_PACKET_LEN - J1939TP_CONST_NUMBER_1) / J1939TP_DT_PACKET_LEN))
        {
            /*invalid total number of packets*/
            result = E_NOT_OK;
        }
        else
        {
            /*check the PGN supported by the channel*/
            found = J1939Tp_TxPgnSupportByChnl(chnlIdx, pgn);
            if ((boolean)FALSE == found)
            {
                /*PGN not supported*/
                result = E_NOT_OK;
            }
        }
    }
    return result;
}

/*check the PGN support by channel or not*/
FUNC(boolean, J1939TP_CODE)
J1939Tp_TxPgnSupportByChnl(uint8 chnlIdx, uint32 pgn)
{
    boolean found = FALSE;
    uint8 index;
    uint8 numOfPg;
    P2CONST(J1939Tp_PgPCCfgType, AUTOMATIC, J1939TP_CONST_UNSPECIFIED) pgCfgPtr;
    numOfPg = J1939Tp_TxChnnelPCCfgs[chnlIdx].numOfPg;
    pgCfgPtr = J1939Tp_TxChnnelPCCfgs[chnlIdx].txPgs;
    for (index = 0; (index < numOfPg) && ((boolean)FALSE == found); index++)
    {
        if (pgn == pgCfgPtr[index].pgn)
        {
            found = TRUE;
        }
    }
    return found;
}

#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/

#define J1939TP_STOP_SEC_CODE
#include "J1939Tp_MemMap.h"

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
#define J1939TP_START_SEC_CODE
#include "J1939Tp_MemMap.h"
/*release TX connection*/
static FUNC(void, J1939TP_CODE) J1939Tp_ReleaseTxConnection(uint8 connectionIdx)
{
    /*connection not in used list for channel*/
    J1939Tp_TxConnectionList[connectionIdx].next = J1939TP_CONST_NUMBER_255;
    J1939Tp_TxConnectionList[connectionIdx].previous = J1939TP_CONST_NUMBER_255;
    /*initialize connection runtime status information*/
    J1939Tp_TxConnectionStatus[connectionIdx].state = J1939TP_TX_CONNECTION_IDLE;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.chnlIdx = J1939TP_CONST_NUMBER_255;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.currrentBS = 0;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.da = J1939TP_ADDRESS_NULL;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.nextPacketNo = 0;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.runType = J1939TP_CONNECTION_NONE;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.sa = J1939TP_ADDRESS_NULL;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.sduIdx = J1939TP_COMSTACK_PDUID_INVALID;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.totalLen = 0;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.pkCntInBlock = 0;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.totalPacket = 0;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.maxPackets = 0;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.pgn = 0;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.prio = J1939TP_PRIO_DEFAULT;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.timerType = J1939TP_TIMER_NONE;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.timerCnt = 0;
    J1939Tp_TxConnectionStatus[connectionIdx].commInfo.ctsWTUsed = FALSE;
    J1939Tp_TxConnectionStatus[connectionIdx].retryCnt = 0;
}
#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
/*get the TX connection of SDU*/
static FUNC(uint8, J1939TP_CODE) J1939Tp_GetTxConnByChnlSdu(uint8 chnlIdx, PduIdType txSduId)
{
    uint8 connIdx;
    uint8 result = J1939TP_CONST_NUMBER_255;
    connIdx = J1939Tp_TxChnlStatus[chnlIdx].connectListHead;
    while (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        if (txSduId == J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx)
        {
            result = connIdx;
            connIdx = J1939TP_CONST_NUMBER_255;
        }
        else
        {
            connIdx = J1939Tp_TxConnectionList[connIdx].next;
        }
    }
    return result;
}
#endif

/*Get TX connection of channel with meta data information and PGN*/
static FUNC(uint8, J1939TP_CODE)
    J1939Tp_GetTxTpConnByRxMetaPgn(uint8 chnlIdx, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr, uint32 pgn)
{
    uint8 result = J1939TP_CONST_NUMBER_255;
    uint8 connIdx;
    /*iterate the connections of the specific TX channel*/
    connIdx = J1939Tp_TxChnlStatus[chnlIdx].connectListHead;
    while ((connIdx != J1939TP_CONST_NUMBER_255) && (J1939TP_CONST_NUMBER_255 == result))
    {
        if (((J1939TP_CONNECTION_CMDT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
             || (J1939TP_CONNECTION_BAM == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType))
            && (metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] == J1939Tp_TxConnectionStatus[connIdx].commInfo.sa)
            && (metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] == J1939Tp_TxConnectionStatus[connIdx].commInfo.da)
            && (pgn == J1939Tp_TxConnectionStatus[connIdx].commInfo.pgn))
        {
            result = connIdx;
        }
        else
        {
            /*move to next connection*/
            connIdx = J1939Tp_TxConnectionList[connIdx].next;
        }
    }
    return result;
}

/*stop the TX connection, release the connection and disconnect from channel*/
static FUNC(void, J1939TP_CODE) J1939Tp_StopTxConnection(uint8 connIdx)
{
    uint8 chnlIdx;
    uint8 connPre;
    uint8 connNext;
    J1939Tp_ConnectionRunTypeType connType;
    SchM_Enter_J1939Tp_TxConnectionStatus();
    chnlIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.chnlIdx;
    /*release connection*/
    connPre = J1939Tp_TxConnectionList[connIdx].previous;
    connNext = J1939Tp_TxConnectionList[connIdx].next;
    connType = J1939Tp_TxConnectionStatus[connIdx].commInfo.runType;
    J1939Tp_ReleaseTxConnection(connIdx);
    /*update channel connection list*/
    if (J1939TP_CONST_NUMBER_255 == connPre)
    {
        /*it is the head of list*/
        J1939Tp_TxChnlStatus[chnlIdx].connectListHead = connNext;
    }
    else
    {
        J1939Tp_TxConnectionList[connPre].next = connNext;
    }
    if (J1939TP_CONST_NUMBER_255 != connNext)
    {
        /*not the last one*/
        J1939Tp_TxConnectionList[connNext].previous = connPre;
    }
    if (J1939TP_CONNECTION_DIRECT == connType)
    {
        J1939Tp_TxChnlStatus[chnlIdx].directConnNum--;
    }
    else
    {
        J1939Tp_TxChnlStatus[chnlIdx].tpConnNum--;
    }
    SchM_Exit_J1939Tp_TxConnectionStatus();
}

/*Abort the transmission processing in the specific TX connection*/
static FUNC(void, J1939TP_CODE) J1939Tp_AbortTransmission(uint8 connIdx, uint8 reason)
{
    uint8 chnlIdx;
    uint32 pgn;
    uint8 abrtPgData[J1939TP_CONST_NUMBER_8];
    uint8 metaData[J1939TP_META_LEN_MAX];
    PduInfoType abrtPgInfo;
    PduIdType txCmNpduIdx;
    chnlIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.chnlIdx;
    pgn = J1939Tp_TxConnectionStatus[connIdx].commInfo.pgn;
    if (J1939TP_CONNECTION_CMDT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
    {
        /*abort the TX CMDT connection, send TP.CM_ABRT*/
        txCmNpduIdx = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txCmNpduIdx;
        abrtPgInfo.SduDataPtr = abrtPgData;
        abrtPgInfo.MetaDataPtr = metaData;
        abrtPgInfo.SduLength = (PduLengthType)J1939TP_CONST_NUMBER_8;
        /*construct TP.CM_ABRT data information*/
        abrtPgData[J1939TP_CM_CTRL_BYTE_OFFSET] = J1939TP_CM_CTRL_BYTE_ABRT;
        abrtPgData[J1939TP_CM_ABRT_REASON] = reason;
        abrtPgData[J1939TP_CM_ABRT_RESERVED_1] = J1939TP_CONST_NUMBER_255;
        abrtPgData[J1939TP_CM_ABRT_RESERVED_2] = J1939TP_CONST_NUMBER_255;
        abrtPgData[J1939TP_CM_ABRT_RESERVED_3] = J1939TP_CONST_NUMBER_255;
        abrtPgData[J1939TP_CM_ABRT_PGN_LSB] = (uint8)pgn;
        abrtPgData[J1939TP_CM_ABRT_PGN_MID] = (uint8)(pgn >> J1939TP_CONST_NUMBER_8);
        abrtPgData[J1939TP_CM_ABRT_PGN_MSB] = (uint8)(pgn >> J1939TP_CONST_NUMBER_16);
        /*construct meta data information*/
        if (J1939Tp_PBCfgPtr->txNPduInfo[txCmNpduIdx].metaLen > J1939TP_META_SA_OFFSET)
        {
            metaData[J1939TP_META_SA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.sa;
            if (J1939Tp_PBCfgPtr->txNPduInfo[txCmNpduIdx].metaLen > J1939TP_META_DA_OFFSET)
            {
                metaData[J1939TP_META_DA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.da;
                if (J1939Tp_PBCfgPtr->txNPduInfo[txCmNpduIdx].metaLen > J1939TP_META_PRI_OFFSET)
                {
                    metaData[J1939TP_META_RESERVE_OFFSET] = J1939TP_CONST_NUMBER_255;
                    metaData[J1939TP_META_PRI_OFFSET] =
                        (uint8)(J1939TP_META_PRI_DEFAULT << J1939TP_META_PRI_BIT_OFFSET);
                }
            }
        }
        /*call CanIf_Transmit to send the TP.CM_ABRT*/
        (void)CanIf_Transmit(J1939Tp_PBCfgPtr->txNPduInfo[txCmNpduIdx].txCanIfPduId, &abrtPgInfo);
    }
    /*stop and release the connection from channel*/
    J1939Tp_StopTxConnection(connIdx);
}

/*get the TX PGN by the direct NPDU ID*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_GetPgnByChnlTxDirectNPduId(PduIdType txPduId, P2VAR(uint32, AUTOMATIC, AUTOMATIC) pgnPtr)
{
    Std_ReturnType ret = E_NOT_OK;
    uint8 chnlIdx;
    uint8 index;
    uint8 numOfPg;
    P2CONST(J1939Tp_PgPCCfgType, TYPEDEF, J1939TP_CONST_UNSPECIFIED) pgnCfgPtr;
    chnlIdx = J1939Tp_TxNPduPCCfgs[txPduId].txChannel;
    pgnCfgPtr = J1939Tp_TxChnnelPCCfgs[chnlIdx].txPgs;
    numOfPg = J1939Tp_TxChnnelPCCfgs[chnlIdx].numOfPg;
    for (index = 0; (index < numOfPg) && (E_NOT_OK == ret); index++)
    {
        /*only PG with dynamic length can transmitted by direct NPDU through TP*/
        if ((pgnCfgPtr[index].directPduIdx == txPduId) && ((boolean)TRUE == pgnCfgPtr[index].dynLen))
        {
            ret = E_OK;
            *pgnPtr = pgnCfgPtr[index].pgn;
        }
    }
    return ret;
}

/*handle TX connection for channel*/
static FUNC(void, J1939TP_CODE) J1939Tp_HandleTxChnlTxConnection(uint8 chnlIdx)
{
    uint8 connIdx;
    uint8 nextConnIdx;
    PduIdType txSduIdx;
    connIdx = J1939Tp_TxChnlStatus[chnlIdx].connectListHead;
    /*iterate and handle for the connection list of channel*/
    while (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        nextConnIdx = J1939Tp_TxConnectionList[connIdx].next;
        /*handle timer of connection if started*/
        if (0u != J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt)
        {
            SchM_Enter_J1939Tp_TxConnectionStatus();
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt--;
            SchM_Exit_J1939Tp_TxConnectionStatus();
            if (0u == J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt)
            {
                /*timer timeout*/
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
                J1939Tp_ConnectionTimeout(J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType);
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
                txSduIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx;
                if ((J1939TP_TX_CONNECTION_V4_RTS_BAM_CFM == J1939Tp_TxConnectionStatus[connIdx].state)
                    || (J1939TP_TX_CONNECTION_BLOCK_V4CFM == J1939Tp_TxConnectionStatus[connIdx].state))
                {
                    /*confirmation timeout happened when send NPDU, abort
                     * connection without sending TP.CM_ABRT*/
                    J1939Tp_StopTxConnection(connIdx);
                }
                else
                {
                    /*abort connection with sending TP.CM_ABRT for CMDT connection*/
                    J1939Tp_AbortTransmission(connIdx, J1939TP_CM_ABRT_REASON_3);
                }
                /*notify upper*/
                PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
            }
        }
        /*handle the state machine of TX connection*/
        switch (J1939Tp_TxConnectionStatus[connIdx].state)
        {
        case J1939TP_TX_CONNECTION_START:
            /*handle accepted transmitting request*/
            J1939Tp_TxStart(connIdx);
            break;
        case J1939TP_TX_CONNECTION_RQST_BUF:
            /*request buffer for data transmitting*/
            J1939Tp_RequestTxBuffer(connIdx);
            break;
        case J1939TP_TX_CONNECTION_BLOCK_TRANSMITTING:
            /*transmitting DT packet for block*/
            J1939Tp_TransmitDt(connIdx);
            break;
        case J1939TP_TX_CONNECTION_END:
            /*data transmitting complete*/
            J1939Tp_TransmitEndOrPreEnd(connIdx);
            break;
        case J1939TP_TX_CONNECTION_ACK_RECEIVED:
            /*acknowledgment received for CMDT transmitting*/
            J1939Tp_TransmitCmdtFinish(connIdx);
            break;
        default:
            /*doing nothing*/
            break;
        }
        /*move to next item*/
        connIdx = nextConnIdx;
    } /*End of while loop*/
}

/*handle accepted transmitting request*/
static FUNC(void, J1939TP_CODE) J1939Tp_TxStart(uint8 connIdx)
{
    switch (J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
    {
    case J1939TP_CONNECTION_DIRECT:
        /*start transmitting direct PDU*/
        J1939Tp_TxStartDirect(connIdx);
        break;
    case J1939TP_CONNECTION_BAM:
        /*start BAM transmitting */
        J1939Tp_TxStartBAM(connIdx);
        break;
    case J1939TP_CONNECTION_CMDT:
        /*start CMDT transmitting*/
        J1939Tp_TxStartCMDT(connIdx);
        break;
    default:
        /*invalid connection runtime type*/
        break;
    }
}

/*start transmitting direct PDU*/
static FUNC(void, J1939TP_CODE) J1939Tp_TxStartDirect(uint8 connIdx)
{
    uint8 chnlIdx;
    BufReq_ReturnType bufRet;
    PduLengthType availableLen;
    PduLengthType totalLen;
    PduInfoType pduInfo;
    uint8 pgnIdx;
    PduIdType txSduIdx;
    PduIdType txDirectNpduIdx;
    uint8 directData[J1939TP_CONST_NUMBER_8];
    uint8 metaData[J1939TP_CONST_NUMBER_4];
    PduLengthType fillLen;
    Std_ReturnType ret;
    txSduIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx;
    pgnIdx = J1939Tp_PBCfgPtr->txSdus[txSduIdx].pgnIdx;
    chnlIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.chnlIdx;
    totalLen = J1939Tp_TxConnectionStatus[connIdx].commInfo.totalLen;
    pduInfo.SduDataPtr = directData;
    pduInfo.MetaDataPtr = metaData;
    pduInfo.SduLength = totalLen;
    /*get TX data of the direct PDU*/
    bufRet = PduR_J1939TpCopyTxData(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, &pduInfo, NULL_PTR, &availableLen);
    if (BUFREQ_OK == bufRet)
    {
        /*get TX data success, transmit it*/
        fillLen = J1939TP_CONST_NUMBER_8 - totalLen;
        if (fillLen > 0u)
        {
            /*padding not used bytes with 0xFF*/
            J1939Tp_MemSet(&directData[totalLen], J1939TP_CONST_NUMBER_255, fillLen);
            totalLen = J1939TP_CONST_NUMBER_8;
        }
        txDirectNpduIdx = J1939Tp_TxChnnelPCCfgs[chnlIdx].txPgs[pgnIdx].directPduIdx;
        /*fill meta data information if needed*/
        if (J1939Tp_PBCfgPtr->txNPduInfo[txDirectNpduIdx].metaLen > 0u)
        {
            metaData[J1939TP_META_SA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.sa;
            if (J1939Tp_PBCfgPtr->txNPduInfo[txDirectNpduIdx].metaLen > J1939TP_META_DA_OFFSET)
            {
                metaData[J1939TP_META_DA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.da;
                if (J1939Tp_PBCfgPtr->txNPduInfo[txDirectNpduIdx].metaLen > J1939TP_META_PRI_OFFSET)
                {
                    metaData[J1939TP_META_RESERVE_OFFSET] = J1939TP_CONST_NUMBER_255;
                    metaData[J1939TP_META_PRI_OFFSET] =
                        (uint8)(J1939Tp_TxConnectionStatus[connIdx].commInfo.prio << J1939TP_META_PRI_BIT_OFFSET);
                }
            }
        }
        pduInfo.SduLength = totalLen;
        /*call CANIF API to transmit the PDU*/
        ret = CanIf_Transmit(J1939Tp_PBCfgPtr->txNPduInfo[txDirectNpduIdx].txCanIfPduId, &pduInfo);
        if (E_OK == ret)
        {
            SchM_Enter_J1939Tp_TxConnectionStatus();
            J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_BLOCK_V4CFM;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TX_CFM;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TX_CONF_TIMEOUT;
            SchM_Exit_J1939Tp_TxConnectionStatus();
        }
    }
    if ((BUFREQ_OK != bufRet) || (E_OK != ret))
    {
        /*get TX data not successful, stop transmitting*/
        J1939Tp_StopTxConnection(connIdx);
        PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
    }
}

/*start BAM transmitting */
static FUNC(void, J1939TP_CODE) J1939Tp_TxStartBAM(uint8 connIdx)
{
    uint8 chnlIdx;
    PduLengthType totalLen;
    PduInfoType pduInfo;
    uint32 pgn;
    PduIdType txSduIdx;
    PduIdType txCmNPduIdx;
    uint8 bamData[J1939TP_CONST_NUMBER_8];
    uint8 metaData[J1939TP_META_LEN_MAX];
    Std_ReturnType ret;
    txSduIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx;
    pgn = J1939Tp_TxConnectionStatus[connIdx].commInfo.pgn;
    chnlIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.chnlIdx;
    totalLen = J1939Tp_TxConnectionStatus[connIdx].commInfo.totalLen;
    txCmNPduIdx = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txCmNpduIdx;
    /*pack TP_CM.BAM data for sending*/
    bamData[J1939TP_CM_BAM_MSG_PACKET_NUM] = J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket;
    bamData[J1939TP_CM_CTRL_BYTE_OFFSET] = J1939TP_CM_CTRL_BYTE_BAM;
    bamData[J1939TP_CM_BAM_MSG_SIZE_LSB] = (uint8)totalLen;
    bamData[J1939TP_CM_BAM_MSG_SIZE_MSB] = (uint8)(totalLen >> J1939TP_CONST_NUMBER_8);
    bamData[J1939TP_CM_BAM_RESERVED] = J1939TP_CONST_NUMBER_255;
    bamData[J1939TP_CM_BAM_PGN_LSB] = (uint8)pgn;
    bamData[J1939TP_CM_BAM_PGN_MID] = (uint8)(pgn >> J1939TP_CONST_NUMBER_8);
    bamData[J1939TP_CM_BAM_PGN_MSB] = (uint8)(pgn >> J1939TP_CONST_NUMBER_16);
    /*meta data information if needed*/
    if (J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].metaLen > 0u)
    {
        metaData[J1939TP_META_SA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.sa;
        if (J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].metaLen > J1939TP_META_DA_OFFSET)
        {
            metaData[J1939TP_META_DA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.da;
            if (J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].metaLen > J1939TP_META_PRI_OFFSET)
            {
                metaData[J1939TP_META_RESERVE_OFFSET] = J1939TP_CONST_NUMBER_255;
                metaData[J1939TP_META_PRI_OFFSET] = (uint8)(J1939TP_META_PRI_DEFAULT << J1939TP_META_PRI_BIT_OFFSET);
            }
        }
    }
    pduInfo.SduDataPtr = bamData;
    pduInfo.MetaDataPtr = metaData;
    pduInfo.SduLength = (PduLengthType)J1939TP_CONST_NUMBER_8;
    /*call CANIF API to send TP_CM.BAM*/
    ret = CanIf_Transmit(J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].txCanIfPduId, &pduInfo);
    if (E_OK == ret)
    {
        SchM_Enter_J1939Tp_TxConnectionStatus();
        J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_V4_RTS_BAM_CFM;
        J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TX_CFM;
        J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TX_CONF_TIMEOUT;
        SchM_Exit_J1939Tp_TxConnectionStatus();
    }
    else
    {
        /*transmit TP_CM.BAM failed, stop transmitting*/
        J1939Tp_StopTxConnection(connIdx);
        PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
    }
}

/*start CMDT transmitting*/
static FUNC(void, J1939TP_CODE) J1939Tp_TxStartCMDT(uint8 connIdx)
{
    uint8 chnlIdx;
    PduLengthType totalLen;
    PduInfoType pduInfo;
    uint32 pgn;
    PduIdType txSduIdx;
    PduIdType txCmNPduIdx;
    uint8 rtsData[J1939TP_CONST_NUMBER_8];
    uint8 metaData[J1939TP_CONST_NUMBER_4];
    Std_ReturnType ret;
    boolean toContinue = TRUE;
#if (J1939TP_TX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON)
    BufReq_ReturnType bufRet;
    PduLengthType availableLen;
#endif /*J1939TP_TX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON*/
    txSduIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx;
    pgn = J1939Tp_TxConnectionStatus[connIdx].commInfo.pgn;
    chnlIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.chnlIdx;
    totalLen = J1939Tp_TxConnectionStatus[connIdx].commInfo.totalLen;
    txCmNPduIdx = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txCmNpduIdx;
#if (J1939TP_TX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON)
    if ((boolean)TRUE == J1939Tp_TxChnnelPCCfgs[chnlIdx].txBlockSizeDyn)
    {
        pduInfo.SduDataPtr = NULL_PTR;
        pduInfo.MetaDataPtr = NULL_PTR;
        pduInfo.SduLength = 0;
        bufRet =
            PduR_J1939TpCopyTxData(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, &pduInfo, NULL_PTR, &availableLen);
        if (BUFREQ_OK == bufRet)
        {
            /*get TX buffer OK*/
            if (availableLen >= J1939TP_DT_PACKET_LEN)
            {
                SchM_Enter_J1939Tp_TxConnectionStatus();
                uint8 maxPackNum = J1939Tp_TxConnectionStatus[connIdx].commInfo.maxPackets;
                uint8 packetToSend = (uint8)((availableLen + J1939TP_DT_PACKET_LEN - 1u) / J1939TP_DT_PACKET_LEN);
                /*Maybe max packets of block is undefined*/
                if (0u == maxPackNum)
                {
                    J1939Tp_TxConnectionStatus[connIdx].commInfo.maxPackets = packetToSend;
                }
                else if (packetToSend < maxPackNum)
                {
                    J1939Tp_TxConnectionStatus[connIdx].commInfo.maxPackets = packetToSend;
                }
                else
                {
                    /*DONOT modify the max packet. There is enough resource to send in predefined max packets*/
                }
                SchM_Exit_J1939Tp_TxConnectionStatus();
            }
            else
            {
                /*buffer not enough to send at least one packet*/
                toContinue = FALSE;
            }
        }
        else if (BUFREQ_E_BUSY == bufRet)
        {
            /*try again next running round*/
            toContinue = FALSE;
        }
        else
        {
            /*get TX buffer failed, stop transmitting*/
            toContinue = FALSE;
            J1939Tp_StopTxConnection(connIdx);
            PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
        }
    }
#endif /*J1939TP_TX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON*/
    if ((boolean)TRUE == toContinue)
    {
        /*construct and transmit TP_CM.RTS*/
        rtsData[J1939TP_CM_CTRL_BYTE_OFFSET] = J1939TP_CM_CTRL_BYTE_RTS;
        rtsData[J1939TP_CM_RTS_MAX_PACKET_NUM] = J1939Tp_TxConnectionStatus[connIdx].commInfo.maxPackets;
        rtsData[J1939TP_CM_RTS_MSG_PACKET_NUM] = J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket;
        rtsData[J1939TP_CM_RTS_MSG_SIZE_LSB] = (uint8)totalLen;
        rtsData[J1939TP_CM_RTS_MSG_SIZE_MSB] = (uint8)(totalLen >> J1939TP_CONST_NUMBER_8);
        rtsData[J1939TP_CM_RTS_PGN_LSB] = (uint8)pgn;
        rtsData[J1939TP_CM_RTS_PGN_MID] = (uint8)(pgn >> J1939TP_CONST_NUMBER_8);
        rtsData[J1939TP_CM_RTS_PGN_MSB] = (uint8)(pgn >> J1939TP_CONST_NUMBER_16);
        if (J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].metaLen > 0u)
        {
            metaData[J1939TP_META_SA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.sa;
            if (J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].metaLen > J1939TP_META_DA_OFFSET)
            {
                metaData[J1939TP_META_DA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.da;
                if (J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].metaLen > J1939TP_META_PRI_OFFSET)
                {
                    metaData[J1939TP_META_RESERVE_OFFSET] = J1939TP_CONST_NUMBER_255;
                    metaData[J1939TP_META_PRI_OFFSET] =
                        (uint8)(J1939TP_META_PRI_DEFAULT << J1939TP_META_PRI_BIT_OFFSET);
                }
            }
        }
        pduInfo.SduDataPtr = rtsData;
        pduInfo.MetaDataPtr = metaData;
        pduInfo.SduLength = (PduLengthType)J1939TP_CONST_NUMBER_8;
        /*call CANIF API to send TP_CM.RTS*/
        ret = CanIf_Transmit(J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].txCanIfPduId, &pduInfo);
        if (E_OK == ret)
        {
            SchM_Enter_J1939Tp_TxConnectionStatus();
            J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_V4_RTS_BAM_CFM;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TX_CFM;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TX_CONF_TIMEOUT;
            SchM_Exit_J1939Tp_TxConnectionStatus();
        }
        else
        {
            /*transmit TP_CM.RTS failed, stop transmitting*/
            J1939Tp_StopTxConnection(connIdx);
            PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
        }
    } /*TRUE == toContinue*/
}

/*request buffer for data transmitting*/
static FUNC(void, J1939TP_CODE) J1939Tp_RequestTxBuffer(uint8 connIdx)
{
    BufReq_ReturnType bufRet;
    uint8 dtData[J1939TP_CONST_NUMBER_8];
    uint8 metaData[J1939TP_META_LEN_MAX];
    PduInfoType pduinfo;
    PduLengthType availableLen;
#if (J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON)
    RetryInfoType retryInfo;
#endif /*J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON*/
    const RetryInfoType* retryPtr;
    uint8 chnlIdx;
    PduIdType txSduIdx;
    PduIdType txDtNPduIdx;
    Std_ReturnType ret;
    uint8 fillLen;
    txSduIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx;
    chnlIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.chnlIdx;
    txDtNPduIdx = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txDtNpduIdx;
    /*get the first packet data to send for the block*/
    dtData[J1939TP_DT_SN] = J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo;
    pduinfo.SduDataPtr = &dtData[J1939TP_DT_SN + J1939TP_CONST_NUMBER_1];
    pduinfo.MetaDataPtr = metaData;
    if (J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo
        == J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket)
    {
        /*the last DT packet*/
        pduinfo.SduLength = J1939Tp_TxConnectionStatus[connIdx].commInfo.totalLen
                            - (((PduLengthType)(J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket)
                                - (PduLengthType)J1939TP_CONST_NUMBER_1)
                               * J1939TP_DT_PACKET_LEN);
        fillLen = (uint8)J1939TP_DT_PACKET_LEN - (uint8)pduinfo.SduLength;
    }
    else
    {
        pduinfo.SduLength = J1939TP_DT_PACKET_LEN;
        fillLen = 0;
    }
#if (J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON)
    if ((boolean)TRUE == J1939Tp_TxChnnelPCCfgs[chnlIdx].txRetrySupport)
    {
        retryInfo.TpDataState = TP_DATACONF;
        retryPtr = &retryInfo;
    }
    else
#endif /*J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON*/
    {
        retryPtr = NULL_PTR;
    }
    bufRet = PduR_J1939TpCopyTxData(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, &pduinfo, retryPtr, &availableLen);

    if (BUFREQ_OK == bufRet)
    {
        pduinfo.SduLength++;
        if (fillLen > 0u)
        {
            J1939Tp_MemSet(&dtData[pduinfo.SduLength], J1939TP_CONST_NUMBER_255, fillLen);
        }
        /*get the data OK, transmit the DT*/
        pduinfo.SduDataPtr = dtData;
        pduinfo.SduLength = J1939TP_CONST_NUMBER_8;
        /*add meta data information if needed*/
        if (J1939Tp_PBCfgPtr->txNPduInfo[txDtNPduIdx].metaLen > 0u)
        {
            pduinfo.MetaDataPtr[J1939TP_META_SA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.sa;
            if (J1939Tp_PBCfgPtr->txNPduInfo[txDtNPduIdx].metaLen > J1939TP_META_DA_OFFSET)
            {
                pduinfo.MetaDataPtr[J1939TP_META_DA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.da;
                if (J1939Tp_PBCfgPtr->txNPduInfo[txDtNPduIdx].metaLen > J1939TP_META_PRI_OFFSET)
                {
                    pduinfo.MetaDataPtr[J1939TP_META_RESERVE_OFFSET] = J1939TP_CONST_NUMBER_255;
                    pduinfo.MetaDataPtr[J1939TP_META_PRI_OFFSET] =
                        (uint8)(J1939TP_META_PRI_DEFAULT << J1939TP_META_PRI_BIT_OFFSET);
                }
            }
        }
        /*call CANIF API to transmit DT packet*/
        ret = CanIf_Transmit(J1939Tp_PBCfgPtr->txNPduInfo[txDtNPduIdx].txCanIfPduId, &pduinfo);
        if (E_OK == ret)
        {
            SchM_Enter_J1939Tp_TxConnectionStatus();
            J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_BLOCK_V4CFM;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TX_CFM;
            J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TX_CONF_TIMEOUT;
            SchM_Exit_J1939Tp_TxConnectionStatus();
        }
        else
        {
            /*error happened, stop the transmitting*/
            J1939Tp_StopTxConnection(connIdx);
            PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
        }
    } /*BUFREQ_OK == bufRet*/
    else if (BUFREQ_E_BUSY == bufRet)
    {
        SchM_Enter_J1939Tp_TxConnectionStatus();
        /*request data busy, try again latter*/
        J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_BLOCK_TRANSMITTING;
        SchM_Exit_J1939Tp_TxConnectionStatus();
    }
    else
    {
        /*error happened, abort the transmitting*/
        J1939Tp_AbortTransmission(connIdx, J1939TP_CM_ABRT_REASON_2);
        PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
    }
}

/*transmitting DT packet for block*/
static FUNC(void, J1939TP_CODE) J1939Tp_TransmitDt(uint8 connIdx)
{
    BufReq_ReturnType bufRet;
    uint8 dtData[J1939TP_CONST_NUMBER_8];
    uint8 metaData[J1939TP_CONST_NUMBER_4];
    PduInfoType pduinfo;
    PduLengthType availableLen;
#if (J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON)
    RetryInfoType retryInfo;
#endif /*J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON*/
    const RetryInfoType* retryPtr;
    uint8 chnlIdx;
    PduIdType txSduIdx;
    PduIdType txDtNPduIdx;
    PduLengthType fillLen;
    Std_ReturnType ret;
    if ((J1939TP_CONNECTION_BAM != J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
        || ((J1939TP_TIMEOUT_TR - J1939TP_TIMEOUT_50MS) >= J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt))
    {
        /*CMDT transmitting or 50ms passed for BAM transmitting, send a new DT*/
        txSduIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx;
        chnlIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.chnlIdx;
        txDtNPduIdx = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txDtNpduIdx;
        /*get the first packet data to send for the block*/
        dtData[J1939TP_DT_SN] = J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo;
        pduinfo.SduDataPtr = &dtData[J1939TP_DT_SN + J1939TP_CONST_NUMBER_1];
        pduinfo.MetaDataPtr = NULL_PTR;
        if (J1939Tp_TxConnectionStatus[connIdx].commInfo.nextPacketNo
            == J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket)
        {
            /*the last DT packet*/
            pduinfo.SduLength = J1939Tp_TxConnectionStatus[connIdx].commInfo.totalLen
                                - (((PduLengthType)(J1939Tp_TxConnectionStatus[connIdx].commInfo.totalPacket)
                                    - (PduLengthType)J1939TP_CONST_NUMBER_1)
                                   * J1939TP_DT_PACKET_LEN);
            fillLen = J1939TP_DT_PACKET_LEN - pduinfo.SduLength;
        }
        else
        {
            pduinfo.SduLength = J1939TP_DT_PACKET_LEN;
            fillLen = 0;
        }
#if (J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON)
        if ((J1939TP_CONNECTION_CMDT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
            && ((boolean)TRUE == J1939Tp_TxChnnelPCCfgs[chnlIdx].txRetrySupport))
        {
            if (0u != J1939Tp_TxConnectionStatus[connIdx].retryCnt)
            {
                /*re-transmitting DT packet*/
                retryInfo.TpDataState = TP_DATARETRY;
                retryInfo.TxTpDataCnt = J1939Tp_TxConnectionStatus[connIdx].retryCnt;
            }
            else
            {
                retryInfo.TpDataState = TP_CONFPENDING;
            }
            retryPtr = &retryInfo;
        }
        else
#endif /*J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON*/
        {
            retryPtr = NULL_PTR;
        }
        /*get DT data from upper*/
        bufRet =
            PduR_J1939TpCopyTxData(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, &pduinfo, retryPtr, &availableLen);
        if (BUFREQ_OK == bufRet)
        {
            SchM_Enter_J1939Tp_TxConnectionStatus();
            /*get the data OK, transmit the DT*/
            J1939Tp_TxConnectionStatus[connIdx].retryCnt = 0;
            SchM_Exit_J1939Tp_TxConnectionStatus();
            pduinfo.SduLength++;
            if (fillLen > 0u)
            {
                J1939Tp_MemSet(&dtData[pduinfo.SduLength], J1939TP_CONST_NUMBER_255, fillLen);
            }
            pduinfo.SduDataPtr = dtData;
            pduinfo.MetaDataPtr = metaData;
            pduinfo.SduLength = J1939TP_CONST_NUMBER_8;
            /*add meta data information if needed*/
            if (J1939Tp_PBCfgPtr->txNPduInfo[txDtNPduIdx].metaLen > 0u)
            {
                pduinfo.MetaDataPtr[J1939TP_META_SA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.sa;
                if (J1939Tp_PBCfgPtr->txNPduInfo[txDtNPduIdx].metaLen > J1939TP_META_DA_OFFSET)
                {
                    pduinfo.MetaDataPtr[J1939TP_META_DA_OFFSET] = J1939Tp_TxConnectionStatus[connIdx].commInfo.da;
                    if (J1939Tp_PBCfgPtr->txNPduInfo[txDtNPduIdx].metaLen > J1939TP_META_PRI_OFFSET)
                    {
                        pduinfo.MetaDataPtr[J1939TP_META_RESERVE_OFFSET] = J1939TP_CONST_NUMBER_255;
                        pduinfo.MetaDataPtr[J1939TP_META_PRI_OFFSET] =
                            (uint8)(J1939TP_META_PRI_DEFAULT << J1939TP_META_PRI_BIT_OFFSET);
                    }
                }
            }
            /*call CANIF API to transmit DT packet*/
            ret = CanIf_Transmit(J1939Tp_PBCfgPtr->txNPduInfo[txDtNPduIdx].txCanIfPduId, &pduinfo);
            if (E_OK == ret)
            {
                SchM_Enter_J1939Tp_TxConnectionStatus();
                J1939Tp_TxConnectionStatus[connIdx].state = J1939TP_TX_CONNECTION_BLOCK_V4CFM;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TX_CFM;
                J1939Tp_TxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TX_CONF_TIMEOUT;
                SchM_Exit_J1939Tp_TxConnectionStatus();
            }
            else
            {
                /*error happened, stop the transmitting*/
                J1939Tp_StopTxConnection(connIdx);
                PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
            }
        } /*BUFREQ_OK == bufRet*/
        else if (BUFREQ_E_BUSY != bufRet)
        {
            /*error happened, abort the transmitting*/
            J1939Tp_AbortTransmission(connIdx, J1939TP_CM_ABRT_REASON_2);
            PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
        }
        else
        {
            /*request data busy, try again latter*/
        }
    }
}

/*transmitting complete*/
static FUNC(void, J1939TP_CODE) J1939Tp_TransmitEndOrPreEnd(uint8 connIdx)
{
    PduIdType txSduIdx;
    txSduIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx;
    /*action needs only for BAM and direct transmitting*/
    if ((J1939TP_CONNECTION_BAM == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
        || (J1939TP_CONNECTION_DIRECT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType))
    {
        /*transmitting finished, stop the connection and notify upper*/
        J1939Tp_StopTxConnection(connIdx);
        PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_OK);
    }
}

/*acknowledgment received for CMDT transmitting*/
static FUNC(void, J1939TP_CODE) J1939Tp_TransmitCmdtFinish(uint8 connIdx)
{
    PduIdType txSduIdx;
    txSduIdx = J1939Tp_TxConnectionStatus[connIdx].commInfo.sduIdx;
    /*only valid for CMDT connection*/
    if (J1939TP_CONNECTION_CMDT == J1939Tp_TxConnectionStatus[connIdx].commInfo.runType)
    {
        /*stop the connection and notify upper*/
        J1939Tp_StopTxConnection(connIdx);
        PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_OK);
    }
    else
    {
        /*invalid connection run type and state*/
        J1939Tp_StopTxConnection(connIdx);
        PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[txSduIdx].sduUperId, E_NOT_OK);
    }
}

#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*check PB configuration validation for generic TX channel*/
static FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckGenericTxChannelPBCfg(
    P2CONST(J1939Tp_ConfigType, AUTOMATIC, J1939TP_APPL_DATA) configPtr,
    uint8 chnlIdx)
{
    Std_ReturnType result = E_OK;
    uint8 index;
    /*generic channel, SA/DA can be non-specific address value(s)*/
    if (((J1939TP_ADDRESS_NULL != configPtr->txChannels[chnlIdx].txDa)
         && (J1939TP_ADDRESS_NULL != configPtr->txChannels[chnlIdx].txSa))
        || ((J1939TP_ADDRESS_GLOBAL != configPtr->txChannels[chnlIdx].txDa)
            && (J1939TP_PROTOCOL_BAM == J1939Tp_TxChnnelPCCfgs[chnlIdx].protocol))
        || ((J1939TP_ADDRESS_NULL != configPtr->txChannels[chnlIdx].txDa)
            && (J1939TP_PROTOCOL_NONE == J1939Tp_TxChnnelPCCfgs[chnlIdx].protocol)))
    {
        result = E_NOT_OK;
    }
    else
    {
        /*checking RX-NPDU for TX channel if needed*/
#if (J1939TP_RX_NPDU_NUMBER_MAX > 0)
        for (index = 0; (index < J1939TP_RX_NPDU_NUMBER_MAX) && (E_OK == result); index++)
        {
            if (J1939Tp_RxNPduPCCfgs[index].txChannel == chnlIdx)
            {
                if ((configPtr->rxNPduMetaLen[index] == 0u)
                    || ((J1939TP_ADDRESS_NULL == configPtr->txChannels[chnlIdx].txSa)
                        && (configPtr->rxNPduMetaLen[index] <= J1939TP_META_DA_OFFSET)))
                {
                    result = E_NOT_OK;
                }
            }
        }
#endif /*J1939TP_RX_NPDU_NUMBER_MAX > 0*/
        /*check TX-NPDU for TX channel*/
        for (index = 0; (index < J1939TP_TX_NPDU_NUMBER_MAX) && (E_OK == result); index++)
        {
            if (J1939Tp_TxNPduPCCfgs[index].txChannel == chnlIdx)
            {
                if ((0u == configPtr->txNPduInfo[index].metaLen)
                    || ((J1939TP_ADDRESS_NULL == configPtr->txChannels[chnlIdx].txDa)
                        && (configPtr->txNPduInfo[index].metaLen < J1939TP_META_DA_OFFSET)))
                {
                    result = E_NOT_OK;
                }
            }
        }
        /*check TX SDU for TX channel*/
        for (index = 0; (index < J1939TP_TX_SDU_NUMBER_MAX) && (E_OK == result); index++)
        {
            if (configPtr->txSdus[index].chnlIdx == chnlIdx)
            {
                if (configPtr->txSdus[index].metaLen == 0u)
                {
                    result = E_NOT_OK;
                }
                else
                {
                    if ((configPtr->txSdus[index].metaLen > J1939TP_META_SA_OFFSET)
                        && (J1939TP_ADDRESS_NULL != configPtr->txChannels[chnlIdx].txSa)
                        && (J1939TP_ADDRESS_NULL != configPtr->txSdus[index].sa)
                        && (configPtr->txChannels[chnlIdx].txSa != configPtr->txSdus[index].sa))
                    {
                        result = E_NOT_OK;
                    }
                    if ((configPtr->txSdus[index].metaLen > J1939TP_META_DA_OFFSET)
                        && (J1939TP_ADDRESS_NULL != configPtr->txChannels[chnlIdx].txDa)
                        && (J1939TP_ADDRESS_NULL != configPtr->txSdus[index].da)
                        && (configPtr->txChannels[chnlIdx].txDa != configPtr->txSdus[index].da))
                    {
                        result = E_NOT_OK;
                    }
                }
            }
        }
    }
    return result;
}
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/

#define J1939TP_STOP_SEC_CODE
#include "J1939Tp_MemMap.h"

#endif /*J1939TP_TX_SDU_NUMBER_MAX > 0       \
        && J1939TP_TX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_TX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_TX_CONNECTION_NUMBER_MAX > 0*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
