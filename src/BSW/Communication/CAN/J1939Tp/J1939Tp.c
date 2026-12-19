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
**  FILENAME    : J1939Tp.c                                                   **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : Implementation for J1939TP                                  **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/
/* <VERSION>  <DATE>    <AUTHOR>        <REVISION LOG>
 *  V2.0.0    2020-7-8     tai.zou          First version
 *  V2.0.1    2020-8-8     darren.zhang     delete header file used memmap
 *  V2.0.2    2023-03-10   darren.zhang     Calling PduR_J1939TpCopyTxData to
 *                                          query the available length carries
 *                                          metadata
 *  V2.0.3    2023-08-10   xue.han          QAC Change
 *  V2.0.4    2023-11-16   haibin.shao      Modify some development error to run time error API
 *  V2.0.5    2023-11-21   tao.yu           Implementation of J1939Tp_RxSduTpParameter related processing
 *  V2.0.6    2024-02-29   haibin.shao      CPT-3838,CPT-8350: fix CPT-3838, send TP.Cnnet_Abort after two
 *                                          retransmission errors received
 *  V2.0.6    2024-02-29   xue.han          QAC
 *  V2.0.7    2024-02-29   haibin.shao      CPT-8413: Modify the processing state machine
 *                                          after receiving TP.CM_ENDACK during data transmission
 *  V2.0.8    2024-03-23   haibin.shao      CPT-8473: Adjust the calling policy of the SCHM interface
 *  V2.0.9    2024-03-25   haibin.shao      CPT-3839: Description TP.DT or TP.CM_RTS whose destination address does not
 *                                          match the transport protocol is received. TP.Conn_Abort is not returned
 *  V2.0.10   2024-05-06   haibin.shao      QAC Change
 *  V2.0.11   2024-04-17   haibin.shao      Resolves the rejection of the TP.CM_Abort message during BAM communication
 *                                          and adjusts the "Abort" reason code
 *  V2.0.12   2024-07-03   haibin.shao      Removes development error reports caused by uninitialization in the main
 *                                          function
 *  V2.0.13   2024-08-13   haibin.shao      Append QAC remarks and remove main function declarations from header files
 *  V2.0.14   2024-08-23   haibin.shao      Resolve compilation issues in the default configuration
 *  V2.0.15   2024-08-23   haibin.shao      Removes redundant "Abort" from the Direct transport mode
 *  V2.0.16   2024-12-18   haibin.shao      Resolve the link failure caused by the incorrect setting of the maximum
 *                                          number of transmitted packets when Rx establishes CTS links
 */

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Tp_Internal.h"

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
#if (J1939TP_RX_SDU_NUMBER_MAX > 0)
/*load RX SDU TP_BS parameter value*/
static FUNC(void, J1939TP_CODE) J1939Tp_LoadRxSduBS(void);
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0*/

#if (J1939TP_RX_NPDU_NUMBER_MAX > 0)
static FUNC(void, J1939TP_CODE) J1939Tp_CmNpduRxIndSendAbort(
    PduIdType rxPduId,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr,
    uint8 reason);
/*receive TP.CM frame*/
static FUNC(void, J1939TP_CODE)
    J1939Tp_CmNpduRxIndication(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);
#endif /*J1939TP_RX_NPDU_NUMBER_MAX > 0*/

#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*check PB configuration validation*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckPBCfgValidation(P2CONST(J1939Tp_ConfigType, AUTOMATIC, J1939TP_APPL_DATA) configPtr);

#if (J1939TP_RX_SDU_NUMBER_MAX > 0)
/*check parameter for API J1939Tp_ChangeParameter*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckChangeParameterParameter(PduIdType id, TPParameterType parameter, uint16 value);
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0*/

#if (J1939TP_RX_NPDU_NUMBER_MAX > 0)
/*check parameter for API J1939Tp_RxIndication*/
static FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckRxIndicationParameter(
    PduIdType rxPduId,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);

/*check received TP.CM_ABRT*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckTpCmABRT(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);
#endif /*J1939TP_RX_NPDU_NUMBER_MAX > 0*/

#if (J1939TP_TX_NPDU_NUMBER_MAX > 0)
/*check parameter for J1939Tp_TxConfirmation*/
static FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckTxCfmParameter(PduIdType txPduId);
#endif /*J1939TP_TX_NPDU_NUMBER_MAX > 0*/

#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/

/*check parameter for API J1939Tp_RxIndication, the NPDU is TP.CM*/
static FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckCMRxIndicationParameter(
    PduIdType rxPduId,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);

#define J1939TP_STOP_SEC_CODE
#include "J1939Tp_MemMap.h"
/*******************************************************************************
**                      Global Constant Definitions                           **
*******************************************************************************/
#ifndef J1939TP_UNUSED
#define J1939TP_UNUSED(a) (void)(a)
#endif
/*******************************************************************************
**                      Global Variable Definitions                           **
*******************************************************************************/
/*global variable to store the PB configuration pointer*/
#define J1939TP_START_SEC_VAR_CLEARED_PTR
#include "J1939Tp_MemMap.h"
P2CONST(J1939Tp_ConfigType, J1939TP_VAR_CLEARED_PTR, J1939TP_APPL_DATA)
J1939Tp_PBCfgPtr;
#define J1939TP_STOP_SEC_VAR_CLEARED_PTR
#include "J1939Tp_MemMap.h"

#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*module initialize state*/
#define J1939TP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "J1939Tp_MemMap.h"
VAR(J1939Tp_StateType, J1939TP_VAR_CLEARED_UNSPECIFIED)
J1939Tp_ModuleState;
#define J1939TP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "J1939Tp_MemMap.h"
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/

/*******************************************************************************
**                      Private Constant Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/
#if (J1939TP_RX_SDU_NUMBER_MAX > 0)
/*TP parameter BS value for RX SDU at runtime, can change by API
 * J1939Tp_ChangeParameter*/
#define J1939TP_START_SEC_VAR_NO_INIT_8
#include "J1939Tp_MemMap.h"
VAR(uint8, J1939TP_VAR_NO_INIT_8) J1939Tp_RxSduTpParameter[J1939TP_RX_SDU_NUMBER_MAX];
#define J1939TP_STOP_SEC_VAR_NO_INIT_8
#include "J1939Tp_MemMap.h"
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0*/

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939TP_START_SEC_CODE
#include "J1939Tp_MemMap.h"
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
J1939Tp_Init(P2CONST(J1939Tp_ConfigType, AUTOMATIC, J1939TP_APPL_DATA) ConfigPtr)
{
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    Std_ReturnType isValid;
#endif
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    if (J1939TP_ON == J1939Tp_ModuleState)
    {
        /*report DET error*/
        (void)Det_ReportError(J1939TP_MODULE_ID, J1939TP_INSTANCE_ID, J1939TP_SERVICE_ID_INIT, J1939TP_E_REINIT);
    }
    else if (NULL_PTR == ConfigPtr)
    {
        /*report DET error*/
        (void)Det_ReportError(J1939TP_MODULE_ID, J1939TP_INSTANCE_ID, J1939TP_SERVICE_ID_INIT, J1939TP_E_PARAM_POINTER);
    }
    else
    {
        /*check PB configuration validation*/
        isValid = J1939Tp_CheckPBCfgValidation(ConfigPtr);
        if (E_OK != isValid)
        {
            /*report DET error*/
            (void)Det_ReportRuntimeError(
                J1939TP_MODULE_ID,
                J1939TP_INSTANCE_ID,
                J1939TP_SERVICE_ID_INIT,
                J1939TP_E_INIT_FAILED);
        }
        else
        {
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
            /*store PB configuration pointer*/
            J1939Tp_PBCfgPtr = ConfigPtr;
            /*initialize for SDU RX*/
#if (                                                                                                          \
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))
            J1939Tp_RxInit();
#endif      /*J1939TP_RX_SDU_NUMBER_MAX > 0       \
             && J1939TP_RX_CHANNEL_NUMBER_MAX > 0 \
             && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
             && J1939TP_RX_CONNECTION_NUMBER_MAX > 0*/
            /*initialize for SDU TX*/
#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_TX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))
            J1939Tp_TxInit();
#endif      /*J1939TP_TX_SDU_NUMBER_MAX > 0       \
             && J1939TP_TX_CHANNEL_NUMBER_MAX > 0 \
             && J1939TP_TX_NPDU_NUMBER_MAX > 0    \
             && J1939TP_TX_CONNECTION_NUMBER_MAX > 0*/
            /*load RX SDU TP_BS parameter value*/
#if (J1939TP_RX_SDU_NUMBER_MAX > 0)
            J1939Tp_LoadRxSduBS();
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0*/
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
            J1939Tp_ModuleState = J1939TP_ON;
#endif /* J1939TP_DEV_ERROR_DETECT == STD_ON */
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
}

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
J1939Tp_Shutdown(void)
{
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    if (J1939TP_OFF == J1939Tp_ModuleState)
    {
        /*report DET error*/
        (void)Det_ReportError(J1939TP_MODULE_ID, J1939TP_INSTANCE_ID, J1939TP_SERVICE_ID_SHUTDOWN, J1939TP_E_UNINIT);
    }
    else
    {
#endif  /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
        /*initialize for SDU RX*/
#if (                                                                                                          \
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))
        J1939Tp_RxInit();
#endif  /*J1939TP_RX_SDU_NUMBER_MAX > 0       \
         && J1939TP_RX_CHANNEL_NUMBER_MAX > 0 \
         && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
         && J1939TP_RX_CONNECTION_NUMBER_MAX > 0*/
        /*initialize for SDU TX*/
#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_TX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))
        J1939Tp_TxInit();
#endif /*J1939TP_TX_SDU_NUMBER_MAX > 0       \
        && J1939TP_TX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_TX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_TX_CONNECTION_NUMBER_MAX > 0*/
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
        J1939Tp_ModuleState = J1939TP_OFF;
    }
#endif
}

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
J1939Tp_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, J1939TP_APPL_DATA) VersionInfo)
{
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == VersionInfo)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_GET_VERSIONINFO,
            J1939TP_E_PARAM_POINTER);
    }
    else
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
    {
        VersionInfo->moduleID = J1939TP_MODULE_ID;
        VersionInfo->sw_major_version = J1939TP_SW_MAJOR_VERSION;
        VersionInfo->sw_minor_version = J1939TP_SW_MINOR_VERSION;
        VersionInfo->sw_patch_version = J1939TP_SW_PATCH_VERSION;
        VersionInfo->vendorID = J1939TP_VENDOR_ID;
    }
}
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
J1939Tp_Transmit(PduIdType TxSduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) TxInfoPtr)
{
    Std_ReturnType result;
#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_TX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))
    uint8 chnlIdx;
    boolean found;
    uint8 connIdx;
    J1939Tp_AddrInfoType addrInfo;
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    result = J1939Tp_CheckTransmitParameter(TxSduId, TxInfoPtr);
    if (E_OK == result)
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
    {
        /*get the channel the SDU belongs to*/
        chnlIdx = J1939Tp_PBCfgPtr->txSdus[TxSduId].chnlIdx;
        /*check if the channel is transmitting the same SDU*/
        found = J1939Tp_IsTxSduProcessing(chnlIdx, TxSduId);
        if ((boolean)TRUE == found)
        {
            /*the same SDU is in processing, reject the new request*/
            result = E_NOT_OK;
        }
        else
        {
            /*check the channel full or not*/
            found = J1939Tp_IsTxChannelFull(chnlIdx, TxInfoPtr->SduLength);
            if ((boolean)TRUE == found)
            {
                /*channel is full, reject the new request*/
                result = E_NOT_OK;
            }
            else
            {
                /*channel is not full, try to get a new connection to accept it*/
                /* first calc addr infomation */
                J1939Tp_TxCalcInfo(TxSduId, TxInfoPtr, &addrInfo);
                connIdx = J1939Tp_GetFreeTxConnection(chnlIdx, &addrInfo);
                if (J1939TP_CONST_NUMBER_255 == connIdx)
                {
                    /* no more connection available */
                    result = E_NOT_OK;
                }
                else
                {
                    /*accept the transmit request*/
                    J1939Tp_AcceptTxRequest(TxSduId, connIdx, &addrInfo);
                    result = E_OK;
                }
            }
        }
    }
#endif /*J1939TP_TX_SDU_NUMBER_MAX > 0       \
        && J1939TP_TX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_TX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_TX_CONNECTION_NUMBER_MAX > 0*/
    return result;
}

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
J1939Tp_CancelTransmit(PduIdType TxSduId)
{
    Std_ReturnType result;
#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_TX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))
    boolean found;
    uint8 chnlIdx;
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    result = J1939Tp_CheckCancelTransmitParameter(TxSduId);
    if (E_OK == result)
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
    {
        /*get the channel the SDU belongs to*/
        chnlIdx = J1939Tp_PBCfgPtr->txSdus[TxSduId].chnlIdx;
        /*check if the SDU is active transmitting or not*/
        found = J1939Tp_IsTxSduProcessing(chnlIdx, TxSduId);
        if ((boolean)FALSE == found)
        {
            /*TxSduId is currently not active*/
            result = E_NOT_OK;
        }
        else
        {
            /*try to cancel the transmitting SDU*/
            result = J1939Tp_CancelTransmittingChnlSdu(chnlIdx, TxSduId);
        }
    }
#endif /*J1939TP_TX_SDU_NUMBER_MAX > 0       \
        && J1939TP_TX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_TX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_TX_CONNECTION_NUMBER_MAX > 0*/
    return result;
}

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
J1939Tp_CancelReceive(PduIdType RxSduId)
{
    Std_ReturnType result;
#if (                                                                                                          \
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))
    boolean found;
    uint8 chnlIdx;
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    result = J1939Tp_CheckCancelReceiveParameter(RxSduId);
    if (E_OK == result)
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
    {
        /*get the channel of the RX SDU belongs to*/
        chnlIdx = J1939Tp_PBCfgPtr->rxSdus[RxSduId].chnlIdx;
        /*check if the SDU is active receiving or not*/
        found = J1939Tp_IsRxSduProcessing(chnlIdx, RxSduId);
        if ((boolean)FALSE == found)
        {
            /*RxSduId is currently not active*/
            result = E_NOT_OK;
        }
        else
        {
            /*try to cancel the SDU receiving*/
            result = J1939Tp_CancelReceivingChnlSdu(chnlIdx, RxSduId);
        }
    }
#else
    (void)RxSduId;
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0       \
        && J1939TP_RX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_RX_CONNECTION_NUMBER_MAX > 0*/
    return result;
}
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
J1939Tp_ChangeParameter(PduIdType id, TPParameterType Parameter, uint16 Value)
{
    Std_ReturnType result;
#if (J1939TP_RX_SDU_NUMBER_MAX > 0)
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    result = J1939Tp_CheckChangeParameterParameter(id, Parameter, Value);
    if (E_OK == result)
#else
    result = E_OK;
    (void)(Parameter);
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
    {
        SchM_Enter_J1939Tp_RxSduTpParameter();
        J1939Tp_RxSduTpParameter[id] = (uint8)Value;
        SchM_Exit_J1939Tp_RxSduTpParameter();
    }
#else
    result = E_NOT_OK;
    (void)id;
    (void)(Parameter);
    (void)(Value);
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0*/
    return result;
}

/**
 * Main function of the J1939Tp. Used for scheduling purposes and timeout
 * supervision.
 * Service ID: 0x04
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939TP_CODE)
J1939Tp_MainFunction(void)
{
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    if (J1939TP_ON == J1939Tp_ModuleState)
#endif
    {
#if (                                                                                                          \
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))
        J1939Tp_MainFunctionRx();
#endif
#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_TX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))
        J1939Tp_MainFunctionTx();
#endif
    }
}

#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*handle timeout event for RX/TX connection*/
FUNC(void, J1939TP_CODE)
J1939Tp_ConnectionTimeout(J1939Tp_TimerTypeType timerType)
{
#if J1939TP_CONNECT_TIMEOUT_DET
    switch (timerType)
    {
    case J1939TP_TIMER_T1:
        /*T1 timeout*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_MAIN_FUNCTION,
            J1939TP_E_TIMEOUT_T1);
        break;
    case J1939TP_TIMER_T2:
        /*T2 timeout*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_MAIN_FUNCTION,
            J1939TP_E_TIMEOUT_T2);
        break;
    case J1939TP_TIMER_T3:
        /*T3 timeout*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_MAIN_FUNCTION,
            J1939TP_E_TIMEOUT_T3);
        break;
    case J1939TP_TIMER_T4:
        /*T4 timeout*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_MAIN_FUNCTION,
            J1939TP_E_TIMEOUT_T4);
        break;
    case J1939TP_TIMER_TR:
        /*TR timeout*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_MAIN_FUNCTION,
            J1939TP_E_TIMEOUT_TR);
        break;
    case J1939TP_TIMER_TH:
        /*TH timeout*/
        (void)Det_ReportRuntimeError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_MAIN_FUNCTION,
            J1939TP_E_TIMEOUT_TH);
        break;
    case J1939TP_TIMER_TX_CFM:
        /*TX confirmation timeout*/
        break;
    default:
        /*invalid timer type*/
        break;
    }
#else
    J1939TP_UNUSED(timerType);
#endif /* J1939TP_CONNECT_TIMEOUT_DET */
}
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/

#define J1939TP_STOP_SEC_CODE
#include "J1939Tp_MemMap.h"

#define J1939TP_START_SEC_RXINDICATION_CALLBACK_CODE
#include "J1939Tp_MemMap.h"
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
J1939Tp_RxIndication(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) PduInfoPtr)
{
#if (J1939TP_RX_NPDU_NUMBER_MAX > 0)
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    Std_ReturnType ret;
    ret = J1939Tp_CheckRxIndicationParameter(RxPduId, PduInfoPtr);
    if (E_OK == ret)
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
    {
        /*handle receiving according to the NPDU type*/
        switch (J1939Tp_RxNPduPCCfgs[RxPduId].type)
        {
#if (                                                                                                          \
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))
        case J1939TP_NPDU_TYPE_DT:
            /*check TP.DT NPDU validation*/
            if (E_OK == J1939Tp_CheckDTRxIndicationParameter(RxPduId, PduInfoPtr))
            {
                /*receive TP.CM_DT frame*/
                J1939Tp_DtNpduRxIndication(RxPduId, PduInfoPtr);
            }
            break;
        case J1939TP_NPDU_TYPE_DIRECT:
            /*check direct NPDU*/
            if (E_OK == J1939Tp_CheckDirectRxIndicationParameter(RxPduId, PduInfoPtr))
            {
                /*receive direct Npdu frame*/
                J1939Tp_DirectNpduRxIndication(RxPduId, PduInfoPtr);
            }
            break;
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0       \
        && J1939TP_RX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_RX_CONNECTION_NUMBER_MAX > 0*/
        case J1939TP_NPDU_TYPE_CM:
            /*check TP.CM NPDU validation*/
            if (E_OK == J1939Tp_CheckCMRxIndicationParameter(RxPduId, PduInfoPtr))
            {
                /*receive TP.CM frame*/
                J1939Tp_CmNpduRxIndication(RxPduId, PduInfoPtr);
            }
            break;
        default:
            /*invalid NPDU type, nothing to do*/
            break;
        }
    }
#endif /*J1939TP_RX_NPDU_NUMBER_MAX > 0*/
}
#define J1939TP_STOP_SEC_RXINDICATION_CALLBACK_CODE
#include "J1939Tp_MemMap.h"

#define J1939TP_START_SEC_TXCONFIRMATION_CALLBACK_CODE
#include "J1939Tp_MemMap.h"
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
J1939Tp_TxConfirmation(PduIdType TxPduId)
{
#if (J1939TP_TX_NPDU_NUMBER_MAX > 0)
    uint8 chnlIdx;
    boolean toContinue = TRUE;
    J1939Tp_NPduTypeType cfmType;
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    Std_ReturnType ret;
    ret = J1939Tp_CheckTxCfmParameter(TxPduId);
    if (E_OK == ret)
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
    {
        /*get the NPDU confirmation type*/
        cfmType = J1939Tp_TxNPduPCCfgs[TxPduId].type;
#if (                                                                                                          \
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))
        /*try to handle confirmation for RX channel, RX channel only could send
         * TP.CM_CTS TP.CM_ABRT TP.CM_ENDACK NPDU*/
        chnlIdx = J1939Tp_TxNPduPCCfgs[TxPduId].rxChannel;
        if ((J1939TP_NPDU_TYPE_CM == cfmType) && (J1939TP_RX_CHANNEL_NUMBER_MAX > chnlIdx))
        {
            /*try to handle RX channel TP.CM_XX confirmation*/
            toContinue = J1939Tp_HandleCmCfmRxChnl(chnlIdx);
        }
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0       \
        && J1939TP_RX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_RX_CONNECTION_NUMBER_MAX > 0*/
#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_TX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))
        /*try to handle confirmation for TX channel, TX channel could send more
         * type of NPDUs, i.e. TP.CM_RTS, TP.CM_ABRT, TP.CM_BAM, TP.DT and direct
         * NPDU.*/
        chnlIdx = J1939Tp_TxNPduPCCfgs[TxPduId].txChannel;
        if (((boolean)TRUE == toContinue) && (J1939TP_TX_CHANNEL_NUMBER_MAX > chnlIdx))
        {
            switch (cfmType)
            {
            case J1939TP_NPDU_TYPE_CM:
                /*try to handle TX channel TP.CM_XX confirmation*/
                toContinue = J1939Tp_HandleCmCfmTxChnl(chnlIdx);
                break;
            case J1939TP_NPDU_TYPE_DT:
                /*try to handle TX channel TP.DT confirmation*/
                toContinue = J1939Tp_HandleDtCfmTxChnl(chnlIdx);
                break;
            case J1939TP_NPDU_TYPE_DIRECT:
                /*try to handle TX channel direct NPDU confirmation*/
                toContinue = J1939Tp_HandleDirectCfmTxChnl(chnlIdx, TxPduId);
                break;
            default:
                /*invalid configure, never reached if configure correct*/
                break;
            }
            /*TRUE: Not found this connection. FALSE: Found the connection and confirmed it*/
            (void)toContinue;
        }
#endif /*J1939TP_TX_SDU_NUMBER_MAX > 0       \
        && J1939TP_TX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_TX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_TX_CONNECTION_NUMBER_MAX > 0*/
    }
#endif /*J1939TP_TX_NPDU_NUMBER_MAX > 0*/
}

#define J1939TP_STOP_SEC_TXCONFIRMATION_CALLBACK_CODE
#include "J1939Tp_MemMap.h"
/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
#define J1939TP_START_SEC_CODE
#include "J1939Tp_MemMap.h"
#if (J1939TP_RX_SDU_NUMBER_MAX > 0)
/*load RX SDU TP_BS parameter value*/
static FUNC(void, J1939TP_CODE) J1939Tp_LoadRxSduBS(void)
{
    uint8 index;
    uint8 chnlIdx;
    for (index = 0; index < J1939TP_RX_SDU_NUMBER_MAX; index++)
    {
        chnlIdx = J1939Tp_PBCfgPtr->rxSdus[index].chnlIdx;
        if (J1939TP_RX_CHANNEL_NUMBER_MAX > chnlIdx)
        {
            /*load parameter from configuration*/
            J1939Tp_RxSduTpParameter[index] = J1939Tp_RxChnnelPCCfgs[chnlIdx].rxPacketsPerBlock;
        }
        else
        {
            /*no channel related to this SDU*/
            J1939Tp_RxSduTpParameter[index] = J1939TP_CONST_NUMBER_255;
        }
    }
}

#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0*/

#if (J1939TP_RX_NPDU_NUMBER_MAX > 0)
static FUNC(void, J1939TP_CODE) J1939Tp_CmNpduRxIndSendAbort(
    PduIdType rxPduId,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr,
    uint8 reason)
{
    uint8 MetaDataBuf[J1939TP_CONST_NUMBER_4];
    uint8 SduDataBuf[J1939TP_CONST_NUMBER_8] = {
        J1939TP_CM_CTRL_BYTE_ABRT,
        J1939TP_CM_ABRT_REASON_FF,
        J1939TP_CONST_NUMBER_255,
        J1939TP_CONST_NUMBER_255,
        J1939TP_CONST_NUMBER_255,
        J1939TP_CONST_NUMBER_255,
        J1939TP_CONST_NUMBER_255,
        J1939TP_CONST_NUMBER_255,
    };
    PduInfoType abrtPgInfo;
    PduLengthType metaLen;
    PduIdType txCmNpduIdx;
    uint8 chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].txChannel;
    /* Check if the channel index number is out of range */
    if (chnlIdx < J1939TP_TX_CHANNEL_NUMBER_MAX)
    {
        abrtPgInfo.MetaDataPtr = MetaDataBuf;
        abrtPgInfo.SduDataPtr = SduDataBuf;
        abrtPgInfo.SduLength = (PduLengthType)J1939TP_CONST_NUMBER_8;
        metaLen = J1939Tp_PBCfgPtr->rxNPduMetaLen[rxPduId];
        if (metaLen > 0u)
        {
            J1939Tp_MemCpy(abrtPgInfo.MetaDataPtr, (pduInfoPtr->MetaDataPtr), metaLen);
        }
        abrtPgInfo.SduDataPtr[J1939TP_CM_ABRT_REASON] = reason;
        abrtPgInfo.SduDataPtr[J1939TP_CM_ABRT_PGN_LSB] = pduInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_LSB];
        abrtPgInfo.SduDataPtr[J1939TP_CM_ABRT_PGN_MID] = pduInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_MID];
        abrtPgInfo.SduDataPtr[J1939TP_CM_ABRT_PGN_MSB] = pduInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_MSB];
        abrtPgInfo.MetaDataPtr[J1939TP_META_DA_OFFSET] = abrtPgInfo.MetaDataPtr[J1939TP_META_SA_OFFSET];
        abrtPgInfo.MetaDataPtr[J1939TP_META_SA_OFFSET] = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txSa;
        /* call CanIf_Transmit to send the TP.CM_ABRT */
        txCmNpduIdx = J1939Tp_PBCfgPtr->txChannels[chnlIdx].txCmNpduIdx;
        (void)CanIf_Transmit(J1939Tp_PBCfgPtr->txNPduInfo[txCmNpduIdx].txCanIfPduId, &abrtPgInfo);
    }
}

/*receive TP.CM frame*/
static FUNC(void, J1939TP_CODE)
    J1939Tp_CmNpduRxIndication(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    uint8 chnlIdx;
    uint8 cmType;
    PduLengthType metaLen;
    uint8 metaData[J1939TP_META_LEN_MAX];
    PduInfoType metaInfo;
    PduInfoType dataInfo;
    boolean toContinue;
    boolean Rx2Continue;
    boolean Tx2Continue = TRUE;
    /*get meta data and TP.CM PG data information from PDU packet*/
    dataInfo.SduDataPtr = pduInfoPtr->SduDataPtr;
    dataInfo.SduLength = pduInfoPtr->SduLength;
    dataInfo.MetaDataPtr = NULL_PTR;
    metaInfo.SduDataPtr = metaData;
    metaLen = J1939Tp_PBCfgPtr->rxNPduMetaLen[rxPduId];
    metaInfo.SduLength = metaLen;
    metaInfo.MetaDataPtr = NULL_PTR;
    /*copy meta data, if needed*/
    if (metaLen > 0u)
    {
        J1939Tp_MemCpy(metaData, (pduInfoPtr->MetaDataPtr), metaLen);
    }
    /*get the TP.CM_XXX type from the data of the PDU packet*/
    cmType = dataInfo.SduDataPtr[J1939TP_CM_CTRL_BYTE_OFFSET];
    switch (cmType)
    {
#if (                                                                                                          \
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))
    case J1939TP_CM_CTRL_BYTE_BAM:
        /*handle TP.CM_BAM reception for RX channel*/
        chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].rxChannel;
        /*check and filter the TP.CM_BAM*/
        toContinue = J1939Tp_FilterRxCmBam(chnlIdx, &metaInfo);
        if ((boolean)TRUE == toContinue)
        {
            J1939Tp_HandleCmBamReception(chnlIdx, &metaInfo, &dataInfo);
        }
        break;
    case J1939TP_CM_CTRL_BYTE_RTS:
        /*handle TP.CM_RTS reception for RX channel*/
        chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].rxChannel;
        /*check and filter the TP.CM_RTS*/
        toContinue = J1939Tp_FilterRxCmRxChnl(chnlIdx, &metaInfo);
        if ((boolean)TRUE == toContinue)
        {
            J1939Tp_HandleCmRtsReception(chnlIdx, &metaInfo, &dataInfo);
        }
        else
        {
            /*notify upper module*/
            PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxPduId].sduUperId, E_NOT_OK);
            /* Send TP.CM_Abort message */
            J1939Tp_CmNpduRxIndSendAbort(rxPduId, pduInfoPtr, J1939TP_CM_ABRT_REASON_1);
        }
        break;
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0       \
        && J1939TP_RX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_RX_CONNECTION_NUMBER_MAX > 0*/
#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_TX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))
    case J1939TP_CM_CTRL_BYTE_CTS:
        /*handle TP.CM_CTS reception for TX channel*/
        chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].txChannel;
        /*check and filter the received TP.CM_CTS*/
        toContinue = J1939Tp_FilterRxCmTxChnl(chnlIdx, &metaInfo);
        if ((boolean)TRUE == toContinue)
        {
            J1939Tp_HandleCmCtsReception(chnlIdx, &metaInfo, &dataInfo);
        }
        else
        {
            /*notify upper module*/
            PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxPduId].sduUperId, E_NOT_OK);
            /* Send TP.CM_Abort message */
            J1939Tp_CmNpduRxIndSendAbort(rxPduId, pduInfoPtr, J1939TP_CM_ABRT_REASON_1);
        }
        break;
    case J1939TP_CM_CTRL_BYTE_ENDACK:
        /*handle TP.CM_EndOfMsgAck for TX channel*/
        chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].txChannel;
        /*check and filter the received TP.CM_ENDACK*/
        toContinue = J1939Tp_FilterRxCmTxChnl(chnlIdx, &metaInfo);
        if ((boolean)TRUE == toContinue)
        {
            J1939Tp_HandleCmEndAckReception(chnlIdx, &metaInfo, &dataInfo);
        }
        else
        {
            /*notify upper module*/
            PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxPduId].sduUperId, E_NOT_OK);
            /* Send TP.CM_Abort message */
            J1939Tp_CmNpduRxIndSendAbort(rxPduId, pduInfoPtr, J1939TP_CM_ABRT_REASON_1);
        }
        break;
#endif /*J1939TP_TX_SDU_NUMBER_MAX > 0       \
        && J1939TP_TX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_TX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_TX_CONNECTION_NUMBER_MAX > 0*/
    case J1939TP_CM_CTRL_BYTE_ABRT:
        /*handle TP.CM_ABRT reception for RX or TX channel*/
        /*check and filter the received TP.CM_ABORT*/
#if (                                                                                                          \
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))
        chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].rxChannel;
        /*filter for RX channel*/
        Rx2Continue = J1939Tp_FilterRxCmRxChnl(chnlIdx, &metaInfo);
        if ((boolean)TRUE == Rx2Continue)
        {
            /*try to receive TP.CM_Abort for RX channel*/
            Tx2Continue = J1939Tp_HandleRxCmAbrtRxChnl(chnlIdx, &metaInfo, &dataInfo);
        }
        else
        {
            /*notify upper module*/
            PduR_J1939TpRxIndication(J1939Tp_PBCfgPtr->rxSdus[rxPduId].sduUperId, E_NOT_OK);
        }
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0       \
        && J1939TP_RX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_RX_CONNECTION_NUMBER_MAX > 0*/
#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_TX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))
        chnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].txChannel;
        if ((boolean)TRUE == Tx2Continue)
        {
            /*filter for TX channel*/
            Tx2Continue = J1939Tp_FilterRxCmTxChnl(chnlIdx, &metaInfo);
            if ((boolean)TRUE == Tx2Continue)
            {
                /*try to receive TP.CM_Abort for TX channel*/
                Tx2Continue = J1939Tp_HandleRxCmAbrtTxChnl(chnlIdx, &metaInfo, &dataInfo);
                /*This return variable will never be used*/
                (void)Tx2Continue;
            }
            else
            {
                /*notify upper module*/
                PduR_J1939TpTxConfirmation(J1939Tp_PBCfgPtr->txSdus[rxPduId].sduUperId, E_NOT_OK);
            }
        }
#endif /*J1939TP_TX_SDU_NUMBER_MAX > 0       \
        && J1939TP_TX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_TX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_TX_CONNECTION_NUMBER_MAX > 0*/
        break;
    default:
        /*invalid control byte value*/
        break;
    }
}
#endif /*J1939TP_RX_NPDU_NUMBER_MAX > 0*/

#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*check PB configuration validation*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckPBCfgValidation(P2CONST(J1939Tp_ConfigType, AUTOMATIC, J1939TP_APPL_DATA) configPtr)
{
    Std_ReturnType result;
#if (J1939TP_RX_CHANNEL_NUMBER_MAX > 0)
    /*check RX channel configure*/
    result = J1939Tp_CheckRxChannelPBCfg(configPtr);
    if (E_OK == result)
    {
#endif /*J1939TP_RX_CHANNEL_NUMBER_MAX > 0*/
#if (J1939TP_TX_CHANNEL_NUMBER_MAX > 0)
        /*check TX channel configure*/
        result = J1939Tp_CheckTxChannelPBCfg(configPtr);
#endif /*J1939TP_TX_CHANNEL_NUMBER_MAX > 0*/
#if (J1939TP_RX_CHANNEL_NUMBER_MAX > 0)
    }
#endif /*J1939TP_RX_CHANNEL_NUMBER_MAX > 0*/
    return result;
}

#if (J1939TP_RX_SDU_NUMBER_MAX > 0)
/*check parameter for API J1939Tp_ChangeParameter*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckChangeParameterParameter(PduIdType id, TPParameterType parameter, uint16 value)
{
    Std_ReturnType result;
    if (J1939TP_OFF == J1939Tp_ModuleState)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_CHANGE_PARAMETER,
            J1939TP_E_UNINIT);
        result = E_NOT_OK;
    }
    else if (
        (id >= J1939TP_RX_SDU_NUMBER_MAX) || (J1939Tp_PBCfgPtr->rxSdus[id].chnlIdx >= J1939TP_RX_CHANNEL_NUMBER_MAX))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_CHANGE_PARAMETER,
            J1939TP_E_INVALID_PDU_SDU_ID);
        result = E_NOT_OK;
    }
    else if (TP_BS != parameter)
    {
        result = E_NOT_OK;
    }
    else if (value > J1939TP_CONST_NUMBER_255)
    {
        result = E_NOT_OK;
    }
    else
    {
        result = E_OK;
    }
    return result;
}
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0*/

#if (J1939TP_RX_NPDU_NUMBER_MAX > 0)
/*check parameter for API J1939Tp_RxIndication*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckRxIndicationParameter(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    Std_ReturnType result;
    if (J1939TP_OFF == J1939Tp_ModuleState)
    {
        /*report DET error*/
        (void)
            Det_ReportError(J1939TP_MODULE_ID, J1939TP_INSTANCE_ID, J1939TP_SERVICE_ID_RXINDICATION, J1939TP_E_UNINIT);
        result = E_NOT_OK;
    }
    else if (rxPduId >= J1939TP_RX_NPDU_NUMBER_MAX)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_RXINDICATION,
            J1939TP_E_INVALID_PDU_SDU_ID);
        result = E_NOT_OK;
    }
    else if ((NULL_PTR == pduInfoPtr) || (NULL_PTR == pduInfoPtr->SduDataPtr))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_RXINDICATION,
            J1939TP_E_PARAM_POINTER);
        result = E_NOT_OK;
    }
    else
    {
        result = E_OK;
    }
    return result;
}

/*check received TP.CM_ABRT*/
static FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckTpCmABRT(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    Std_ReturnType result = E_OK;
    uint32 pgn;
    uint8 reason;
    boolean found = FALSE;
    /*get channels of the NPDU*/
#if (0U < J1939TP_TX_CHANNEL_NUMBER_MAX)
    uint8 txChnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].txChannel;
#endif /* 0U < J1939TP_TX_CHANNEL_NUMBER_MAX */
#if (0U < J1939TP_RX_CHANNEL_NUMBER_MAX)
    uint8 rxChnlIdx = J1939Tp_RxNPduPCCfgs[rxPduId].rxChannel;
#endif /* 0U < J1939TP_RX_CHANNEL_NUMBER_MAX */
    if (
#if (0U < J1939TP_TX_CHANNEL_NUMBER_MAX)
        (txChnlIdx >= J1939TP_TX_CHANNEL_NUMBER_MAX)
#else
        (TRUE)
#endif /* 0U < J1939TP_TX_CHANNEL_NUMBER_MAX */
#if (0U < J1939TP_RX_CHANNEL_NUMBER_MAX)
        && (rxChnlIdx >= J1939TP_RX_CHANNEL_NUMBER_MAX)
#endif /* 0U < J1939TP_RX_CHANNEL_NUMBER_MAX */
    )
    {
        /*invalid NPDU-channel relation configure*/
        result = E_NOT_OK;
    }
    else
    {
        /*get abort reason*/
        reason = pduInfoPtr->SduDataPtr[J1939TP_CM_ABRT_REASON];
        if ((reason > J1939TP_CM_ABRT_REASON_4) && (reason < J1939TP_CM_ABRT_REASON_FF))
        {
            /*invalid abort reason*/
            (void)Det_ReportRuntimeError(
                J1939TP_MODULE_ID,
                J1939TP_INSTANCE_ID,
                J1939TP_SERVICE_ID_RXINDICATION,
                J1939TP_E_INVALID_CAR);
            result = E_NOT_OK;
        }
        else
        {
            /*get pgn from frame data*/
            pgn = pduInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_LSB];
            pgn = (uint32)((uint32)pduInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_MID] << J1939TP_CONST_NUMBER_8) | pgn;
            pgn = (uint32)((uint32)pduInfoPtr->SduDataPtr[J1939TP_CM_ABRT_PGN_MSB] << J1939TP_CONST_NUMBER_16) | pgn;
#if (0u < J1939TP_TX_CHANNEL_NUMBER_MAX)
            if (txChnlIdx < J1939TP_TX_CHANNEL_NUMBER_MAX)
            {
                /*check PGN supported by TX channel or not*/
#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_TX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))
                found = J1939Tp_TxPgnSupportByChnl(txChnlIdx, pgn);
#endif /*J1939TP_TX_SDU_NUMBER_MAX > 0       \
        && J1939TP_TX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_TX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_TX_CONNECTION_NUMBER_MAX > 0*/
            }
#endif /* if 0u < J1939TP_TX_CHANNEL_NUMBER_MAX */
#if (0u < J1939TP_RX_CHANNEL_NUMBER_MAX)
            if (((boolean)FALSE == found) && (rxChnlIdx < J1939TP_RX_CHANNEL_NUMBER_MAX))
            {
                /*check PGN supported by RX channel or not*/
#if (                                                                                                          \
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))
                found = J1939Tp_RxPgnSupportByChnl(rxChnlIdx, pgn);
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0       \
        && J1939TP_RX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_RX_CONNECTION_NUMBER_MAX > 0*/
            }
#endif /* if 0u < J1939TP_RX_CHANNEL_NUMBER_MAX */
            if ((boolean)FALSE == found)
            {
                /*not supported PGN*/
                result = E_NOT_OK;
            }
        }
    }
    return result;
}
#endif /*J1939TP_RX_NPDU_NUMBER_MAX > 0*/

#if (J1939TP_TX_NPDU_NUMBER_MAX > 0)
/*check parameter for J1939Tp_TxConfirmation*/
static FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckTxCfmParameter(PduIdType txPduId)
{
    Std_ReturnType ret = E_OK;
    if (J1939TP_OFF == J1939Tp_ModuleState)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_TXCONFIRMATION,
            J1939TP_E_UNINIT);
        ret = E_NOT_OK;
    }
    else if (
        (txPduId >= J1939TP_TX_NPDU_NUMBER_MAX)
        || (
#if (0U < J1939TP_RX_CHANNEL_NUMBER_MAX)
            (J1939TP_RX_CHANNEL_NUMBER_MAX <= J1939Tp_TxNPduPCCfgs[txPduId].rxChannel)
#else
            (TRUE)
#endif /* 0U < J1939TP_RX_CHANNEL_NUMBER_MAX */
            &&
#if (0U < J1939TP_TX_CHANNEL_NUMBER_MAX)
            (J1939TP_TX_CHANNEL_NUMBER_MAX <= J1939Tp_TxNPduPCCfgs[txPduId].txChannel)
#else
            (TRUE)
#endif /* 0U < J1939TP_RX_CHANNEL_NUMBER_MAX */
                ))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939TP_MODULE_ID,
            J1939TP_INSTANCE_ID,
            J1939TP_SERVICE_ID_TXCONFIRMATION,
            J1939TP_E_INVALID_PDU_SDU_ID);
        ret = E_NOT_OK;
    }
    else
    {
        /* nothing */
    }
    return ret;
}
#endif /*J1939TP_TX_NPDU_NUMBER_MAX > 0*/

#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/

/*check parameter for API J1939Tp_RxIndication, the NPDU is TP.CM*/
static FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckCMRxIndicationParameter(
    PduIdType rxPduId,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr)
{
    Std_ReturnType result = E_OK;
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
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /*get control byte of TP.CM*/
        uint8 ctrlByte = pduInfoPtr->SduDataPtr[J1939TP_CM_CTRL_BYTE_OFFSET];
        switch (ctrlByte)
        {
#if (                                                                                                          \
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))
        case J1939TP_CM_CTRL_BYTE_RTS:
            result = J1939Tp_CheckTpCmRTS(rxPduId, pduInfoPtr);
            break;
        case J1939TP_CM_CTRL_BYTE_BAM:
            result = J1939Tp_CheckTpCmBAM(rxPduId, pduInfoPtr);
            break;
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0       \
        && J1939TP_RX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_RX_CONNECTION_NUMBER_MAX > 0 */
#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))
        case J1939TP_CM_CTRL_BYTE_CTS:
            result = J1939Tp_CheckTpCmCTS(rxPduId, pduInfoPtr);
            break;
        case J1939TP_CM_CTRL_BYTE_ENDACK:
            result = J1939Tp_CheckTpCmACK(rxPduId, pduInfoPtr);
            break;
#endif /*J1939TP_TX_SDU_NUMBER_MAX > 0       \
        && J1939TP_TX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_TX_CONNECTION_NUMBER_MAX > 0*/
        case J1939TP_CM_CTRL_BYTE_ABRT:
            result = J1939Tp_CheckTpCmABRT(rxPduId, pduInfoPtr);
            break;
        default:
            /*invalid Control by of TP.CM*/
            result = E_NOT_OK;
            break;
        }
    }
#else
    (void)rxPduId;
#endif /* J1939TP_DEV_ERROR_DETECT == STD_ON */
    return result;
}

#define J1939TP_STOP_SEC_CODE
#include "J1939Tp_MemMap.h"

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
