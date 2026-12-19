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
**  FILENAME    : J1939Tp_Rx.c                                                **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : internal implementation for J1939TP reception               **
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
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))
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
/*release RX connection*/
static FUNC(void, J1939TP_CODE) J1939Tp_ReleaseRxConnection(uint8 connectionIdx);

/*get SDU by the PGN from channel without meta information*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_GetRxSduByChnlPgnWOMeta(uint8 chnlIdx, uint32 pgn, P2VAR(PduIdType, AUTOMATIC, AUTOMATIC) rxSduId);

/*get SDU by the PGN from channel with meta information*/
static FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_GetRxSduByChnlPgnWithMeta(
    uint8 chnlIdx,
    uint32 pgn,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) metaInfo,
    P2VAR(PduIdType, AUTOMATIC, AUTOMATIC) rxSduId);

/*get the RX connection of SDU*/
static FUNC(uint8, J1939TP_CODE) J1939Tp_GetRxConnByChnlSdu(uint8 chnlIdx, PduIdType rxSduId);

/*get RX TP connection with out meta information*/
static FUNC(uint8, J1939TP_CODE) J1939Tp_GetRxTpConnByChnlWOMeta(uint8 chnlIdx);

/*get RX TP connection with meta information for generic channel*/
static FUNC(uint8, J1939TP_CODE)
    J1939Tp_GetRxTpConnByChnlWithMeta(uint8 chnlIdx, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr);

/*stop the RX connection, release the connection and disconnect from channel*/
static FUNC(void, J1939TP_CODE) J1939Tp_StopRxConnection(uint8 connIdx);

static FUNC(void, J1939TP_CODE) J1939_RxSendAbort(
    VAR(uint8, J1939TP_APPL_DATA) chnlIdx,
    VAR(uint32, J1939TP_APPL_DATA) pgn,
    VAR(uint8, J1939TP_APPL_DATA) reason,
    VAR(uint8, J1939TP_APPL_DATA) sa,
    VAR(uint8, J1939TP_APPL_DATA) da);

/*CMDT connection data reception complete, send TP.CM_ENDofMsgAck*/
static FUNC(void, J1939TP_CODE) J1939Tp_SendEndAck(uint8 connIdx);

/* Abort the reception processing in the specific RX connection */
static FUNC(void, J1939TP_CODE) J1939Tp_AbortReception(uint8 connIdx, uint8 reason);

/*send retry TP.CM_CTS request*/
static FUNC(void, J1939TP_CODE) J1939Tp_SendCTS(uint8 connIdx, uint8 pkNum);

/*get a connection to receive the direct NPDU*/
static FUNC(uint8, J1939TP_CODE) J1939Tp_GetFreeRxConnection(void);

/* check rx Concurrent is allow */
static FUNC(boolean, J1939TP_CODE) J1939Tp_CheckConcurrentIsAllow(
    VAR(uint8, J1939TP_APPL_DATA) chnlIdx,
    VAR(uint8, J1939TP_APPL_DATA) sa,
    VAR(uint8, J1939TP_APPL_DATA) da,
    VAR(J1939Tp_ConnectionRunTypeType, J1939TP_APPL_DATA) connType);

/*receive RX direct SDU data to upper layer*/
static FUNC(void, J1939TP_CODE) J1939Tp_ReceiveDirectSduData(
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) metaInfoPtr,
    uint8 connIdx);

/*get pgn by channel direct NPDU ID*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_GetPgnByChnlRxDirectNPduId(PduIdType rxPduId, P2VAR(uint32, AUTOMATIC, AUTOMATIC) pgnPtr);

/*check the DT package information with non-generic channel to filter it*/
static FUNC(boolean, J1939TP_CODE) J1939Tp_FilterRxDtPduByNonGenChnl(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr,
    P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr);

/*check the DT package information with generic channel to filter it*/
static FUNC(boolean, J1939TP_CODE) J1939Tp_FilterRxDtPduByGenChnl(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr,
    P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr);

/*receive the data of DT package for channel if valid*/
static FUNC(void, J1939TP_CODE) J1939Tp_ReceiveDtData(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr);

/*handle RX connection for channel*/
static FUNC(void, J1939TP_CODE) J1939Tp_HandleRxChnlRxConnection(uint8 chnlIdx);

/*RTS or BAM received, start a reception, call start of reception*/
static FUNC(void, J1939TP_CODE) J1939Tp_RxStart(uint8 connIdx);

/*request buffer for the next block reception*/
static FUNC(void, J1939TP_CODE) J1939Tp_RxRqstBlockBuffer(uint8 connIdx);

/*the last DT received for the last block, start a new block*/
static FUNC(void, J1939TP_CODE) J1939Tp_RxBlockEnd(uint8 connIdx);

/*the last DT for whole SDU received, reception end*/
static FUNC(void, J1939TP_CODE) J1939Tp_RxEndOrPreEnd(uint8 connIdx);

/*TP.CM_ENDofMSGACK confirmed, whole SDU CMDT reception finished*/
static FUNC(void, J1939TP_CODE) J1939Tp_RxFinished(uint8 connIdx);

#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*check PB configuration validation for generic RX channel*/
static FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckGenericRxChannelPBCfg(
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
/*RX connection list elements and status*/
static VAR(J1939Tp_ListElementType, J1939TP_VAR_NO_INIT_UNSPECIFIED)
    J1939Tp_RxConnectionList[J1939TP_RX_CONNECTION_NUMBER_MAX];
/*RX connection runtime status*/
static VAR(J1939Tp_RxConnectionStatusType, J1939TP_VAR_NO_INIT_UNSPECIFIED)
    J1939Tp_RxConnectionStatus[J1939TP_RX_CONNECTION_NUMBER_MAX];
#define J1939TP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Tp_MemMap.h"

/*RX channel status*/
#define J1939TP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Tp_MemMap.h"
static VAR(J1939Tp_ChannelStatusType, J1939TP_VAR_NO_INIT_UNSPECIFIED)
    J1939Tp_RxChnlStatus[J1939TP_RX_CHANNEL_NUMBER_MAX];
#define J1939TP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Tp_MemMap.h"

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939TP_START_SEC_CODE
#include "J1939Tp_MemMap.h"
/*module initialize for RX*/
FUNC(void, J1939TP_CODE) J1939Tp_RxInit(void)
{
    uint8 index;
    /*initialize RX channel status*/
    for (index = 0; index < J1939TP_RX_CHANNEL_NUMBER_MAX; index++)
    {
        J1939Tp_RxChnlStatus[index].connectListHead = J1939TP_CONST_NUMBER_255;
        J1939Tp_RxChnlStatus[index].directConnNum = 0;
        J1939Tp_RxChnlStatus[index].tpConnNum = 0;
    }
    /*initialize RX connections*/
    for (index = 0; index < J1939TP_RX_CONNECTION_NUMBER_MAX; index++)
    {
        J1939Tp_ReleaseRxConnection(index);
    }
}

/*check if the RX SDU is processing in the channel*/
FUNC(boolean, J1939TP_CODE) J1939Tp_IsRxSduProcessing(uint8 chnlIdx, PduIdType rxSduId)
{
    boolean result = FALSE;
    uint8 connIdx;
    connIdx = J1939Tp_RxChnlStatus[chnlIdx].connectListHead;
    while (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        if (rxSduId == J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx)
        {
            result = TRUE;
            connIdx = J1939TP_CONST_NUMBER_255;
        }
        else
        {
            connIdx = J1939Tp_RxConnectionList[connIdx].next;
        }
    }
    return result;
}

#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
/*cancel the receiving SDU in channel*/
FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CancelReceivingChnlSdu(uint8 chnlIdx, PduIdType rxSduId)
{
    Std_ReturnType result = E_OK;
    uint8 connIdx;
    /*get the RX connection of SDU*/
    connIdx = J1939Tp_GetRxConnByChnlSdu(chnlIdx, rxSduId);
    if (J1939TP_CONST_NUMBER_255 == connIdx)
    {
        result = E_NOT_OK;
    }
    else if (J1939TP_CONNECTION_DIRECT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
    {
        /*currently a direct frame is received*/
        result = E_NOT_OK;
    }
    else if (
        (J1939TP_RX_CONNECTION_END == J1939Tp_RxConnectionStatus[connIdx].state)
        && (J1939TP_CONNECTION_BAM == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType))
    {
        /*last TP.DT frame has already been received during BAM reception*/
        result = E_NOT_OK;
    }
    else if (
        ((J1939TP_RX_CONNECTION_ACK_CFMED == J1939Tp_RxConnectionStatus[connIdx].state)
         || (J1939TP_RX_CONNECTION_V4_ACK_CFM == J1939Tp_RxConnectionStatus[connIdx].state))
        && (J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType))
    {
        /*TP.CM_EOMAck frame has already been sent during CMDT reception*/
        result = E_NOT_OK;
    }
    else
    {
        /*cancel the receiving and release the connection*/
        J1939Tp_AbortReception(connIdx, J1939TP_CM_ABRT_REASON_2);
    }
    return result;
}
#endif

/*receive TP.CM_DT frame*/
FUNC(void, J1939TP_CODE)
J1939Tp_DtNpduRxIndication(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    uint8 sa;
    uint8 da;
    uint32 pgn;
    uint8 pgnIdx;
    uint8 chnlIdx;
    PduInfoType metaInfo;
    PduInfoType dataInfo;
    uint8 metaData[J1939TP_META_LEN_MAX];
    boolean toContinue;
    /*extract meta data information and PG data from PDU package*/
    metaInfo.SduDataPtr = metaData;
    metaInfo.SduLength = J1939Tp_PBCfgPtr->rxNPduMetaLen[rxPduId];
    metaInfo.MetaDataPtr = NULL_PTR;
    dataInfo.SduDataPtr = pduInfoPtr->SduDataPtr;
    dataInfo.SduLength = pduInfoPtr->SduLength;
    dataInfo.MetaDataPtr = NULL_PTR;
    /*get channel which is to receive the DT package*/
    chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].rxChannel;
    /*check if the channel is processing TP receiving*/
    if (0u != J1939Tp_RxChnlStatus[chnlIdx].tpConnNum)
    {
        /*check the address information matching and processing condition*/
        if ((boolean)FALSE == J1939Tp_PBCfgPtr->rxChannels[chnlIdx].isGeneric)
        {
            /*channel is not generic, check the address information of DT package*/
            toContinue = J1939Tp_FilterRxDtPduByNonGenChnl(chnlIdx, pduInfoPtr, &metaInfo);
        }
        else
        {
            /*channel is generic, check the address information of DT package*/
            toContinue = J1939Tp_FilterRxDtPduByGenChnl(chnlIdx, pduInfoPtr, &metaInfo);
        }
        if (metaInfo.SduLength >= J1939TP_META_PRI_OFFSET)
        {
            metaInfo.SduDataPtr[J1939TP_META_PRI_OFFSET] = pduInfoPtr->MetaDataPtr[J1939TP_META_PRI_OFFSET];
        }
        if ((boolean)TRUE == toContinue)
        {
            /*receive DT PDU data for channel*/
            J1939Tp_ReceiveDtData(chnlIdx, &dataInfo, &metaInfo);
        }
        else
        {
            /*notify upper module*/
            PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxPduId].sduUperId, E_NOT_OK);
            chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].txChannel;
            /* Check if the channel index number is out of range */
            if (chnlIdx < J1939TP_TX_CHANNEL_NUMBER_MAX)
            {
                pgnIdx = J1939Tp_PBCfgPtr->txSdus[rxPduId].pgnIdx;
                sa = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txSa;
                da = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txDa;
                pgn = J1939Tp_TxChnnelPCCfgs[chnlIdx].txPgs[pgnIdx].pgn;
                /* Address error, abort the receiving */
                J1939_RxSendAbort(chnlIdx, pgn, J1939TP_CM_ABRT_REASON_1, sa, da);
            }
            else
            {
                /*invalid configure for RXNPDU and channel*/
                (void)Det_ReportRuntimeError(
                    J1939TP_MODULE_ID,
                    J1939TP_INSTANCE_ID,
                    J1939TP_SERVICE_ID_RXINDICATION,
                    J1939TP_E_INVALID_PDU_SDU_ID);
            }
        }
    }
}

/*receive direct NPDU frame*/
FUNC(void, J1939TP_CODE)
J1939Tp_DirectNpduRxIndication(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    uint8 chnlIdx;
    uint32 pgn;
    PduIdType rxSduId = 0;
    Std_ReturnType ret;
    PduInfoType metaInfo;
    uint8 metaData[J1939TP_META_LEN_MAX];
    boolean found;
    uint8 connIdx;
    uint8 head;
    uint8 pf;
    boolean sduOccupied;
    PduIdType index;
    /*get the pgn of the direct NPDU*/
    ret = J1939Tp_GetPgnByChnlRxDirectNPduId(rxPduId, &pgn);
    if (E_OK == ret)
    {
        chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].rxChannel;
        metaInfo.SduDataPtr = metaData;
        metaInfo.SduLength = J1939Tp_PBCfgPtr->rxNPduMetaLen[rxPduId];
        metaInfo.MetaDataPtr = NULL_PTR;
        /*get the SDU of the direct NPDU*/
        if ((boolean)FALSE == J1939Tp_PBCfgPtr->rxChannels[chnlIdx].isGeneric)
        {
            ret = J1939Tp_GetRxSduByChnlPgnWOMeta(chnlIdx, pgn, &rxSduId);
            /*Check whether this SDU is occupied*/
            sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduId);
            for (index = rxSduId; (index < J1939TP_RX_SDU_NUMBER_MAX) && (TRUE == sduOccupied) && (E_OK == ret);
                 index++)
            {
                /*Search next sduId with the same information*/
                rxSduId++;
                ret = J1939Tp_GetRxSduByChnlPgnWOMeta(chnlIdx, pgn, &rxSduId);
                /*Update index value*/
                index = rxSduId; /* PRQA S 2469 */ /* VL_J1939Tp_2469 */
                sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduId);
            }
            metaData[J1939TP_META_SA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa;
            metaData[J1939TP_META_DA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa;
        }
        else
        {
            /*get pf of the pgn*/
            pf = (uint8)(pgn >> J1939TP_CONST_NUMBER_8);
            metaData[J1939TP_META_SA_OFFSET] = pduInfoPtr->MetaDataPtr[J1939TP_META_SA_OFFSET];
            if (metaInfo.SduLength > J1939TP_META_DA_OFFSET)
            {
                /*channel may with variable DA*/
                if (pf >= J1939TP_PGN_PF_BOUNDARY)
                {
                    /*PDF2 PG, DA is global*/
                    metaData[J1939TP_META_DA_OFFSET] = J1939TP_ADDRESS_GLOBAL;
                }
                else
                {
                    metaData[J1939TP_META_DA_OFFSET] = pduInfoPtr->MetaDataPtr[J1939TP_META_DA_OFFSET];
                }
            }
            else
            {
                if (pf >= J1939TP_PGN_PF_BOUNDARY)
                {
                    /*PDF2 PG, DA is global*/
                    metaData[J1939TP_META_DA_OFFSET] = J1939TP_ADDRESS_GLOBAL;
                }
                else
                {
                    /*channel with specific DA*/
                    metaData[J1939TP_META_DA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa;
                }
                metaInfo.SduLength = J1939TP_META_DA_OFFSET + J1939TP_CONST_NUMBER_1;
            }
            ret = J1939Tp_GetRxSduByChnlPgnWithMeta(chnlIdx, pgn, &metaInfo, &rxSduId);
            /*Check whether this SDU is occupied*/
            sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduId);
            for (index = rxSduId; (index < J1939TP_RX_SDU_NUMBER_MAX) && (TRUE == sduOccupied) && (E_OK == ret);
                 index++)
            {
                /*Search next sduId with the same information*/
                rxSduId++;
                ret = J1939Tp_GetRxSduByChnlPgnWithMeta(chnlIdx, pgn, &metaInfo, &rxSduId);
                /*Update index value*/
                index = rxSduId; /* PRQA S 2469 */ /* VL_J1939Tp_2469 */
                sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduId);
            }
        }
        if (E_OK == ret)
        {
            /*check if the SDU is busy now*/
            found = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduId);
            if ((boolean)FALSE == found)
            {
                /*get a connection to receive the direct NPDU*/
                connIdx = J1939Tp_GetFreeRxConnection();
                if (J1939TP_CONST_NUMBER_255 != connIdx)
                {
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*use this connection for receive the direct NPDU*/
                    head = J1939Tp_RxChnlStatus[chnlIdx].connectListHead;
                    J1939Tp_RxConnectionList[connIdx].next = head;
                    J1939Tp_RxChnlStatus[chnlIdx].connectListHead = connIdx;
                    J1939Tp_RxChnlStatus[chnlIdx].directConnNum++;
                    if (J1939TP_CONST_NUMBER_255 != head)
                    {
                        J1939Tp_RxConnectionList[head].previous = connIdx;
                    }
                    J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_START;
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.chnlIdx = chnlIdx;
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.pgn = pgn;
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx = rxSduId;
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.da = metaData[J1939TP_META_DA_OFFSET];
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.sa = metaData[J1939TP_META_SA_OFFSET];
                    if (J1939Tp_PBCfgPtr->rxNPduMetaLen[rxPduId] > J1939TP_META_PRI_OFFSET)
                    {
                        J1939Tp_RxConnectionStatus[connIdx].commInfo.prio =
                            (uint8)(pduInfoPtr->MetaDataPtr[J1939TP_META_PRI_OFFSET] >> J1939TP_META_PRI_BIT_OFFSET);
                        metaData[J1939TP_META_PRI_OFFSET] = pduInfoPtr->MetaDataPtr[J1939TP_META_PRI_OFFSET];
                    }
                    else
                    {
                        J1939Tp_RxConnectionStatus[connIdx].commInfo.prio = J1939TP_META_PRI_DEFAULT;
                    }
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen = pduInfoPtr->SduLength;
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.runType = J1939TP_CONNECTION_DIRECT;
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                    /*Adapt metadata format*/
                    metaInfo.MetaDataPtr = metaData;
                    metaInfo.SduDataPtr = NULL_PTR;
                    metaInfo.SduLength = 0;
                    /*receive data*/
                    J1939Tp_ReceiveDirectSduData(pduInfoPtr, &metaInfo, connIdx);
                    /*stop and release connection*/
                    J1939Tp_StopRxConnection(connIdx);
                }
            }
        }
    }
}

/*check and filter the Received TP.CM_BAM PDU*/
FUNC(boolean, J1939TP_CODE)
J1939Tp_FilterRxCmBam(uint8 chnlIdx, P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr)
{
    boolean toContinue = FALSE;
    if (chnlIdx < J1939TP_RX_CHANNEL_NUMBER_MAX)
    {
        toContinue = TRUE;
        if (metaInfoPtr->SduLength > J1939TP_META_SA_OFFSET)
        {
            if (metaInfoPtr->SduLength <= J1939TP_META_DA_OFFSET)
            {
                /*no DA information in PDU data, set meta as the Global Address for BAM reception*/
                metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] = J1939TP_ADDRESS_GLOBAL;
                metaInfoPtr->SduLength = J1939TP_META_DA_OFFSET + J1939TP_CONST_NUMBER_1;
            }
        }
        else
        {
            /*no meta data for PDU, set meta data with channel's*/
            metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa;
            metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa;
            metaInfoPtr->SduLength = J1939TP_META_DA_OFFSET + J1939TP_CONST_NUMBER_1;
        }
        /*check address and channel configuration*/
        if (J1939TP_ADDRESS_GLOBAL != metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET])
        {
            /*PDU meta data not match the request for TP.CM_BAM*/
            toContinue = FALSE;
        }
        else if ((boolean)FALSE == J1939Tp_PBCfgPtr->rxChannels[chnlIdx].isGeneric)
        {
            /*non-generic RX channel*/
            if (J1939TP_PROTOCOL_BAM == J1939Tp_RxChnnelPCCfgs[chnlIdx].protocol)
            {
                if ((metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa)
                    || (metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa))
                {
                    /*address information not match*/
                    toContinue = FALSE;
                }
            }
            else
            {
                /*not BAM RX channel*/
                toContinue = FALSE;
            }
        } /*non-generic RX channel*/
        else
        {
            /*generic RX channel*/
            if (J1939TP_PROTOCOL_CMDT == J1939Tp_RxChnnelPCCfgs[chnlIdx].protocol)
            {
                /*not a BAM support RX channel*/
                toContinue = FALSE;
            }
            else
            {
                /*check address matching*/
                if (((J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa)
                     && (metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa))
                    || ((J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa)
                        && (metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET]
                            != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa)))
                {
                    /*address not match*/
                    toContinue = FALSE;
                }
            }
        }
    }
    return toContinue;
}

/*handle TP.CM_BAM reception for RX channel*/
FUNC(void, J1939TP_CODE)
J1939Tp_HandleCmBamReception(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr)
{
    uint32 pgn;
    PduIdType rxSduIdx = 0;
    Std_ReturnType ret;
    uint8 connIdx;
    boolean toContinue = TRUE;
    uint8 head;
    uint16 totalLen;
    boolean sduOccupied;
    PduIdType index;
    /*get PGN from TP.CM_BAM PDU data*/
    pgn = dataInfoPtr->SduDataPtr[J1939TP_CM_BAM_PGN_LSB];
    pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_BAM_PGN_MID]) << J1939TP_CONST_NUMBER_8) | pgn);
    pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_BAM_PGN_MSB]) << J1939TP_CONST_NUMBER_16) | pgn);
    /*get the RX-SDU by PGN for channel*/
    if ((boolean)FALSE == J1939Tp_PBCfgPtr->rxChannels[chnlIdx].isGeneric)
    {
        /*non-generic RX channel*/
        ret = J1939Tp_GetRxSduByChnlPgnWOMeta(chnlIdx, pgn, &rxSduIdx);
        /*Check whether this SDU is occupied*/
        sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
        for (index = rxSduIdx; (index < J1939TP_RX_SDU_NUMBER_MAX) && (TRUE == sduOccupied) && (E_OK == ret); index++)
        {
            /*Search next sduId with the same information*/
            rxSduIdx++;
            ret = J1939Tp_GetRxSduByChnlPgnWOMeta(chnlIdx, pgn, &rxSduIdx);
            /*Update index value*/
            index = rxSduIdx; /* PRQA S 2469 */ /* VL_J1939Tp_2469 */
            sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
        }
    }
    else
    {
        /*generic RX channel*/
        ret = J1939Tp_GetRxSduByChnlPgnWithMeta(chnlIdx, pgn, metaInfoPtr, &rxSduIdx);
        /*Check whether this SDU is occupied*/
        sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
        for (index = rxSduIdx; (index < J1939TP_RX_SDU_NUMBER_MAX) && (TRUE == sduOccupied) && (E_OK == ret); index++)
        {
            /*Search next sduId with the same information*/
            rxSduIdx++;
            ret = J1939Tp_GetRxSduByChnlPgnWithMeta(chnlIdx, pgn, metaInfoPtr, &rxSduIdx);
            /*Update index value*/
            index = rxSduIdx; /* PRQA S 2469 */ /* VL_J1939Tp_2469 */
            sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
        }
    }
    if (E_OK == ret)
    {
        /*try to get connection used by this RX-SDU*/
        connIdx = J1939Tp_GetRxConnByChnlSdu(chnlIdx, rxSduIdx);
        if (J1939TP_CONST_NUMBER_255 != connIdx)
        {
            /*SDU is in processing*/
            /*check if the connection is process the same PGN or not*/
            if ((pgn == J1939Tp_RxConnectionStatus[connIdx].commInfo.pgn)
                && (metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] == J1939Tp_RxConnectionStatus[connIdx].commInfo.sa))
            {
                /*stop old reception to start a new one*/
                if (J1939TP_RX_CONNECTION_START != J1939Tp_RxConnectionStatus[connIdx].state)
                {
                    /*already notified upper module, notify upper to stop old*/
                    PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
                }
                J1939Tp_StopRxConnection(connIdx);
            }
            else
            {
                /*the SDU is processing for another PGN, ignore this PGN*/
                toContinue = FALSE;
            }
        }
        if ((boolean)TRUE == toContinue)
        {
            /* first check Concurrent problem */
            toContinue = J1939Tp_CheckConcurrentIsAllow(
                chnlIdx,
                metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET],
                metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET],
                J1939TP_CONNECTION_BAM);
            if (TRUE == toContinue)
            {
                /*start a new BAM reception for SDU*/
                connIdx = J1939Tp_GetFreeRxConnection();
            }
            else
            {
                /* not allow continue,because Concurrent problem*/
                connIdx = J1939TP_CONST_NUMBER_255;
            }
            if (J1939TP_CONST_NUMBER_255 != connIdx)
            {
                SchM_Enter_J1939Tp_RxConnectionStatus();
                /*use the connection for receive this SDU for channel*/
                head = J1939Tp_RxChnlStatus[chnlIdx].connectListHead;
                J1939Tp_RxChnlStatus[chnlIdx].connectListHead = connIdx;
                J1939Tp_RxConnectionList[connIdx].next = head;
                if (J1939TP_CONST_NUMBER_255 != head)
                {
                    J1939Tp_RxConnectionList[head].previous = connIdx;
                }
                J1939Tp_RxChnlStatus[chnlIdx].tpConnNum++;
                /*fill SDU information in connection*/
                J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_START;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.runType = J1939TP_CONNECTION_BAM;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.chnlIdx = chnlIdx;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx = rxSduIdx;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.sa = metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET];
                J1939Tp_RxConnectionStatus[connIdx].commInfo.da = J1939TP_ADDRESS_GLOBAL;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.pgn = pgn;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.nextPacketNo = J1939TP_CONST_NUMBER_1;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.pkCntInBlock = 0;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS =
                    dataInfoPtr->SduDataPtr[J1939TP_CM_BAM_MSG_PACKET_NUM];
                if (metaInfoPtr->SduLength > J1939TP_META_PRI_OFFSET)
                {
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.prio =
                        (uint8)(metaInfoPtr->SduDataPtr[J1939TP_META_PRI_OFFSET] >> J1939TP_META_PRI_BIT_OFFSET);
                }
                else
                {
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.prio = J1939TP_META_PRI_DEFAULT;
                }
                totalLen = dataInfoPtr->SduDataPtr[J1939TP_CM_BAM_MSG_SIZE_MSB];
                totalLen = (uint16)(totalLen << J1939TP_CONST_NUMBER_8)
                           | (uint16)(dataInfoPtr->SduDataPtr[J1939TP_CM_BAM_MSG_SIZE_LSB]);
                J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen = totalLen;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.totalPacket =
                    dataInfoPtr->SduDataPtr[J1939TP_CM_BAM_MSG_PACKET_NUM];
                /*start timer T1*/
                J1939Tp_RxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_T1;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_T1;
                SchM_Exit_J1939Tp_RxConnectionStatus();
            }
        }
    }
}

/*check and filter the received TP.CM_XXX of CMDT connection for RX channel*/
FUNC(boolean, J1939TP_CODE)
J1939Tp_FilterRxCmRxChnl(uint8 chnlIdx, P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr)
{
    boolean toContinue = FALSE;
    if (chnlIdx < J1939TP_RX_CHANNEL_NUMBER_MAX)
    {
        toContinue = TRUE;
        if (metaInfoPtr->SduLength > J1939TP_META_SA_OFFSET)
        {
            if (metaInfoPtr->SduLength <= J1939TP_META_DA_OFFSET)
            {
                /*no DA information in PDU data, set meta as the  channel Address for
                 * CMDT reception*/
                metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa;
                metaInfoPtr->SduLength = J1939TP_META_DA_OFFSET + J1939TP_CONST_NUMBER_1;
            }
        }
        else
        {
            /*no meta data for PDU, set meta data with channel's*/
            metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa;
            metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa;
            metaInfoPtr->SduLength = J1939TP_META_DA_OFFSET + J1939TP_CONST_NUMBER_1;
        }
        /*check address and channel configuration*/
        if (J1939TP_ADDRESS_GLOBAL == metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET])
        {
            /*DA of PDU must not be global for CMDT reception*/
            toContinue = FALSE;
        }
        else if ((boolean)FALSE == J1939Tp_PBCfgPtr->rxChannels[chnlIdx].isGeneric)
        {
            if (J1939TP_PROTOCOL_CMDT == J1939Tp_RxChnnelPCCfgs[chnlIdx].protocol)
            {
                if ((J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa != metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET])
                    || (J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa != metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET]))
                {
                    /*address not match*/
                    toContinue = FALSE;
                }
            }
            else
            {
                /*not a CMDT RX channel*/
                toContinue = FALSE;
            }
        } /*non-generic RX channel*/
        else
        { /*generic RX channel*/
            if (J1939TP_PROTOCOL_BAM == J1939Tp_RxChnnelPCCfgs[chnlIdx].protocol)
            {
                /*not a CMDT support RX channel*/
                toContinue = FALSE;
            }
            else
            {
                /*check address matching*/
                if (((J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa)
                     && (metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa))
                    || ((J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa)
                        && (metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET]
                            != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa)))
                {
                    /*address not match*/
                    toContinue = FALSE;
                }
            }
        }
    }
    return toContinue;
}

/*handle TP.CM_RTS reception for RX channel*/
/* PRQA S 6010 ++ */ /* VL_MTR_J1939Tp_STCYC */
FUNC(void, J1939TP_CODE)
J1939Tp_HandleCmRtsReception(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr)
/* PRQA S 6010 -- */
{
    uint32 pgn;
    PduIdType rxSduIdx = 0;
    Std_ReturnType ret;
    uint8 connIdx;
    boolean toContinue = FALSE;
    uint8 head;
    uint16 totalLen;
    boolean sduOccupied;
    PduIdType index;
    /*get PGN from TP.CM_RTS PDU data*/
    pgn = dataInfoPtr->SduDataPtr[J1939TP_CM_BAM_PGN_LSB];
    pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_BAM_PGN_MID]) << J1939TP_CONST_NUMBER_8) | pgn);
    pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_BAM_PGN_MSB]) << J1939TP_CONST_NUMBER_16) | pgn);
    /*get the RX-SDU by PGN for channel*/
    if ((boolean)FALSE == J1939Tp_PBCfgPtr->rxChannels[chnlIdx].isGeneric)
    { /*non-generic RX channel*/
        ret = J1939Tp_GetRxSduByChnlPgnWOMeta(chnlIdx, pgn, &rxSduIdx);
        /*Check whether this SDU is occupied*/
        sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
        /*Find out whether there is a existed connection of this sdu. If it exist, restart it*/
        for (index = rxSduIdx; (index < J1939TP_RX_SDU_NUMBER_MAX) && (TRUE == sduOccupied) && (E_OK == ret); index++)
        { /*try to get connection used by this RX-SDU*/
            connIdx = J1939Tp_GetRxConnByChnlSdu(chnlIdx, rxSduIdx);
            /*SDU is in processing*/ /*check if the connection is process the same PGN or not*/
            if ((pgn == J1939Tp_RxConnectionStatus[connIdx].commInfo.pgn)
                && (metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] == J1939Tp_RxConnectionStatus[connIdx].commInfo.sa))
            { /*stop old reception to start a new one*/
                if (J1939TP_RX_CONNECTION_START != J1939Tp_RxConnectionStatus[connIdx].state)
                {
                    /*already notified upper module, notify to stop*/
                    PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
                }
                J1939Tp_StopRxConnection(connIdx);
                /*Restart the connection*/
                toContinue = TRUE;
                break;
            }
            else
            { /*Search next sduId with the same information*/
                rxSduIdx++;
                ret = J1939Tp_GetRxSduByChnlPgnWOMeta(chnlIdx, pgn, &rxSduIdx);
                index = rxSduIdx; /* PRQA S 2469 */ /* VL_J1939Tp_2469 */
                sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
            }
        }
        /*There is no existed connection which use the same information. Start a new connection*/
        if (FALSE == toContinue)
        {
            rxSduIdx = 0;
            ret = J1939Tp_GetRxSduByChnlPgnWOMeta(chnlIdx, pgn, &rxSduIdx);
            /*Check whether this SDU is occupied*/
            sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
            for (index = rxSduIdx; (index < J1939TP_RX_SDU_NUMBER_MAX) && (TRUE == sduOccupied) && (E_OK == ret);
                 index++)
            { /*Search next sduId with the same information*/
                rxSduIdx++;
                ret = J1939Tp_GetRxSduByChnlPgnWOMeta(chnlIdx, pgn, &rxSduIdx);
                index = rxSduIdx; /* PRQA S 2469 */ /* VL_J1939Tp_2469 */
                sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
            }
            if ((rxSduIdx < J1939TP_RX_SDU_NUMBER_MAX) && (E_OK == ret))
            { /*Find a valid SDU*/
                toContinue = TRUE;
            }
        }
    }
    else
    {
        /*generic RX channel*/
        ret = J1939Tp_GetRxSduByChnlPgnWithMeta(chnlIdx, pgn, metaInfoPtr, &rxSduIdx);
        /*Check whether this SDU is occupied*/
        sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
        /*Find out whether there is a existed connection of this sdu. If it exist, restart it*/
        for (index = rxSduIdx; (index < J1939TP_RX_SDU_NUMBER_MAX) && (TRUE == sduOccupied) && (E_OK == ret); index++)
        { /*try to get connection used by this RX-SDU*/
            connIdx = J1939Tp_GetRxConnByChnlSdu(chnlIdx, rxSduIdx);
            /*SDU is in processing*/
            /*check if the connection is process the same PGN or not*/
            if ((pgn == J1939Tp_RxConnectionStatus[connIdx].commInfo.pgn)
                && (metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] == J1939Tp_RxConnectionStatus[connIdx].commInfo.sa))
            { /*stop old reception to start a new one*/
                if (J1939TP_RX_CONNECTION_START != J1939Tp_RxConnectionStatus[connIdx].state)
                { /*already notified upper module, notify to stop*/
                    PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
                }
                J1939Tp_StopRxConnection(connIdx);
                /*Restart the connection*/
                toContinue = TRUE;
                break;
            }
            else
            { /*Search next sduId with the same information*/
                rxSduIdx++;
                ret = J1939Tp_GetRxSduByChnlPgnWithMeta(chnlIdx, pgn, metaInfoPtr, &rxSduIdx);
                index = rxSduIdx; /* PRQA S 2469 */ /* VL_J1939Tp_2469 */
                sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
            }
        }
        /*There is no existed connection which use the same information. Start a new connection*/
        if (FALSE == toContinue)
        {
            rxSduIdx = 0;
            ret = J1939Tp_GetRxSduByChnlPgnWithMeta(chnlIdx, pgn, metaInfoPtr, &rxSduIdx);
            /*Check whether this SDU is occupied*/
            sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
            for (index = rxSduIdx; (index < J1939TP_RX_SDU_NUMBER_MAX) && (TRUE == sduOccupied) && (E_OK == ret);
                 index++)
            { /*Search next sduId with the same information*/
                rxSduIdx++;
                ret = J1939Tp_GetRxSduByChnlPgnWithMeta(chnlIdx, pgn, metaInfoPtr, &rxSduIdx);
                index = rxSduIdx; /* PRQA S 2469 */ /* VL_J1939Tp_2469 */
                sduOccupied = J1939Tp_IsRxSduProcessing(chnlIdx, rxSduIdx);
            }
            if ((rxSduIdx < J1939TP_RX_SDU_NUMBER_MAX) && (E_OK == ret))
            { /*Find a valid SDU*/
                toContinue = TRUE;
            }
        }
    }
    if ((boolean)TRUE == toContinue)
    {
        /* first check Concurrent problem */
        toContinue = J1939Tp_CheckConcurrentIsAllow(
            chnlIdx,
            metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET],
            metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET],
            J1939TP_CONNECTION_CMDT);
        if (TRUE == toContinue)
        { /*start a new CMDT reception for SDU*/
            connIdx = J1939Tp_GetFreeRxConnection();
        }
        else
        { /* not allow continue,because Concurrent problem,this scene shall send abort */
            connIdx = J1939TP_CONST_NUMBER_255;
            J1939_RxSendAbort(
                chnlIdx,
                pgn,
                J1939TP_CM_ABRT_REASON_1,
                metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET],
                metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET]);
        }
        if (J1939TP_CONST_NUMBER_255 != connIdx)
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            uint8 maxPackets = dataInfoPtr->SduDataPtr[J1939TP_CM_RTS_MAX_PACKET_NUM];
            /*use the connection for receive this SDU for channel*/
            head = J1939Tp_RxChnlStatus[chnlIdx].connectListHead;
            J1939Tp_RxChnlStatus[chnlIdx].connectListHead = connIdx;
            J1939Tp_RxConnectionList[connIdx].next = head;
            if (J1939TP_CONST_NUMBER_255 != head)
            {
                J1939Tp_RxConnectionList[head].previous = connIdx;
            }
            J1939Tp_RxChnlStatus[chnlIdx].tpConnNum++;
            /*fill SDU information in connection*/
            J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_START;
            J1939Tp_RxConnectionStatus[connIdx].commInfo.runType = J1939TP_CONNECTION_CMDT;
            J1939Tp_RxConnectionStatus[connIdx].commInfo.chnlIdx = chnlIdx;
            J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx = rxSduIdx;
            J1939Tp_RxConnectionStatus[connIdx].commInfo.sa = metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET];
            J1939Tp_RxConnectionStatus[connIdx].commInfo.da = metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET];
            J1939Tp_RxConnectionStatus[connIdx].commInfo.pgn = pgn;
            J1939Tp_RxConnectionStatus[connIdx].commInfo.nextPacketNo = J1939TP_CONST_NUMBER_1;
            J1939Tp_RxConnectionStatus[connIdx].commInfo.pkCntInBlock = 0u;
            J1939Tp_RxConnectionStatus[connIdx].commInfo.maxPackets =
                ((J1939Tp_RxSduTpParameter[rxSduIdx] == 0u) || (maxPackets <= J1939Tp_RxSduTpParameter[rxSduIdx]))
                    ? maxPackets
                    : J1939Tp_RxSduTpParameter[rxSduIdx];
            if (metaInfoPtr->SduLength > J1939TP_META_PRI_OFFSET)
            {
                J1939Tp_RxConnectionStatus[connIdx].commInfo.prio =
                    (uint8)(metaInfoPtr->SduDataPtr[J1939TP_META_PRI_OFFSET] >> J1939TP_META_PRI_BIT_OFFSET);
            }
            else
            {
                J1939Tp_RxConnectionStatus[connIdx].commInfo.prio = J1939TP_META_PRI_DEFAULT;
            }
            totalLen = dataInfoPtr->SduDataPtr[J1939TP_CM_RTS_MSG_SIZE_MSB];
            totalLen = (uint16)(totalLen << J1939TP_CONST_NUMBER_8)
                       | (uint16)(dataInfoPtr->SduDataPtr[J1939TP_CM_RTS_MSG_SIZE_LSB]);
            J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen = totalLen;
            J1939Tp_RxConnectionStatus[connIdx].commInfo.totalPacket =
                dataInfoPtr->SduDataPtr[J1939TP_CM_RTS_MSG_PACKET_NUM];
            /*start timer TR*/
            J1939Tp_RxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TR;
            J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_TR;
            SchM_Exit_J1939Tp_RxConnectionStatus();
        }
    }
}

/*handle TP.CM_ABRT reception for RX channel*/
FUNC(boolean, J1939TP_CODE)
J1939Tp_HandleRxCmAbrtRxChnl(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr)
{
    boolean toContinue = TRUE;
    uint8 connIdx;
    uint32 pgn;
    PduIdType rxSduIdx;
    /*get connection whose SA/DA match the meta data information*/
    connIdx = J1939Tp_GetRxTpConnByChnlWithMeta(chnlIdx, metaInfoPtr);
    if ((J1939TP_CONST_NUMBER_255 != connIdx)
        && (J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType))
    {
        /*a connection for the same SA/DA found, check if it is processing the
         * PGN which to be abort*/
        pgn = dataInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_LSB];
        pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_MID]) << J1939TP_CONST_NUMBER_8) | pgn);
        pgn = (uint32)(((uint32)(dataInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_MSB]) << J1939TP_CONST_NUMBER_16) | pgn);
        if (pgn == J1939Tp_RxConnectionStatus[connIdx].commInfo.pgn)
        {
            /*get the SDU id, and notify upper for abortion*/
            rxSduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
            /*notify upper module, only if already notify upper for start of
             * reception*/
            if (J1939TP_RX_CONNECTION_START != J1939Tp_RxConnectionStatus[connIdx].state)
            {
                PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
            }
            /*stop the connection for channel*/
            J1939Tp_StopRxConnection(connIdx);
            toContinue = FALSE;
        }
    }
    return toContinue;
}

/*try to handle RX channel TP.CM_XX confirmation*/
FUNC(boolean, J1939TP_CODE) J1939Tp_HandleCmCfmRxChnl(uint8 chnlIdx)
{
    boolean toContinue = TRUE;
    uint8 connIdx;
    boolean found = FALSE;
    /*iterate the connection list of the channel to check whether the connection
     * is waiting for a TP.CM confirmation from lower module*/
    connIdx = J1939Tp_RxChnlStatus[chnlIdx].connectListHead;
    while (((boolean)FALSE == found) && (J1939TP_CONST_NUMBER_255 != connIdx))
    {
        if ((J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
            && ((J1939TP_RX_CONNECTION_V4_FC_CFM == J1939Tp_RxConnectionStatus[connIdx].state)
                || (J1939TP_RX_CONNECTION_V4_ACK_CFM == J1939Tp_RxConnectionStatus[connIdx].state)))
        {
            found = TRUE;
        }
        else
        {
            connIdx = J1939Tp_RxConnectionList[connIdx].next;
        }
    }
    if ((boolean)TRUE == found)
    {
        SchM_Enter_J1939Tp_RxConnectionStatus();
        /*a connection found, handle the confirmation for it*/
        toContinue = FALSE;
        /*stop the timer*/
        J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = 0;
        /*update connection status according to the old state*/
        if (J1939TP_RX_CONNECTION_V4_FC_CFM == J1939Tp_RxConnectionStatus[connIdx].state)
        {
            /*confirmation for TP.CM_CTS*/
            if ((boolean)TRUE == J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed)
            {
                /*a wait CTS just sent, start timer TH, set the connection
                 * state to continue requesting buffer for reception*/
                J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_RQST_BUF;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TH;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_TH;
            }
            else
            {
                /*a normal CTS sent, start timer T2, and set the connection to
                 * continue to receiving block data*/
                J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_BLOCK_RECEIVING;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_T2;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_T2;
            }
        } /*TP.CM_CTS confirmation*/
        else
        {
            /*confirmation for TP.CM_ENDOfMsgACK*/
            /*set connection state for ACK confirmed*/
            J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_ACK_CFMED;
        }
        SchM_Exit_J1939Tp_RxConnectionStatus();
    }
    return toContinue;
}

/*main function for reception of channels*/
FUNC(void, J1939TP_CODE) J1939Tp_MainFunctionRx(void)
{
    uint8 chnlIdx;
    /*iteration and handle every reception channel*/
    for (chnlIdx = 0; chnlIdx < J1939TP_RX_CHANNEL_NUMBER_MAX; chnlIdx++)
    {
        if (J1939TP_CONST_NUMBER_255 != J1939Tp_RxChnlStatus[chnlIdx].connectListHead)
        {
            /*there is connection in processing state*/
            J1939Tp_HandleRxChnlRxConnection(chnlIdx);
        }
    }
}

/*********development checking functions***************************/
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*check PB configuration validation for RX channel*/
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CheckRxChannelPBCfg(P2CONST(J1939Tp_ConfigType, AUTOMATIC, J1939TP_APPL_DATA) configPtr)
{
    Std_ReturnType result = E_OK;
    uint8 chnlIdx;
    uint8 index;
    for (chnlIdx = 0; (chnlIdx < J1939TP_RX_CHANNEL_NUMBER_MAX) && (E_OK == result); chnlIdx++)
    {
        if ((boolean)FALSE == configPtr->rxChannels[chnlIdx].isGeneric)
        {
            /*non-generic channel, SA/DA both must be specific address*/
            if ((J1939TP_ADDRESS_NULL == configPtr->rxChannels[chnlIdx].rxSa)
                || (J1939TP_ADDRESS_NULL == configPtr->rxChannels[chnlIdx].rxDa)
                || (J1939TP_PROTOCOL_NONE == J1939Tp_RxChnnelPCCfgs[chnlIdx].protocol))
            {
                result = E_NOT_OK;
            }
            else
            {
                /*check NPDU and SDU configuration of this channel*/
                for (index = 0; (index < J1939TP_RX_SDU_NUMBER_MAX) && (E_OK == result); index++)
                {
                    if (configPtr->rxSdus[index].chnlIdx == chnlIdx)
                    {
                        /*SDU is valid when no meta data or with meta data equals
                         * channel value*/
                        if ((configPtr->rxSdus[index].metaLen > J1939TP_META_SA_OFFSET)
                            && (configPtr->rxSdus[index].sa != J1939TP_ADDRESS_NULL)
                            && (configPtr->rxSdus[index].sa != configPtr->rxChannels[chnlIdx].rxSa))
                        {
                            result = E_NOT_OK;
                        }
                        if ((configPtr->rxSdus[index].metaLen > J1939TP_META_DA_OFFSET)
                            && (configPtr->rxSdus[index].da != J1939TP_ADDRESS_NULL)
                            && (configPtr->rxSdus[index].da != configPtr->rxChannels[chnlIdx].rxDa))
                        {
                            result = E_NOT_OK;
                        }
                    }
                }
            }
        } /*non-generic RX channel*/
        else
        {
            /*check PB configuration validation for generic RX channel*/
            result = J1939Tp_CheckGenericRxChannelPBCfg(configPtr, chnlIdx);
        }
    }
    return result;
}

#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
/*check parameter for API J1939Tp_CancelReceive*/
FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckCancelReceiveParameter(PduIdType rxSduId)
{
    Std_ReturnType result = E_OK;
    if (J1939TP_OFF == J1939Tp_ModuleState)
    {
        /*report DET error*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_CANCEL_RECEIVE,
            J1939TP_E_UNINIT);
        result = E_NOT_OK;
    }
    else if (
        (rxSduId >= J1939TP_RX_SDU_NUMBER_MAX)
        || (J1939Tp_PBCfgPtr->rxSdus[rxSduId].chnlIdx >= J1939TP_RX_CHANNEL_NUMBER_MAX)
        || ((boolean)FALSE == J1939Tp_RxChnnelPCCfgs[J1939Tp_PBCfgPtr->rxSdus[rxSduId].chnlIdx].rxCanCellSupport))
    {
        /*report DET error*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_CANCEL_RECEIVE,
            J1939TP_E_INVALID_PDU_SDU_ID);
        result = E_NOT_OK;
    }
    else
    {
        /* nothing */
    }
    return result;
}
#endif

/*check received TP.CM_RTS*/
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CheckTpCmRTS(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    Std_ReturnType result = E_OK;
    uint16 totalLen;
    uint8 totalPackets;
    uint32 pgn;
    uint8 chnlIdx;
    boolean found;
    chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].rxChannel;
    /*get total message length from frame data*/
    totalLen = pduInfoPtr->SduDataPtr[J1939TP_CM_RTS_MSG_SIZE_LSB];
    totalLen =
        (uint16)((uint16)(pduInfoPtr->SduDataPtr[J1939TP_CM_RTS_MSG_SIZE_MSB]) << J1939TP_CONST_NUMBER_8) | totalLen;
    /*get total number of packets in frame data*/
    totalPackets = pduInfoPtr->SduDataPtr[J1939TP_CM_RTS_MSG_PACKET_NUM];
    /*get pgn from frame data*/
    pgn = pduInfoPtr->SduDataPtr[J1939TP_CM_RTS_PGN_LSB];
    pgn = (uint32)(((uint32)(pduInfoPtr->SduDataPtr[J1939TP_CM_RTS_PGN_MID]) << J1939TP_CONST_NUMBER_8) | pgn);
    pgn = (uint32)(((uint32)(pduInfoPtr->SduDataPtr[J1939TP_CM_RTS_PGN_MSB]) << J1939TP_CONST_NUMBER_16) | pgn);
    if (chnlIdx >= J1939TP_RX_CHANNEL_NUMBER_MAX)
    {
        /*invalid NPDU channel configure*/
        result = E_NOT_OK;
    }
    else if ((totalLen <= J1939TP_CONST_NUMBER_8) || (totalLen > J1939TP_PG_LEN_MAX))
    {
        /*invalid total message length*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_RXINDICATION,
            J1939TP_E_INVALID_TMS);
        result = E_NOT_OK;
    }
    else if (
        totalPackets != (uint8)((totalLen + J1939TP_DT_PACKET_LEN - J1939TP_CONST_NUMBER_1) / J1939TP_DT_PACKET_LEN))
    {
        /*invalid total number of packets in TP.CM_RTS*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_RXINDICATION,
            J1939TP_E_INVALID_TNOP);
        result = E_NOT_OK;
    }
    else
    {
        /*check if PGN support by channel or not*/
        found = J1939Tp_RxPgnSupportByChnl(chnlIdx, pgn);
        if ((boolean)FALSE == found)
        {
            /*unexpected PGN in TP.CM_RTS*/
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

/*check received TP.CM_BAM*/
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CheckTpCmBAM(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    Std_ReturnType result = E_OK;
    uint16 totalLen;
    uint8 totalPackets;
    uint32 pgn;
    uint8 chnlIdx;
    boolean found;
    chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].rxChannel;
    /*get total message length from frame data*/
    totalLen = pduInfoPtr->SduDataPtr[J1939TP_CM_BAM_MSG_SIZE_LSB];
    totalLen =
        (uint16)((uint16)(pduInfoPtr->SduDataPtr[J1939TP_CM_BAM_MSG_SIZE_MSB]) << J1939TP_CONST_NUMBER_8) | totalLen;
    /*get total number of packets in frame data*/
    totalPackets = pduInfoPtr->SduDataPtr[J1939TP_CM_BAM_MSG_PACKET_NUM];
    /*get pgn from frame data*/
    pgn = pduInfoPtr->SduDataPtr[J1939TP_CM_BAM_PGN_LSB];
    pgn = (uint32)(((uint32)(pduInfoPtr->SduDataPtr[J1939TP_CM_BAM_PGN_MID]) << J1939TP_CONST_NUMBER_8) | pgn);
    pgn = (uint32)(((uint32)(pduInfoPtr->SduDataPtr[J1939TP_CM_BAM_PGN_MSB]) << J1939TP_CONST_NUMBER_16) | pgn);
    if (chnlIdx >= J1939TP_RX_CHANNEL_NUMBER_MAX)
    {
        /*invalid NPDU channel configure*/
        result = E_NOT_OK;
    }
    else if ((totalLen <= J1939TP_CONST_NUMBER_8) || (totalLen > J1939TP_PG_LEN_MAX))
    {
        /*invalid total message length*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_RXINDICATION,
            J1939TP_E_INVALID_TMS);
        result = E_NOT_OK;
    }
    else if (
        totalPackets != (uint8)((totalLen + J1939TP_DT_PACKET_LEN - J1939TP_CONST_NUMBER_1) / J1939TP_DT_PACKET_LEN))
    {
        /*invalid total number of packets in TP.CM_BAM*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_RXINDICATION,
            J1939TP_E_INVALID_TNOP);
        result = E_NOT_OK;
    }
    else
    {
        /*check PGN support by channel or not*/
        found = J1939Tp_RxPgnSupportByChnl(chnlIdx, pgn);
        if ((boolean)FALSE == found)
        {
            /*unexpected PGN in TP.CM_BAM*/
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

/*check PGN support by channel or not*/
FUNC(boolean, J1939TP_CODE)
J1939Tp_RxPgnSupportByChnl(uint8 chnlIdx, uint32 pgn)
{
    boolean found = FALSE;
    uint8 index;
    uint8 numOfPg;
    P2CONST(J1939Tp_PgPCCfgType, AUTOMATIC, J1939TP_CONST_UNSPECIFIED) pgCfgPtr;
    numOfPg = J1939Tp_RxChnnelPCCfgs[chnlIdx].numOfPg;
    pgCfgPtr = J1939Tp_RxChnnelPCCfgs[chnlIdx].rxPgs;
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

/*check parameter for API J1939Tp_RxIndication, the NPDU is direct NPDU*/
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CheckDirectRxIndicationParameter(
    PduIdType rxPduId,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    Std_ReturnType result;
    uint32 pgn;
    uint8 chnlIdx;
    uint8 pf;
    uint8 da;
    uint8 sa;
    uint8 pgnIdx;
    uint8 metaLen;
    chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].rxChannel;
    metaLen = J1939Tp_PBCfgPtr->rxNPduMetaLen[rxPduId];
    if (pduInfoPtr->SduLength > ((PduLengthType)J1939TP_CONST_NUMBER_8))
    {
        /*invalid length, report DET error*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_RXINDICATION,
            J1939TP_E_PARAM_POINTER);
        result = E_NOT_OK;
    }
    else if (chnlIdx >= J1939TP_RX_CHANNEL_NUMBER_MAX)
    {
        /*invalid configure for RXNPDU and channel*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_RXINDICATION,
            J1939TP_E_INVALID_PDU_SDU_ID);
        result = E_NOT_OK;
    }
    else
    {
        /*get pgn by channel direct NPDU ID*/
        result = J1939Tp_GetPgnByChnlRxDirectNPduId(rxPduId, &pgn);
        if (E_OK != result)
        {
            /*invalid configure for direct NPDU and PGN*/
            (void)Det_ReportRuntimeError(
                J1939TP_MODULE_ID,
                J1939TP_INSTANCE_ID,
                J1939TP_SERVICE_ID_RXINDICATION,
                J1939TP_E_INVALID_PDU_SDU_ID);
            result = E_NOT_OK;
        }
        else
        {
            /*get PGN PF*/
            pf = (uint8)(pgn >> J1939TP_CONST_NUMBER_8);
            if (metaLen != 0u)
            { /*check meta data information*/
                sa = pduInfoPtr->MetaDataPtr[J1939TP_META_SA_OFFSET];
                if (metaLen > J1939TP_META_DA_OFFSET)
                {
                    da = pduInfoPtr->MetaDataPtr[J1939TP_META_DA_OFFSET];
                }
                if (((J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa)
                     && (sa != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa))
                    || ((metaLen > J1939TP_META_DA_OFFSET) && (pf < J1939TP_PGN_PF_BOUNDARY)
                        && (J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa)
                        && (da != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa)))
                {
                    /*notify upper module*/
                    PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxPduId].sduUperId, E_NOT_OK);
                    /* meta information not match */
                    result = E_NOT_OK;
                }
            }
        }
    }
    return result;
}

/*check parameter for API J1939Tp_RxIndication, the NPDU is TP.DT*/
FUNC(Std_ReturnType, J1939TP_CODE)
J1939Tp_CheckDTRxIndicationParameter(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    Std_ReturnType result = E_OK;
    uint8 chnlIdx;
    uint8 metaLen;
    uint8 connIdx = J1939TP_CONST_NUMBER_255;
    uint8 metaData[J1939TP_META_LEN_MAX];
    uint8 sn;
    PduIdType rxSduIdx;
    PduInfoType metaInfo;
    chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].rxChannel;
    metaLen = J1939Tp_PBCfgPtr->rxNPduMetaLen[rxPduId];
    metaInfo.SduLength = metaLen;
    metaInfo.SduDataPtr = metaData;
    metaInfo.MetaDataPtr = NULL_PTR;
    if (pduInfoPtr->SduLength != ((PduLengthType)J1939TP_CONST_NUMBER_8))
    {
        /*invalid length, report DET error*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_RXINDICATION,
            J1939TP_E_PARAM_POINTER);
        result = E_NOT_OK;
    }
    else if (chnlIdx >= J1939TP_RX_CHANNEL_NUMBER_MAX)
    {
        /*invalid configure for RXNPDU and channel*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_RXINDICATION,
            J1939TP_E_INVALID_PDU_SDU_ID);
        result = E_NOT_OK;
    }
    else
    {
        /*get connection for this DT receiving*/
        if (0u == metaLen)
        {
            connIdx = J1939Tp_GetRxTpConnByChnlWOMeta(chnlIdx);
        }
        else
        {
            /*get SA of DT*/
            metaData[J1939TP_META_SA_OFFSET] = pduInfoPtr->MetaDataPtr[J1939TP_META_SA_OFFSET];
            if (metaLen > J1939TP_META_DA_OFFSET)
            {
                metaData[J1939TP_META_DA_OFFSET] = pduInfoPtr->MetaDataPtr[J1939TP_META_DA_OFFSET];
            }
            if ((boolean)FALSE == J1939Tp_PBCfgPtr->rxChannels[chnlIdx].isGeneric)
            {
                if ((metaData[J1939TP_META_SA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa)
                    || ((metaLen > J1939TP_META_DA_OFFSET)
                        && (metaData[J1939TP_META_DA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa)))
                {
                    result = E_NOT_OK;
                }
            }
            else
            {
                /*generic channel, every non-variable address must be equal.*/
                if (((J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa)
                     && (metaData[J1939TP_META_SA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa))
                    || ((metaLen > J1939TP_META_DA_OFFSET)
                        && (J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa)
                        && (metaData[J1939TP_META_DA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa)))
                {
                    result = E_NOT_OK;
                }
            }
            if (E_OK == result)
            {
                connIdx = J1939Tp_GetRxTpConnByChnlWithMeta(chnlIdx, &metaInfo);
            }
        }
        if (J1939TP_CONST_NUMBER_255 == connIdx)
        {
            /* unexpected DT */
            result = E_NOT_OK;
        }
        else
        {
            /*get sn of the DT*/
            sn = pduInfoPtr->SduDataPtr[J1939TP_DT_SN];
            if ((J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
#if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
                && ((boolean)FALSE == J1939Tp_RxChnnelPCCfgs[chnlIdx].rxRetrySupport)
#endif
                && (J1939Tp_RxConnectionStatus[connIdx].commInfo.nextPacketNo != sn))
            {
                /*unexpected serial number in received TP.DT*/
                rxSduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
                /*Notified upper module*/
                PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
                if (J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
                {
                    J1939Tp_AbortReception(connIdx, J1939TP_CM_ABRT_REASON_7);
                }
                else
                {
                    /*Stop the connection*/
                    J1939Tp_StopRxConnection(connIdx);
                }
                result = E_NOT_OK;
            }
        }
    }
    return result;
}

#define J1939TP_STOP_SEC_CODE
#include "J1939Tp_MemMap.h"

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
#define J1939TP_START_SEC_CODE
#include "J1939Tp_MemMap.h"
/*release RX connection*/
static FUNC(void, J1939TP_CODE) J1939Tp_ReleaseRxConnection(uint8 connectionIdx)
{
    /*connection not in used list for channel*/
    J1939Tp_RxConnectionList[connectionIdx].next = J1939TP_CONST_NUMBER_255;
    J1939Tp_RxConnectionList[connectionIdx].previous = J1939TP_CONST_NUMBER_255;
    /*initialize connection runtime status information*/
    J1939Tp_RxConnectionStatus[connectionIdx].state = J1939TP_RX_CONNECTION_IDLE;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.chnlIdx = J1939TP_CONST_NUMBER_255;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.currrentBS = 0;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.da = J1939TP_ADDRESS_NULL;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.sa = J1939TP_ADDRESS_NULL;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.pgn = 0;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.prio = J1939TP_PRIO_DEFAULT;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.nextPacketNo = 0;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.runType = J1939TP_CONNECTION_NONE;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.sduIdx = J1939TP_COMSTACK_PDUID_INVALID;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.totalLen = 0;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.totalPacket = 0;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.maxPackets = 0;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.pkCntInBlock = 0;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.timerType = J1939TP_TIMER_NONE;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.timerCnt = 0;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.ctsWTUsed = FALSE;
#if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.retryFlag = FALSE;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.retryTimer = 0;
    J1939Tp_RxConnectionStatus[connectionIdx].commInfo.retryErrorCnt = 0;
#endif /*J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON*/
}

/*get RX SDU by the PGN from channel without meta information*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_GetRxSduByChnlPgnWOMeta(uint8 chnlIdx, uint32 pgn, P2VAR(PduIdType, AUTOMATIC, AUTOMATIC) rxSduId)
{
    Std_ReturnType result = E_NOT_OK;
    PduIdType index;
    uint8 pgnIdx;
    for (index = *rxSduId; (index < J1939TP_RX_SDU_NUMBER_MAX) && (E_NOT_OK == result); index++)
    {
        pgnIdx = J1939Tp_PBCfgPtr->rxSdus[index].pgnIdx;
        if ((J1939Tp_PBCfgPtr->rxSdus[index].chnlIdx == chnlIdx)
            && (J1939Tp_RxChnnelPCCfgs[chnlIdx].rxPgs[pgnIdx].pgn == pgn))
        {
            *rxSduId = index;
            result = E_OK;
        }
    }
    return result;
}

/*get RX SDU by the PGN from channel with meta information*/
static FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_GetRxSduByChnlPgnWithMeta(
    uint8 chnlIdx,
    uint32 pgn,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) metaInfo,
    P2VAR(PduIdType, AUTOMATIC, AUTOMATIC) rxSduId)
{
    Std_ReturnType result = E_NOT_OK;
    PduIdType index;
    uint8 pgnIdx;
    for (index = *rxSduId; (index < J1939TP_RX_SDU_NUMBER_MAX) && (E_NOT_OK == result); index++)
    {
        pgnIdx = J1939Tp_PBCfgPtr->rxSdus[index].pgnIdx;
        if ((J1939Tp_PBCfgPtr->rxSdus[index].chnlIdx == chnlIdx)
            && (J1939Tp_RxChnnelPCCfgs[chnlIdx].rxPgs[pgnIdx].pgn == pgn))
        {
            if (((J1939Tp_PBCfgPtr->rxSdus[index].da == metaInfo->SduDataPtr[J1939TP_META_DA_OFFSET])
                 && (J1939Tp_PBCfgPtr->rxSdus[index].sa == metaInfo->SduDataPtr[J1939TP_META_SA_OFFSET]))
                || ((J1939TP_ADDRESS_NULL == J1939Tp_PBCfgPtr->rxSdus[index].da)
                    && (J1939Tp_PBCfgPtr->rxSdus[index].sa == metaInfo->SduDataPtr[J1939TP_META_SA_OFFSET]))
                || ((metaInfo->SduDataPtr[J1939TP_META_DA_OFFSET] == J1939Tp_PBCfgPtr->rxSdus[index].da)
                    && (J1939Tp_PBCfgPtr->rxSdus[index].sa == J1939TP_ADDRESS_NULL))
                || ((J1939TP_ADDRESS_NULL == J1939Tp_PBCfgPtr->rxSdus[index].da)
                    && (J1939Tp_PBCfgPtr->rxSdus[index].sa == J1939TP_ADDRESS_NULL)))
            {
                *rxSduId = index;
                result = E_OK;
            }
        }
    }
    return result;
}

/*get the RX connection of SDU*/
static FUNC(uint8, J1939TP_CODE) J1939Tp_GetRxConnByChnlSdu(uint8 chnlIdx, PduIdType rxSduId)
{
    uint8 connIdx;
    uint8 result = J1939TP_CONST_NUMBER_255;
    connIdx = J1939Tp_RxChnlStatus[chnlIdx].connectListHead;
    while (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        if (rxSduId == J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx)
        {
            result = connIdx;
            connIdx = J1939TP_CONST_NUMBER_255;
        }
        else
        {
            connIdx = J1939Tp_RxConnectionList[connIdx].next;
        }
    }
    return result;
}

/*get RX TP connection with out meta information*/
static FUNC(uint8, J1939TP_CODE) J1939Tp_GetRxTpConnByChnlWOMeta(uint8 chnlIdx)
{
    uint8 result = J1939TP_CONST_NUMBER_255;
    uint8 connIdx;
    connIdx = J1939Tp_RxChnlStatus[chnlIdx].connectListHead;
    while (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        if ((J1939TP_CONNECTION_BAM == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
            || (J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType))
        {
            result = connIdx;
            connIdx = J1939TP_CONST_NUMBER_255;
        }
        else
        {
            connIdx = J1939Tp_RxConnectionList[connIdx].next;
        }
    }
    return result;
}

/*get RX TP connection with meta information for generic channel*/
static FUNC(uint8, J1939TP_CODE)
    J1939Tp_GetRxTpConnByChnlWithMeta(uint8 chnlIdx, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr)
{
    uint8 result = J1939TP_CONST_NUMBER_255;
    uint8 connIdx;
    connIdx = J1939Tp_RxChnlStatus[chnlIdx].connectListHead;
    while (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        if (((J1939TP_CONNECTION_BAM == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
             || (J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType))
            && (metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] == J1939Tp_RxConnectionStatus[connIdx].commInfo.sa))
        {
            if (metaInfoPtr->SduLength == J1939TP_META_DA_OFFSET)
            {
                result = connIdx;
                connIdx = J1939TP_CONST_NUMBER_255;
            }
            else if (metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] == J1939Tp_RxConnectionStatus[connIdx].commInfo.da)
            {
                result = connIdx;
                connIdx = J1939TP_CONST_NUMBER_255;
            }
            else
            {
                /*not match*/
            }
        }
        if (J1939TP_CONST_NUMBER_255 == result)
        {
            connIdx = J1939Tp_RxConnectionList[connIdx].next;
        }
    }
    return result;
}

/*stop the RX connection, release the connection and disconnect from channel*/
static FUNC(void, J1939TP_CODE) J1939Tp_StopRxConnection(uint8 connIdx)
{
    uint8 chnlIdx;
    uint8 connPre;
    uint8 connNext;
    J1939Tp_ConnectionRunTypeType connType;
    SchM_Enter_J1939Tp_RxConnectionStatus();
    chnlIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.chnlIdx;
    connType = J1939Tp_RxConnectionStatus[connIdx].commInfo.runType;
    /*release connection*/
    connPre = J1939Tp_RxConnectionList[connIdx].previous;
    connNext = J1939Tp_RxConnectionList[connIdx].next;
    J1939Tp_ReleaseRxConnection(connIdx);
    /*update channel connection list*/
    if (J1939TP_CONST_NUMBER_255 == connPre)
    {
        /*it is the head of list*/
        J1939Tp_RxChnlStatus[chnlIdx].connectListHead = connNext;
    }
    else
    {
        J1939Tp_RxConnectionList[connPre].next = connNext;
    }
    if (J1939TP_CONST_NUMBER_255 != connNext)
    {
        /*not the last one*/
        J1939Tp_RxConnectionList[connNext].previous = connPre;
    }
    if (J1939TP_CONNECTION_DIRECT == connType)
    {
        J1939Tp_RxChnlStatus[chnlIdx].directConnNum--;
    }
    else
    {
        J1939Tp_RxChnlStatus[chnlIdx].tpConnNum--;
    }
    SchM_Exit_J1939Tp_RxConnectionStatus();
}

static FUNC(void, J1939TP_CODE) J1939_RxSendAbort(
    VAR(uint8, J1939TP_APPL_DATA) chnlIdx,
    VAR(uint32, J1939TP_APPL_DATA) pgn,
    VAR(uint8, J1939TP_APPL_DATA) reason,
    VAR(uint8, J1939TP_APPL_DATA) sa,
    VAR(uint8, J1939TP_APPL_DATA) da)
{
    uint8 abrtPgData[J1939TP_CONST_NUMBER_8];
    uint8 metaData[J1939TP_META_LEN_MAX];
    PduInfoType abrtPgInfo;
    PduIdType txCmNpduIdx;
    txCmNpduIdx = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].txCmNpduIdx;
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
        metaData[J1939TP_META_SA_OFFSET] = da;
        if (J1939Tp_PBCfgPtr->txNPduInfo[txCmNpduIdx].metaLen > J1939TP_META_DA_OFFSET)
        {
            metaData[J1939TP_META_DA_OFFSET] = sa;
            if (J1939Tp_PBCfgPtr->txNPduInfo[txCmNpduIdx].metaLen > J1939TP_META_PRI_OFFSET)
            {
                metaData[J1939TP_META_RESERVE_OFFSET] = J1939TP_CONST_NUMBER_255;
                metaData[J1939TP_META_PRI_OFFSET] = (uint8)(J1939TP_META_PRI_DEFAULT << J1939TP_META_PRI_BIT_OFFSET);
            }
        }
    }
    /*call CanIf_Transmit to send the TP.CM_ABRT*/
    (void)CanIf_Transmit(J1939Tp_PBCfgPtr->txNPduInfo[txCmNpduIdx].txCanIfPduId, &abrtPgInfo);
}

/*Abort the reception processing in the specific RX connection*/
static FUNC(void, J1939TP_CODE) J1939Tp_AbortReception(uint8 connIdx, uint8 reason)
{
#if (J1939TP_TX_NPDU_NUMBER_MAX > 0)
    uint8 chnlIdx;
    uint32 pgn;
    chnlIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.chnlIdx;
    pgn = J1939Tp_RxConnectionStatus[connIdx].commInfo.pgn;
    if ((chnlIdx < J1939TP_TX_CHANNEL_NUMBER_MAX)
        && (J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType))
    {
        J1939_RxSendAbort(
            chnlIdx,
            pgn,
            reason,
            J1939Tp_RxConnectionStatus[connIdx].commInfo.sa,
            J1939Tp_RxConnectionStatus[connIdx].commInfo.da);
    }
#endif
    /*stop and release the connection from channel*/
    J1939Tp_StopRxConnection(connIdx);
}

/*send retry TP.CM_CTS request*/
static FUNC(void, J1939TP_CODE) J1939Tp_SendCTS(uint8 connIdx, uint8 pkNum)
{
#if (J1939TP_TX_NPDU_NUMBER_MAX > 0)
    uint8 ctsData[J1939TP_CONST_NUMBER_8];
    uint8 metaData[J1939TP_META_LEN_MAX];
    PduInfoType ctsInfo;
    PduIdType txCmNPduIdx;
    uint8 chnlIdx;
    PduLengthType metaLen;
    uint32 pgn;
    uint8 prio;
    Std_ReturnType ret;
    PduIdType rxSduIdx;
    /*information from connection*/
    chnlIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.chnlIdx;
    txCmNPduIdx = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].txCmNpduIdx;
    metaLen = J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].metaLen;
    pgn = J1939Tp_RxConnectionStatus[connIdx].commInfo.pgn;
    prio = J1939Tp_RxConnectionStatus[connIdx].commInfo.prio;
    ctsInfo.SduDataPtr = ctsData;
    ctsInfo.MetaDataPtr = metaData;
    ctsInfo.SduLength = J1939TP_CONST_NUMBER_8;
    /*construct TM.CM_CTS data*/
    ctsData[J1939TP_CM_CTRL_BYTE_OFFSET] = J1939TP_CM_CTRL_BYTE_CTS;
    /*remain packets in current block*/
    ctsData[J1939TP_CM_CTS_MSG_PACKET_NUM] = pkNum;
    ctsData[J1939TP_CM_CTS_NEXT_PACKET_NUM] = J1939Tp_RxConnectionStatus[connIdx].commInfo.nextPacketNo;
    ctsData[J1939TP_CM_CTS_RESERVED_1] = J1939TP_CONST_NUMBER_255;
    ctsData[J1939TP_CM_CTS_RESERVED_2] = J1939TP_CONST_NUMBER_255;
    ctsData[J1939TP_CM_CTS_PGN_LSB] = (uint8)pgn;
    ctsData[J1939TP_CM_CTS_PGN_MID] = (uint8)(pgn >> J1939TP_CONST_NUMBER_8);
    ctsData[J1939TP_CM_CTS_PGN_MSB] = (uint8)(pgn >> J1939TP_CONST_NUMBER_16);
    /*construct meta data if needed*/
    if (metaLen > J1939TP_META_SA_OFFSET)
    {
        /*TP.CM_CTS SA is the DA of the RX SDU*/
        metaData[J1939TP_META_SA_OFFSET] = J1939Tp_RxConnectionStatus[connIdx].commInfo.da;
        if (metaLen > J1939TP_META_DA_OFFSET)
        {
            /*TP.CM_CTS DA is the SA of the RX SDU*/
            metaData[J1939TP_META_DA_OFFSET] = J1939Tp_RxConnectionStatus[connIdx].commInfo.sa;
            if (metaLen > J1939TP_META_PRI_OFFSET)
            {
                /*fill the priority and don't care bytes*/
                metaData[J1939TP_META_RESERVE_OFFSET] = J1939TP_CONST_NUMBER_255;
                metaData[J1939TP_META_PRI_OFFSET] = (uint8)(prio << J1939TP_META_PRI_BIT_OFFSET);
            }
        }
    }
    /*Call CanIf API to send the TP.CM_CTS, and start the confirmation timer*/
    ret = CanIf_Transmit(J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].txCanIfPduId, &ctsInfo);
    if (E_OK == ret)
    {
        SchM_Enter_J1939Tp_RxConnectionStatus();
        J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_V4_FC_CFM;
        J1939Tp_RxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TX_CFM;
        J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TX_CONF_TIMEOUT;
        SchM_Exit_J1939Tp_RxConnectionStatus();
    }
    else
    {
        /*transmit TP_CM.CTS failed, stop receiving*/
        J1939Tp_StopRxConnection(connIdx);
        rxSduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
        PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
    }
#endif
}

/*CMDT connection data reception complete, send TP.CM_ENDofMsgAck*/
static FUNC(void, J1939TP_CODE) J1939Tp_SendEndAck(uint8 connIdx)
{
#if (J1939TP_TX_NPDU_NUMBER_MAX > 0)
    uint8 ackData[J1939TP_CONST_NUMBER_8];
    uint8 metaData[J1939TP_META_LEN_MAX];
    PduInfoType ackInfo;
    PduIdType txCmNPduIdx;
    uint8 chnlIdx;
    PduLengthType metaLen;
    uint32 pgn;
    uint8 prio;
    Std_ReturnType ret;
    PduIdType rxSduIdx;
    /*information from connection*/
    chnlIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.chnlIdx;
    txCmNPduIdx = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].txCmNpduIdx;
    metaLen = J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].metaLen;
    pgn = J1939Tp_RxConnectionStatus[connIdx].commInfo.pgn;
    prio = J1939Tp_RxConnectionStatus[connIdx].commInfo.prio;
    ackInfo.SduDataPtr = ackData;
    ackInfo.MetaDataPtr = metaData;
    ackInfo.SduLength = J1939TP_CONST_NUMBER_8;
    /*construct TM.CM_ENDofMsgAck data*/
    ackData[J1939TP_CM_CTRL_BYTE_OFFSET] = J1939TP_CM_CTRL_BYTE_ENDACK;
    /*total length of the received SDU*/
    ackData[J1939TP_CM_ENDACK_MSG_SIZE_LSB] = (uint8)(J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen);
    ackData[J1939TP_CM_ENDACK_MSG_SIZE_MSB] =
        (uint8)(J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen >> J1939TP_CONST_NUMBER_8);
    ackData[J1939TP_CM_ENDACK_MSG_PACKET_NUM] = J1939Tp_RxConnectionStatus[connIdx].commInfo.totalPacket;
    ackData[J1939TP_CM_ENDACK_RESERVED] = J1939TP_CONST_NUMBER_255;
    ackData[J1939TP_CM_ENDACK_PGN_LSB] = (uint8)pgn;
    ackData[J1939TP_CM_ENDACK_PGN_MID] = (uint8)(pgn >> J1939TP_CONST_NUMBER_8);
    ackData[J1939TP_CM_ENDACK_PGN_MSB] = (uint8)(pgn >> J1939TP_CONST_NUMBER_16);
    /*construct meta data if needed*/
    if (metaLen > J1939TP_META_SA_OFFSET)
    {
        /*TP.CM_ENDofMsgAck SA is the DA of the RX SDU*/
        metaData[J1939TP_META_SA_OFFSET] = J1939Tp_RxConnectionStatus[connIdx].commInfo.da;
        if (metaLen > J1939TP_META_DA_OFFSET)
        {
            /*TP.CM_ENDofMsgAck DA is the SA of the RX SDU*/
            metaData[J1939TP_META_DA_OFFSET] = J1939Tp_RxConnectionStatus[connIdx].commInfo.sa;
            if (metaLen > J1939TP_META_PRI_OFFSET)
            {
                /*fill the priority and don't care bytes*/
                metaData[J1939TP_META_RESERVE_OFFSET] = J1939TP_CONST_NUMBER_255;
                metaData[J1939TP_META_PRI_OFFSET] = (uint8)(prio << J1939TP_META_PRI_BIT_OFFSET);
            }
        }
    }
    /*Call CanIf API to send the TP.CM_ENDofMsgAck, and start the confirmation
     * timer*/
    ret = CanIf_Transmit(J1939Tp_PBCfgPtr->txNPduInfo[txCmNPduIdx].txCanIfPduId, &ackInfo);
    if (E_OK == ret)
    {
        SchM_Enter_J1939Tp_RxConnectionStatus();
        J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_V4_ACK_CFM;
        J1939Tp_RxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TX_CFM;
        J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TX_CONF_TIMEOUT;
        SchM_Exit_J1939Tp_RxConnectionStatus();
    }
    else
    {
        /*transmit ACK failed, stop receiving*/
        J1939Tp_StopRxConnection(connIdx);
        rxSduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
        PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
    }
#endif
}

/*get a connection to receive the direct NPDU*/
static FUNC(uint8, J1939TP_CODE) J1939Tp_GetFreeRxConnection(void)
{
    uint8 result = J1939TP_CONST_NUMBER_255;
#if (J1939TP_RX_CONNECTION_NUMBER_MAX > 0)
    uint8 index;
    for (index = 0; (J1939TP_CONST_NUMBER_255 == result) && (index < J1939TP_RX_CONNECTION_NUMBER_MAX); index++)
    {
        if ((J1939TP_CONST_NUMBER_255 == J1939Tp_RxConnectionList[index].next)
            && (J1939TP_CONST_NUMBER_255 == J1939Tp_RxConnectionList[index].previous)
            && (J1939TP_RX_CONNECTION_IDLE == J1939Tp_RxConnectionStatus[index].state))
        {
            result = index;
        }
    }
#endif /*J1939TP_RX_CONNECTION_NUMBER_MAX > 0*/
    return result;
}
/* check rx Concurrent is allow */
static FUNC(boolean, J1939TP_CODE) J1939Tp_CheckConcurrentIsAllow(
    VAR(uint8, J1939TP_APPL_DATA) chnlIdx,
    VAR(uint8, J1939TP_APPL_DATA) sa,
    VAR(uint8, J1939TP_APPL_DATA) da,
    VAR(J1939Tp_ConnectionRunTypeType, J1939TP_APPL_DATA) connType)
{
    boolean ret = TRUE;
    uint8 connIdx;
    connIdx = J1939Tp_RxChnlStatus[chnlIdx].connectListHead;
    while (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        const J1939Tp_RxConnectionStatusType* listItem = &J1939Tp_RxConnectionStatus[connIdx];
        if ((listItem->state != J1939TP_RX_CONNECTION_IDLE) && (connType == listItem->commInfo.runType)
            && (sa == listItem->commInfo.sa) && (da == listItem->commInfo.da))
        {
            ret = FALSE;
            connIdx = J1939TP_CONST_NUMBER_255;
        }
        else
        {
            connIdx = J1939Tp_RxConnectionList[connIdx].next;
        }
    }
    return ret;
}

/*receive RX direct SDU data to upper layer*/
static FUNC(void, J1939TP_CODE) J1939Tp_ReceiveDirectSduData(
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) metaInfoPtr,
    uint8 connIdx)
{
    BufReq_ReturnType ret;
    PduIdType rxSduIdx;
    PduIdType rxSduId;
    PduLengthType bufLen;
    PduInfoType pduDataInfo;
    SchM_Enter_J1939Tp_RxConnectionStatus();
    /*get the SDU ID in upper module*/
    rxSduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
    rxSduId = J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId;
    J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_RQST_BUF;
    SchM_Exit_J1939Tp_RxConnectionStatus();
    /*notify upper to start of reception*/
    ret = PduR_J1939TpStartOfReception(
        rxSduId,
        metaInfoPtr,
        J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen,
        &bufLen);
    if (BUFREQ_OK == ret)
    {
        if (bufLen >= J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen)
        {
            /*copy data to upper module*/
            pduDataInfo.SduLength = J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen;
            pduDataInfo.SduDataPtr = pduInfoPtr->SduDataPtr;
            pduDataInfo.MetaDataPtr = metaInfoPtr->MetaDataPtr;
            ret = PduR_J1939TpCopyRxData(rxSduId, &pduDataInfo, &bufLen);
        }
        else
        {
            ret = BUFREQ_E_NOT_OK;
        }
        if (BUFREQ_OK != ret)
        {
            /*buffer is not enough*/
            PduR_J1939TpRxIndication(rxSduId, E_NOT_OK);
        }
        else
        {
            PduR_J1939TpRxIndication(rxSduId, E_OK);
        }
    }
}

/*get pgn by channel direct NPDU ID*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_GetPgnByChnlRxDirectNPduId(PduIdType rxPduId, P2VAR(uint32, AUTOMATIC, AUTOMATIC) pgnPtr)
{
    Std_ReturnType result = E_NOT_OK;
    uint8 chnlIdx;
    uint8 index;
    uint8 numOfPg;
    P2CONST(J1939Tp_PgPCCfgType, TYPEDEF, J1939TP_CONST_UNSPECIFIED) pgnCfgPtr;
    chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].rxChannel;
    pgnCfgPtr = J1939Tp_RxChnnelPCCfgs[chnlIdx].rxPgs;
    numOfPg = J1939Tp_RxChnnelPCCfgs[chnlIdx].numOfPg;
    for (index = 0; (index < numOfPg) && (E_NOT_OK == result); index++)
    {
        /*only PG with dynamic length can be receive by direct NPDU through TP*/
        if ((pgnCfgPtr[index].directPduIdx == rxPduId) && ((boolean)TRUE == pgnCfgPtr[index].dynLen))
        {
            result = E_OK;
            *pgnPtr = pgnCfgPtr[index].pgn;
        }
    }
    return result;
}

/*check the DT package information with non-generic channel to filter it*/
static FUNC(boolean, J1939TP_CODE) J1939Tp_FilterRxDtPduByNonGenChnl(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr,
    P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr)
{
    boolean toContinue = TRUE;

    if (0u != metaInfoPtr->SduLength)
    {
        metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] = pduInfoPtr->MetaDataPtr[J1939TP_META_SA_OFFSET];
        if (metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa)
        {
            /*SA not equal*/
            toContinue = FALSE;
        }
        else
        { /*SA equals*/
            if (metaInfoPtr->SduLength > J1939TP_META_DA_OFFSET)
            {
                metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] = pduInfoPtr->MetaDataPtr[J1939TP_META_DA_OFFSET];
                if (metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa)
                {
                    /*DA not equals*/
                    toContinue = FALSE;
                }
            }
            else
            {
                /*no DA information in DT package, set with channel DA*/
                metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa;
                metaInfoPtr->SduLength = J1939TP_META_DA_OFFSET + J1939TP_CONST_NUMBER_1;
            }
        }
    }
    else
    {
        /*TP receiving is processing without meta data*/
        metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa;
        metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa;
        metaInfoPtr->SduLength = J1939TP_META_DA_OFFSET + J1939TP_CONST_NUMBER_1;
    }
    return toContinue;
}

/*check the DT package information with generic channel to filter it*/
static FUNC(boolean, J1939TP_CODE) J1939Tp_FilterRxDtPduByGenChnl(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr,
    P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr)
{
    boolean toContinue = TRUE;

    /*SA in PDU data*/
    metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] = pduInfoPtr->MetaDataPtr[J1939TP_META_SA_OFFSET];
    if ((J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa)
        && (metaInfoPtr->SduDataPtr[J1939TP_META_SA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxSa))
    {
        /*SA not equals*/
        toContinue = FALSE;
    }
    else
    { /*SA equals or SA of channel is variable*/
        if (metaInfoPtr->SduLength > J1939TP_META_DA_OFFSET)
        {
            metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] = pduInfoPtr->MetaDataPtr[J1939TP_META_DA_OFFSET];
            if ((J1939TP_ADDRESS_NULL != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa)
                && (metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] != J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa))
            {
                /*DA not equals and DA of channel is not variable*/
                toContinue = FALSE;
            }
        }
        else
        {
            /*meta-data not contain DA information, use the chnannel's DA*/
            metaInfoPtr->SduDataPtr[J1939TP_META_DA_OFFSET] = J1939Tp_PBCfgPtr->rxChannels[chnlIdx].rxDa;
            metaInfoPtr->SduLength = J1939TP_META_DA_OFFSET + J1939TP_CONST_NUMBER_1;
        }
    }
    return toContinue;
}

/*receive the data of DT package for channel if valid*/
/* PRQA S 6010 ++ */ /* VL_MTR_J1939Tp_STCYC */
static FUNC(void, J1939TP_CODE) J1939Tp_ReceiveDtData(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr)
/* PRQA S 6010 -- */
{
    uint8 connIdx;
    uint8 sn;
    PduIdType rxSduIdx;
    BufReq_ReturnType ret;
    PduLengthType remainBufLen;
    PduInfoType localDtaInfo;

    localDtaInfo = *dataInfoPtr;
    localDtaInfo.MetaDataPtr = metaInfoPtr->SduDataPtr;
    /*try to get RX connection by meta data information from channel*/
    if ((boolean)FALSE == J1939Tp_PBCfgPtr->rxChannels[chnlIdx].isGeneric)
    {
        connIdx = J1939Tp_GetRxTpConnByChnlWOMeta(chnlIdx);
    }
    else
    {
        connIdx = J1939Tp_GetRxTpConnByChnlWithMeta(chnlIdx, metaInfoPtr);
    }
    /*check if the channel is processing a TP receiving for addressed nodes the
     * same with DT's*/
    if (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        /*check if the channel-connection is receiving DT package*/
        if ((J1939TP_RX_CONNECTION_BLOCK_RECEIVING == J1939Tp_RxConnectionStatus[connIdx].state)
#if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
            && (FALSE == J1939Tp_RxConnectionStatus[connIdx].commInfo.retryFlag)
#endif /*J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON*/
        )
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            /*stop the timer for waiting TP.DT packet*/
            J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = 0;
            rxSduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
            SchM_Exit_J1939Tp_RxConnectionStatus();
            /*get SN of the DT from data*/
            sn = localDtaInfo.SduDataPtr[J1939TP_DT_SN];
            localDtaInfo.SduDataPtr++;
            localDtaInfo.SduLength -= J1939TP_CONST_NUMBER_1;
            if (sn == J1939Tp_RxConnectionStatus[connIdx].commInfo.nextPacketNo)
            {
#if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
                J1939Tp_RxConnectionStatus[connIdx].commInfo.retryErrorCnt = 0;
#endif
                /*it is the exact package the connection is waiting for,
                 * copy the data to upper*/
                if (sn == J1939Tp_RxConnectionStatus[connIdx].commInfo.totalPacket)
                {
                    /*the last DT packet*/
                    localDtaInfo.SduLength =
                        J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen
                        - (J1939TP_DT_PACKET_LEN * ((PduLengthType)sn - (PduLengthType)J1939TP_CONST_NUMBER_1));
                }
                /*call upper callback function to copy RX data*/
                ret =
                    PduR_J1939TpCopyRxData(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, &localDtaInfo, &remainBufLen);
                if (BUFREQ_OK == ret)
                {
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*receive data success*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.pkCntInBlock++;
                    if (sn == J1939Tp_RxConnectionStatus[connIdx].commInfo.totalPacket)
                    {
                        /*whole SDU reception finished*/
                        J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_END;
                        if (J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
                        {
                            /*start timer for sending END of MSG ACK for CMDT*/
                            J1939Tp_RxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TR;
                            J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_TR;
                        }
                    }
                    else
                    {
                        /*whole SDU not finished yet*/
                        J1939Tp_RxConnectionStatus[connIdx].commInfo.nextPacketNo++;
                        if ((J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
                            && (J1939Tp_RxConnectionStatus[connIdx].commInfo.pkCntInBlock
                                == J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS))
                        {
                            /*the current CMDT block reception finished*/
                            J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_BLOCK_END;
                            J1939Tp_RxConnectionStatus[connIdx].commInfo.pkCntInBlock = 0;
                            /*start timer for sending CTS for another block*/
                            J1939Tp_RxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_TR;
                            J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_TR;
                        }
                        else
                        {
                            /*start to waiting another TP.DT*/
                            J1939Tp_RxConnectionStatus[connIdx].commInfo.timerType = J1939TP_TIMER_T1;
                            J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = J1939TP_TIMEOUT_T1;
                        }
                    }
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                }
                else
                {
                    if (J1939Tp_RxConnectionStatus[connIdx].commInfo.runType == J1939TP_CONNECTION_CMDT)
                    {
                        /*receive error, abort the reception*/
                        J1939Tp_AbortReception(connIdx, J1939TP_CM_ABRT_REASON_2);
                        /*notify upper module*/
                        PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
                    }
                }
            } /*sn == J1939Tp_RxConnectionStatus[connIdx].commInfo.nextPacketNo*/
#if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
            else if (
                ((boolean)TRUE == J1939Tp_RxChnnelPCCfgs[chnlIdx].rxRetrySupport)
                && (J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[chnlIdx].commInfo.runType)
                && (sn > J1939Tp_RxConnectionStatus[connIdx].commInfo.nextPacketNo))
            {
                if (0u == (sn % J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS))
                {
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.retryErrorCnt++;
                    /* Check if the DT transmit attempt has occurred twice */
                    if (J1939Tp_RxConnectionStatus[connIdx].commInfo.retryErrorCnt < J1939TP_MAX_CTS_TX_RETRY_TIMERS)
                    {
                        SchM_Enter_J1939Tp_RxConnectionStatus();
                        /*The final packet of current block*/
                        /*send retry TP.CM_CTS request*/
                        J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = FALSE;
                        SchM_Exit_J1939Tp_RxConnectionStatus();
                        J1939Tp_SendCTS(
                            connIdx,
                            (J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS
                             - J1939Tp_RxConnectionStatus[connIdx].commInfo.pkCntInBlock));
                    }
                    else
                    {
                        if (J1939Tp_RxConnectionStatus[connIdx].commInfo.runType == J1939TP_CONNECTION_CMDT)
                        {
                            J1939Tp_AbortReception(connIdx, J1939TP_CM_ABRT_REASON_5);
                            /*notify upper module*/
                            PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
                        }
                    }
                }
                else
                {
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*Set relevant flag. Wait for the final DT frame of current block or timeout occurred*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.retryFlag = TRUE;
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.retryTimer = J1939TP_TIMEOUT_T1;
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                }
            }
#endif /*J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON*/
            else
            {
                if (J1939Tp_RxConnectionStatus[connIdx].commInfo.runType == J1939TP_CONNECTION_CMDT)
                {
                    /*SN error, abort the receiving*/
                    J1939Tp_AbortReception(connIdx, J1939TP_CM_ABRT_REASON_FF);
                    /*notify upper module*/
                    PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
                }
            }
        }
#if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
        else if (TRUE == J1939Tp_RxConnectionStatus[connIdx].commInfo.retryFlag)
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            /*stop the timer for waiting TP.DT packet*/
            J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt = 0;
            SchM_Exit_J1939Tp_RxConnectionStatus();
            /*get SN of the DT from data*/
            sn = localDtaInfo.SduDataPtr[J1939TP_DT_SN];
            if (0u == (sn % J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS))
            {
                SchM_Enter_J1939Tp_RxConnectionStatus();
                /*The final packet of current block*/
                /*send retry TP.CM_CTS request*/
                J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = FALSE;
                SchM_Exit_J1939Tp_RxConnectionStatus();
                J1939Tp_SendCTS(
                    connIdx,
                    (J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS
                     - J1939Tp_RxConnectionStatus[connIdx].commInfo.pkCntInBlock));
                SchM_Enter_J1939Tp_RxConnectionStatus();
                /*Recover normal connection status*/
                J1939Tp_RxConnectionStatus[connIdx].commInfo.retryFlag = FALSE;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.retryTimer = 0;
                SchM_Exit_J1939Tp_RxConnectionStatus();
            }
            else
            {
                SchM_Enter_J1939Tp_RxConnectionStatus();
                /*Reset timer. Wait for the final DT frame of current block or timeout occurred*/
                J1939Tp_RxConnectionStatus[connIdx].commInfo.retryTimer = J1939TP_TIMEOUT_T1;
                SchM_Exit_J1939Tp_RxConnectionStatus();
            }
        }
#endif /*J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON*/
        else
        {
            /* do nothing */
        }
    }
}

/*handle RX connection for channel*/
static FUNC(void, J1939TP_CODE) J1939Tp_HandleRxChnlRxConnection(uint8 chnlIdx)
{
    uint8 connIdx;
    uint8 nextConnIdx;
    PduIdType rxSduIdx;
    connIdx = J1939Tp_RxChnlStatus[chnlIdx].connectListHead;
    /*iterate and handle for the connection list of channel*/
    while (J1939TP_CONST_NUMBER_255 != connIdx)
    {
        nextConnIdx = J1939Tp_RxConnectionList[connIdx].next;
        /*handle timer of the connection*/
        if (0u != J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt)
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            /*decrease the timer counter*/
            J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt--;
            SchM_Exit_J1939Tp_RxConnectionStatus();
            if (0u == J1939Tp_RxConnectionStatus[connIdx].commInfo.timerCnt)
            {
                /*timer timeout, abort the reception*/
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
                J1939Tp_ConnectionTimeout(J1939Tp_RxConnectionStatus[connIdx].commInfo.timerType);
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
                rxSduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
                if ((J1939TP_RX_CONNECTION_V4_ACK_CFM == J1939Tp_RxConnectionStatus[connIdx].state)
                    || (J1939TP_RX_CONNECTION_V4_FC_CFM == J1939Tp_RxConnectionStatus[connIdx].state))
                {
                    /*confirmation timeout happened when send NPDU, abort
                     * connection without sending TP.CM_ABRT*/
                    J1939Tp_StopRxConnection(connIdx);
                }
                else
                {
                    /*abort connection with sending TP.CM_ABRT for CMDT connection*/
                    J1939Tp_AbortReception(connIdx, J1939TP_CM_ABRT_REASON_3);
                }
                /*notify upper*/
                PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
            }
        }
        /*handle timer of request buffer*/
        if (0u != J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf)
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            /*decrease the timer counter*/
            J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf--;
            SchM_Exit_J1939Tp_RxConnectionStatus();
            if (0u == J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf)
            {
                /*timer timeout, abort the reception*/
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
                J1939Tp_ConnectionTimeout(J1939TP_TIMER_T1);
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
                rxSduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
                if ((J1939TP_RX_CONNECTION_V4_ACK_CFM == J1939Tp_RxConnectionStatus[connIdx].state)
                    || (J1939TP_RX_CONNECTION_V4_FC_CFM == J1939Tp_RxConnectionStatus[connIdx].state))
                {
                    /*confirmation timeout happened when send NPDU, abort
                     * connection without sending TP.CM_ABRT*/
                    J1939Tp_StopRxConnection(connIdx);
                }
                else
                {
                    /*abort connection with sending TP.CM_ABRT for CMDT connection*/
                    J1939Tp_AbortReception(connIdx, J1939TP_CM_ABRT_REASON_3);
                }
                /*notify upper*/
                PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxSduIdx].sduUperId, E_NOT_OK);
            }
        }

#if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
        /*Handle of retry timer*/
        if (0u != J1939Tp_RxConnectionStatus[connIdx].commInfo.retryTimer)
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            J1939Tp_RxConnectionStatus[connIdx].commInfo.retryTimer--;
            SchM_Exit_J1939Tp_RxConnectionStatus();
            if (0u == J1939Tp_RxConnectionStatus[connIdx].commInfo.retryTimer)
            {
                SchM_Enter_J1939Tp_RxConnectionStatus();
                /*send retry TP.CM_CTS request*/
                J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = FALSE;
                SchM_Exit_J1939Tp_RxConnectionStatus();
                J1939Tp_SendCTS(
                    connIdx,
                    (J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS
                     - J1939Tp_RxConnectionStatus[connIdx].commInfo.pkCntInBlock));
                SchM_Enter_J1939Tp_RxConnectionStatus();
                /*Recover normal connection status*/
                J1939Tp_RxConnectionStatus[connIdx].commInfo.retryFlag = FALSE;
                J1939Tp_RxConnectionStatus[connIdx].commInfo.retryTimer = 0;
                SchM_Exit_J1939Tp_RxConnectionStatus();
            }
        } /*Handle of retry timer*/
#endif

        /*handle the state machine for RX connection*/
        switch (J1939Tp_RxConnectionStatus[connIdx].state)
        {
        case J1939TP_RX_CONNECTION_START:
            /*RTS or BAM received, start a reception, call start of reception*/
            J1939Tp_RxStart(connIdx);
            break;
        case J1939TP_RX_CONNECTION_RQST_BUF:
            /*request buffer for the next block reception*/
            J1939Tp_RxRqstBlockBuffer(connIdx);
            break;
        case J1939TP_RX_CONNECTION_BLOCK_END:
            /*the last DT received for the last block, start a new block*/
            J1939Tp_RxBlockEnd(connIdx);
            break;
        case J1939TP_RX_CONNECTION_END:
            /*the last DT for whole SDU received, reception end*/
            J1939Tp_RxEndOrPreEnd(connIdx);
            break;
        case J1939TP_RX_CONNECTION_ACK_CFMED:
            /*TP.CM_ENDofMSGACK confirmed, whole SDU CMDT reception finished*/
            J1939Tp_RxFinished(connIdx);
            break;
        default:
            /*no action need in other states*/
            break;
        }
        /*move to next item*/
        connIdx = nextConnIdx;
    } /*End of while loop*/
}

/*RTS or BAM received, start a reception, call start of reception*/
/* PRQA S 6010 ++ */ /* VL_MTR_J1939Tp_STCYC */
static FUNC(void, J1939TP_CODE) J1939Tp_RxStart(uint8 connIdx)
/* PRQA S 6010 -- */
{
    uint8 chnlIdx;
    uint8 packetToSend;
    uint8 bufPkNum;
    PduLengthType bufAvailable;
    BufReq_ReturnType bfRet;
    uint8 metaData[J1939TP_META_LEN_MAX] = {0};
    PduInfoType metaInfo;
    PduIdType sduIdx;
    /*Initialize mataInfo*/
    metaInfo.SduDataPtr = NULL_PTR;
    metaInfo.SduLength = 0;
    SchM_Enter_J1939Tp_RxConnectionStatus();
    chnlIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.chnlIdx;
    sduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
    /*get the configured maximum packet per block for RX channel, 255 if maximum
     *  not supported or BAM connection*/
    packetToSend = J1939Tp_RxChnnelPCCfgs[chnlIdx].rxPacketsPerBlock;
    if (packetToSend > J1939Tp_RxConnectionStatus[connIdx].commInfo.totalPacket)
    {
        /*use the total number of packets*/
        packetToSend = J1939Tp_RxConnectionStatus[connIdx].commInfo.totalPacket;
    }
    if ((J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
        && (packetToSend > J1939Tp_RxConnectionStatus[connIdx].commInfo.maxPackets))
    {
        /*the maximum number of packets received from TP.CM_RTS*/
        packetToSend = J1939Tp_RxConnectionStatus[connIdx].commInfo.maxPackets;
    }
    else if (0u != packetToSend)
    {
        J1939Tp_RxConnectionStatus[connIdx].commInfo.maxPackets = packetToSend;
    }
    else
    {
        /*RxPacketsPerBlock is undefined. Auto-select a appropriate value with the buffer size later.*/
    }
    /*notify upper for starting of reception*/
    if (J1939Tp_PBCfgPtr->rxSdus[sduIdx].metaLen > J1939TP_META_SA_OFFSET)
    {
        /*Meta data exists. Fill it with connection information*/
        metaInfo.MetaDataPtr = metaData;
        metaData[J1939TP_META_SA_OFFSET] = J1939Tp_RxConnectionStatus[connIdx].commInfo.sa;
        metaData[J1939TP_META_DA_OFFSET] = J1939Tp_RxConnectionStatus[connIdx].commInfo.da;
        metaData[J1939TP_META_PRI_OFFSET] =
            (uint8)(J1939Tp_RxConnectionStatus[connIdx].commInfo.prio << J1939TP_META_PRI_BIT_OFFSET);
    }
    SchM_Exit_J1939Tp_RxConnectionStatus();
    /*call start of reception*/
    bfRet = PduR_J1939TpStartOfReception(
        J1939Tp_PBCfgPtr->rxSdus[sduIdx].sduUperId,
        &metaInfo,
        J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen,
        &bufAvailable);
    switch (bfRet)
    {
    case BUFREQ_OK:
        /*OK returned*/
        /*OK, handle according to the available buffer length*/
        if (J1939TP_CONNECTION_BAM == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            /*BAM connection*/
            if (bufAvailable < J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen)
            {
                /*cannot receive the whole SDU, try again next round*/
                J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_RQST_BUF;
                /*Initialize timer for buffer request*/
                J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf = J1939TP_TIMEOUT_T1;
            }
            else
            {
                /*get enough buffer, ready to receive DT packets*/
                J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_BLOCK_RECEIVING;
            }
            SchM_Exit_J1939Tp_RxConnectionStatus();
        } /*BAM connection*/
        else
        { /*CMDT connection*/
            /*calculate block packets number with the available buffer length*/
            bufPkNum = (uint8)(bufAvailable / J1939TP_DT_PACKET_LEN);
#if (J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON)
            if ((boolean)TRUE == J1939Tp_RxChnnelPCCfgs[chnlIdx].rxBlockSizeDyn)
            { /*dynamic calculation for block size*/
#if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
                bufAvailable = (PduLengthType)((bufAvailable * J1939Tp_RxChnnelPCCfgs[chnlIdx].rxDynBufferRatio)
                                               / J1939TP_CONST_NUMBER_100);
                /*user adapted buffer available length to calculate block
                 *  packets number*/
                bufPkNum = (uint8)(bufAvailable / J1939TP_DT_PACKET_LEN);
#endif /*J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON*/
                /*Maybe the max packets of block is undefined*/
                if (0u == packetToSend)
                {
                    if (bufPkNum > J1939Tp_RxConnectionStatus[connIdx].commInfo.totalPacket)
                    {
                        /*use the total number of packets*/
                        bufPkNum = J1939Tp_RxConnectionStatus[connIdx].commInfo.totalPacket;
                    }
                    if (bufPkNum > J1939Tp_RxConnectionStatus[connIdx].commInfo.maxPackets)
                    {
                        /*the maximum number of packets received from TP.CM_RTS*/
                        bufPkNum = J1939Tp_RxConnectionStatus[connIdx].commInfo.maxPackets;
                    }
                    else
                    {
                        /*DONOT modify the max packet. Maybe more resource will be released during reception*/
                    }
                    packetToSend = bufPkNum;
                }
                else if (bufPkNum < packetToSend)
                {
                    /*choose the smaller value*/
                    packetToSend = bufPkNum;
                }
                else
                {
                    /*Use the ready value*/
                }

                if (packetToSend < J1939TP_CONST_NUMBER_1)
                {
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*buffer not enough for sending at lease one packet, try again
                     * next round*/
                    J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_RQST_BUF;
                    /*Initialize timer for buffer request*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf = J1939TP_TIMEOUT_T1;
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                }
                else
                {
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*send normal CTS to start a block receiving*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS = packetToSend;
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                    J1939Tp_SendCTS(connIdx, packetToSend);
                }
            } /*dynamic block size*/
            else
#endif /*J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON*/
            {
                SchM_Enter_J1939Tp_RxConnectionStatus();
                /*fixed block size*/
                J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS = packetToSend;
                SchM_Exit_J1939Tp_RxConnectionStatus();
                if (bufPkNum < packetToSend)
                {
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*cannot receive the whole block, try again next round*/
                    J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_RQST_BUF;
                    /*Initialize timer for buffer request*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf = J1939TP_TIMEOUT_T1;
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                }
                else
                {
                    /*get enough buffer, send CTS and ready to receive DT
                     * packets*/
                    J1939Tp_SendCTS(connIdx, packetToSend);
                }
            }
        }
        break;
    case BUFREQ_E_BUSY:
        /*BUSY returned*/
        /*busy now*/
        if (J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            /*send a wait CTS for CMDT connection*/
            J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = TRUE;
            SchM_Exit_J1939Tp_RxConnectionStatus();
            J1939Tp_SendCTS(connIdx, 0);
        }
        else
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            /*BAM connection, continue to request buffer next round*/
            J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_RQST_BUF;
            SchM_Exit_J1939Tp_RxConnectionStatus();
        }
        break;
    default:
        /*BUFREQ_E_NOT_OK or BUFREQ_E_OVFL error happened*/
        /*start reception failed, abort the reception*/
        J1939Tp_AbortReception(connIdx, J1939TP_CM_ABRT_REASON_1);
        break;
    } /*End of switch*/
}

/*request buffer for the next block reception*/
static FUNC(void, J1939TP_CODE) J1939Tp_RxRqstBlockBuffer(uint8 connIdx)
{
    uint8 packetToSend;
    uint8 bufPkNum;
    uint8 remainBufBytes;
    uint8 remainPackBytes;
    uint8 metaData[J1939TP_META_LEN_MAX] = {0};
    boolean finalBlockFlag = FALSE;
    PduLengthType bufAvailable;
    BufReq_ReturnType bfRet;
    PduIdType sduIdx;
    PduInfoType datainfo;
    sduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
    packetToSend = J1939Tp_RxConnectionStatus[connIdx].commInfo.maxPackets;
    /*call XXX_CopyRxData with length set as zero to get the available buffer
     *  now*/
    datainfo.SduDataPtr = NULL_PTR;
    datainfo.MetaDataPtr = metaData;
    datainfo.SduLength = 0;
    metaData[J1939TP_META_SA_OFFSET] = J1939Tp_RxConnectionStatus[connIdx].commInfo.sa;
    metaData[J1939TP_META_DA_OFFSET] = J1939Tp_RxConnectionStatus[connIdx].commInfo.da;
    metaData[J1939TP_META_PRI_OFFSET] =
        (uint8)(J1939Tp_RxConnectionStatus[connIdx].commInfo.prio << J1939TP_META_PRI_BIT_OFFSET);
    bfRet = PduR_J1939TpCopyRxData(J1939Tp_PBCfgPtr->rxSdus[sduIdx].sduUperId, &datainfo, &bufAvailable);
    switch (bfRet)
    {
    case BUFREQ_OK:
        /*OK returned*/
        /*calculate block packets number with the available buffer length*/
        bufPkNum = (uint8)(bufAvailable / J1939TP_DT_PACKET_LEN);
        if (J1939TP_CONNECTION_BAM == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            /*BAM connection*/
            if (bufPkNum >= packetToSend)
            {
                /*get enough buffer, ready to receive DT packets*/
                J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_BLOCK_RECEIVING;
                /*Clear timer for buffer request*/
                J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf = 0;
            }
            else if (bufPkNum == (packetToSend - 1u))
            {
                remainBufBytes = (uint8)(bufAvailable % J1939TP_DT_PACKET_LEN);
                remainPackBytes =
                    (uint8)(J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen % J1939TP_DT_PACKET_LEN);
                if (remainBufBytes >= remainPackBytes)
                {
                    /*get enough buffer, ready to receive DT packets*/
                    J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_BLOCK_RECEIVING;
                    /*Clear timer for buffer request*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf = 0;
                }
            }
            else
            {
                /* nothing */
            }
            SchM_Exit_J1939Tp_RxConnectionStatus();
        } /*BAM connection*/
        else
        { /*CMDT connection*/
#if (J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON)
            if (0u == J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS)
            {
                /*block size still not set, only happened when block size need
                 * dynamic calculate*/
#if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
                uint8 chnlIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.chnlIdx;
                bufAvailable = (PduLengthType)((bufAvailable * J1939Tp_RxChnnelPCCfgs[chnlIdx].rxDynBufferRatio)
                                               / J1939TP_CONST_NUMBER_100);
                /*user adapted buffer available length to calculate block
                 *  packets number*/
                bufPkNum = (uint8)(bufAvailable / J1939TP_DT_PACKET_LEN);
#endif /*J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON*/
                if (bufPkNum < packetToSend)
                {
                    /*choose the smaller value*/
                    packetToSend = bufPkNum;
                }
                if (packetToSend >= J1939TP_CONST_NUMBER_1)
                {
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*send normal CTS to start a block receiving*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS = packetToSend;
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = FALSE;
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                    J1939Tp_SendCTS(connIdx, packetToSend);
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*Clear timer for buffer request*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf = 0;
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                }
                else
                {
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*send a wait CTS for CMDT connection*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = TRUE;
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                    J1939Tp_SendCTS(connIdx, 0);
                }
            }
            else
#endif /*J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON*/
            {
                /*block size set already*/
                packetToSend = J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS;
                if ((J1939Tp_RxConnectionStatus[connIdx].commInfo.totalPacket
                     - J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS)
                    < J1939Tp_RxConnectionStatus[connIdx].commInfo.nextPacketNo)
                {
                    /*This is the final block*/
                    finalBlockFlag = TRUE;
                }
                if (bufPkNum >= packetToSend)
                {
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*get enough buffer, send CTS and ready to receive DT
                     * packets*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = FALSE;
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                    J1939Tp_SendCTS(connIdx, packetToSend);
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*Clear timer for buffer request*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf = 0;
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                }
                else if ((bufPkNum == (packetToSend - 1u)) && (finalBlockFlag == TRUE))
                {
                    remainBufBytes = (uint8)(bufAvailable % J1939TP_DT_PACKET_LEN);
                    remainPackBytes =
                        (uint8)(J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen % J1939TP_DT_PACKET_LEN);
                    if (remainBufBytes >= remainPackBytes)
                    {
                        SchM_Enter_J1939Tp_RxConnectionStatus();
                        /*get enough buffer, send CTS and ready to receive DT packets*/
                        J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = FALSE;
                        SchM_Exit_J1939Tp_RxConnectionStatus();
                        J1939Tp_SendCTS(connIdx, packetToSend);
                        SchM_Enter_J1939Tp_RxConnectionStatus();
                        /*Clear timer for buffer request*/
                        J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf = 0;
                        SchM_Exit_J1939Tp_RxConnectionStatus();
                    }
                }
                else
                {
                    SchM_Enter_J1939Tp_RxConnectionStatus();
                    /*send a wait CTS for CMDT connection*/
                    J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = TRUE;
                    SchM_Exit_J1939Tp_RxConnectionStatus();
                    J1939Tp_SendCTS(connIdx, 0);
                }
            }
        }
        break;
    case BUFREQ_E_BUSY:
        /*BUSY returned*/
        if ((J1939TP_CONNECTION_CMDT == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
            && ((boolean)FALSE == J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed))
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            /*send a wait CTS for CMDT connection*/
            J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = TRUE;
            SchM_Exit_J1939Tp_RxConnectionStatus();
            J1939Tp_SendCTS(connIdx, 0);
        }
        break;
    default:
        /*BUFREQ_E_NOT_OK or BUFREQ_E_OVFL error happened*/
        /*start reception failed, abort the reception*/
        J1939Tp_AbortReception(connIdx, J1939TP_CM_ABRT_REASON_1);
        /*notify upper*/
        PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[sduIdx].sduUperId, E_NOT_OK);
        break;
    } /*end of switch*/
}

/*the last DT received for the last block, start a new block*/
static FUNC(void, J1939TP_CODE) J1939Tp_RxBlockEnd(uint8 connIdx)
{
    uint8 packetToSend;
    uint8 bufPkNum;
    uint8 remainBufBytes;
    uint8 remainPackBytes;
    boolean finalBlockFlag = FALSE;
    PduLengthType bufAvailable;
    BufReq_ReturnType bfRet;
    PduIdType sduIdx;
    PduInfoType datainfo;
    uint8 remainPkNum;
    uint8 metaData[J1939TP_META_LEN_MAX] = {0};
    sduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
    /*get the remained number of packets for the whole SDU*/
    remainPkNum = J1939Tp_RxConnectionStatus[connIdx].commInfo.totalPacket
                  - J1939Tp_RxConnectionStatus[connIdx].commInfo.nextPacketNo + J1939TP_CONST_NUMBER_1;
    if (remainPkNum < J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS)
    {
        SchM_Enter_J1939Tp_RxConnectionStatus();
        /*the final block, adapt to the remain number of packets*/
        J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS = remainPkNum;
        SchM_Exit_J1939Tp_RxConnectionStatus();
        /*This is the final block*/
        finalBlockFlag = TRUE;
    }
    packetToSend = J1939Tp_RxConnectionStatus[connIdx].commInfo.currrentBS;
    /*call XXX_CopyRxData with length set as zero to get the available buffer
     *  now*/
    datainfo.SduDataPtr = NULL_PTR;
    datainfo.MetaDataPtr = metaData;
    datainfo.SduLength = 0;
    metaData[J1939TP_META_SA_OFFSET] = J1939Tp_RxConnectionStatus[connIdx].commInfo.sa;
    metaData[J1939TP_META_DA_OFFSET] = J1939Tp_RxConnectionStatus[connIdx].commInfo.da;
    metaData[J1939TP_META_PRI_OFFSET] =
        (uint8)(J1939Tp_RxConnectionStatus[connIdx].commInfo.prio << J1939TP_META_PRI_BIT_OFFSET);
    bfRet = PduR_J1939TpCopyRxData(J1939Tp_PBCfgPtr->rxSdus[sduIdx].sduUperId, &datainfo, &bufAvailable);
    switch (bfRet)
    {
    case BUFREQ_OK:
        /*OK returned*/
        /*calculate block packets number with the available buffer length*/
        bufPkNum = (uint8)(bufAvailable / J1939TP_DT_PACKET_LEN);
        if (bufPkNum >= packetToSend)
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            /*get enough buffer, send CTS and ready to receive DT packets*/
            J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = FALSE;
            SchM_Exit_J1939Tp_RxConnectionStatus();
            J1939Tp_SendCTS(connIdx, packetToSend);
        }
        else if ((bufPkNum == (packetToSend - 1u)) && (finalBlockFlag == TRUE))
        {
            remainBufBytes = (uint8)(bufAvailable % J1939TP_DT_PACKET_LEN);
            remainPackBytes = (uint8)(J1939Tp_RxConnectionStatus[connIdx].commInfo.totalLen % J1939TP_DT_PACKET_LEN);
            if (remainBufBytes >= remainPackBytes)
            {
                SchM_Enter_J1939Tp_RxConnectionStatus();
                /*get enough buffer, send CTS and ready to receive DT packets*/
                J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = FALSE;
                SchM_Exit_J1939Tp_RxConnectionStatus();
                J1939Tp_SendCTS(connIdx, packetToSend);
            }
        }
        else
        {
            SchM_Enter_J1939Tp_RxConnectionStatus();
            /*buffer not enough for a new block reception, try again next round*/
            J1939Tp_RxConnectionStatus[connIdx].state = J1939TP_RX_CONNECTION_RQST_BUF;
            /*Initialize timer for buffer request*/
            J1939Tp_RxConnectionStatus[connIdx].commInfo.timer4RequestBuf = J1939TP_TIMEOUT_T1;
            SchM_Exit_J1939Tp_RxConnectionStatus();
        }
        break;
    case BUFREQ_E_BUSY:
        /*BUSY returned*/
        SchM_Enter_J1939Tp_RxConnectionStatus();
        /*send a wait CTS for CMDT connection*/
        J1939Tp_RxConnectionStatus[connIdx].commInfo.ctsWTUsed = TRUE;
        SchM_Exit_J1939Tp_RxConnectionStatus();
        J1939Tp_SendCTS(connIdx, 0);
        break;
    default:
        /*BUFREQ_E_NOT_OK or BUFREQ_E_OVFL error happened*/
        /*start reception failed, abort the reception*/
        J1939Tp_AbortReception(connIdx, J1939TP_CM_ABRT_REASON_1);
        /*notify upper*/
        PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[sduIdx].sduUperId, E_NOT_OK);
        break;
    } /*end of switch*/
}

/*the last DT for whole SDU received, reception end*/
static FUNC(void, J1939TP_CODE) J1939Tp_RxEndOrPreEnd(uint8 connIdx)
{
    PduIdType sduIdx;
    sduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
    if (J1939TP_CONNECTION_BAM == J1939Tp_RxConnectionStatus[connIdx].commInfo.runType)
    {
        /*BAM connection ended*/
        /*stop the connection and notify upper for completion*/
        J1939Tp_StopRxConnection(connIdx);
        PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[sduIdx].sduUperId, E_OK);
    }
    else
    {
        /*CMDT connection data reception complete, send TP.CM_ENDofMsgAck*/
        J1939Tp_SendEndAck(connIdx);
    }
}

/*TP.CM_ENDofMSGACK confirmed, whole SDU CMDT reception finished*/
static FUNC(void, J1939TP_CODE) J1939Tp_RxFinished(uint8 connIdx)
{
    PduIdType sduIdx;
    sduIdx = J1939Tp_RxConnectionStatus[connIdx].commInfo.sduIdx;
    /*stop the connection and notify upper for completion*/
    J1939Tp_StopRxConnection(connIdx);
    PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[sduIdx].sduUperId, E_OK);
}

#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*check PB configuration validation for generic RX channel*/
static FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckGenericRxChannelPBCfg(
    P2CONST(J1939Tp_ConfigType, AUTOMATIC, J1939TP_APPL_DATA) configPtr,
    uint8 chnlIdx)
{
    Std_ReturnType result = E_OK;
    uint8 index;
    /*generic channel, SA/DA can be non-specific address*/
    if (((J1939TP_ADDRESS_NULL != configPtr->rxChannels[chnlIdx].rxSa)
         && (J1939TP_ADDRESS_NULL != configPtr->rxChannels[chnlIdx].rxDa))
        || ((J1939TP_ADDRESS_GLOBAL != configPtr->rxChannels[chnlIdx].rxDa)
            && (J1939TP_PROTOCOL_BAM == J1939Tp_RxChnnelPCCfgs[chnlIdx].protocol))
        || ((J1939TP_ADDRESS_NULL != configPtr->rxChannels[chnlIdx].rxDa)
            && (J1939TP_PROTOCOL_NONE == J1939Tp_RxChnnelPCCfgs[chnlIdx].protocol)))
    {
        /*both SA and DA is specific address value,
         * or no protocol configured, but DA is a specific address*/
        result = E_NOT_OK;
    }
    else
    {
        /*check NPDU and SDU configuration of this channel*/
        /*check RX channels' RX-NPDU configure*/
        for (index = 0; (index < J1939TP_RX_NPDU_NUMBER_MAX) && (E_OK == result); index++)
        {
            if (J1939Tp_RxNPduPCCfgs[index].rxChannel == chnlIdx)
            {
                if ((0u == configPtr->rxNPduMetaLen[index])
                    || ((J1939TP_ADDRESS_NULL == configPtr->rxChannels[chnlIdx].rxDa)
                        && (configPtr->rxNPduMetaLen[index] <= J1939TP_META_DA_OFFSET)))
                {
                    result = E_NOT_OK;
                }
            }
        }
        /*check RX channel's TX-NPDU configure*/
#if (J1939TP_TX_NPDU_NUMBER_MAX > 0)
        for (index = 0; (index < J1939TP_TX_NPDU_NUMBER_MAX) && (E_OK == result); index++)
        {
            if (J1939Tp_TxNPduPCCfgs[index].rxChannel == chnlIdx)
            {
                if ((0u == configPtr->txNPduInfo[index].metaLen)
                    || ((J1939TP_ADDRESS_NULL == configPtr->rxChannels[chnlIdx].rxSa)
                        && (configPtr->txNPduInfo[index].metaLen <= J1939TP_META_DA_OFFSET)))
                {
                    result = E_NOT_OK;
                }
            }
        }
#endif /*J1939TP_TX_NPDU_NUMBER_MAX > 0*/
        /*check RX channels' SDU configuration*/
        for (index = 0; (index < J1939TP_RX_SDU_NUMBER_MAX) && (E_OK == result); index++)
        {
            if (configPtr->rxSdus[index].chnlIdx == chnlIdx)
            {
                if (0u == configPtr->rxSdus[index].metaLen)
                {
                    result = E_NOT_OK;
                }
                else
                {
                    if ((configPtr->rxSdus[index].metaLen > J1939TP_META_SA_OFFSET)
                        && (J1939TP_ADDRESS_NULL != configPtr->rxSdus[index].sa)
                        && (configPtr->rxChannels[chnlIdx].rxSa != configPtr->rxSdus[index].sa))
                    {
                        result = E_NOT_OK;
                    }
                    if ((configPtr->rxSdus[index].metaLen > J1939TP_META_DA_OFFSET)
                        && (J1939TP_ADDRESS_NULL != configPtr->rxSdus[index].da)
                        && (configPtr->rxChannels[chnlIdx].rxDa != configPtr->rxSdus[index].da))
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

#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0       \
        && J1939TP_RX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_RX_CONNECTION_NUMBER_MAX > 0*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
