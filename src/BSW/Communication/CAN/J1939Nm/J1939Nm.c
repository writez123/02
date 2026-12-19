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
**  FILENAME    : J1939Nm.c                                                   **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : Implementation for J1939NM                                  **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/
/* <VERSION>  <DATE>    <AUTHOR>        <REVISION LOG>
 *  V2.0.0    2020-7-8     tai.zou         First version
 *  V2.0.1    2022-08-02   darren.zhang    modify memmap
 *  V2.0.2    2020-08-08   darren.zhang    delete header file used memmap
 *  V2.0.3    2023-12-07   haibin.shao     Adjust SchM related protections to the J1939 protocol stack
 *  V2.0.4    2024-03-01   haibin.shao     The J1939Nm compilation problem is solved
 *                                         when the J1939 protocol stack is not integrated with Rm
 *  V2.0.5    2024-05-06    haibin.shao    QAC Change
 *  V2.0.6    2024-05-16    haibin.shao    QAC Change and Adjust the scope of macro usage
 *  V2.0.7    2024-07-03    haibin.shao    Removes development error reports caused by uninitialization
 *                                         in the main function
 *  V2.0.8   2024-08-13    haibin.shao    Append QAC remarks and remove main function declarations from header files
 *  V2.0.9   2024-08-23    haibin.shao     Resolve compilation issues in the default configuration
 */

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Nm.h"
#include "Nm_Cbk.h"
#include "J1939Nm_Cbk.h"
#include "SchM_J1939Nm.h"
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif
#include "CanIf.h"
#include "J1939Nm_Internal.h"
#include "BswM_J1939Nm.h"
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/
/*Published information elements*/
#define J1939NM_AR_RELEASE_MAJOR_VERSION    (uint8)4
#define J1939NM_AR_RELEASE_MINOR_VERSION    (uint8)2
#define J1939NM_AR_RELEASE_REVISION_VERSION (uint8)2

#define J1939NM_SW_MAJOR_VERSION            (uint8)2
#define J1939NM_SW_MINOR_VERSION            (uint8)0
#define J1939NM_SW_PATCH_VERSION            (uint8)9

#define J1939NM_INSTANCE_ID                 (uint8)0

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/

/*******************************************************************************
**                      Private Type Definitions                              **
*******************************************************************************/
/*type definition for state of channel in NM_STATE_OFFLINE*/
typedef enum
{
    J1939NM_OFFLINE_STATE_AC_LOST,
    J1939NM_OFFLINE_STATE_CLAIMING
} J1939Nm_ChnlOfflineStateType;

/*type definition for runtime information of Node-Channel*/
typedef struct
{
    Nm_ModeType nodeChnlMode;                  /*network mode of node-channel*/
    Nm_StateType nodeChnlState;                /*network state of node-channel*/
    J1939Nm_ChnlOfflineStateType offlineState; /*sub-state in off line*/
    uint8 nodeChnlAC250Timer;                  /*timer stayed for in state Claiming*/
} J1939Nm_NodeChannelStateType;

/*type definition for runtime information of network channel*/
typedef struct
{
    Nm_ModeType chnlMode;   /*network mode of channel*/
    Nm_StateType chnlState; /*state of channel*/
    uint8 txCounter;        /*number for PG pending and sending*/
    uint8 txBufHead;        /*node transmitting something in the channel*/
    uint16 cfmTimerRemain;  /*TX timer remain of the number of main cycle*/
} J1939Nm_NetworkStatusType;

/*state of transmitting buffer*/
typedef enum
{
    J1939NM_TX_BUF_STATE_IDLE,
    J1939NM_TX_BUF_STATE_PENDING,
    J1939NM_TX_BUF_STATE_SENDING
} J1939Nm_TxBufferStateType;

/*type definition for transmitting buffer of node-channel in a specific
 * channel*/
typedef struct
{
    J1939Nm_TxBufferStateType state; /*node-channel TX state*/
    boolean acToSend;                /*TRUE: pending to send AC*/
    uint8 delayCounter;              /*main cycle remain for sending the PG*/
} J1939Nm_NodeChannelTxBufType;

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
#define J1939NM_START_SEC_CODE
#include "J1939Nm_MemMap.h"

/*Valid node configuration and initialize node NAMEs information*/
static FUNC(boolean, J1939NM_CODE) J1939Nm_InitAllNodesNAME(void);

/*Initialize the node NAME information according to PC and PB configuration*/
static FUNC(void, J1939NM_CODE) J1939Nm_InitNodeNAME(uint8 nodeIdx);

/*Clear all the transmit buffer in J1939NM module*/
static FUNC(void, J1939NM_CODE) J1939Nm_ClearAllTxBuffer(void);

/*Clear transmit buffer for a channel in J1939NM module*/
static FUNC(void, J1939NM_CODE) J1939Nm_ClearTxBufferByChannel(uint8 chnlIdx);

/*get the index of channel in J1939NM module by network handle*/
static FUNC(uint8, J1939NM_CODE) J1939Nm_GetIdxOfChannel(NetworkHandleType nmChannelHandle);

/*Set node-channel mode to a specific value for the specific node-channels of
 * a specific channel with parameter chnlIdx.*/
static FUNC(void, J1939NM_CODE) J1939Nm_SetNodeChannelModeByChannel(uint8 chnlIdx, Nm_ModeType mode);

/*Set node-channel mode to a specific value for all the used node-channel.*/
static FUNC(void, J1939NM_CODE) J1939Nm_SetAllNodeChannelMode(Nm_ModeType mode);

/*Set node-channel state to a specific value for a specific node-channel.*/
static FUNC(void, J1939NM_CODE) J1939Nm_SetSingleNodeChannelState(uint8 nodeIdx, uint8 chnlIdx, Nm_StateType state);

/*Set node-channel state to a specific value for the specific node-channels
 * of one specific channel.*/
static FUNC(void, J1939NM_CODE) J1939Nm_SetNodeChannelStateByChannel(uint8 chnlIdx, Nm_StateType state);

/*Set node-channel state to a specific value for all used node-channels.*/
static FUNC(void, J1939NM_CODE) J1939Nm_SetAllNodeChannelState(Nm_StateType state);

/*Handle startup delay for nodes of a specific channel, according to the start
 * configuration of every node*/
static FUNC(void, J1939NM_CODE) J1939Nm_HandleStartupDelay(uint8 chnlIdx);

/*Trigger Addressed Claim PG sending for all the used node-channels of one
 * channel.*/
static FUNC(void, J1939NM_CODE) J1939Nm_TriggerACPgnTxByChannel(uint8 chnlIdx);

/*Send Address Claimed PG for a specific node-channel*/
static FUNC(void, J1939NM_CODE) J1939Nm_TriggerPgByNodeChannel(J1939Nm_CommuniParas para);

/*move the channel TX head to the next node, and send the AC PG or
 * CannotClaimedAddress PG according to the TX buffer information*/
static FUNC(void, J1939NM_CODE) J1939Nm_MoveAndSend4Channel(uint8 chnlIdx);

/*Handle the received AC PG for the channel*/
static FUNC(void, J1939NM_CODE)
    J1939Nm_HandleACPgReceptionByChannel(uint8 chnlIdx, P2CONST(PduInfoType, AUTOMATIC, J1939NM_APPL_DATA) PduInfoPtr);

/*Check the off-line state of specific channel, accumulate its sate to off-line
 * if necessary*/
static FUNC(void, J1939NM_CODE) J1939Nm_OfflineChk4Channel(uint8 chnlIdx);

/*Handle the AddressClaim PG request for the specific node-channel*/
static FUNC(void, J1939NM_CODE)
    J1939Nm_HandleACRequest(uint8 node, NetworkHandleType channel, uint8 priority, uint8 destAddress);

/*Calculate the delay for bus-off recovery with all nodes NAME*/
static FUNC(uint8, J1939NM_CODE) J1939Nm_CalculateDelay4Channel(uint8 chnlIdx);

/*Handle 250ms delay for node-channel in claiming state*/
static FUNC(void, J1939NM_CODE) J1939Nm_nodeChannelClaimingTimer(void);

/*Handle transmit confirmation timer for channel*/
static FUNC(void, J1939NM_CODE) J1939Nm_txConfirmationTimer4Channel(void);

/*Handle delay counter for CannotClaimAddress node-channel*/
static FUNC(void, J1939NM_CODE) J1939Nm_nodeChannelCCADelayTimer(void);

#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
/*check if the specific network handle is valid*/
static FUNC(boolean, J1939NM_CODE) J1939Nm_CheckChannel(NetworkHandleType nmChannelHandle);

/*Check if the TxPduId from confirmation is valid*/
static FUNC(boolean, J1939NM_CODE) J1939Nm_CheckTxPduId(PduIdType TxPduId);

/*Check if the received RXPDU is valid. J1939NM receive and handle AC only.
 * only valid if RXPDUID is valid and PduInfoPtr is not NULL, and PDU data
 * length is great or equal than 9 bytes, and the meta-data length is great
 * or equal than 1*/
static FUNC(boolean, J1939NM_CODE)
    J1939Nm_CheckRxPdu(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939NM_APPL_DATA) PduInfoPtr);
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/

#define J1939NM_STOP_SEC_CODE
#include "J1939Nm_MemMap.h"
/*******************************************************************************
**                      Private Constant Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/
#define J1939NM_START_SEC_VAR_CLEARED_PTR
#include "J1939Nm_MemMap.h"
/*Module internal variable for PB configure pointer*/
static P2CONST(J1939Nm_ConfigType, J1939NM_VAR_CLEARED_32, J1939NM_APPL_DATA) J1939Nm_PBcfgPtr = NULL_PTR;
#define J1939NM_STOP_SEC_VAR_CLEARED_PTR
#include "J1939Nm_MemMap.h"

#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
#define J1939NM_START_SEC_VAR_INIT_BOOLEAN
#include "J1939Nm_MemMap.h"
/*module initialization status */
static VAR(boolean, J1939NM_VAR_INIT_BOOLEAN) J1939Nm_InitStatus = FALSE;
#define J1939NM_STOP_SEC_VAR_INIT_BOOLEAN
#include "J1939Nm_MemMap.h"
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/

#define J1939NM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "J1939Nm_MemMap.h"
/*runtime information for every node-channel path*/
static VAR(J1939Nm_NodeChannelStateType, J1939NM_VAR_CLEARED_UNSPECIFIED)
    J1939Nm_NodeChnlState[J1939NM_NODE_NUMBER_MAX][J1939NM_CHANNEL_NUMBER_MAX];
#define J1939NM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "J1939Nm_MemMap.h"

#define J1939NM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "J1939Nm_MemMap.h"
/*runtime transmit buffer for AC and CannotClaimedAddress sending*/
static VAR(J1939Nm_NodeChannelTxBufType, J1939NM_VAR_CLEARED_8)
    J1939Nm_NodeChnlTxBuf[J1939NM_NODE_NUMBER_MAX][J1939NM_CHANNEL_NUMBER_MAX];
#define J1939NM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "J1939Nm_MemMap.h"

#define J1939NM_START_SEC_VAR_CLEARED_8
#include "J1939Nm_MemMap.h"
/*NAME information for nodes in format of CAN BYTEs*/
static VAR(uint8, J1939NM_VAR_CLEARED_8) J1939Nm_NodeNAME[J1939NM_NODE_NUMBER_MAX][J1939NM_PDU_LENGTH_MAX];
#define J1939NM_STOP_SEC_VAR_CLEARED_8
#include "J1939Nm_MemMap.h"

#define J1939NM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "J1939Nm_MemMap.h"
/*record the network request status and deferred claiming status for every
 *network handle*/
static VAR(J1939Nm_NetworkStatusType, J1939NM_VAR_CLEARED_UNSPECIFIED)
    J1939Nm_NetworkStatus[J1939NM_CHANNEL_NUMBER_MAX];
#define J1939NM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "J1939Nm_MemMap.h"

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939NM_START_SEC_CODE
#include "J1939Nm_MemMap.h"
/**
 * This function initializes the J1939 Network Management module.
 * Service ID: 0x01
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): configPtr, Pointer to selected configuration structure
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939NM_CODE)
J1939Nm_Init(P2CONST(J1939Nm_ConfigType, AUTOMATIC, J1939NM_APPL_DATA) configPtr)
{
    boolean success;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == configPtr)
    {
        /*report to DET*/
        (void)Det_ReportError(J1939NM_MODULE_ID, J1939NM_INSTANCE_ID, J1939NM_SERVICE_ID_INIT, J1939NM_E_PARAM_POINTER);
    }
    else if ((boolean)TRUE == J1939Nm_InitStatus)
    {
        /* report DET error*/
        (void)Det_ReportError(J1939NM_MODULE_ID, J1939NM_INSTANCE_ID, J1939NM_SERVICE_ID_INIT, J1939NM_E_REINIT);
    }
    else
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
    {
        /*store this PB configure pointer*/
        J1939Nm_PBcfgPtr = configPtr;
        /*Valid node configuration and initialize node NAMEs information*/
        success = J1939Nm_InitAllNodesNAME();
        if ((boolean)TRUE == success)
        {
            /*initialize the mode and state for all node-channels*/
            J1939Nm_SetAllNodeChannelMode(NM_MODE_BUS_SLEEP);
            J1939Nm_SetAllNodeChannelState(NM_STATE_BUS_SLEEP);
            /*Clear all Transmit buffer*/
            J1939Nm_ClearAllTxBuffer();
        }
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
        else
        {
            /*initialize failed, report DET error*/
            (void)
                Det_ReportError(J1939NM_MODULE_ID, J1939NM_INSTANCE_ID, J1939NM_SERVICE_ID_INIT, J1939NM_E_INIT_FAILED);
        }
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
        /*Set module initialized*/
        J1939Nm_InitStatus = success;
#endif /* J1939NM_DEV_ERROR_DETECT == STD_ON */
    }
}

/**
 * This function resets the J1939 Network Management module to the uninitialized
 * state.
 * Service ID: 0x02
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939NM_CODE)
J1939Nm_DeInit(void)
{
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    if ((boolean)FALSE == J1939Nm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(J1939NM_MODULE_ID, J1939NM_INSTANCE_ID, J1939NM_SERVICE_ID_DEINIT, J1939NM_E_UNINIT);
    }
    else
    {
        /*Set module not initialized*/
        J1939Nm_InitStatus = FALSE;
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
        /*De-initialize the mode and state for all node-channels*/
        J1939Nm_SetAllNodeChannelMode(NM_MODE_BUS_SLEEP);
        J1939Nm_SetAllNodeChannelState(NM_STATE_UNINIT);
        /*Clear all Transmit buffer*/
        J1939Nm_ClearAllTxBuffer();
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    }
#endif
}

#if (J1939NM_VERSIONINFO_API == STD_ON)
/**
 * Returns the version information of this module.
 * Service ID: 0x03
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): versionInfo, Pointer to where to store the version
 *                    information of this module.
 * Return value: NA
 */
FUNC(void, J1939NM_CODE)
J1939Nm_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, J1939NM_APPL_DATA) versionInfo)
{
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == versionInfo)
    {
        /*report to DET*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_GET_VERSION_INFO,
            J1939NM_E_PARAM_POINTER);
    }
    else
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
    {
        versionInfo->moduleID = J1939NM_MODULE_ID;
        versionInfo->sw_major_version = J1939NM_SW_MAJOR_VERSION;
        versionInfo->sw_minor_version = J1939NM_SW_MINOR_VERSION;
        versionInfo->sw_patch_version = J1939NM_SW_PATCH_VERSION;
        versionInfo->vendorID = J1939NM_VENDOR_ID;
    }
}
#endif /* J1939NM_VERSIONINFO_API == STD_ON */

/**
 * Request the network, since ECU needs to communicate on the bus.
 * Service ID: 0x05
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant (but not for the same NM-Channel)
 * Parameters(IN): nmChannelHandle, Identification of the NM-channel
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: No error
 *               E_NOT_OK: Requesting of network has failed
 */
FUNC(Std_ReturnType, J1939NM_CODE)
J1939Nm_NetworkRequest(NetworkHandleType nmChannelHandle)
{
    Std_ReturnType result = E_NOT_OK;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    boolean isChnlValid;
#endif
    uint8 chnlIdx;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    /*check if module is initialized first*/
    if ((boolean)FALSE == J1939Nm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_NETWORK_REQUEST,
            J1939NM_E_UNINIT);
    }
    else
    {
        /*check if channel is valid*/
        isChnlValid = J1939Nm_CheckChannel(nmChannelHandle);
        if ((boolean)FALSE == isChnlValid)
        {
            /*report DET error*/
            (void)Det_ReportError(
                J1939NM_MODULE_ID,
                J1939NM_INSTANCE_ID,
                J1939NM_SERVICE_ID_NETWORK_REQUEST,
                J1939NM_E_INVALID_NETWORK_ID);
        }
        else
        {
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
            /*get index of channel in module*/
            chnlIdx = J1939Nm_GetIdxOfChannel(nmChannelHandle);
            /*check network request status*/
            if (NM_MODE_NETWORK != J1939Nm_NetworkStatus[chnlIdx].chnlMode)
            {
                SchM_Enter_J1939Nm_NetworkStatus();
                /*update network request status*/
                J1939Nm_NetworkStatus[chnlIdx].chnlMode = NM_MODE_NETWORK;
                SchM_Exit_J1939Nm_NetworkStatus();
                /*set all NodeChannels of the reported channel to NetworkMode.*/
                J1939Nm_SetNodeChannelModeByChannel(chnlIdx, NM_MODE_NETWORK);
                /*notify this mode change to the NM Interface via Nm_NetworkMode*/
                Nm_NetworkMode(nmChannelHandle);
                /*Trigger transmission of an AddressClaimed PG for each NodeChannel where
                 * J1939NmChannelUsesAddressArbitration*/
                if ((boolean)TRUE == J1939Nm_PBcfgPtr->chnUseAddrArbitration[chnlIdx])
                {
                    J1939Nm_TriggerACPgnTxByChannel(chnlIdx);
                }
                /*Handle startup delay process for nodes of this channel*/
                J1939Nm_HandleStartupDelay(chnlIdx);
            } /*NM_MODE_NETWORK != J1939Nm_NetworkStatus[chnlIdx].chnlMode*/
            else
            {
                /*network request already*/
            }
            result = E_OK;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
    return result;
}

/**
 * Release the network, since ECU doesn't have to communicate on the bus.
 * Service ID: 0x06
 * Sync/Async: Asynchronous
 * Reentrancy: Reentrant (but not for the same NM-Channel)
 * Parameters(IN): nmChannelHandle, Identification of the NM-channel
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: No error
 *               E_NOT_OK: Releasing of network has failed
 */
FUNC(Std_ReturnType, J1939NM_CODE)
J1939Nm_NetworkRelease(NetworkHandleType nmChannelHandle)
{
    Std_ReturnType result = E_NOT_OK;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    boolean isChnlValid;
#endif
    uint8 chnlIdx;
    uint8 nodeIdx;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    /*check if module is initialized first*/
    if ((boolean)FALSE == J1939Nm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_NETWORK_RELEASE,
            J1939NM_E_UNINIT);
    }
    else
    {
        /*check if channel is valid*/
        isChnlValid = J1939Nm_CheckChannel(nmChannelHandle);
        if ((boolean)FALSE == isChnlValid)
        {
            /*report DET error*/
            (void)Det_ReportError(
                J1939NM_MODULE_ID,
                J1939NM_INSTANCE_ID,
                J1939NM_SERVICE_ID_NETWORK_RELEASE,
                J1939NM_E_INVALID_NETWORK_ID);
        }
        else
        {
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
            /*get index of channel in module*/
            chnlIdx = J1939Nm_GetIdxOfChannel(nmChannelHandle);
            /*check network request status*/
            if (NM_MODE_NETWORK == J1939Nm_NetworkStatus[chnlIdx].chnlMode)
            {
                SchM_Enter_J1939Nm_NetworkStatus();
                /*update network request status*/
                J1939Nm_NetworkStatus[chnlIdx].chnlMode = NM_MODE_BUS_SLEEP;
                SchM_Exit_J1939Nm_NetworkStatus();
                /*set all NodeChannels of the reported channel to SleepMode.*/
                J1939Nm_SetNodeChannelModeByChannel(chnlIdx, NM_MODE_BUS_SLEEP);
                /*notify this mode change to the NM Interface via Nm_BusSleepMode*/
                Nm_BusSleepMode(nmChannelHandle);
                /*report a state change to SleepMode to the NM Interface via
                 * Nm_StateChangeNotification(NM_STATE_BUS_SLEEP)*/
                Nm_StateChangeNotification(
                    nmChannelHandle,
                    J1939Nm_NetworkStatus[chnlIdx].chnlState,
                    NM_STATE_BUS_SLEEP);
                /*set all node-channels of the reported channel to sleep state*/
                J1939Nm_SetNodeChannelStateByChannel(chnlIdx, NM_STATE_BUS_SLEEP);
                /*report a state change to BswM via BswM_J1939Nm_StateChangeNotification
                 *(NM_STATE_BUS_SLEEP)*/
                for (nodeIdx = 0; nodeIdx < J1939NM_NODE_NUMBER_MAX; nodeIdx++)
                {
                    if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
                        && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx]))
                    {
                        BswM_J1939Nm_StateChangeNotification(nmChannelHandle, nodeIdx, NM_STATE_BUS_SLEEP);
                    }
                }
                /*Clear TX buffer of this channel*/
                J1939Nm_ClearTxBufferByChannel(chnlIdx);
            } /*NM_MODE_NETWORK == J1939Nm_NetworkStatus[chnlIdx].chnlMode*/
            else
            {
                /*network not request yet*/
            }
            result = E_OK;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
    return result;
}

/**
 * Returns the state and the mode of the network management.
 * Service ID: 0x0d
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): NetworkHandle, Identification of the NM-channel
 * Parameters(INOUT): NA
 * Parameters(OUT): nmStatePtr,Pointer where state of the network management
 *                      shall be copied to.
 *                  nmModePtr, Pointer where the mode of the network management
 *                      shall be copied to.
 * Return value: E_OK: No error
 *               E_NOT_OK: Getting of NM state has failed
 */
FUNC(Std_ReturnType, J1939NM_CODE)
J1939Nm_GetState(
    NetworkHandleType NetworkHandle,
    P2VAR(Nm_StateType, AUTOMATIC, J1939NM_APPL_DATA) nmStatePtr,
    P2VAR(Nm_ModeType, AUTOMATIC, J1939NM_APPL_DATA) nmModePtr)
{
    Std_ReturnType result = E_NOT_OK;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    boolean isChnlValid;
#endif
    uint8 chnlIdx;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    /*check if module is initialized first*/
    if ((boolean)FALSE == J1939Nm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(J1939NM_MODULE_ID, J1939NM_INSTANCE_ID, J1939NM_SERVICE_ID_GET_STATE, J1939NM_E_UNINIT);
    }
    else
    {
        /*check if channel is valid*/
        isChnlValid = J1939Nm_CheckChannel(NetworkHandle);
        if ((boolean)FALSE == isChnlValid)
        {
            /*report DET error*/
            (void)Det_ReportError(
                J1939NM_MODULE_ID,
                J1939NM_INSTANCE_ID,
                J1939NM_SERVICE_ID_GET_STATE,
                J1939NM_E_INVALID_NETWORK_ID);
        }
        else if ((NULL_PTR == nmStatePtr) || (NULL_PTR == nmModePtr))
        {
            /*report DET error*/
            (void)Det_ReportError(
                J1939NM_MODULE_ID,
                J1939NM_INSTANCE_ID,
                J1939NM_SERVICE_ID_GET_STATE,
                J1939NM_E_PARAM_POINTER);
        }
        else
        {
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
            SchM_Enter_J1939Nm_NetworkStatus();
            /*get index of channel in module*/
            chnlIdx = J1939Nm_GetIdxOfChannel(NetworkHandle);
            *nmModePtr = J1939Nm_NetworkStatus[chnlIdx].chnlMode;
            *nmStatePtr = J1939Nm_NetworkStatus[chnlIdx].chnlState;
            SchM_Exit_J1939Nm_NetworkStatus();
            result = E_OK;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
    return result;
}

/**
 * This callout function returns the number of CanSM base cycles to wait
 * additionally to L1/L2 after a BusOff occurred.
 * Service ID: 0x10
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant for different networks
 * Parameters(IN): network, CAN network where a BusOff occurred
 * Parameters(INOUT): NA
 * Parameters(OUT): delayCyclesPtr,Number of CanSM base cycles to wait
 *                  additionally to L1/L2 after a BusOff occurred
 * Return value: NA
 */
FUNC(void, J1939NM_CODE)
J1939Nm_GetBusOffDelay(NetworkHandleType network, P2VAR(uint8, AUTOMATIC, J1939NM_APPL_DATA) delayCyclesPtr)
{
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    boolean isChnlValid;
#endif
    uint8 chnlIdx;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    /*check if module is initialized first*/
    if ((boolean)FALSE == J1939Nm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_GET_BUSOFF_DELAY,
            J1939NM_E_UNINIT);
    }
    else
    {
        /*check if channel is valid*/
        isChnlValid = J1939Nm_CheckChannel(network);
        if ((boolean)FALSE == isChnlValid)
        {
            /*report DET error*/
            (void)Det_ReportError(
                J1939NM_MODULE_ID,
                J1939NM_INSTANCE_ID,
                J1939NM_SERVICE_ID_GET_BUSOFF_DELAY,
                J1939NM_E_INVALID_NETWORK_ID);
        }
        else if (NULL_PTR == delayCyclesPtr)
        {
            /*report DET error*/
            (void)Det_ReportError(
                J1939NM_MODULE_ID,
                J1939NM_INSTANCE_ID,
                J1939NM_SERVICE_ID_GET_BUSOFF_DELAY,
                J1939NM_E_PARAM_POINTER);
        }
        else
        {
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
            /*get index of channel in module*/
            chnlIdx = J1939Nm_GetIdxOfChannel(network);
            *delayCyclesPtr = J1939Nm_CalculateDelay4Channel(chnlIdx);
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
}

/**
 * Passive startup of the NM. It triggers the transition from Bus-Sleep Mode to
 * the Network Mode without requesting the network.
 * Service ID: 0x0f
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant (but not for the same NM-Channel)
 * Parameters(IN): nmChannelHandle, Identification of the NM-channel
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: No error
 *               E_NOT_OK: Passive startup of network management has failed
 */
FUNC(Std_ReturnType, J1939NM_CODE)
J1939Nm_PassiveStartUp(NetworkHandleType nmChannelHandle)
{
    (void)nmChannelHandle;
    /*This API is just a dummy to satisfy NM interface linkage. It shall always
     * return E_NOT_OK*/
    return E_NOT_OK;
}

/**
 * Main function of the J1939 Network Management module. Used for scheduling
 * purposes and timeout supervision.
 * Service ID: 0x04
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939NM_CODE)
J1939Nm_MainFunction(void)
{
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    /*check if module is initialized first*/
    if ((boolean)TRUE == J1939Nm_InitStatus)
#endif
    {
        /*Handle 250ms delay for node-channel in claiming state*/
        J1939Nm_nodeChannelClaimingTimer();
        /*Handle transmit confirmation timer for channel*/
        J1939Nm_txConfirmationTimer4Channel();
        /*Handle delay counter for CannotClaimAddress node-channel*/
        J1939Nm_nodeChannelCCADelayTimer();
    }
}
#define J1939NM_STOP_SEC_CODE
#include "J1939Nm_MemMap.h"

#define J1939NM_START_SEC_RXINDICATION_CALLBACK_CODE
#include "J1939Nm_MemMap.h"
/**
 * Indication of a received I-PDU from a lower layer communication interface
 * module.
 * Service ID: 0x42
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant for different PduIds. Non reentrant for the same PduId
 * Parameters(IN): RxPduId, ID of the received I-PDU
 *                 PduInfoPtr, Contains the length (SduLength) of the received
 *                   I-PDU and a pointer to a buffer (SduDataPtr) containing
 *                   the I-PDU
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939NM_RXINDICATION_CODE)
J1939Nm_RxIndication(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939NM_APPL_DATA) PduInfoPtr)
{
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    boolean isRxPduValid;
#endif
#if defined(J1939NM_USER_CALLOUT)
    uint8 index;
    NetworkHandleType channel;
    uint8 sourceAddress;
    uint8 name[J1939NM_PDU_LENGTH_MAX];
#endif

#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    /*check if module is initialized first*/
    if ((boolean)FALSE == J1939Nm_InitStatus)
    {
        /*report DET error*/
        (void)
            Det_ReportError(J1939NM_MODULE_ID, J1939NM_INSTANCE_ID, J1939NM_SERVICE_ID_RXINDICATION, J1939NM_E_UNINIT);
    }
    else
    {
        /*check the RxPdu validation*/
        isRxPduValid = J1939Nm_CheckRxPdu(RxPduId, PduInfoPtr);
        if ((boolean)FALSE == isRxPduValid)
        {
            /*report DET error*/
            (void)Det_ReportError(
                J1939NM_MODULE_ID,
                J1939NM_INSTANCE_ID,
                J1939NM_SERVICE_ID_RXINDICATION,
                J1939NM_E_INVALID_PDU_SDU_ID);
        }
        else
        {
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
            /*check if J1939NmChannelUsesAddressArbitration is enabled for this channel.
             * Only channel with J1939NmChannelUsesAddressArbitration enabled can receive
             * and handle AC PG*/
            if ((NM_MODE_NETWORK == J1939Nm_NetworkStatus[RxPduId].chnlMode)
                && ((boolean)TRUE == J1939Nm_PBcfgPtr->chnUseAddrArbitration[RxPduId]))
            {
                J1939Nm_HandleACPgReceptionByChannel((uint8)RxPduId, PduInfoPtr);
            }
#if defined(J1939NM_USER_CALLOUT)
            /*If enabled via J1939NmUserCallout, the J1939Nm shall forward the source
             * address and the content of each AddressClaimed PG to the call-out
             * function <User_AddressClaimedIndication>*/
            channel = RxPduId;
            sourceAddress = PduInfoPtr->MetaDataPtr[J1939NM_PDU_META_SA_OFFSET];
            for (index = 0; index < J1939NM_PDU_LENGTH_MAX; index++)
            {
                name[index] = PduInfoPtr->SduDataPtr[index];
            }
            J1939NM_USER_CALLOUT(channel, sourceAddress, name);
#endif
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif
}
#define J1939NM_STOP_SEC_RXINDICATION_CALLBACK_CODE
#include "J1939Nm_MemMap.h"

#define J1939NM_START_SEC_TXCONFIRMATION_CALLBACK_CODE
#include "J1939Nm_MemMap.h"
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
FUNC(void, J1939NM_TXCONFIRMATION_CODE)
J1939Nm_TxConfirmation(PduIdType TxPduId)
{
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    boolean isTxPduIdValid;
#endif
    uint8 nodeIdx;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    /*check if module is initialized first*/
    if ((boolean)FALSE == J1939Nm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_TXCONFIRMATION,
            J1939NM_E_UNINIT);
    }
    else
    {
        /*check if TxPduId is valid*/
        isTxPduIdValid = J1939Nm_CheckTxPduId(TxPduId);
        if ((boolean)FALSE == isTxPduIdValid)
        {
            /*report DET error*/
            (void)Det_ReportError(
                J1939NM_MODULE_ID,
                J1939NM_INSTANCE_ID,
                J1939NM_SERVICE_ID_TXCONFIRMATION,
                J1939NM_E_INVALID_PDU_SDU_ID);
        }
        else
        {
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
            /*check the whether the channel is waiting a confirmation*/
            if (0u != J1939Nm_NetworkStatus[TxPduId].txCounter)
            {
                SchM_Enter_J1939Nm_NetworkStatus();
                /*Get the node-channel TX buffer and update state*/
                J1939Nm_NetworkStatus[TxPduId].txCounter--;
                J1939Nm_NetworkStatus[TxPduId].cfmTimerRemain = 0;
                nodeIdx = J1939Nm_NetworkStatus[TxPduId].txBufHead;
                SchM_Exit_J1939Nm_NetworkStatus();
                /*If node-channel TX buffer is pending for a new PG sending, just
                 * update the channel TX head to the next node, leave node-channel
                 * status not changed. If the PG sending node-channel TX buffer is
                 * the one the confirm belongs to , release the TX buffer and start
                 * 250ms timer if the PG is AC and node-channel is in state claiming*/
                if (J1939NM_TX_BUF_STATE_SENDING == J1939Nm_NodeChnlTxBuf[nodeIdx][TxPduId].state)
                {
                    SchM_Enter_J1939Nm_NodeChannelState();
                    if (((boolean)TRUE == J1939Nm_NodeChnlTxBuf[nodeIdx][TxPduId].acToSend)
                        && (J1939NM_OFFLINE_STATE_CLAIMING == J1939Nm_NodeChnlState[nodeIdx][TxPduId].offlineState))
                    {
                        /*start 250ms delay timer*/
                        J1939Nm_NodeChnlState[nodeIdx][TxPduId].nodeChnlAC250Timer =
                            J1939NM_CONST_NUMBER_250 / J1939Nm_MainFunctionPeriod;
                    }
                    /*release TX buffer*/
                    J1939Nm_NodeChnlTxBuf[nodeIdx][TxPduId].acToSend = FALSE;
                    J1939Nm_NodeChnlTxBuf[nodeIdx][TxPduId].delayCounter = 0;
                    J1939Nm_NodeChnlTxBuf[nodeIdx][TxPduId].state = J1939NM_TX_BUF_STATE_IDLE;
                    SchM_Exit_J1939Nm_NodeChannelState();
                }
                /*check if there is more PG to send for this channel*/
                if (0u == J1939Nm_NetworkStatus[TxPduId].txCounter)
                {
                    SchM_Enter_J1939Nm_NetworkStatus();
                    /*no more PG to send*/
                    J1939Nm_NetworkStatus[TxPduId].txBufHead = J1939NM_TX_BUFFER_END;
                    SchM_Exit_J1939Nm_NetworkStatus();
                }
                else
                {
                    /*move to the next node and send the PG*/
                    J1939Nm_MoveAndSend4Channel((uint8)TxPduId);
                }
            } /*0 != J1939Nm_NetworkStatus[TxPduId].txCounter*/
            else
            {
                /*unexpected confirmation*/
            }
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
}
#define J1939NM_STOP_SEC_TXCONFIRMATION_CALLBACK_CODE
#include "J1939Nm_MemMap.h"

#if (J1939NM_ASSOCIATED_WITH_J1939RM == STD_ON)
#define J1939NM_START_SEC_REQUESTINDICATION_CALLBACK_CODE
#include "J1939Nm_MemMap.h"
/**
 * Indicates reception of a Request PG.
 * Service ID: 0x43
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): node, Node by which the request was received
 *        channel, Channel on which the request was received
 *        requestedPgn, PGN of the requested PG
 *        sourceAddress, Address of the node that sent the Request PG
 *        destAddress, Address of this node or 0xFF for broadcast
 *        priority, Priority of the Request PG
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
/* PRQA S 6040 ++ */ /* VL_MTR_J1939Nm_STPAR */
FUNC(void, J1939NM_REQUESTINDICATION_CODE)
J1939Nm_RequestIndication(
    uint8 node,
    NetworkHandleType channel,
    uint32 requestedPgn,
    P2CONST(J1939Rm_ExtIdInfoType, AUTOMATIC, J1939RM_APPL_DATA) extIdInfo,
    uint8 sourceAddress,
    uint8 destAddress,
    uint8 priority)
/* PRQA S 6040 -- */
{
    (void)requestedPgn;
    (void)sourceAddress;
    (void)destAddress;
    (void)extIdInfo;
#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
    /*check if module is initialized first*/
    if ((boolean)FALSE == J1939Nm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_REQUESTINDICATION,
            J1939NM_E_UNINIT);
    } /*FALSE == J1939Nm_InitStatus*/
    /*check if node is valid*/
    else if (node >= J1939NM_NODE_NUMBER_MAX)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_REQUESTINDICATION,
            J1939NM_E_INVALID_NODE);
    }
    /*Check validation of target channel*/
    else if ((boolean)FALSE == J1939Nm_CheckChannel(channel))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_REQUESTINDICATION,
            J1939NM_E_INVALID_NETWORK_ID);
    }
    /*check the requested PGN, only AddressClaim PGN valid*/
    else if (J1939NM_ADDRESS_CLAIMED_PGN != requestedPgn)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_REQUESTINDICATION,
            J1939NM_E_INVALID_PGN);
    }
    /*Check source address*/
    else if (J1939NM_NETWORK_ADDRESS_GLOBAL == sourceAddress)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_REQUESTINDICATION,
            J1939NM_E_INVALID_ADDRESS);
    }
    /*Check destination address*/
    else if (
        (J1939NM_NETWORK_ADDRESS_GLOBAL != destAddress)
        && (J1939Nm_PBcfgPtr->pNodesNAMEAdress[node]->preferredAddress != destAddress))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_REQUESTINDICATION,
            J1939NM_E_INVALID_ADDRESS);
    }
    /*Check the priority*/
    else if (J1939NM_PDU_PRI_LOWEST < priority)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939NM_MODULE_ID,
            J1939NM_INSTANCE_ID,
            J1939NM_SERVICE_ID_REQUESTINDICATION,
            J1939NM_E_INVALID_PRIO);
    }
    else
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/
    {
        /*When the J1939 Network Management module receives a request for the
         * AddressClaimed PGN from the J1939 Request Manager, it will answer either
         * with an AddressClaimed or with a CannotClaimAddress PG, depending on the
         * current state*/
        J1939Nm_HandleACRequest(node, channel, priority, destAddress);
    } /* TRUE == J1939Nm_InitStatus*/
}
#define J1939NM_STOP_SEC_REQUESTINDICATION_CALLBACK_CODE
#include "J1939Nm_MemMap.h"
#endif /* STD_ON == J1939NM_ASSOCIATED_WITH_J1939RM */

#define J1939NM_START_SEC_APPL_CODE
#include "J1939Nm_MemMap.h"
/*Call-out function type definition for random number for delaying for bus off
 * recovery and transmission of a CannotClaimAddress PG. The calculation shall
 * use the NAME of a node as seed, the result should be 1..153*/
/* PRQA S 1505 ++ */ /* VL_J1939Nm_1505 */
FUNC(uint8, J1939NM_APPL_CODE) J1939Nm_CalloutRandomDelay(uint64 nodeNAME)
/* PRQA S 1505 -- */
{
    uint8 delay = 90;
    /*project specific implementation code here.*/
    (void)nodeNAME;
    return delay;
}
#define J1939NM_STOP_SEC_APPL_CODE
#include "J1939Nm_MemMap.h"

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
#define J1939NM_START_SEC_CODE
#include "J1939Nm_MemMap.h"
/*Valid node configuration and initialize node NAMEs information*/
static FUNC(boolean, J1939NM_CODE) J1939Nm_InitAllNodesNAME(void)
{
    boolean result = TRUE;
    boolean found;
    uint8 nodeIdx;
    uint8 chnlIdx;
    for (nodeIdx = 0; ((boolean)TRUE == result) && (nodeIdx < J1939NM_NODE_NUMBER_MAX); nodeIdx++)
    {
        /*configure is valid only if the node is used and the PB configure for
         * NAME is not NULL pointer*/
        found = FALSE;
        for (chnlIdx = 0; ((boolean)FALSE == found) && (chnlIdx < J1939NM_CHANNEL_NUMBER_MAX); chnlIdx++)
        {
            if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
                && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx]))
            {
                found = TRUE;
                if (NULL_PTR != J1939Nm_PBcfgPtr->pNodesNAMEAdress[nodeIdx])
                {
                    /*configure valid, initialize the node NAME information*/
                    J1939Nm_InitNodeNAME(nodeIdx);
                }
                else
                {
                    /*configure is invalid, stop further action for J1939NM
                     * module initialization*/
                    result = FALSE;
                }
            }
        }
    }
    return result;
}

/*Initialize the node NAME information according to PC and PB configuration*/
static FUNC(void, J1939NM_CODE) J1939Nm_InitNodeNAME(uint8 nodeIdx)
{
    uint64 finalNAME;
    uint8 byteIndex;
    finalNAME = J1939Nm_PBcfgPtr->pNodesNAMEAdress[nodeIdx]->nodeNAME;
    if ((boolean)TRUE == J1939Nm_NodeArbAddrCapableField[nodeIdx])
    {
        /*Set the Arbitration Address Capable bit of NAME*/
        finalNAME = finalNAME | J1939NM_NODENAME_AAC_BIT_MASK;
    }
    else
    {
        /*Clear the Arbitration Address Capable bit of NAME*/
        finalNAME = finalNAME & (~J1939NM_NODENAME_AAC_BIT_MASK);
    }
    /*convert 64 bit format to CAN BYTEs format*/
    for (byteIndex = 0; byteIndex < J1939NM_CONST_NUMBER_8; byteIndex++)
    {
        J1939Nm_NodeNAME[nodeIdx][byteIndex] = (uint8)finalNAME;
        finalNAME = finalNAME >> J1939NM_CONST_NUMBER_8;
    }
}

/*Clear all the transmit buffer in J1939NM module*/
static FUNC(void, J1939NM_CODE) J1939Nm_ClearAllTxBuffer(void)
{
    uint8 chnlIdx;
    for (chnlIdx = 0; chnlIdx < J1939NM_CHANNEL_NUMBER_MAX; chnlIdx++)
    {
        J1939Nm_ClearTxBufferByChannel(chnlIdx);
    }
}

/*Clear transmit buffer for a channel in J1939NM module*/
static FUNC(void, J1939NM_CODE) J1939Nm_ClearTxBufferByChannel(uint8 chnlIdx)
{
    uint8 nodeIdx;
    SchM_Enter_J1939Nm_NetworkStatus();
    for (nodeIdx = 0; nodeIdx < J1939NM_NODE_NUMBER_MAX; nodeIdx++)
    {
        J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].state = J1939NM_TX_BUF_STATE_IDLE;
        J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].delayCounter = 0;
    }
    J1939Nm_NetworkStatus[chnlIdx].txBufHead = J1939NM_TX_BUFFER_END;
    J1939Nm_NetworkStatus[chnlIdx].cfmTimerRemain = 0;
    J1939Nm_NetworkStatus[chnlIdx].txCounter = J1939NM_CHANNEL_TX_BUFFER_EMPTY;
    SchM_Exit_J1939Nm_NetworkStatus();
}

/*get the index of channel in J1939NM module by network handle*/
static FUNC(uint8, J1939NM_CODE) J1939Nm_GetIdxOfChannel(NetworkHandleType nmChannelHandle)
{
    uint8 result = J1939NM_CONST_NUMBER_255;
    uint8 chnlIdx;
    for (chnlIdx = 0; (J1939NM_CONST_NUMBER_255 == result) && (chnlIdx < J1939NM_CHANNEL_NUMBER_MAX); chnlIdx++)
    {
        /*check if a COMM channel is configured equal to the parameter*/
        if (J1939Nm_ChnlLcfg[chnlIdx].networkHandle == nmChannelHandle)
        {
            result = chnlIdx;
        }
    }
    return result;
}

/*Set node-channel mode to a specific value for the specific node-channels of
 * a specific channel with parameter chnlIdx.*/
static FUNC(void, J1939NM_CODE) J1939Nm_SetNodeChannelModeByChannel(uint8 chnlIdx, Nm_ModeType mode)
{
    uint8 nodeIdx;
    boolean found = FALSE;
    /*set mode for all the node of the specific channel*/
    for (nodeIdx = 0; nodeIdx < J1939NM_NODE_NUMBER_MAX; nodeIdx++)
    {
        /*only if the node-channel really used*/
        if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
            && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx]))
        {
            found = TRUE;
            SchM_Enter_J1939Nm_NodeChannelState();
            J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlMode = mode;
            SchM_Exit_J1939Nm_NodeChannelState();
        }
    }
    if ((boolean)TRUE == found)
    {
        /*update channel mode*/
        SchM_Enter_J1939Nm_NetworkStatus();
        J1939Nm_NetworkStatus[chnlIdx].chnlMode = mode;
        SchM_Exit_J1939Nm_NetworkStatus();
    }
}

/*Set node-channel mode to a specific value for all the used node-channel.*/
static FUNC(void, J1939NM_CODE) J1939Nm_SetAllNodeChannelMode(Nm_ModeType mode)
{
    uint8 nodeIdx;
    uint8 chnlIdx;
    boolean found;
    /*set mode for all the node-channel which is really used*/
    for (chnlIdx = 0; chnlIdx < J1939NM_CHANNEL_NUMBER_MAX; chnlIdx++)
    {
        found = FALSE;
        for (nodeIdx = 0; nodeIdx < J1939NM_NODE_NUMBER_MAX; nodeIdx++)
        {
            if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
                && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx]))
            {
                found = TRUE;
                SchM_Enter_J1939Nm_NodeChannelState();
                J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlMode = mode;
                SchM_Exit_J1939Nm_NodeChannelState();
            }
        }
        if ((boolean)TRUE == found)
        {
            /*update channel mode*/
            SchM_Enter_J1939Nm_NetworkStatus();
            J1939Nm_NetworkStatus[chnlIdx].chnlMode = mode;
            SchM_Exit_J1939Nm_NetworkStatus();
        }
    }
}

/*Set node-channel state to a specific value for a specific node-channel.*/
static FUNC(void, J1939NM_CODE) J1939Nm_SetSingleNodeChannelState(uint8 nodeIdx, uint8 chnlIdx, Nm_StateType state)
{
    /*set state for the specific one node-channel*/
    J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlState = state;
}

/*Set node-channel state to a specific value for the specific node-channels
 * of one specific channel.*/
static FUNC(void, J1939NM_CODE) J1939Nm_SetNodeChannelStateByChannel(uint8 chnlIdx, Nm_StateType state)
{
    uint8 nodeIdx;
    boolean found = FALSE;
    /*set state for all the node of the specific channel*/
    for (nodeIdx = 0; nodeIdx < J1939NM_NODE_NUMBER_MAX; nodeIdx++)
    {
        /*only if the node-channel really used*/
        if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
            && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx]))
        {
            found = TRUE;
            SchM_Enter_J1939Nm_NodeChannelState();
            J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlState = state;
            SchM_Exit_J1939Nm_NodeChannelState();
        }
    }
    if ((boolean)TRUE == found)
    {
        /*set the channel state*/
        SchM_Enter_J1939Nm_NetworkStatus();
        J1939Nm_NetworkStatus[chnlIdx].chnlState = state;
        SchM_Exit_J1939Nm_NetworkStatus();
    }
}

/*Set node-channel state to a specific value for all used node-channels.*/
static FUNC(void, J1939NM_CODE) J1939Nm_SetAllNodeChannelState(Nm_StateType state)
{
    uint8 nodeIdx;
    uint8 chnlIdx;
    boolean found;
    /*set mode for all the node-channel which is really used*/
    for (chnlIdx = 0; chnlIdx < J1939NM_CHANNEL_NUMBER_MAX; chnlIdx++)
    {
        found = FALSE;
        for (nodeIdx = 0; nodeIdx < J1939NM_NODE_NUMBER_MAX; nodeIdx++)
        {
            if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
                && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx]))
            {
                found = TRUE;
                SchM_Enter_J1939Nm_NodeChannelState();
                J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlState = state;
                SchM_Exit_J1939Nm_NodeChannelState();
            }
        }
        if ((boolean)TRUE == found)
        {
            /*set the channel state*/
            SchM_Enter_J1939Nm_NetworkStatus();
            J1939Nm_NetworkStatus[chnlIdx].chnlState = state;
            SchM_Exit_J1939Nm_NetworkStatus();
        }
    }
}

/*Handle startup delay for nodes of a specific channel, according to the start
 * configuration of every node.*/
static FUNC(void, J1939NM_CODE) J1939Nm_HandleStartupDelay(uint8 chnlIdx)
{
    boolean allDeferred = TRUE;
    uint8 nodeIdx;
    for (nodeIdx = 0; nodeIdx < J1939NM_NODE_NUMBER_MAX; nodeIdx++)
    {
        /*check startup delay configuration for really used node*/
        if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
            && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx]))
        {
            if ((boolean)TRUE == J1939Nm_NodeStartUpDelay[nodeIdx])
            {
                SchM_Enter_J1939Nm_NodeChannelState();
                /*node-channel enter sub-state 'Claiming' of the 'off-line'*/
                J1939Nm_SetSingleNodeChannelState(nodeIdx, chnlIdx, NM_STATE_OFFLINE);
                J1939Nm_NodeChnlState[nodeIdx][chnlIdx].offlineState = J1939NM_OFFLINE_STATE_CLAIMING;
                SchM_Exit_J1939Nm_NodeChannelState();
                /*report state change to BSWM module*/
                BswM_J1939Nm_StateChangeNotification(
                    J1939Nm_ChnlLcfg[chnlIdx].networkHandle,
                    nodeIdx,
                    NM_STATE_OFFLINE);
                /*Initialize silent channel's delay timer immediately because it will not be initialized by
                 * TxConfirmation*/
                if ((boolean)FALSE == J1939Nm_PBcfgPtr->chnUseAddrArbitration[chnlIdx])
                {
                    SchM_Enter_J1939Nm_NodeChannelState();
                    J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlAC250Timer =
                        J1939NM_CONST_NUMBER_250 / J1939Nm_MainFunctionPeriod;
                    SchM_Exit_J1939Nm_NodeChannelState();
                }
            } /*deferred node*/
            else
            {
                SchM_Enter_J1939Nm_NodeChannelState();
                /*node-channel enter state 'NormalOperation'*/
                J1939Nm_SetSingleNodeChannelState(nodeIdx, chnlIdx, NM_STATE_NORMAL_OPERATION);
                SchM_Exit_J1939Nm_NodeChannelState();
                /*report state change to BSWM module*/
                BswM_J1939Nm_StateChangeNotification(
                    J1939Nm_ChnlLcfg[chnlIdx].networkHandle,
                    nodeIdx,
                    NM_STATE_NORMAL_OPERATION);
                /*then not all the nodes of the channel is deferred*/
                if ((boolean)TRUE == allDeferred)
                {
                    /*the first node-channel to 'NormalOperation' */
                    allDeferred = FALSE;
                    SchM_Enter_J1939Nm_NetworkStatus();
                    J1939Nm_NetworkStatus[chnlIdx].chnlState = NM_STATE_NORMAL_OPERATION;
                    SchM_Exit_J1939Nm_NetworkStatus();
                    /*report state change to NM interface module*/
                    Nm_StateChangeNotification(
                        J1939Nm_ChnlLcfg[chnlIdx].networkHandle,
                        NM_STATE_BUS_SLEEP,
                        NM_STATE_NORMAL_OPERATION);
                }
#if defined(J1939NM_E_ADDRESS_LOST)
                Dem_ReportErrorStatus(J1939NM_E_ADDRESS_LOST, DEM_EVENT_STATUS_PREPASSED);
#endif
            }
        }
    }
    if ((boolean)TRUE == allDeferred)
    {
        /*all nodes of this channel is configured as deferred node-channel*/
        /*report state change to NM interface with NM_STATE_OFFLINE*/
        SchM_Enter_J1939Nm_NetworkStatus();
        J1939Nm_NetworkStatus[chnlIdx].chnlState = NM_STATE_OFFLINE;
        SchM_Exit_J1939Nm_NetworkStatus();
        Nm_StateChangeNotification(J1939Nm_ChnlLcfg[chnlIdx].networkHandle, NM_STATE_BUS_SLEEP, NM_STATE_OFFLINE);
    }
}

/*Trigger Address Claim PG sending for all the used node-channels of one channel.*/
static FUNC(void, J1939NM_CODE) J1939Nm_TriggerACPgnTxByChannel(uint8 chnlIdx)
{
    J1939Nm_CommuniParas para;

    para.chnlIdx = chnlIdx;
    para.acToSend = TRUE;
    para.delayCounter = 0;
    para.priority = J1939NM_PDU_PRI_DEFUALT;
    for (para.nodeIdx = 0; para.nodeIdx < J1939NM_NODE_NUMBER_MAX; para.nodeIdx++)
    {
        /*Send AC PG only for really used node-channel*/
        if (((boolean)TRUE == J1939Nm_NodeChannelRef[para.nodeIdx][para.chnlIdx])
            && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[para.nodeIdx][para.chnlIdx]))
        {
            J1939Nm_TriggerPgByNodeChannel(para);
        }
    }
}

/*Send Address Claimed PG for a specific node-channel.
 * when 'acToSend' is TRUE, 'delayCounter' must be zero, that is 'delayCounter'
 * needed for CannotClaimedAddress PG only*/
static FUNC(void, J1939NM_CODE) J1939Nm_TriggerPgByNodeChannel(J1939Nm_CommuniParas para)
{
    PduInfoType acPduInfo;
    uint8 metaData[J1939NM_META_DATA_LEN];

    SchM_Enter_J1939Nm_NodeChannelState();
    J1939Nm_NodeChnlTxBuf[para.nodeIdx][para.chnlIdx].acToSend = para.acToSend;
    J1939Nm_NodeChnlTxBuf[para.nodeIdx][para.chnlIdx].delayCounter = para.delayCounter;
    SchM_Exit_J1939Nm_NodeChannelState();
    if (J1939NM_CHANNEL_TX_BUFFER_EMPTY == J1939Nm_NetworkStatus[para.chnlIdx].txCounter)
    {
        /*TX buffer of the channel is empty, store the transmitting request in
         * the buffer*/
        /*update node-channel TX buffer state and determine transmit or not*/
        if ((boolean)TRUE == para.acToSend)
        {
            /*set source address with node preferred address and transmit the
             * AC immediately*/
            /*construct the PDU information to send*/
            acPduInfo.SduDataPtr = J1939Nm_NodeNAME[para.nodeIdx];
            acPduInfo.MetaDataPtr = metaData;
            acPduInfo.SduLength = (uint16)J1939NM_CONST_NUMBER_8;
            metaData[J1939NM_PDU_META_SA_OFFSET] = J1939Nm_PBcfgPtr->pNodesNAMEAdress[para.nodeIdx]->preferredAddress;
            metaData[J1939NM_PDU_META_DA_OFFSET] = J1939NM_NETWORK_ADDRESS_GLOBAL;
            metaData[J1939NM_PDU_META_PRI_OFFSET] = para.priority << J1939NM_PDU_META_PRI_SHIFT;
            SchM_Enter_J1939Nm_NodeChannelState();
            J1939Nm_NodeChnlTxBuf[para.nodeIdx][para.chnlIdx].state = J1939NM_TX_BUF_STATE_SENDING;
            SchM_Exit_J1939Nm_NodeChannelState();
            /*Call CANIF API to send the AC PG*/
            (void)CanIf_Transmit(J1939Nm_ChnlLcfg[para.chnlIdx].txPduRef, &acPduInfo);
            SchM_Enter_J1939Nm_NetworkStatus();
            J1939Nm_NetworkStatus[para.chnlIdx].cfmTimerRemain = J1939Nm_TxConfirmationTimeout;
            /*It shall be set as 250ms when TxComfirmation be invoked*/
            J1939Nm_NodeChnlState[para.nodeIdx][para.chnlIdx].nodeChnlAC250Timer = 0;
            SchM_Exit_J1939Nm_NetworkStatus();
        }
        else
        {
            SchM_Enter_J1939Nm_NodeChannelState();
            /*trigger a CannotClaimedAddress PG transmit request*/
            J1939Nm_NodeChnlTxBuf[para.nodeIdx][para.chnlIdx].state = J1939NM_TX_BUF_STATE_PENDING;
            SchM_Exit_J1939Nm_NodeChannelState();
        }
        SchM_Enter_J1939Nm_NetworkStatus();
        /*update channel TX information*/
        J1939Nm_NetworkStatus[para.chnlIdx].txBufHead = para.nodeIdx;
        J1939Nm_NetworkStatus[para.chnlIdx].txCounter++;
        SchM_Exit_J1939Nm_NetworkStatus();
    }
    else
    {
        /*A PG is transmitting the channel, pend the current AC PG in the
         * channel. If current node-channel is the one that channel is transmitting,
         * or the TX buffer for this node-channel is idle, update the TX buffer state
         * and increase the counter to send. If the TX buffer of this node-channel
         * is PENDING, just update the TX buffer, without increasing the counter*/
        if ((J1939NM_TX_BUF_STATE_SENDING == J1939Nm_NodeChnlTxBuf[para.nodeIdx][para.chnlIdx].state)
            || (J1939NM_TX_BUF_STATE_IDLE == J1939Nm_NodeChnlTxBuf[para.nodeIdx][para.chnlIdx].state))
        {
            SchM_Enter_J1939Nm_NetworkStatus();
            J1939Nm_NetworkStatus[para.chnlIdx].txCounter++;
            J1939Nm_NodeChnlTxBuf[para.nodeIdx][para.chnlIdx].state = J1939NM_TX_BUF_STATE_PENDING;
            SchM_Exit_J1939Nm_NetworkStatus();
        }
    }
}

/*move the channel TX head to the next node, and send the AC PG or
 * CannotClaimedAddress PG according to the TX buffer information*/
static FUNC(void, J1939NM_CODE) J1939Nm_MoveAndSend4Channel(uint8 chnlIdx)
{
    uint8 nodeIdx;
    uint8 firstNode = J1939NM_TX_BUFFER_END;
    uint8 index;
    boolean found = FALSE;
    PduInfoType pgPduInfo;
    uint8 metaData[J1939NM_META_DATA_LEN];
    /*set node to the current confirmed node-channel*/
    nodeIdx = J1939Nm_NetworkStatus[chnlIdx].txBufHead;
    /*iterate to the node-channel of this channel till a pending TX buffer
     * found*/
    for (index = 0; ((boolean)FALSE == found) && (index < J1939NM_NODE_NUMBER_MAX); index++)
    {
        /*move to the first node who need transmit immediately*/
        nodeIdx++;
        nodeIdx = (nodeIdx >= J1939NM_NODE_NUMBER_MAX) ? 0u : nodeIdx;
        if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
            && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx])
            && (J1939NM_TX_BUF_STATE_PENDING == J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].state))
        {
            if (J1939NM_TX_BUFFER_END == firstNode)
            {
                /*record the first valid TX buffer to send*/
                firstNode = nodeIdx;
            }
            if (0u == J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].delayCounter)
            {
                SchM_Enter_J1939Nm_NetworkStatus();
                /*need transmit immediately set the channel TX header to the
                 * current node*/
                J1939Nm_NetworkStatus[chnlIdx].txBufHead = nodeIdx;
                SchM_Exit_J1939Nm_NetworkStatus();
                found = TRUE;
            }
        }
    }
    if ((boolean)TRUE == found)
    {
        /*immediate TX buffer found, send it*/
        pgPduInfo.SduDataPtr = J1939Nm_NodeNAME[nodeIdx];
        pgPduInfo.MetaDataPtr = metaData;
        pgPduInfo.SduLength = (uint16)J1939NM_CONST_NUMBER_8;
        if ((boolean)TRUE == J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].acToSend)
        {
            /*send AC PG, set SA with preferred address*/
            metaData[J1939NM_PDU_META_SA_OFFSET] = J1939Nm_PBcfgPtr->pNodesNAMEAdress[nodeIdx]->preferredAddress;
        }
        else
        {
            /*Send CannotClaimedAddress PG*/
            metaData[J1939NM_PDU_META_SA_OFFSET] = J1939NM_NETWORK_ADDRESS_NULL;
        }
        metaData[J1939NM_PDU_META_DA_OFFSET] = J1939NM_NETWORK_ADDRESS_GLOBAL;
        metaData[J1939NM_PDU_META_PRI_OFFSET] = J1939NM_PDU_PRI_DEFUALT << J1939NM_PDU_META_PRI_SHIFT;
        SchM_Enter_J1939Nm_NodeChannelState();
        J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].state = J1939NM_TX_BUF_STATE_SENDING;
        SchM_Exit_J1939Nm_NodeChannelState();
        /*Call CANIF API to send PG*/
        (void)CanIf_Transmit(J1939Nm_ChnlLcfg[chnlIdx].txPduRef, &pgPduInfo);
        SchM_Enter_J1939Nm_NetworkStatus();
        J1939Nm_NetworkStatus[chnlIdx].cfmTimerRemain = J1939Nm_TxConfirmationTimeout;
        SchM_Exit_J1939Nm_NetworkStatus();
    }
    else
    {
        SchM_Enter_J1939Nm_NetworkStatus();
        /*all the node need to delay, set the header for the channel to the
         * first node*/
        J1939Nm_NetworkStatus[chnlIdx].txBufHead = firstNode;
        SchM_Exit_J1939Nm_NetworkStatus();
    }
}

/*Handle the received AC PG for the channel*/
static FUNC(void, J1939NM_CODE)
    J1939Nm_HandleACPgReceptionByChannel(uint8 chnlIdx, P2CONST(PduInfoType, AUTOMATIC, J1939NM_APPL_DATA) PduInfoPtr)
{
    uint8 rxSA;
    uint64 rxNAME = 0;
    uint8 index;
    J1939Nm_CommuniParas para;

    para.chnlIdx = chnlIdx;
    /*source address of received AddressClaimed PGs must be immediately compared
     *to the source addresses of all NodeChannels attached to the same channel*/
    rxSA = PduInfoPtr->MetaDataPtr[J1939NM_PDU_META_SA_OFFSET];
    /*construct the received NAME from the 8-byte format to 64 bit format*/
    for (index = 0; index < J1939NM_CONST_NUMBER_8; index++)
    {
        rxNAME = rxNAME | ((uint64)PduInfoPtr->SduDataPtr[index] << (index * J1939NM_CONST_NUMBER_8));
    }
    /*If any of node-channel's SA match, the pay-load of the received PG must
     * be compared to the configured NAME for the matching source address,
     * and depending on the relative priority, the J1939NM must send an
     * AddressClaimed or a CannotClaimAddress PG. The priority is determined by
     * the numerical value of the NAME.*/
    for (para.nodeIdx = 0; para.nodeIdx < J1939NM_NODE_NUMBER_MAX; para.nodeIdx++)
    {
        if (((boolean)TRUE == J1939Nm_NodeChannelRef[para.nodeIdx][para.chnlIdx])
            && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[para.nodeIdx][para.chnlIdx])
            && (J1939Nm_PBcfgPtr->pNodesNAMEAdress[para.nodeIdx]->preferredAddress == rxSA))
        {
            /*If the payload has a higher numerical value than the NAME for
             * this node-channel configured address, shall trigger transmission
             * of an AddressClaimed PG for the this NodeChannel*/
            if (rxNAME > J1939Nm_PBcfgPtr->pNodesNAMEAdress[para.nodeIdx]->nodeNAME)
            {
                /*Current node has higher priority. Send a AC PG to contend the address*/
                para.acToSend = TRUE;
                para.delayCounter = 0;
                para.priority = J1939NM_PDU_PRI_DEFUALT;
                /*Trigger transmission of AddressClaimed PG*/
                J1939Nm_TriggerPgByNodeChannel(para);
            }
            else
            {
                /*If the payload has a lower numerical value than the NAME for
                 * this node-channel configured source address, shall induce a
                 * state change of the this NodeChannel to the sub state
                 * AcLost of state Offline, and will trigger transmission
                 * of a CannotClaimAddress PG. Lose the Address*/
                /*get the delay for CannotClaimAddress transmission*/
                para.delayCounter =
                    J1939Nm_CalloutRandomDelay(J1939Nm_PBcfgPtr->pNodesNAMEAdress[para.nodeIdx]->nodeNAME);
                para.delayCounter = para.delayCounter / J1939Nm_MainFunctionPeriod;
                para.acToSend = FALSE;
                para.priority = J1939NM_PDU_PRI_DEFUALT;
                /*Trigger transmission of CannotClaimAddress PG*/
                J1939Nm_TriggerPgByNodeChannel(para);
                SchM_Enter_J1939Nm_NetworkStatus();
                /*update node-channel state and notify BSWM*/
                J1939Nm_NodeChnlState[para.nodeIdx][para.chnlIdx].nodeChnlState = NM_STATE_OFFLINE;
                J1939Nm_NodeChnlState[para.nodeIdx][para.chnlIdx].offlineState = J1939NM_OFFLINE_STATE_AC_LOST;
                SchM_Exit_J1939Nm_NetworkStatus();
                BswM_J1939Nm_StateChangeNotification(
                    J1939Nm_ChnlLcfg[para.chnlIdx].networkHandle,
                    para.nodeIdx,
                    NM_STATE_OFFLINE);
#if defined(J1939NM_E_ADDRESS_LOST)
                Dem_ReportErrorStatus(J1939NM_E_ADDRESS_LOST, DEM_EVENT_STATUS_PREFAILED);
#endif
            }
        }
    }
    /*if the current state of channel is 'NormalOperation', and all the node-
     *channel is in off-line state, need change the channel state to off-line,
     *and notify the state change to NM interface module.*/
    if (NM_STATE_NORMAL_OPERATION == J1939Nm_NetworkStatus[para.chnlIdx].chnlState)
    {
        J1939Nm_OfflineChk4Channel(para.chnlIdx);
    }
}

/*Check the off-line state of specific channel, accumulate its state to off-line
 * if necessary*/
static FUNC(void, J1939NM_CODE) J1939Nm_OfflineChk4Channel(uint8 chnlIdx)
{
    uint8 nodeIdx;
    boolean allOffline = TRUE;
    for (nodeIdx = 0; ((boolean)TRUE == allOffline) && (nodeIdx < J1939NM_NODE_NUMBER_MAX); nodeIdx++)
    {
        if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
            && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx])
            && (NM_STATE_NORMAL_OPERATION == J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlState))
        {
            allOffline = FALSE;
        }
    }
    if ((boolean)TRUE == allOffline)
    {
        /*change state of channel to 'offline' and notify NM interface module*/
        SchM_Enter_J1939Nm_NetworkStatus();
        J1939Nm_NetworkStatus[chnlIdx].chnlState = NM_STATE_OFFLINE;
        SchM_Exit_J1939Nm_NetworkStatus();
        Nm_StateChangeNotification(
            J1939Nm_ChnlLcfg[chnlIdx].networkHandle,
            NM_STATE_NORMAL_OPERATION,
            NM_STATE_OFFLINE);
    }
}

/*Handle the AddressClaim PG request for the specific node-channel*/
static FUNC(void, J1939NM_CODE)
    J1939Nm_HandleACRequest(uint8 node, NetworkHandleType channel, uint8 priority, uint8 destAddress)
{
    J1939Nm_CommuniParas para;

    para.nodeIdx = node;
    para.priority = priority;
    /*get the index of the channel in J1939NM module*/
    para.chnlIdx = J1939Nm_GetIdxOfChannel(channel);
    /*will never be triggered in state SleepMode*/
    if (NM_STATE_BUS_SLEEP != J1939Nm_NetworkStatus[para.chnlIdx].chnlState)
    {
        if (((boolean)TRUE == J1939Nm_NodeChannelRef[para.nodeIdx][para.chnlIdx])
            && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[para.nodeIdx][para.chnlIdx]))
        {
            /*trigger transmission of a CannotClaimAddress PG after a delay
             * calculated when the addressed NodeChannel is in sub state
             * AcLost of state Offline*/
            if ((J1939NM_OFFLINE_STATE_AC_LOST == J1939Nm_NodeChnlState[para.nodeIdx][para.chnlIdx].offlineState)
                && (NM_STATE_OFFLINE == J1939Nm_NodeChnlState[para.nodeIdx][para.chnlIdx].nodeChnlState))
            {
                if (J1939NM_NETWORK_ADDRESS_GLOBAL == destAddress)
                {
                    /*Trigger CannotClaimAddress PG transmission*/
                    para.delayCounter =
                        J1939Nm_CalloutRandomDelay(J1939Nm_PBcfgPtr->pNodesNAMEAdress[para.nodeIdx]->nodeNAME);
                    para.delayCounter = para.delayCounter / J1939Nm_MainFunctionPeriod;
                    para.acToSend = FALSE;
                    J1939Nm_TriggerPgByNodeChannel(para);
                }
            }
            else
            {
                /*trigger transmission of an AddressClaimed PG when the addressed
                 *NodeChannel is in state NormalOperation or sub state Claiming
                 *of state Offline*/
                para.delayCounter = 0;
                para.acToSend = TRUE;
                J1939Nm_TriggerPgByNodeChannel(para);
            }
        }
    }
}

/*Calculate the delay for bus-off recovery with all nodes NAME*/
static FUNC(uint8, J1939NM_CODE) J1939Nm_CalculateDelay4Channel(uint8 chnlIdx)
{
    uint8 nodeIdx;
    uint8 delay = 0;
    for (nodeIdx = 0; nodeIdx < J1939NM_NODE_NUMBER_MAX; nodeIdx++)
    {
        if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
            && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx]))
        {
            delay = delay + J1939Nm_CalloutRandomDelay(J1939Nm_PBcfgPtr->pNodesNAMEAdress[nodeIdx]->nodeNAME);
        }
    }
#if (STD_ON == J1939NM_BUSOFF_DELAY_TICK_PERIOD)
    return (delay / J1939Nm_BusOffDelayTickPeriod);
#else
    return (delay / J1939Nm_MainFunctionPeriod);
#endif /* STD_ON == J1939NM_BUSOFF_DELAY_TICK_PERIOD */
}

/*Handle 250ms delay for node-channel in claiming state*/
static FUNC(void, J1939NM_CODE) J1939Nm_nodeChannelClaimingTimer(void)
{
    uint8 nodeIdx;
    uint8 chnlIdx;
    boolean found;
    for (chnlIdx = 0; chnlIdx < J1939NM_CHANNEL_NUMBER_MAX; chnlIdx++)
    {
        found = FALSE;
        for (nodeIdx = 0; nodeIdx < J1939NM_NODE_NUMBER_MAX; nodeIdx++)
        {
            if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
                && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx])
                && (NM_STATE_OFFLINE == J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlState)
                && (J1939NM_OFFLINE_STATE_CLAIMING == J1939Nm_NodeChnlState[nodeIdx][chnlIdx].offlineState)
                && (0u != J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlAC250Timer))
            {
                J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlAC250Timer--;
                if (0u == J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlAC250Timer)
                {
                    SchM_Enter_J1939Nm_NodeChannelState();
                    /*set node-channel state to NM_STATE_NORMAL_OPERATION and notify
                     * BSWM and NM interface*/
                    J1939Nm_NodeChnlState[nodeIdx][chnlIdx].nodeChnlState = NM_STATE_NORMAL_OPERATION;
                    SchM_Exit_J1939Nm_NodeChannelState();
                    BswM_J1939Nm_StateChangeNotification(
                        J1939Nm_ChnlLcfg[chnlIdx].networkHandle,
                        nodeIdx,
                        NM_STATE_NORMAL_OPERATION);
                    /*notify NM interface at the first node change*/
                    if (((boolean)FALSE == found) && (NM_STATE_OFFLINE == J1939Nm_NetworkStatus[chnlIdx].chnlState))
                    {
                        found = TRUE;
                        SchM_Enter_J1939Nm_NodeChannelState();
                        J1939Nm_NetworkStatus[chnlIdx].chnlState = NM_STATE_NORMAL_OPERATION;
                        SchM_Exit_J1939Nm_NodeChannelState();
                        Nm_StateChangeNotification(
                            J1939Nm_ChnlLcfg[chnlIdx].networkHandle,
                            NM_STATE_OFFLINE,
                            NM_STATE_NORMAL_OPERATION);
                    }
#if defined(J1939NM_E_ADDRESS_LOST)
                    Dem_ReportErrorStatus(J1939NM_E_ADDRESS_LOST, DEM_EVENT_STATUS_PREPASSED);
#endif
                }
            }
        }
    }
}

/*Handle transmit confirmation timer for channel*/
static FUNC(void, J1939NM_CODE) J1939Nm_txConfirmationTimer4Channel(void)
{
    uint8 chnlIdx;
    PduInfoType pgPduInfo;
    uint8 nodeIdx;
    uint8 metaData[J1939NM_META_DATA_LEN];
    for (chnlIdx = 0; chnlIdx < J1939NM_CHANNEL_NUMBER_MAX; chnlIdx++)
    {
        if (0u != J1939Nm_NetworkStatus[chnlIdx].cfmTimerRemain)
        {
            J1939Nm_NetworkStatus[chnlIdx].cfmTimerRemain--;
            if (0u == J1939Nm_NetworkStatus[chnlIdx].cfmTimerRemain)
            {
                /*retransmit the current node-channel*/
                nodeIdx = J1939Nm_NetworkStatus[chnlIdx].txBufHead;
                pgPduInfo.SduDataPtr = J1939Nm_NodeNAME[nodeIdx];
                pgPduInfo.MetaDataPtr = metaData;
                pgPduInfo.SduLength = (uint16)J1939NM_CONST_NUMBER_8;
                if ((boolean)TRUE == J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].acToSend)
                {
                    metaData[J1939NM_PDU_META_SA_OFFSET] =
                        J1939Nm_PBcfgPtr->pNodesNAMEAdress[nodeIdx]->preferredAddress;
                }
                else
                {
                    metaData[J1939NM_PDU_META_SA_OFFSET] = J1939NM_NETWORK_ADDRESS_NULL;
                }
                metaData[J1939NM_PDU_META_DA_OFFSET] = J1939NM_NETWORK_ADDRESS_GLOBAL;
                metaData[J1939NM_PDU_META_PRI_OFFSET] = J1939NM_PDU_PRI_DEFUALT << J1939NM_PDU_META_PRI_SHIFT;
                SchM_Enter_J1939Nm_NetworkStatus();
                J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].state = J1939NM_TX_BUF_STATE_SENDING;
                SchM_Exit_J1939Nm_NetworkStatus();
                (void)CanIf_Transmit(J1939Nm_ChnlLcfg[chnlIdx].txPduRef, &pgPduInfo);
                SchM_Enter_J1939Nm_NetworkStatus();
                J1939Nm_NetworkStatus[chnlIdx].cfmTimerRemain = J1939Nm_TxConfirmationTimeout;
                SchM_Exit_J1939Nm_NetworkStatus();
            }
        }
    }
}

/*Handle delay counter for CannotClaimAddress node-channel*/
static FUNC(void, J1939NM_CODE) J1939Nm_nodeChannelCCADelayTimer(void)
{
    uint8 chnlIdx;
    uint8 nodeIdx;
    PduInfoType pgPduInfo;
    uint8 metaData[J1939NM_META_DATA_LEN];
    for (chnlIdx = 0; chnlIdx < J1939NM_CHANNEL_NUMBER_MAX; chnlIdx++)
    {
        /*check if there is node-channel of this channel need send something*/
        if (0u != J1939Nm_NetworkStatus[chnlIdx].txCounter)
        {
            /*check all the transmitting node-channel, if the node-channel is
             *pending for sending CannotClaimAddress PG, update its delayCounter*/
            for (nodeIdx = 0; nodeIdx < J1939NM_NODE_NUMBER_MAX; nodeIdx++)
            {
                if ((J1939NM_TX_BUF_STATE_PENDING == J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].state)
                    && ((boolean)FALSE == J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].acToSend))
                {
                    SchM_Enter_J1939Nm_NetworkStatus();
                    J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].delayCounter--;
                    SchM_Exit_J1939Nm_NetworkStatus();
                }
            }
            /*if the TX head of this channel is a CannotClaimAddress transmission
             * and it needs transmit now, send it*/
            nodeIdx = J1939Nm_NetworkStatus[chnlIdx].txBufHead;
            if ((J1939NM_TX_BUF_STATE_PENDING == J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].state)
                && ((boolean)FALSE == J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].acToSend)
                && (0u == J1939Nm_NodeChnlTxBuf[nodeIdx][chnlIdx].delayCounter))
            {
                pgPduInfo.SduDataPtr = J1939Nm_NodeNAME[nodeIdx];
                pgPduInfo.MetaDataPtr = metaData;
                pgPduInfo.SduLength = (uint16)J1939NM_CONST_NUMBER_8;
                metaData[J1939NM_PDU_META_SA_OFFSET] = J1939NM_NETWORK_ADDRESS_NULL;
                metaData[J1939NM_PDU_META_DA_OFFSET] = J1939NM_NETWORK_ADDRESS_GLOBAL;
                metaData[J1939NM_PDU_META_PRI_OFFSET] = J1939NM_PDU_PRI_DEFUALT << J1939NM_PDU_META_PRI_SHIFT;
                (void)CanIf_Transmit(J1939Nm_ChnlLcfg[chnlIdx].txPduRef, &pgPduInfo);
                SchM_Enter_J1939Nm_NetworkStatus();
                J1939Nm_NetworkStatus[chnlIdx].cfmTimerRemain = J1939Nm_TxConfirmationTimeout;
                SchM_Exit_J1939Nm_NetworkStatus();
            }
        }
    }
}

#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
/*check if the specific network handle is valid*/
static FUNC(boolean, J1939NM_CODE) J1939Nm_CheckChannel(NetworkHandleType nmChannelHandle)
{
    boolean result = FALSE;
    uint8 chnlIdx;
    uint8 nodeIdx;
    for (chnlIdx = 0; ((boolean)FALSE == result) && (chnlIdx < J1939NM_CHANNEL_NUMBER_MAX); chnlIdx++)
    {
        /*check if a valid COMM channel is configured*/
        if (J1939Nm_ChnlLcfg[chnlIdx].networkHandle == nmChannelHandle)
        {
            /*check if at least one node-channel used really*/
            for (nodeIdx = 0; ((boolean)FALSE == result) && (nodeIdx < J1939NM_NODE_NUMBER_MAX); nodeIdx++)
            {
                if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][chnlIdx])
                    && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][chnlIdx]))
                {
                    result = TRUE;
                }
            }
        }
    }
    return result;
}

/*Check if the TxPduId from confirmation is valid*/
static FUNC(boolean, J1939NM_CODE) J1939Nm_CheckTxPduId(PduIdType TxPduId)
{
    boolean result = FALSE;
    uint8 nodeIdx;
    /*check if a valid COMM channel is configured*/
    if ((J1939NM_CHANNEL_NUMBER_MAX > TxPduId) && (J1939NM_CONST_NUMBER_255 != J1939Nm_ChnlLcfg[TxPduId].networkHandle))
    {
        /*check if at least one node-channel used really*/
        for (nodeIdx = 0; ((boolean)FALSE == result) && (nodeIdx < J1939NM_NODE_NUMBER_MAX); nodeIdx++)
        {
            if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][TxPduId])
                && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][TxPduId]))
            {
                result = TRUE;
            }
        }
    }
    return result;
}

/*Check if the received RXPDU is valid. J1939NM receive and handle AC only.
 * only valid if RXPDUID is valid and PduInfoPtr is not NULL, and PDU data
 * length is great or equal than 9 bytes, and the meta-data length is great
 * or equal than 1*/
static FUNC(boolean, J1939NM_CODE)
    J1939Nm_CheckRxPdu(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939NM_APPL_DATA) PduInfoPtr)
{
    boolean result = FALSE;
    boolean found = FALSE;
    uint8 nodeIdx;
    /*check a valid COMM channel is configured for this RXPDUID in J1939NM*/
    if ((J1939NM_CHANNEL_NUMBER_MAX > RxPduId) && (J1939NM_CONST_NUMBER_255 != J1939Nm_ChnlLcfg[RxPduId].networkHandle))
    {
        /*check at least one node-channel of this channel is really used*/
        for (nodeIdx = 0; ((boolean)FALSE == found) && (nodeIdx < J1939NM_NODE_NUMBER_MAX); nodeIdx++)
        {
            if (((boolean)TRUE == J1939Nm_NodeChannelRef[nodeIdx][RxPduId])
                && ((boolean)TRUE == J1939Nm_PBcfgPtr->nodeChnlUsed[nodeIdx][RxPduId]))
            {
                found = TRUE;
            }
        }
        /*If node-channel found, check the PDU information data*/
        if ((boolean)TRUE == found)
        {
            /*check the PDU meta-data configuration*/
            if ((J1939Nm_ChnlLcfg[RxPduId].rxPduMetaLength >= 1u) && (NULL_PTR != PduInfoPtr)
                && (NULL_PTR != PduInfoPtr->SduDataPtr) && (NULL_PTR != PduInfoPtr->MetaDataPtr))
            {
                result = TRUE;
            }
        }
    }
    return result;
}
#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/

#define J1939NM_STOP_SEC_CODE
#include "J1939Nm_MemMap.h"

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
