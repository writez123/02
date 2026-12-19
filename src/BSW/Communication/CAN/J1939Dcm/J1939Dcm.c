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
**  FILENAME    : J1939Dcm.c                                                  **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : Implementation for J1939DCM                                 **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/
/* <VERSION>  <DATE>    <AUTHOR>        <REVISION LOG>
 *  V2.0.0    2020-7-8     tai.zou          First version
 *  V2.0.1    2022-08-02    darren.zhang    modify memmap
 *  V2.0.2    2020-08-08    darren.zhang     delete header file used memmap
 *  V2.0.3    2023-03-08    darren.zhang     modify DM13 hold signal handle
 *  V2.0.4    2023-08-10    xue.han         QAC Change
 *  V2.0.5    2023-08-10    haibin.shao     Update DM35 period tx msg of J1939Dcm
 *  V2.0.6    2023-11-16    haibin.shao     Modify some development error to run time error API
 *  V2.0.7    2023-11-21    haibin.shao     Solve the lag problem of DM35 event message request
 *  V2.0.8    2023-12-07    haibin.shao     Adjust SchM related protections to the J1939 protocol stack
 *  V2.0.9    2024-03-01    haibin.shao     The J1939Dcm compilation problem is solved
 *                                          when the J1939 protocol stack is not integrated with Rm
 *  V2.0.10   2024-05-06    haibin.shao     QAC Change
 *  V2.0.11   2024-07-02    haibin.shao     Removes development error reports caused by uninitialization in the main
 * function
 *  V2.0.12   2024-08-13    haibin.shao     Append QAC remarks and remove main function declarations from header files
 *  V2.0.13   2024-08-23    haibin.shao     Resolve compilation issues in the default configuration
 *  V2.0.14   2024-09-13    haibin.shao     Append compilation option switch
 *  V2.0.15   2024-09-23    haibin.shao     Solves the compilation limitation of zero-length arrays in DM24
 *            2024-11-22    xue.han         QAC
 */

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Dcm.h"
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
#include "J1939Rm.h"
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
#include "J1939Dcm_Cbk.h"
#include "SchM_J1939Dcm.h"
#include "PduR_J1939Dcm.h"
#include "J1939Dcm_Internal.h"
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
#ifndef J1939Dcm_UNUSED
#define J1939Dcm_UNUSED(a) (void)(a)
#endif
/*******************************************************************************
**                      Private Type Definitions                              **
*******************************************************************************/

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"

/*copy memory */
static FUNC(void, J1939DCM_CODE) J1939Dcm_MemCpy(
    P2VAR(uint8, AUTOMATIC, AUTOMATIC) destPtr,
    P2CONST(uint8, AUTOMATIC, AUTOMATIC) srcPtr,
    uint16 dataLen);
/*Initialize node-channel state*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitNodeChannelState(void);

/*initialize or re-initialize message context*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitMessageContext(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) context,
    J1939Dcm_MessageType msg_type);

/*Initialize the message processing context*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitCommonContext(void);

#if (J1939DCM_DM01_SUPPORT == STD_ON)
/*Initialize the DM01 processing context*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitDM01Context(void);

/*DM01 PG confirmed, handle it with the DM01 conditions*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_DM01Confirmation(PduIdType txPduId);

/*Handle DM01 process in main function*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleDM01(void);

/*handle DM01 processing action*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleDM01Process(void);

/*handle process after DM01 confirmed*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleConfirmedDM01(void);

/*request PDUR to start transmitting DM01 data*/
static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_TransmitDM01(void);

/*get the next node for DM01 processing*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_GetNextDM01Node(uint8 node);

/*move to next channel of the current node.*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_GetNextDM01Channel(uint8 node, uint8 chnlIdx);
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/

#if (J1939DCM_DM35_SUPPORT == STD_ON)
/*Initialize the DM35 processing context*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitDM35Context(uint8 node, uint8 chnlIdx);
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitDM35AllContext(void);

/*DM35 PG confirmed, handle it with the DM35 conditions*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_DM35Confirmation(PduIdType txPduId);

/*Handle DM35 process in main function*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleDM35(void);

/*handle DM35 processing action*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleDM35Process(uint8 node, uint8 chnlIdx);

/*handle process after DM35 confirmed*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleConfirmedDM35(uint8 node, uint8 chnlIdx);

/*request PDUR to start transmitting DM35 data*/
static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_TransmitDM35(uint8 node, uint8 chnlIdx);

#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/

/*get channel index by channel handle*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_GetIdxOfChannel(NetworkHandleType channel);

/*get the index of node in J1939Dcm module by global node index*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_GetIdxOfNode(uint8 node);

/*Get TXPDU index by node-channel and PGN*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_GetTxPduByNodeChannelPgn(uint8 node, uint8 chnlIdx, uint32 requestedPgn);

/*Handle common DM in main function*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleCommonDM(void);

/*request PDUR to start transmitting*/
static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_TransmitCommDM(void);

/*Get DM processing function by the specific DM PGN*/
static FUNC(J1939Dcm_DMxProcessorType, J1939DCM_CODE) J1939Dcm_GetProcessorByPgn(uint32 pgn);

#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)

/*check module state and parameter for INIT API*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_ChkInitParam(P2CONST(J1939Dcm_ConfigType, AUTOMATIC, J1939DCM_APPL_DATA) configPtr);

/*check parameter for SetState API*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_ChkSetStateParam(NetworkHandleType channel, uint8 node, J1939Dcm_StateType newState);

/*check parameters for RequestIndication API*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_ChkRequestIndiParam(uint8 node, NetworkHandleType channel, uint32 requestedPgn);

#if (                                                                                                           \
    (J1939DCM_DM07_SUPPORT == STD_ON) || (J1939DCM_DM13_SUPPORT == STD_ON) || (J1939DCM_DM14_SUPPORT == STD_ON) \
    || (J1939DCM_DM17_SUPPORT == STD_ON))
/*check parameters for RxIndication API*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_ChkRxIndiParam(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939DCM_APPL_DATA) PduInfoPtr);
#endif /*J1939DCM_DM07_SUPPORT == STD_ON   \
        || J1939DCM_DM13_SUPPORT == STD_ON \
        || J1939DCM_DM14_SUPPORT == STD_ON \
        || J1939DCM_DM17_SUPPORT == STD_ON*/

/*check parameter for TxConfirmation API*/
static FUNC(boolean, J1939DCM_CODE) J1939Dcm_ChkTxConfParam(PduIdType TxPduId);

/*check module state*/
static FUNC(boolean, J1939DCM_CODE) J1939Dcm_ChkModuleState(uint8 serviceId);

/*check channel validity for node*/
static FUNC(boolean, J1939DCM_CODE) J1939Dcm_CheckChannel(uint8 node, NetworkHandleType channel, uint8 serviceId);

/*check the requested PGN*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_CheckRequestedPgn(uint8 node, NetworkHandleType channel, uint32 requestedPgn);

#if (J1939DCM_DM01_SUPPORT == STD_ON)
/*check the node validity, only if DM01 supported in this node*/
static FUNC(boolean, J1939DCM_CODE) J1939Dcm_CheckNodeDM01(uint8 node);
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/

static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_CheckCopyTxData(
    PduIdType id,
    P2CONST(PduInfoType, AUTOMATIC, J1939DCM_APPL_DATA) info,
    P2CONST(PduLengthType, AUTOMATIC, J1939DCM_APPL_DATA) availableDataPtr);

#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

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
/* PRQA S 3218++ */ /* VL_J1939Dcm_3218 */
#define J1939DCM_START_SEC_VAR_CLEARED_PTR
#include "J1939Dcm_MemMap.h"
/*PB configuration pointer*/
static P2CONST(J1939Dcm_ConfigType, J1939DCM_VAR_CLEARED_32, J1939DCM_APPL_DATA) J1939Dcm_PBCfgPtr;
#define J1939DCM_STOP_SEC_VAR_CLEARED_PTR
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"
/*common buffer space*/
static VAR(uint8, J1939DCM_VAR_CLEARED_8) J1939Dcm_CommBuffer[J1939DCM_COMMON_BUFFER_SIZE];
#define J1939DCM_STOP_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"

#if (J1939DCM_DM01_SUPPORT == STD_ON)
#define J1939DCM_START_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"
/*DM01 dedicated buffer*/
static VAR(uint8, J1939DCM_VAR_CLEARED_8) J1939Dcm_DM01Buffer[J1939DCM_DM01_BUFFER_SIZE];
#define J1939DCM_STOP_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Dcm_MemMap.h"
/*DM01 runtime status */
static VAR(J1939Dcm_DM01StatusType, J1939DCM_VAR_NO_INIT_UNSPECIFIED) J1939Dcm_DM01Context;
#define J1939DCM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Dcm_MemMap.h"
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/

#if (J1939DCM_DM35_SUPPORT == STD_ON)
#define J1939DCM_START_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"
/*DM35 dedicated buffer*/
static VAR(uint8, J1939DCM_VAR_CLEARED_8) J1939Dcm_DM35Buffer[J1939DCM_DM35_BUFFER_SIZE];
#define J1939DCM_STOP_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Dcm_MemMap.h"
/*DM35 runtime status */
static VAR(J1939Dcm_DM35StatusType, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
    J1939Dcm_DM35Context[J1939DCM_NODE_NUMBER_MAX][J1939DCM_CHANNEL_NUMBER_MAX];
#define J1939DCM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Dcm_MemMap.h"
#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/
/* PRQA S 3218-- */

#define J1939DCM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Dcm_MemMap.h"
/*common runtime processing context*/
static VAR(J1939Dcm_CommonStatusType, J1939DCM_VAR_NO_INIT_UNSPECIFIED) J1939Dcm_CommonContext;
#define J1939DCM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Dcm_MemMap.h"

#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
/*Module initialize status, TRUE initialized, FALSE not initialized*/
#define J1939DCM_START_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
static VAR(boolean, J1939DCM_VAR_CLEARED_BOOLEAN) J1939Dcm_InitStatus;
#define J1939DCM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/

#define J1939DCM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Dcm_MemMap.h"
/*node-channel state*/
static VAR(J1939Dcm_StateType, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
    J1939Dcm_NodeChannelState[J1939DCM_NODE_NUMBER_MAX][J1939DCM_CHANNEL_NUMBER_MAX];
#define J1939DCM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "J1939Dcm_MemMap.h"

#if ((J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM35_SUPPORT == STD_ON))
/*DEM operation running or not*/
#define J1939DCM_START_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
static VAR(boolean, J1939DCM_VAR_CLEARED_BOOLEAN) J1939Dcm_DemRunning;
#define J1939DCM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
#endif /* J1939DCM_DM01_SUPPORT == STD_ON || J1939DCM_DM35_SUPPORT == STD_ON */

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/**
 * This function initializes the J1939 Diagnostic Communication Manager.
 * Service ID: 0x01
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): configPtr, Pointer to selected configuration structure
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_CODE)
J1939Dcm_Init(P2CONST(J1939Dcm_ConfigType, AUTOMATIC, J1939DCM_APPL_DATA) configPtr)
{
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    boolean chkRes;
    chkRes = J1939Dcm_ChkInitParam(configPtr);
    if ((boolean)TRUE == chkRes)
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {
        /*store the PB configuration*/
        J1939Dcm_PBCfgPtr = configPtr;
        /*Initialize the node-channel state in J1939DCM*/
        J1939Dcm_InitNodeChannelState();
        /*Initialize the common processing context*/
        J1939Dcm_InitCommonContext();
#if ((J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM35_SUPPORT == STD_ON))
#if (J1939DCM_DM01_SUPPORT == STD_ON)
        /*Initialize the DM01 processing context*/
        J1939Dcm_InitDM01Context();
#endif /* J1939DCM_DM01_SUPPORT == STD_ON */
#if (J1939DCM_DM35_SUPPORT == STD_ON)
        /*Initialize the DM35 processing all context*/
        J1939Dcm_InitDM35AllContext();
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
        J1939Dcm_DemRunning = FALSE;
#endif /* J1939DCM_DM01_SUPPORT == STD_ON || J1939DCM_DM35_SUPPORT == STD_ON */
#if (                                                                                                              \
    (J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM02_SUPPORT == STD_ON) || (J1939DCM_DM06_SUPPORT == STD_ON)    \
    || (J1939DCM_DM12_SUPPORT == STD_ON) || (J1939DCM_DM23_SUPPORT == STD_ON) || (J1939DCM_DM28_SUPPORT == STD_ON) \
    || (J1939DCM_DM35_SUPPORT == STD_ON))
        J1939Dcm_InitDemDTCStatus();
#endif /*J1939DCM_DM01_SUPPORT == STD_ON   \
        || J1939DCM_DM02_SUPPORT == STD_ON \
        || J1939DCM_DM06_SUPPORT == STD_ON \
        || J1939DCM_DM12_SUPPORT == STD_ON \
        || J1939DCM_DM23_SUPPORT == STD_ON \
        || J1939DCM_DM28_SUPPORT == STD_ON \
        || J1939DCM_DM35_SUPPORT == STD_ON*/
#if ((J1939DCM_DM04_SUPPORT == STD_ON) || (J1939DCM_DM25_SUPPORT == STD_ON))
        J1939Dcm_InitFreezeframeStatus();
#endif /*J1939DCM_DM04_SUPPORT == STD_ON || J1939DCM_DM25_SUPPORT == STD_ON*/
#if (J1939DCM_DM13_SUPPORT == STD_ON)
        J1939Dcm_InitDM13(configPtr->comMChnlRef);
#endif /*J1939DCM_DM13_SUPPORT == STD_ON*/
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
        J1939Dcm_InitStatus = TRUE;
#endif /* J1939DCM_DEV_ERROR_DETECT == STD_ON */
    }
}

/**
 * This function resets the J1939 Diagnostic Communication Manager to the
 * uninitialized state.
 * Service ID: 0x02
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_CODE)
J1939Dcm_DeInit(void)
{
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    boolean chkRes;
    chkRes = J1939Dcm_ChkModuleState(J1939DCM_SERVICE_ID_DEINIT);
    if ((boolean)TRUE == chkRes)
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
        J1939Dcm_InitStatus = FALSE;
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
        /*Initialize the node-channel state in J1939DCM*/
        J1939Dcm_InitNodeChannelState();
        /*Initialize the message processing context*/
        J1939Dcm_InitCommonContext();
#if ((J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM35_SUPPORT == STD_ON))
#if (J1939DCM_DM01_SUPPORT == STD_ON)
        /*Initialize the DM01 processing context*/
        J1939Dcm_InitDM01Context();
#endif /* J1939DCM_DM01_SUPPORT == STD_ON */
#if (J1939DCM_DM35_SUPPORT == STD_ON)
        /*Initialize the DM35 processing all context*/
        J1939Dcm_InitDM35AllContext();
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
        J1939Dcm_DemRunning = FALSE;
#endif /* J1939DCM_DM01_SUPPORT == STD_ON || J1939DCM_DM35_SUPPORT == STD_ON */
    }
}

#if (J1939DCM_VERSION_INFO_API == STD_ON)
/**
 * Returns the version information of this module.
 * Service ID: 0x03
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): versioninfo, Pointer to where to store the version
 *                 information of this module
 * Return value: NA
 */
FUNC(void, J1939DCM_CODE)
J1939Dcm_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, J1939DCM_APPL_DATA) versioninfo)
{
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == versioninfo)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_GET_VERSIONIFO,
            J1939DCM_E_PARAM_POINTER);
    }
    else
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {
        versioninfo->moduleID = J1939DCM_MODULE_ID;
        versioninfo->sw_major_version = J1939DCM_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = J1939DCM_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = J1939DCM_SW_PATCH_VERSION;
        versioninfo->vendorID = J1939DCM_VENDOR_ID;
    }
}
#endif /*J1939DCM_VERSION_INFO_API == STD_ON*/

/**
 * Changes the communication state of J1939Dcm to offline or online.
 * Service ID: 0x0b
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): channel, Channel for which the state shall be changed
 *            node, Node for which the state shall be changed
 *            newState, New state the J1939Dcm shall enter
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: New communication state was set
 *     E_NOT_OK: Communication state was not changed due to wrong value in
 *      NewState or wrong initialization state of the module
 */
FUNC(Std_ReturnType, J1939DCM_CODE)
J1939Dcm_SetState(NetworkHandleType channel, uint8 node, J1939Dcm_StateType newState)
{
    Std_ReturnType result = E_NOT_OK;
    uint8 chnlIdx;
    uint8 nodeIdx;
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    boolean chkRes;
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    /*get the index of the node*/
    nodeIdx = J1939Dcm_GetIdxOfNode(node);
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    chkRes = J1939Dcm_ChkSetStateParam(channel, nodeIdx, newState);
    if ((boolean)TRUE == chkRes)
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {
        /*update node-channel state*/
        SchM_Enter_J1939Dcm_NodeChannelState();
        /*get channel index by channel handle*/
        chnlIdx = J1939Dcm_GetIdxOfChannel(channel);
        J1939Dcm_NodeChannelState[nodeIdx][chnlIdx] = newState;
        SchM_Exit_J1939Dcm_NodeChannelState();
        result = E_OK;
    }
    return result;
}

/**
 * Main function of the J1939 Diagnostic Communication Manager. Used for
 * scheduling purposes and timeout supervision.
 * Service ID: 0x04
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_CODE)
J1939Dcm_MainFunction(void)
{
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    if ((boolean)TRUE == J1939Dcm_InitStatus)
#endif
    {
        /*handle common context and buffer*/
        J1939Dcm_HandleCommonDM();
#if (J1939DCM_DM01_SUPPORT == STD_ON)
        /*handle DM01 context and buffer*/
        J1939Dcm_HandleDM01();
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/
#if (J1939DCM_DM35_SUPPORT == STD_ON)
        /*handle DM35 context and buffer*/
        J1939Dcm_HandleDM35();
#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/
#if (J1939DCM_DM13_SUPPORT == STD_ON)
        J1939Dcm_InternalDM13MainFunction();
#endif /*J1939DCM_DM13_SUPPORT == STD_ON*/
    }
}
#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
#define J1939DCM_START_SEC_REQUESTINDICATION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"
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
/* PRQA S 6040 ++ */ /* VL_MTR_J1939Dcm_STPAR */
FUNC(void, J1939DCM_REQUESTINDICATION_CODE)
J1939Dcm_RequestIndication(
    uint8 node,
    NetworkHandleType channel,
    uint32 requestedPgn,
    P2CONST(J1939Rm_ExtIdInfoType, AUTOMATIC, J1939RM_APPL_DATA) extIdInfo,
    uint8 sourceAddress,
    uint8 destAddress,
    uint8 priority)
/* PRQA S 6040 -- */
{
    uint8 chnlIdx;
    uint8 nodeIdx;
    uint8 txPduIndex;
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) contextPtr;
#if (J1939DCM_DM35_SUPPORT == STD_ON)
    P2VAR(J1939Dcm_DM35StatusType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) DM35StatusPtr;
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    boolean chkRes;
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    (void)extIdInfo;
    /*get the index of the node*/
    nodeIdx = J1939Dcm_GetIdxOfNode(node);
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    chkRes = J1939Dcm_ChkRequestIndiParam(nodeIdx, channel, requestedPgn);
    if ((boolean)TRUE == chkRes)
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {
        /*Get index of channel*/
        chnlIdx = J1939Dcm_GetIdxOfChannel(channel);
#if (J1939DCM_DM35_SUPPORT == STD_ON)
        DM35StatusPtr = &(J1939Dcm_DM35Context[nodeIdx][chnlIdx]);
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
        /*When J1939Dcm_RequestIndication is called and the requested diagnostic
         * message is supported, lock the buffer and start to process it with next
         * execution of J1939Dcm_MainFunction*/
        /*When J1939Dcm_RequestIndication is called and any other diagnostic message
         * (apart from DM01 ) is currently processed, J1939CM shall call
         * J1939Rm_SendAck with parameters ackCode set to J1939RM_ACK_CANNOT_RESPOND
         * to send a negative acknowledgment*/
        if (((J1939DCM_PGN_DM01 != requestedPgn) && (J1939DCM_PGN_DM35 != requestedPgn))
            && (J1939DCM_COMM_BUF_FREE == J1939Dcm_CommonContext.bufState)
            && (
#if (J1939DCM_DM01_SUPPORT == STD_ON)
                (J1939DCM_DM01_BUF_REQUEST != J1939Dcm_DM01Context.bufState)
#endif /* J1939DCM_DM01_SUPPORT == STD_ON */
#if (J1939DCM_DM35_SUPPORT == STD_ON)
                && (J1939DCM_DM35_BUF_REQUEST != DM35StatusPtr->bufState)
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
                    ))
        {
            SchM_Enter_J1939Dcm_MessageContext();
            contextPtr = &(J1939Dcm_CommonContext.msgContext);
            /*get the TXPDU ID by requested PGN*/
            txPduIndex = J1939Dcm_GetTxPduByNodeChannelPgn(nodeIdx, chnlIdx, requestedPgn);
            /*use the common context*/
            J1939Dcm_CommonContext.bufState = J1939DCM_COMM_BUF_REQUEST;
            J1939Dcm_CommonContext.phase = J1939DCM_PHASE_RECEIVED;
            J1939Dcm_CommonContext.processor = J1939Dcm_GetProcessorByPgn(requestedPgn);
            /*update message context*/
            contextPtr->rxPduId = J1939DCM_COMSTACK_PDUID_INVALID;
            contextPtr->bufOffset = 0u;
            contextPtr->chnlIdx = chnlIdx;
            contextPtr->da = destAddress;
            contextPtr->node = nodeIdx;
            contextPtr->pgn = requestedPgn;
            contextPtr->priorioty = priority;
            contextPtr->sa = sourceAddress;
            contextPtr->txPduId = txPduIndex;
            SchM_Exit_J1939Dcm_MessageContext();
        }
#if ((J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM35_SUPPORT == STD_ON))
        else if (
            ((J1939DCM_PGN_DM01 == requestedPgn) || (J1939DCM_PGN_DM35 == requestedPgn))
            && (
#if (J1939DCM_DM01_SUPPORT == STD_ON)
                (J1939DCM_DM01_BUF_FREE == J1939Dcm_DM01Context.bufState)
#endif /* J1939DCM_DM01_SUPPORT == STD_ON */
#if (J1939DCM_DM35_SUPPORT == STD_ON)
                || (J1939DCM_DM35_BUF_FREE == DM35StatusPtr->bufState)
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
                    )
            && (J1939DCM_COMM_BUF_REQUEST != J1939Dcm_CommonContext.bufState))
        {
            /*get the TXPDU ID by requested PGN*/
            txPduIndex = J1939Dcm_GetTxPduByNodeChannelPgn(nodeIdx, chnlIdx, requestedPgn);
#if (J1939DCM_DM01_SUPPORT == STD_ON)
            if (J1939DCM_PGN_DM01 == requestedPgn)
            {
                SchM_Enter_J1939Dcm_MessageContext();
                contextPtr = &(J1939Dcm_DM01Context.msgContext);
                J1939Dcm_DM01Context.bufState = J1939DCM_DM01_BUF_REQUEST;
                J1939Dcm_DM01Context.phase = J1939DCM_PHASE_RECEIVED;
                if (destAddress != J1939DCM_ADDRESS_GLOBAL)
                {
                    contextPtr->maxDtcAcquire = J1939DCM_MAX_DTC_ACQUIRE;
                }
                /*update message context*/
                contextPtr->rxPduId = J1939DCM_COMSTACK_PDUID_INVALID;
                contextPtr->bufOffset = 0;
                contextPtr->chnlIdx = chnlIdx;
                contextPtr->da = destAddress;
                contextPtr->node = nodeIdx;
                contextPtr->pgn = requestedPgn;
                contextPtr->priorioty = priority;
                contextPtr->sa = sourceAddress;
                contextPtr->txPduId = txPduIndex;
                SchM_Exit_J1939Dcm_MessageContext();
            }
            else
#endif /* J1939DCM_DM01_SUPPORT == STD_ON */
#if (J1939DCM_DM35_SUPPORT == STD_ON)
#if (J1939DCM_DM01_SUPPORT == STD_OFF)
                if (J1939DCM_PGN_DM35 == requestedPgn)
#endif
            {
                SchM_Enter_J1939Dcm_MessageContext();
                contextPtr = &(J1939Dcm_DM35Context[nodeIdx][chnlIdx].msgContext);
                DM35StatusPtr->bufState = J1939DCM_DM35_BUF_REQUEST;
                DM35StatusPtr->phase = J1939DCM_PHASE_RECEIVED;
                if (destAddress != J1939DCM_ADDRESS_GLOBAL)
                {
                    contextPtr->maxDtcAcquire = J1939DCM_MAX_DTC_ACQUIRE;
                }
                DM35StatusPtr->triggered = TRUE;
                contextPtr->rxPduId = J1939DCM_COMSTACK_PDUID_INVALID;
                contextPtr->bufOffset = 0u;
                contextPtr->chnlIdx = chnlIdx;
                contextPtr->da = destAddress;
                contextPtr->node = nodeIdx;
                contextPtr->pgn = requestedPgn;
                contextPtr->priorioty = priority;
                contextPtr->sa = sourceAddress;
                contextPtr->txPduId = txPduIndex;
                SchM_Exit_J1939Dcm_MessageContext();
            }
#if (J1939DCM_DM01_SUPPORT == STD_OFF)
            else
#endif
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
            {
                /* do nothing */
            }
        }
        else
#endif /* J1939DCM_DM01_SUPPORT == STD_ON || J1939DCM_DM35_SUPPORT == STD_ON */
        {
            /*When J1939Dcm_RequestIndication is called with destination address
             * (destAddress) is set to the global address (0xff), the J1939Dcm
             * shall not call J1939Rm_SendAck to send an acknowledgment.*/
            if (J1939DCM_ADDRESS_GLOBAL != destAddress)
            {
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
#if ((defined(J1939RM_SUPPORT_ACK_TRANSMISSION)) && (J1939RM_SUPPORT_ACK_TRANSMISSION == STD_ON))
                /*send NACK*/
                (void)J1939Rm_SendAck(
                    J1939Dcm_PBCfgPtr->nodeCfg[nodeIdx].userId,
                    channel,
                    requestedPgn,
                    NULL_PTR,
                    J1939RM_ACK_CANNOT_RESPOND,
                    sourceAddress,
                    priority,
                    FALSE);
#endif
#endif /* J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON */
            }
        }
    } /*End of DET error checking*/
}
#define J1939DCM_STOP_SEC_REQUESTINDICATION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"
#endif /* J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON */

#define J1939DCM_START_SEC_RXINDICATION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"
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
J1939Dcm_RxIndication(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939DCM_APPL_DATA) PduInfoPtr)
{
#if (                                                                                                           \
    (J1939DCM_DM07_SUPPORT == STD_ON) || (J1939DCM_DM13_SUPPORT == STD_ON) || (J1939DCM_DM14_SUPPORT == STD_ON) \
    || (J1939DCM_DM17_SUPPORT == STD_ON))
    uint8 node;
    uint8 chnlIdx;
    uint32 pgn;
    uint8 metaLen;
    boolean chkRes;

#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    chkRes = J1939Dcm_ChkRxIndiParam(RxPduId, PduInfoPtr);
    if ((boolean)TRUE == chkRes)
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {  /*DEV error free*/
        /*get the node-channel this DM is received through*/
        node = J1939Dcm_DMRxPduCfg[RxPduId].node;
        chnlIdx = J1939Dcm_DMRxPduCfg[RxPduId].channel;
        pgn = J1939Dcm_DMRxPduCfg[RxPduId].dmSID;
        metaLen = J1939Dcm_DMRxPduCfg[RxPduId].metaLen;
        /*check node-channel state*/
        if (J1939DCM_STATE_ONLINE == J1939Dcm_NodeChannelState[node][chnlIdx])
        {
            /*check common buffer state*/
            if (J1939DCM_COMM_BUF_FREE == J1939Dcm_CommonContext.bufState)
            {
                SchM_Enter_J1939Dcm_MessageContext();
                /*occupied common buffer for this DM*/
                J1939Dcm_CommonContext.bufState = J1939DCM_COMM_BUF_IF;
                J1939Dcm_CommonContext.msgContext.sa = PduInfoPtr->MetaDataPtr[J1939DCM_META_DATA_SA_OFFSET];
                if (metaLen >= J1939DCM_META_DATA_DONT_OFFSET)
                {
                    J1939Dcm_CommonContext.msgContext.da = PduInfoPtr->MetaDataPtr[J1939DCM_META_DATA_DA_OFFSET];
                }
                else
                {
                    J1939Dcm_CommonContext.msgContext.da = J1939DCM_ADDRESS_GLOBAL;
                }
                if (metaLen == J1939DCM_META_DATA_LEN_MAX)
                {
                    J1939Dcm_CommonContext.msgContext.priorioty =
                        (uint8)(PduInfoPtr->MetaDataPtr[J1939DCM_META_DATA_PRI_OFFSET] >> J1939DCM_META_DATA_PRI_SHIFT);
                }
                if (PduInfoPtr->SduLength > 0u)
                {
                    /*copy DM data*/
                    J1939Dcm_MemCpy(
                        J1939Dcm_CommonContext.msgContext.bufferPtr,
                        PduInfoPtr->SduDataPtr,
                        PduInfoPtr->SduLength);
                }
                J1939Dcm_CommonContext.msgContext.chnlIdx = chnlIdx;
                J1939Dcm_CommonContext.msgContext.node = node;
                J1939Dcm_CommonContext.msgContext.pgn = pgn;
                J1939Dcm_CommonContext.msgContext.rxPduId = RxPduId;
                J1939Dcm_CommonContext.msgContext.bufOffset = PduInfoPtr->SduLength;
                J1939Dcm_CommonContext.processor = J1939Dcm_GetProcessorByPgn(pgn);
                J1939Dcm_CommonContext.phase = J1939DCM_PHASE_RECEIVED;
                SchM_Exit_J1939Dcm_MessageContext();
            }
        }
        else
        {
            /*node-channel is off-line*/
        }
    }
#else
    J1939Dcm_UNUSED(RxPduId);
    J1939Dcm_UNUSED(PduInfoPtr);
#endif /*J1939DCM_DM07_SUPPORT == STD_ON   \
        || J1939DCM_DM13_SUPPORT == STD_ON \
        || J1939DCM_DM14_SUPPORT == STD_ON \
        || J1939DCM_DM17_SUPPORT == STD_ON*/
}
#define J1939DCM_STOP_SEC_RXINDICATION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_TXCONFIRMATION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"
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
J1939Dcm_TxConfirmation(PduIdType TxPduId)
{
    uint32 pgn;
#if (J1939DCM_DM35_SUPPORT == STD_ON)
    uint8 node;
    uint8 chnlIdx;
#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    boolean chkRes;
    chkRes = J1939Dcm_ChkTxConfParam(TxPduId);
    if ((boolean)TRUE == chkRes)
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {  /*DEV error free*/
        pgn = J1939Dcm_DMTxPduCfg[TxPduId].dmSID;
#if (J1939DCM_DM01_SUPPORT == STD_ON)
        /*check context state according to the PGN*/
        if (J1939DCM_PGN_DM01 == pgn)
        {
            /*DM01 PG confirmed, handle it with the DM01 conditions*/
            if (J1939DCM_DM01_BUF_FREE != J1939Dcm_DM01Context.bufState)
            {
                J1939Dcm_DM01Confirmation(TxPduId);
            }
        }
        else
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/
#if (J1939DCM_DM35_SUPPORT == STD_ON)
            if (J1939DCM_PGN_DM35 == pgn)
        {
            node = J1939Dcm_DMTxPduCfg[TxPduId].node;
            chnlIdx = J1939Dcm_DMTxPduCfg[TxPduId].channel;
            /*DM35 PG confirmed, handle it with the DM35 conditions*/
            if (J1939DCM_DM35_BUF_FREE != J1939Dcm_DM35Context[node][chnlIdx].bufState)
            {
                J1939Dcm_DM35Confirmation(TxPduId);
            }
        }
        else
#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/
        {
            /*handle common context PG transmitting confirmation. checking the
             * context is waiting for a confirmation or not*/
            SchM_Enter_J1939Dcm_MessageContext();
            if ((J1939DCM_COMM_BUF_FREE != J1939Dcm_CommonContext.bufState)
                && (J1939DCM_PHASE_RESPONSE == J1939Dcm_CommonContext.phase)
                && (TxPduId == J1939Dcm_CommonContext.msgContext.txPduId))
            {
                /*release the common buffer and context*/
                J1939Dcm_InitCommonContext();
            }
            SchM_Exit_J1939Dcm_MessageContext();
        }
        /*Check node-channel state after confirmation*/
        if (J1939DCM_STATE_OFFLINE
            == J1939Dcm_NodeChannelState[J1939Dcm_DMTxPduCfg[TxPduId].node][J1939Dcm_DMTxPduCfg[TxPduId].channel])
        {
            /*report DET error*/
            (void)Det_ReportRuntimeError(
                J1939DCM_MODULE_ID,
                J1939DCM_INSTANCE_ID,
                J1939DCM_SERVICE_ID_TXCONFIRMATION,
                J1939DCM_E_INVALID_STATE);
        }
    }
}
#define J1939DCM_STOP_SEC_TXCONFIRMATION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_STARTOFRECEPTION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"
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
    P2VAR(PduLengthType, AUTOMATIC, J1939DCM_APPL_DATA) bufferSizePtr) /* PRQA S 3673 */ /* VL_J1939Dcm_3673 */
{
    BufReq_ReturnType result = BUFREQ_E_NOT_OK;
#if ((J1939DCM_DM16_SUPPORT == STD_ON) || (J1939DCM_DM18_SUPPORT == STD_ON))
    uint8 node;
    uint8 chnlIdx;
    uint32 pgn;
    uint8 metaLen;
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    if ((boolean)FALSE == J1939Dcm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_STARTOFRECEPTION,
            J1939DCM_E_UNINIT);
    }
    else if (J1939DCM_RX_PDU_NUMBER_MAX <= id)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_STARTOFRECEPTION,
            J1939DCM_E_INVALID_PDU_SDU_ID);
    }
    else if (
        (J1939Dcm_DMRxPduCfg[id].node >= J1939DCM_NODE_NUMBER_MAX)
        || (J1939DCM_CONST_NUMBER_8 >= J1939Dcm_DMRxPduCfg[id].dmMaxLen))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_STARTOFRECEPTION,
            J1939DCM_E_INVALID_STATE);
    }
    else if ((NULL_PTR == bufferSizePtr) || ((J1939Dcm_DMRxPduCfg[id].metaLen > 0u) && (NULL_PTR == info->MetaDataPtr)))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_STARTOFRECEPTION,
            J1939DCM_E_PARAM_POINTER);
    }
    else
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {  /*DEV error free*/
        if (TpSduLength > J1939DCM_COMMON_BUFFER_SIZE)
        {
            /*requested buffer too big*/
            result = BUFREQ_E_OVFL;
        }
        else
        {
            /*check node-channel state*/
            node = J1939Dcm_DMRxPduCfg[id].node;
            chnlIdx = J1939Dcm_DMRxPduCfg[id].channel;
            pgn = J1939Dcm_DMRxPduCfg[id].dmSID;
            metaLen = J1939Dcm_DMRxPduCfg[id].metaLen;
            if (J1939DCM_STATE_ONLINE == J1939Dcm_NodeChannelState[node][chnlIdx])
            {
                /*check common buffer state*/
                if (J1939DCM_COMM_BUF_FREE == J1939Dcm_CommonContext.bufState)
                {
                    SchM_Enter_J1939Dcm_MessageContext();
                    /*occupied common buffer for this DM*/
                    J1939Dcm_CommonContext.bufState = J1939DCM_COMM_BUF_TP;
                    J1939Dcm_CommonContext.msgContext.sa = info->MetaDataPtr[J1939DCM_META_DATA_SA_OFFSET];
                    if (metaLen >= J1939DCM_META_DATA_DONT_OFFSET)
                    {
                        J1939Dcm_CommonContext.msgContext.da = info->MetaDataPtr[J1939DCM_META_DATA_DA_OFFSET];
                    }
                    else
                    {
                        J1939Dcm_CommonContext.msgContext.da = J1939DCM_ADDRESS_GLOBAL;
                    }
                    if (metaLen == J1939DCM_META_DATA_LEN_MAX)
                    {
                        J1939Dcm_CommonContext.msgContext.priorioty =
                            (uint8)(info->MetaDataPtr[J1939DCM_META_DATA_PRI_OFFSET] >> J1939DCM_META_DATA_PRI_SHIFT);
                    }
                    J1939Dcm_CommonContext.msgContext.chnlIdx = chnlIdx;
                    J1939Dcm_CommonContext.msgContext.node = node;
                    J1939Dcm_CommonContext.msgContext.pgn = pgn;
                    J1939Dcm_CommonContext.msgContext.rxPduId = id;
                    J1939Dcm_CommonContext.msgContext.bufOffset = 0;
                    J1939Dcm_CommonContext.dataLength = TpSduLength;
                    J1939Dcm_CommonContext.processor = J1939Dcm_GetProcessorByPgn(pgn);
                    J1939Dcm_CommonContext.phase = J1939DCM_PHASE_RECEIVING;
                    SchM_Exit_J1939Dcm_MessageContext();
                    *bufferSizePtr = J1939DCM_COMMON_BUFFER_SIZE;
                    result = BUFREQ_OK;
                }
            }
            else
            {
                /*node-channel is off-line*/
            }
        }
    }
#else
    (void)id;
    (void)info;
    (void)TpSduLength;
    (void)bufferSizePtr;
#endif /*J1939DCM_DM16_SUPPORT == STD_ON || J1939DCM_DM18_SUPPORT == STD_ON*/
    return result;
}
#define J1939DCM_STOP_SEC_STARTOFRECEPTION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_COPYRXDATA_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"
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
    P2VAR(PduLengthType, AUTOMATIC, J1939DCM_APPL_DATA) bufferSizePtr) /* PRQA S 3673 */ /* VL_J1939Dcm_3673 */
{
    BufReq_ReturnType result = BUFREQ_E_NOT_OK;
#if ((J1939DCM_DM16_SUPPORT == STD_ON) || (J1939DCM_DM18_SUPPORT == STD_ON))
    uint8 node;
    uint8 chnlIdx;
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    if ((boolean)FALSE == J1939Dcm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_COPYRXDATA,
            J1939DCM_E_UNINIT);
    }
    else if (J1939DCM_RX_PDU_NUMBER_MAX <= id)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_COPYRXDATA,
            J1939DCM_E_INVALID_PDU_SDU_ID);
    }
    else if (
        (J1939Dcm_DMRxPduCfg[id].node >= J1939DCM_NODE_NUMBER_MAX)
        || (J1939DCM_CONST_NUMBER_8 >= J1939Dcm_DMRxPduCfg[id].dmMaxLen))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_COPYRXDATA,
            J1939DCM_E_INVALID_STATE);
    }
    else if (
        (NULL_PTR == bufferSizePtr) || (NULL_PTR == info) || ((info->SduLength > 0u) && (NULL_PTR == info->SduDataPtr)))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_COPYRXDATA,
            J1939DCM_E_PARAM_POINTER);
    }
    else
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {  /*DEV error free*/
        /*check node-channel state*/
        node = J1939Dcm_DMRxPduCfg[id].node;
        chnlIdx = J1939Dcm_DMRxPduCfg[id].channel;
        if (J1939DCM_STATE_ONLINE == J1939Dcm_NodeChannelState[node][chnlIdx])
        {
            /*check common buffer state*/
            SchM_Enter_J1939Dcm_MessageContext();
            if ((J1939DCM_COMM_BUF_TP == J1939Dcm_CommonContext.bufState)
                && (J1939DCM_PHASE_RECEIVING == J1939Dcm_CommonContext.phase)
                && (id == J1939Dcm_CommonContext.msgContext.rxPduId))
            {
                if (0 != info->SduLength)
                {
                    /*copy received data to common buffer*/
                    J1939Dcm_MemCpy(
                        J1939Dcm_CommonContext.msgContext.bufferPtr + J1939Dcm_CommonContext.msgContext.bufOffset,
                        info->SduDataPtr,
                        info->SduLength);
                    J1939Dcm_CommonContext.msgContext.bufOffset =
                        J1939Dcm_CommonContext.msgContext.bufOffset + info->SduLength;
                }
                /*remain data length to receive*/
                *bufferSizePtr = J1939DCM_COMMON_BUFFER_SIZE - J1939Dcm_CommonContext.msgContext.bufOffset;
                result = BUFREQ_OK;
            }
            SchM_Exit_J1939Dcm_MessageContext();
        }
    }
#else
    (void)id;
    (void)info;
    (void)bufferSizePtr;
#endif /*J1939DCM_DM16_SUPPORT == STD_ON || J1939DCM_DM18_SUPPORT == STD_ON*/
    return result;
}
#define J1939DCM_STOP_SEC_COPYRXDATA_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_TPRXINDICATION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"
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
J1939Dcm_TpRxIndication(PduIdType id, Std_ReturnType result)
{
#if ((J1939DCM_DM16_SUPPORT == STD_ON) || (J1939DCM_DM18_SUPPORT == STD_ON))
    uint8 node;
    uint8 chnlIdx;
    boolean success = FALSE;
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    if ((boolean)FALSE == J1939Dcm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_TPRXINDICATION,
            J1939DCM_E_UNINIT);
    }
    else if (
        (J1939DCM_RX_PDU_NUMBER_MAX <= id) || (J1939Dcm_DMRxPduCfg[id].node >= J1939DCM_NODE_NUMBER_MAX)
        || (J1939DCM_CONST_NUMBER_8 >= J1939Dcm_DMRxPduCfg[id].dmMaxLen))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_TPRXINDICATION,
            J1939DCM_E_INVALID_PDU_SDU_ID);
    }
    else
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {  /*DEV error free*/
        /*check node-channel state*/
        node = J1939Dcm_DMRxPduCfg[id].node;
        chnlIdx = J1939Dcm_DMRxPduCfg[id].channel;
        if (J1939DCM_STATE_ONLINE == J1939Dcm_NodeChannelState[node][chnlIdx])
        {
            /*check common buffer state*/
            SchM_Enter_J1939Dcm_MessageContext();
            if ((J1939DCM_COMM_BUF_TP == J1939Dcm_CommonContext.bufState)
                && (J1939DCM_PHASE_RECEIVING == J1939Dcm_CommonContext.phase)
                && (id == J1939Dcm_CommonContext.msgContext.rxPduId))
            {
                if (E_OK == result)
                {
                    /*receiving successful*/
                    J1939Dcm_CommonContext.phase = J1939DCM_PHASE_RECEIVED;
                    success = TRUE;
                }
            }
            SchM_Exit_J1939Dcm_MessageContext();
        }
        if ((boolean)FALSE == success)
        {
            /*release common buffer occupied by this DM*/
            SchM_Enter_J1939Dcm_MessageContext();
            if ((J1939DCM_COMM_BUF_TP == J1939Dcm_CommonContext.bufState)
                && (J1939DCM_PHASE_RECEIVING == J1939Dcm_CommonContext.phase)
                && (id == J1939Dcm_CommonContext.msgContext.rxPduId))
            {
                /*receiving aborted*/
                J1939Dcm_InitCommonContext();
            }
            SchM_Exit_J1939Dcm_MessageContext();
        }
    }
#else
    (void)id;
    (void)result;
#endif /*J1939DCM_DM16_SUPPORT == STD_ON || J1939DCM_DM18_SUPPORT == STD_ON*/
}
#define J1939DCM_STOP_SEC_TPRXINDICATION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_COPYTXDATA_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"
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
    P2VAR(PduLengthType, AUTOMATIC, J1939DCM_APPL_DATA) availableDataPtr)
{
    BufReq_ReturnType result = BUFREQ_E_NOT_OK;
    Std_ReturnType detCheck;
    uint8 node;
    uint8 chnlIdx;
    uint32 pgn;
    J1939Dcm_MsgContextType* msgContextPtr = NULL_PTR;
#if (J1939DCM_DM35_SUPPORT == STD_ON)
    const J1939Dcm_DM35StatusType* DM35StatusPtr = NULL_PTR;
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
    PduLengthType totalLen = 0;
    boolean toContinue = FALSE;
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    detCheck = J1939Dcm_CheckCopyTxData(id, info, availableDataPtr);
    if ((Std_ReturnType)E_OK == detCheck)
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {  /*DEV error free*/
        /*get node-channel information for the PDUID*/
        node = J1939Dcm_DMTxPduCfg[id].node;
        chnlIdx = J1939Dcm_DMTxPduCfg[id].channel;
        pgn = J1939Dcm_DMTxPduCfg[id].dmSID;
        /*check node-channel state*/
        if (J1939DCM_STATE_ONLINE == J1939Dcm_NodeChannelState[node][chnlIdx])
        {
#if (J1939DCM_DM35_SUPPORT == STD_ON)
            DM35StatusPtr = &(J1939Dcm_DM35Context[node][chnlIdx]);
#endif      /* J1939DCM_DM35_SUPPORT == STD_ON */
            /*check if the context if the context is transmitting the PGN*/
#if (J1939DCM_DM01_SUPPORT == STD_ON)
            /*check DM01 context is transmitting DM01 message*/
            if ((J1939DCM_PGN_DM01 == pgn) && (J1939DCM_DM01_BUF_FREE != J1939Dcm_DM01Context.bufState)
                && (J1939DCM_PHASE_RESPONSE == J1939Dcm_DM01Context.phase)
                && (id == J1939Dcm_DM01Context.msgContext.txPduId))
            {
                toContinue = TRUE;
                totalLen = J1939Dcm_DM01Context.dataLength;
                msgContextPtr = &(J1939Dcm_DM01Context.msgContext);
            }
            else
#endif /* J1939DCM_DM01_SUPPORT == STD_ON */
#if (J1939DCM_DM35_SUPPORT == STD_ON)
                /*check DM35 context is transmitting DM35 message*/
                if ((J1939DCM_PGN_DM35 == pgn) && (J1939DCM_DM35_BUF_FREE != DM35StatusPtr->bufState)
                    && (J1939DCM_PHASE_RESPONSE == DM35StatusPtr->phase) && (id == DM35StatusPtr->msgContext.txPduId))
                {
                    toContinue = TRUE;
                    totalLen = DM35StatusPtr->dataLength;
                    msgContextPtr = &(J1939Dcm_DM35Context[node][chnlIdx].msgContext);
                }
                else
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
                    if (((J1939DCM_PGN_DM01 != pgn) && (J1939DCM_PGN_DM35 != pgn))
                        && (J1939DCM_COMM_BUF_FREE != J1939Dcm_CommonContext.bufState)
                        && (J1939DCM_PHASE_RESPONSE == J1939Dcm_CommonContext.phase)
                        && (id == J1939Dcm_CommonContext.msgContext.txPduId))
                    {
                        /*check if the common buffer context is transmitting this PGN*/
                        toContinue = TRUE;
                        totalLen = J1939Dcm_CommonContext.dataLength;
                        msgContextPtr = &(J1939Dcm_CommonContext.msgContext);
                    }
                    else
                    {
                        /*report DET error*/
                        (void)Det_ReportRuntimeError(
                            J1939DCM_MODULE_ID,
                            J1939DCM_INSTANCE_ID,
                            J1939DCM_SERVICE_ID_COPYTXDATA,
                            J1939DCM_E_INVALID_STATE);
                    }
            if ((boolean)TRUE == toContinue)
            {
                /*handle TX data according parameter data*/
                if ((info->SduLength == 0u) && (NULL_PTR == retry))
                {
                    /*query the current amount of available data*/
                    *availableDataPtr = totalLen - msgContextPtr->bufOffset;
                    result = BUFREQ_OK;
                }
                else if (info->SduLength > 0u)
                {
                    if ((NULL_PTR != retry) && (TP_DATARETRY == retry->TpDataState))
                    {
                        if (retry->TxTpDataCnt <= (msgContextPtr->bufOffset - msgContextPtr->retryStart))
                        {
                            SchM_Enter_J1939Dcm_MessageContext();
                            /*retransmit data according to the retry parameters*/
                            msgContextPtr->bufOffset = msgContextPtr->bufOffset - retry->TxTpDataCnt;
                            J1939Dcm_MemCpy(
                                info->SduDataPtr,
                                &(msgContextPtr->bufferPtr[msgContextPtr->bufOffset]),
                                (uint16)info->SduLength);
                            msgContextPtr->bufOffset = msgContextPtr->bufOffset + info->SduLength;
                            *availableDataPtr = totalLen - msgContextPtr->bufOffset;
                            SchM_Exit_J1939Dcm_MessageContext();
                            result = BUFREQ_OK;
                        }
                    } /*End of retransmit*/
                    else
                    {
                        SchM_Enter_J1939Dcm_MessageContext();
                        /*copy TX data to OUT parameter*/
                        if (((NULL_PTR == retry) || (TP_DATACONF == retry->TpDataState))
                            && (info->SduLength <= (totalLen - msgContextPtr->bufOffset)))
                        {
                            /*move retry start position*/
                            msgContextPtr->retryStart = msgContextPtr->bufOffset;
                        }

                        /*copy TX data by requested*/
                        if (info->SduLength > (totalLen - msgContextPtr->bufOffset))
                        {
                            /*not enough transmit data is available*/
                            result = BUFREQ_E_BUSY;
                        }
                        else
                        {
                            J1939Dcm_MemCpy(
                                info->SduDataPtr,
                                &(msgContextPtr->bufferPtr[msgContextPtr->bufOffset]),
                                (uint16)info->SduLength);
                            msgContextPtr->bufOffset = msgContextPtr->bufOffset + info->SduLength;
                            *availableDataPtr = totalLen - msgContextPtr->bufOffset;
                            result = BUFREQ_OK;
                        }
                        SchM_Exit_J1939Dcm_MessageContext();
                    } /*End of normal transmit*/
                }
                else
                { /*info->SduLength == 0, retry not null*/
                    /*retry state change indication*/
                    if (TP_DATACONF == retry->TpDataState)
                    {
                        SchM_Enter_J1939Dcm_MessageContext();
                        /*move retry start position*/
                        msgContextPtr->retryStart = msgContextPtr->bufOffset;
                        SchM_Exit_J1939Dcm_MessageContext();
                        result = BUFREQ_OK;
                    }
                }
            }
        }
    }
    return result;
}
#define J1939DCM_STOP_SEC_COPYTXDATA_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_TPTXCONFIRMATION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"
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
J1939Dcm_TpTxConfirmation(PduIdType id, Std_ReturnType result)
{
    uint32 pgn;
#if (J1939DCM_DM35_SUPPORT == STD_ON)
    uint8 node;
    uint8 chnlIdx;
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    if ((boolean)FALSE == J1939Dcm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_TPTXCONFIRMATION,
            J1939DCM_E_UNINIT);
    }
    else if (J1939DCM_TX_PDU_NUMBER_MAX <= id)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_TPTXCONFIRMATION,
            J1939DCM_E_INVALID_PDU_SDU_ID);
    }
    else if (
        (J1939Dcm_DMTxPduCfg[id].node >= J1939DCM_NODE_NUMBER_MAX)
        || (J1939Dcm_DMTxPduCfg[id].dmMaxLen <= J1939DCM_CONST_NUMBER_8))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_TPTXCONFIRMATION,
            J1939DCM_E_INVALID_STATE);
    }
    else
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    {  /*DEV error free*/
        pgn = J1939Dcm_DMTxPduCfg[id].dmSID;
#if (J1939DCM_DM01_SUPPORT == STD_ON)
        /*check context state according to the PGN*/
        if (J1939DCM_PGN_DM01 == pgn)
        {
            /*DM01 PG confirmed, handle it with the DM01 conditions*/
            if (J1939DCM_DM01_BUF_FREE != J1939Dcm_DM01Context.bufState)
            {
                J1939Dcm_DM01Confirmation(id);
            }
        }
        else
#endif /* J1939DCM_DM01_SUPPORT == STD_ON */
#if (J1939DCM_DM35_SUPPORT == STD_ON)
            if (J1939DCM_PGN_DM35 == pgn)
        {
            node = J1939Dcm_DMTxPduCfg[id].node;
            chnlIdx = J1939Dcm_DMTxPduCfg[id].channel;
            /*DM35 PG confirmed, handle it with the DM35 conditions*/
            if (J1939DCM_DM35_BUF_FREE != J1939Dcm_DM35Context[node][chnlIdx].bufState)
            {
                J1939Dcm_DM35Confirmation(id);
            }
        }
        else
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
        {
            /*handle common context PG transmitting confirmation. checking the
             * context is waiting for a confirmation or not*/
            if ((J1939DCM_COMM_BUF_FREE != J1939Dcm_CommonContext.bufState)
                && (J1939DCM_PHASE_RESPONSE == J1939Dcm_CommonContext.phase)
                && (id == J1939Dcm_CommonContext.msgContext.txPduId))
            {
                SchM_Enter_J1939Dcm_MessageContext();
                /*release the common buffer and context*/
                J1939Dcm_InitCommonContext();
                SchM_Exit_J1939Dcm_MessageContext();
            }
            else
            {
                /*report DET error*/
                (void)Det_ReportRuntimeError(
                    J1939DCM_MODULE_ID,
                    J1939DCM_INSTANCE_ID,
                    J1939DCM_SERVICE_ID_TPTXCONFIRMATION,
                    J1939DCM_E_INVALID_STATE);
            }
        }
        /*result not used, use it to avoid MISRA warning*/
        (void)result;
    }
}
#define J1939DCM_STOP_SEC_TPTXCONFIRMATION_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"

#if (J1939DCM_DM01_SUPPORT == STD_ON)
#define J1939DCM_START_SEC_DEMTRIGGERONDTCSTATUS_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"
/**
 * Trigger for DM01 message that a DTC status change has happened.
 * Service ID: 0x0a
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): DTC, Diagnostic Trouble Code in UDS format
 *     ClientId, DemClientId value that references the fault memory assigned to the DTC.
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_DEMTRIGGERONDTCSTATUS_CODE)
J1939Dcm_DemTriggerOnDTCStatus(uint32 DTC, uint8 ClientId)
{
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    boolean isNodeValid;
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
    uint8 nodeIdx;
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
    if ((boolean)FALSE == J1939Dcm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_DEMTRIGERONDTCSTATUS,
            J1939DCM_E_UNINIT);
    }
    else
    {
        /*get the index of the node*/
        nodeIdx = J1939Dcm_GetIdxOfNode(ClientId);
        /*check the node validity, only if DM01 supported in this node*/
        isNodeValid = J1939Dcm_CheckNodeDM01(nodeIdx);
        if ((boolean)FALSE == isNodeValid)
        {
            /*report DET error*/
            (void)Det_ReportError(
                J1939DCM_MODULE_ID,
                J1939DCM_INSTANCE_ID,
                J1939DCM_SERVICE_ID_DEMTRIGERONDTCSTATUS,
                J1939DCM_E_INVALID_NODE);
        }
        else
        {
#else
    /*get the index of the node*/
    nodeIdx = J1939Dcm_GetIdxOfNode(ClientId);
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
            SchM_Enter_J1939Dcm_MessageContext();
            /*check the DEM trigger time interval to make sure no more than once DTC
             * status trigger happened in one second*/
            if (J1939Dcm_DM01Context.triggerInterval == 0u)
            {
                /*no DTC status trigger happened yet or one second expired since last*/
                J1939Dcm_DM01Context.triggerDTC = DTC;
                J1939Dcm_DM01Context.triggerInterval = J1939Dcm_TimeoutOneSecond;
                J1939Dcm_DM01Context.triggerNode = nodeIdx;
                J1939Dcm_DM01Context.triggered = TRUE;
            }
            SchM_Exit_J1939Dcm_MessageContext();
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
        }
    }
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
}
#define J1939DCM_STOP_SEC_DEMTRIGGERONDTCSTATUS_CALLBACK_CODE
#include "J1939Dcm_MemMap.h"
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/

#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*copy memory */
static FUNC(void, J1939DCM_CODE) J1939Dcm_MemCpy(
    P2VAR(uint8, AUTOMATIC, AUTOMATIC) destPtr,
    P2CONST(uint8, AUTOMATIC, AUTOMATIC) srcPtr,
    uint16 dataLen)
{
    uint16 lDataLen = dataLen;
    while (lDataLen > 0u)
    {
        lDataLen--;
        destPtr[lDataLen] = srcPtr[lDataLen];
    }
}

/*notify the J1939DCM DMx specific job process done*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalProcessDone(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
    J1939Rm_AckCode ackCode,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
    J1939Dcm_MessageType msg_type)
{
#if ((J1939DCM_DM01_SUPPORT == STD_OFF) && (J1939DCM_DM35_SUPPORT == STD_OFF))
    J1939Dcm_UNUSED(msgContext);
#endif
    if (J1939DCM_COMMON_MSG == msg_type)
    {
        SchM_Enter_J1939Dcm_MessageContext();
        if ((J1939DCM_COMM_BUF_FREE != J1939Dcm_CommonContext.bufState)
            && (J1939DCM_PHASE_PROCESSING == J1939Dcm_CommonContext.phase))
        {
            /*processing normal completed, move to next step: transmitting*/
            J1939Dcm_CommonContext.phase = J1939DCM_PHASE_PROCESS_DONE;
#if (J1939DCM_DM13_SUPPORT == STD_ON)
            if (J1939DCM_PGN_DM13 == J1939Dcm_CommonContext.msgContext.pgn)
            {
                /*no data transmit for DM13, release the context and buffer*/
                J1939Dcm_InitCommonContext();
            }
#endif /*J1939DCM_DM13_SUPPORT == STD_ON*/
        }
        SchM_Exit_J1939Dcm_MessageContext();
    }
#if (J1939DCM_DM01_SUPPORT == STD_ON)
else if (J1939DCM_DM01_MSG == msg_type)
    {
        if ((J1939DCM_DM01_BUF_FREE != J1939Dcm_DM01Context.bufState)
            && (J1939DCM_PHASE_PROCESSING == J1939Dcm_DM01Context.phase))
        {
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_OFF)
                SchM_Enter_J1939Dcm_MessageContext();
                /*processing normal completed, move to next step: transmitting*/
                J1939Dcm_DM01Context.phase = J1939DCM_PHASE_PROCESS_DONE;
                SchM_Exit_J1939Dcm_MessageContext();
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
            if (J1939RM_ACK_POSITIVE == ackCode)
            {
                SchM_Enter_J1939Dcm_MessageContext();
                /*processing normal completed, move to next step: transmitting*/
                J1939Dcm_DM01Context.phase = J1939DCM_PHASE_PROCESS_DONE;
                SchM_Exit_J1939Dcm_MessageContext();
            }
            else if (J1939DCM_DM01_BUF_REQUEST == J1939Dcm_DM01Context.bufState)
            {
                /*Send NACK for DM01 request*/
                J1939Dcm_InternalSendACK(msgContext, ackCode, J1939DCM_DM01_MSG);
            }
            else

            {
                SchM_Enter_J1939Dcm_MessageContext();
                /*error happened when process for period or trigger, no transmitting
                 * and move to next node-channel*/
                J1939Dcm_DM01Context.phase = J1939DCM_PHASE_RESPONSE_CONFIRMED;
                SchM_Exit_J1939Dcm_MessageContext();
            }
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
        }
    }
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/
#if (J1939DCM_DM35_SUPPORT == STD_ON)
    else if (J1939DCM_DM35_MSG == msg_type)
    {
        if ((J1939DCM_DM35_BUF_FREE != J1939Dcm_DM35Context[msgContext->node][msgContext->chnlIdx].bufState)
            && (J1939DCM_PHASE_PROCESSING == J1939Dcm_DM35Context[msgContext->node][msgContext->chnlIdx].phase))
        {
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
            if (J1939RM_ACK_POSITIVE == ackCode)
            {
                SchM_Enter_J1939Dcm_MessageContext();
                /*processing normal completed, move to next step: transmitting*/
                J1939Dcm_DM35Context[msgContext->node][msgContext->chnlIdx].phase = J1939DCM_PHASE_PROCESS_DONE;
                SchM_Exit_J1939Dcm_MessageContext();
            }
            else if (J1939DCM_DM35_BUF_REQUEST == J1939Dcm_DM35Context[msgContext->node][msgContext->chnlIdx].bufState)
            {
                /*Send NACK for DM35 request*/
                J1939Dcm_InternalSendACK(msgContext, ackCode, J1939DCM_DM35_MSG);
            }
            else
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
            {
                SchM_Enter_J1939Dcm_MessageContext();
                /*error happened when process for period or trigger, no transmitting and move to next node-channel*/
                J1939Dcm_DM35Context[msgContext->node][msgContext->chnlIdx].phase = J1939DCM_PHASE_RESPONSE_CONFIRMED;
                SchM_Exit_J1939Dcm_MessageContext();
            }
        }
    }
#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/
    else
    {
        /* do nothing */
    }
}

/*Send DMx specific ACK */
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalSendACK(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
    J1939Rm_AckCode ackCode,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
    J1939Dcm_MessageType msg_type)
{
#if (J1939DCM_DM35_SUPPORT == STD_ON)
    P2VAR(J1939Dcm_DM35StatusType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
    DM35StatusPtr;
#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/
    if (J1939DCM_COMMON_MSG == msg_type)
    {
        if ((J1939DCM_COMM_BUF_REQUEST == J1939Dcm_CommonContext.bufState)
            && ((J1939DCM_PHASE_PROCESSING == J1939Dcm_CommonContext.phase)
                || (J1939DCM_PHASE_PROCESS_DONE == J1939Dcm_CommonContext.phase)))
        {
            if (J1939DCM_ADDRESS_GLOBAL != msgContext->da)
            {
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
#if ((defined(J1939RM_SUPPORT_ACK_TRANSMISSION)) && (J1939RM_SUPPORT_ACK_TRANSMISSION == STD_ON))
                /*send ACK PG with ackCode*/
                (void)J1939Rm_SendAck(
                    J1939Dcm_PBCfgPtr->nodeCfg[msgContext->node].userId,
                    J1939Dcm_PBCfgPtr->comMChnlRef[msgContext->chnlIdx],
                    msgContext->pgn,
                    NULL_PTR,
                    ackCode,
                    msgContext->sa,
                    msgContext->priorioty,
                    FALSE);
#endif
#endif /* J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON */
            }
            SchM_Enter_J1939Dcm_MessageContext();
            /*release context and buffer*/
            J1939Dcm_InitCommonContext();
            SchM_Exit_J1939Dcm_MessageContext();
        }
    }
#if (J1939DCM_DM01_SUPPORT == STD_ON)
    else if (J1939DCM_DM01_MSG == msg_type)
    {
        if ((J1939DCM_DM01_BUF_REQUEST == J1939Dcm_DM01Context.bufState)
            && ((J1939DCM_PHASE_PROCESSING == J1939Dcm_DM01Context.phase)
                || (J1939DCM_PHASE_PROCESS_DONE == J1939Dcm_DM01Context.phase)))
        {
            if (J1939DCM_ADDRESS_GLOBAL != msgContext->da)
            {
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
#if ((defined(J1939RM_SUPPORT_ACK_TRANSMISSION)) && (J1939RM_SUPPORT_ACK_TRANSMISSION == STD_ON))
                /*send ACK PG with ackCode*/
                (void)J1939Rm_SendAck(
                    J1939Dcm_PBCfgPtr->nodeCfg[msgContext->node].userId,
                    J1939Dcm_PBCfgPtr->comMChnlRef[msgContext->chnlIdx],
                    msgContext->pgn,
                    NULL_PTR,
                    ackCode,
                    msgContext->sa,
                    msgContext->priorioty,
                    FALSE);
#endif
#endif /* J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON */
            }
            SchM_Enter_J1939Dcm_MessageContext();
            /*release buffer and update context state*/
            J1939Dcm_DM01Context.bufState = J1939DCM_DM01_BUF_FREE;
            J1939Dcm_DM01Context.phase = J1939DCM_PHASE_IDLE;
            J1939Dcm_InitMessageContext(msgContext, J1939DCM_DM01_MSG);
            SchM_Exit_J1939Dcm_MessageContext();
        }
    }
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/
#if (J1939DCM_DM35_SUPPORT == STD_ON)
    else if (J1939DCM_DM35_MSG == msg_type)
    {
        DM35StatusPtr = &(J1939Dcm_DM35Context[msgContext->node][msgContext->chnlIdx]);
        if ((J1939DCM_DM35_BUF_REQUEST == DM35StatusPtr->bufState)
            && ((J1939DCM_PHASE_PROCESSING == DM35StatusPtr->phase)
                || (J1939DCM_PHASE_PROCESS_DONE == DM35StatusPtr->phase)))
        {
            if (J1939DCM_ADDRESS_GLOBAL != msgContext->da)
            {
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
#if ((defined(J1939RM_SUPPORT_ACK_TRANSMISSION)) && (J1939RM_SUPPORT_ACK_TRANSMISSION == STD_ON))
                /*send ACK PG with ackCode*/
                (void)J1939Rm_SendAck(
                    J1939Dcm_PBCfgPtr->nodeCfg[msgContext->node].userId,
                    J1939Dcm_PBCfgPtr->comMChnlRef[msgContext->chnlIdx],
                    msgContext->pgn,
                    NULL_PTR,
                    ackCode,
                    msgContext->sa,
                    msgContext->priorioty,
                    FALSE);
#endif
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
            }
            SchM_Enter_J1939Dcm_MessageContext();
            /*release buffer and update context state*/
            DM35StatusPtr->bufState = J1939DCM_DM35_BUF_FREE;
            DM35StatusPtr->phase = J1939DCM_PHASE_IDLE;
            J1939Dcm_InitMessageContext(msgContext, J1939DCM_DM35_MSG);
            SchM_Exit_J1939Dcm_MessageContext();
        }
    }
#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/
    else
    {
        /* do nothing */
    }
#if ((J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM35_SUPPORT == STD_ON))
    SchM_Enter_J1939Dcm_MessageContext();
    /*release DEM operation*/
    J1939Dcm_DemRunning = FALSE;
    SchM_Exit_J1939Dcm_MessageContext();
#endif /* J1939DCM_DM01_SUPPORT == STD_ON || J1939DCM_DM35_SUPPORT == STD_ON */
}

/*get node index by the specified address*/
FUNC(uint8, J1939DCM_CODE)
J1939Dcm_GetNodeIdxByAddress(uint8 da)
{
    uint8 result = J1939DCM_CONST_NUMBER_255;
    uint8 nodeIdx;
    boolean found = FALSE;
    uint8 index;
    for (index = 0; ((boolean)FALSE == found) && (index < J1939DCM_NODE_NUMBER_MAX); index++)
    {
        if (J1939Dcm_PBCfgPtr->nodeCfg[index].address == da)
        {
            nodeIdx = index;
            found = TRUE;
        }
    }
    if ((boolean)TRUE == found)
    {
        found = FALSE;
        /*check the node is used*/
        for (index = 0; ((boolean)FALSE == found) && (index < J1939DCM_CHANNEL_NUMBER_MAX); index++)
        {
            if ((boolean)TRUE == J1939Dcm_NodeChannelRef[nodeIdx][index])
            {
                found = TRUE;
                result = nodeIdx;
            }
        }
    }
    return result;
}

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*Initialize node-channel state*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitNodeChannelState(void)
{
    uint8 nodeIdx;
    uint8 chnlIdx;
    for (nodeIdx = 0; nodeIdx < J1939DCM_NODE_NUMBER_MAX; nodeIdx++)
    {
        for (chnlIdx = 0; chnlIdx < J1939DCM_CHANNEL_NUMBER_MAX; chnlIdx++)
        {
            J1939Dcm_NodeChannelState[nodeIdx][chnlIdx] = J1939DCM_STATE_OFFLINE;
        }
    }
}

/*initialize or re-initialize message context*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitMessageContext(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) context,
    J1939Dcm_MessageType msg_type)
{
    context->bufOffset = 0;
    context->retryStart = 0;
    context->chnlIdx = J1939DCM_CONST_NUMBER_255;
    context->da = J1939DCM_ADDRESS_NULL;
    context->node = J1939DCM_CONST_NUMBER_255;
    context->pgn = 0;
    context->priorioty = J1939DCM_PGN_PRIORITY_DEFAULT;
    context->sa = J1939DCM_ADDRESS_NULL;
    context->rxPduId = J1939DCM_COMSTACK_PDUID_INVALID;
    context->txPduId = J1939DCM_COMSTACK_PDUID_INVALID;
    if (J1939DCM_COMMON_MSG == msg_type)
    {
        context->maxDtcAcquire = J1939DCM_MAX_DTC_ACQUIRE;
        context->bufferPtr = J1939Dcm_CommBuffer;
    }
#if (J1939DCM_DM01_SUPPORT == STD_ON)
    else if (J1939DCM_DM01_MSG == msg_type)
    {
        context->maxDtcAcquire = J1939DCM_DM01_DTC_NUMBER_MAX;
        context->bufferPtr = J1939Dcm_DM01Buffer;
    }
#endif /* J1939DCM_DM01_SUPPORT == STD_ON */
#if (J1939DCM_DM35_SUPPORT == STD_ON)
    else if (J1939DCM_DM35_MSG == msg_type)
    {
        context->maxDtcAcquire = J1939DCM_DM35_DTC_NUMBER_MAX;
        context->bufferPtr = J1939Dcm_DM35Buffer;
    }
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
    else
    {
        /*  do nothing */
    }
}

/*Initialize the message processing context*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitCommonContext(void)
{
    J1939Dcm_CommonContext.bufState = J1939DCM_COMM_BUF_FREE;
    J1939Dcm_CommonContext.dataLength = 0;
    J1939Dcm_CommonContext.phase = J1939DCM_PHASE_IDLE;
    J1939Dcm_CommonContext.processor = NULL_PTR;
    J1939Dcm_InitMessageContext(&(J1939Dcm_CommonContext.msgContext), J1939DCM_COMMON_MSG);
}

#if (J1939DCM_DM01_SUPPORT == STD_ON)
/*Initialize the DM01 processing context*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitDM01Context(void)
{
    J1939Dcm_DM01Context.bufState = J1939DCM_DM01_BUF_FREE;
    J1939Dcm_DM01Context.dataLength = 0;
    /*start one second periodic timer*/
    J1939Dcm_DM01Context.periodCounter = J1939Dcm_TimeoutOneSecond;
    J1939Dcm_DM01Context.periodExpired = FALSE;
    J1939Dcm_DM01Context.phase = J1939DCM_PHASE_IDLE;
    J1939Dcm_DM01Context.processor = J1939Dcm_GetProcessorByPgn(J1939DCM_PGN_DM01);
    J1939Dcm_DM01Context.triggerDTC = 0;
    J1939Dcm_DM01Context.triggerInterval = 0;
    J1939Dcm_DM01Context.triggerNode = J1939DCM_CONST_NUMBER_255;
    J1939Dcm_DM01Context.triggered = FALSE;
    J1939Dcm_InitMessageContext(&(J1939Dcm_DM01Context.msgContext), J1939DCM_DM01_MSG);
}
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/

#if (J1939DCM_DM35_SUPPORT == STD_ON)
/*Initialize the DM35 processing context*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitDM35Context(uint8 node, uint8 chnlIdx)
{
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
    msgcontextPtr;
    P2VAR(J1939Dcm_DM35StatusType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
    DM35StatusPtr;
    DM35StatusPtr = &(J1939Dcm_DM35Context[node][chnlIdx]);
    msgcontextPtr = &(J1939Dcm_DM35Context[node][chnlIdx].msgContext);
    DM35StatusPtr->bufState = J1939DCM_DM35_BUF_FREE;
    DM35StatusPtr->dataLength = 0u;
    DM35StatusPtr->periodCounter = 0u;
    DM35StatusPtr->periodExpired = FALSE;
    DM35StatusPtr->phase = J1939DCM_PHASE_IDLE;
    DM35StatusPtr->processor = J1939Dcm_GetProcessorByPgn(J1939DCM_PGN_DM35);
    DM35StatusPtr->triggered = FALSE;
    J1939Dcm_InitMessageContext(msgcontextPtr, J1939DCM_DM35_MSG);
}
static FUNC(void, J1939DCM_CODE) J1939Dcm_InitDM35AllContext(void)
{
    uint8 iloop, jloop;
    for (iloop = 0; iloop < J1939DCM_NODE_NUMBER_MAX; iloop++)
    {
        for (jloop = 0; jloop < J1939DCM_CHANNEL_NUMBER_MAX; jloop++)
        {
            J1939Dcm_InitDM35Context(iloop, jloop);
        }
    }
}
#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/

/*get channel index by channel handle*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_GetIdxOfChannel(NetworkHandleType channel)
{
    uint8 chnlIdx = J1939DCM_CONST_NUMBER_255;
    uint8 index;
    for (index = 0; (J1939DCM_CONST_NUMBER_255 == chnlIdx) && (index < J1939DCM_CHANNEL_NUMBER_MAX); index++)
    {
        if (J1939Dcm_PBCfgPtr->comMChnlRef[index] == channel)
        {
            chnlIdx = index;
        }
    }
    return chnlIdx;
}

/*get the index of node in J1939Dcm module by global node index*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_GetIdxOfNode(uint8 node)
{
    uint8 result = J1939DCM_CONST_NUMBER_255;
    uint8 nodeIdx;

    for (nodeIdx = 0; (J1939DCM_CONST_NUMBER_255 == result) && (nodeIdx < J1939DCM_NODE_NUMBER_MAX); nodeIdx++)
    {
        /*check if a local node is configured equal to the parameter*/
        if (node == J1939Dcm_PBCfgPtr->globalNode[nodeIdx])
        {
            result = nodeIdx;
        }
    }
    return result;
}

/*Get TXPDU index by node-channel and PGN*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_GetTxPduByNodeChannelPgn(uint8 node, uint8 chnlIdx, uint32 requestedPgn)
{
    uint8 index;
    uint8 result = J1939DCM_CONST_NUMBER_255;
    for (index = 0; (J1939DCM_CONST_NUMBER_255 == result) && (index < J1939DCM_TX_PDU_NUMBER_MAX); index++)
    {
        if ((J1939Dcm_DMTxPduCfg[index].channel == chnlIdx) && (J1939Dcm_DMTxPduCfg[index].node == node)
            && (J1939Dcm_DMTxPduCfg[index].dmSID == requestedPgn))
        {
            result = index;
        }
    }
    return result;
}

/*Handle common DM in main function*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleCommonDM(void)
{
    Std_ReturnType ret;
    J1939Dcm_DMxProcessorType dmProcessor = NULL_PTR;
    J1939Dcm_MsgContextType* msgcontextPtr = &(J1939Dcm_CommonContext.msgContext);
    if (J1939DCM_COMM_BUF_FREE != J1939Dcm_CommonContext.bufState)
    {
        switch (J1939Dcm_CommonContext.phase)
        {
        case J1939DCM_PHASE_RECEIVED:
            /*request or command received completed*/
#if ((J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM35_SUPPORT == STD_ON))
            if ((J1939DCM_PGN_DM13 == J1939Dcm_CommonContext.msgContext.pgn)
                || (J1939DCM_PGN_DM19 == J1939Dcm_CommonContext.msgContext.pgn)
                || ((boolean)FALSE == J1939Dcm_DemRunning))
#endif /*J1939DCM_DM01_SUPPORT == STD_ON || J1939DCM_DM35_SUPPORT == STD_ON*/
            {
                dmProcessor = J1939Dcm_CommonContext.processor;
#if ((J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM35_SUPPORT == STD_ON))
                if ((J1939DCM_PGN_DM13 != J1939Dcm_CommonContext.msgContext.pgn)
                    && (J1939DCM_PGN_DM19 != J1939Dcm_CommonContext.msgContext.pgn))
                {
                    SchM_Enter_J1939Dcm_MessageContext();
                    /*lock DEM operation*/
                    J1939Dcm_DemRunning = TRUE;
                    SchM_Exit_J1939Dcm_MessageContext();
                }
#endif /*J1939DCM_DM01_SUPPORT == STD_ON || J1939DCM_DM35_SUPPORT == STD_ON*/
            }
            if (NULL_PTR != dmProcessor)
            {
                SchM_Enter_J1939Dcm_MessageContext();
                J1939Dcm_CommonContext.phase = J1939DCM_PHASE_PROCESSING;
                SchM_Enter_J1939Dcm_MessageContext();
                dmProcessor(msgcontextPtr);
            }
            else
            {
                J1939Dcm_CommonContext.phase = J1939DCM_PHASE_PROCESSING;
                J1939Dcm_InternalSendACK(
                    msgcontextPtr,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                    J1939RM_ACK_CANNOT_RESPOND,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                    J1939DCM_COMMON_MSG);
                SchM_Enter_J1939Dcm_MessageContext();
                J1939Dcm_InitCommonContext();
                SchM_Exit_J1939Dcm_MessageContext();
            }
            break;
        case J1939DCM_PHASE_PROCESSING:
            SchM_Enter_J1939Dcm_MessageContext();
            /*request or command is processing*/
            dmProcessor = J1939Dcm_CommonContext.processor;
            msgcontextPtr = &(J1939Dcm_CommonContext.msgContext);
            SchM_Exit_J1939Dcm_MessageContext();
            if (NULL_PTR != dmProcessor)
            {
                dmProcessor(msgcontextPtr);
            }
            else
            {
                /*error happened, not consistent*/
                SchM_Enter_J1939Dcm_MessageContext();
                J1939Dcm_InitCommonContext();
                SchM_Exit_J1939Dcm_MessageContext();
            }
            break;
        case J1939DCM_PHASE_PROCESS_DONE:
            /*release DEM operation*/
#if ((J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM35_SUPPORT == STD_ON))
            if ((J1939DCM_PGN_DM13 != J1939Dcm_CommonContext.msgContext.pgn)
                && (J1939DCM_PGN_DM19 != J1939Dcm_CommonContext.msgContext.pgn))
            {
                SchM_Enter_J1939Dcm_MessageContext();
                J1939Dcm_DemRunning = FALSE;
                SchM_Exit_J1939Dcm_MessageContext();
            }
#endif /*J1939DCM_DM01_SUPPORT == STD_ON || J1939DCM_DM35_SUPPORT == STD_ON*/
            SchM_Enter_J1939Dcm_MessageContext();
            msgcontextPtr = &(J1939Dcm_CommonContext.msgContext);
            /*request or command process completed, start transmitting data*/
            J1939Dcm_CommonContext.dataLength = J1939Dcm_CommonContext.msgContext.bufOffset;
            J1939Dcm_CommonContext.msgContext.bufOffset = 0;
            SchM_Exit_J1939Dcm_MessageContext();
            /*start transmitting*/
            ret = J1939Dcm_TransmitCommDM();
            if (E_OK == ret)
            {
                /*transmit accepted*/
                SchM_Enter_J1939Dcm_MessageContext();
                J1939Dcm_CommonContext.phase = J1939DCM_PHASE_RESPONSE;
                SchM_Exit_J1939Dcm_MessageContext();
            }
            else
            {
                /*transmit not accepted*/
                J1939Dcm_InternalSendACK(
                    msgcontextPtr,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                    J1939RM_ACK_CANNOT_RESPOND,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                    J1939DCM_COMMON_MSG);
            }
            break;
        default:
            /*nothing to do in main function for other phase*/
            break;
        } /*End of switch*/
    }
    else
    {
        /* don thing */
    }
}

/*request PDUR to start transmitting*/
static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_TransmitCommDM(void)
{
    PduInfoType pduInfo;
    uint8 metaData[J1939DCM_META_DATA_LEN_MAX];
    PduIdType txPduIdx;
    uint8 sa;
    uint8 da;
    uint8 node;
    uint8 chnlIdx;
    boolean valid = TRUE;
    Std_ReturnType ret = E_NOT_OK;
    node = J1939Dcm_CommonContext.msgContext.node;
    chnlIdx = J1939Dcm_CommonContext.msgContext.chnlIdx;
    if (J1939DCM_STATE_ONLINE == J1939Dcm_NodeChannelState[node][chnlIdx])
    {
        SchM_Enter_J1939Dcm_MessageContext();
        txPduIdx = J1939Dcm_CommonContext.msgContext.txPduId;
        /*construct PDU-INFO according to the DM maximum length*/
        if (J1939Dcm_DMTxPduCfg[txPduIdx].dmMaxLen > J1939DCM_CONST_NUMBER_8)
        {
            /*use TP process to transmit DM data*/
            /*data length in PDU-INFO is DM total data length*/
            pduInfo.SduLength = J1939Dcm_CommonContext.dataLength;
            if (J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > 0u)
            {
                pduInfo.SduDataPtr = NULL_PTR;
                pduInfo.MetaDataPtr = metaData;
            }
            else
            {
                /*no meta data*/
                pduInfo.SduDataPtr = NULL_PTR;
                pduInfo.MetaDataPtr = NULL_PTR;
            }
        }
        else
        {
            /*use IF process to transmit DM data*/
            /*Check actual data length*/
            if (J1939Dcm_CommonContext.dataLength > J1939DCM_CONST_NUMBER_8)
            {
                valid = FALSE;
            }
            /*data length in PDU-INFO is DM total length and meta length*/
            pduInfo.SduLength = J1939Dcm_CommonContext.dataLength;
            pduInfo.SduDataPtr = J1939Dcm_CommonContext.msgContext.bufferPtr;
            pduInfo.MetaDataPtr = metaData;
        }
        /*set meta data information for PDU*/
        if ((J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > 0u) && (pduInfo.MetaDataPtr != NULL_PTR))
        {
            /*set SA of meta data*/
            if (J1939DCM_COMM_BUF_REQUEST == J1939Dcm_CommonContext.bufState)
            {
                sa = J1939Dcm_PBCfgPtr->nodeCfg[J1939Dcm_CommonContext.msgContext.node].address;
            }
            else
            {
                sa = J1939Dcm_CommonContext.msgContext.sa;
            }
            pduInfo.MetaDataPtr[J1939DCM_META_DATA_SA_OFFSET] = sa;
        }
        if ((J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > J1939DCM_META_DATA_DA_OFFSET) && (pduInfo.MetaDataPtr != NULL_PTR))
        {
            /*set DA of meta data*/
            if (J1939DCM_COMM_BUF_REQUEST == J1939Dcm_CommonContext.bufState)
            {
                if (J1939DCM_ADDRESS_GLOBAL == J1939Dcm_CommonContext.msgContext.da)
                {
                    /*global request*/
                    da = J1939DCM_ADDRESS_GLOBAL;
                }
                else
                {
                    /*destination specific request*/
                    da = J1939Dcm_CommonContext.msgContext.sa;
                }
            }
            else
            {
                da = J1939Dcm_CommonContext.msgContext.da;
            }
            pduInfo.MetaDataPtr[J1939DCM_META_DATA_DA_OFFSET] = da;
        }
        if ((J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > J1939DCM_META_DATA_PRI_OFFSET)
            && (pduInfo.MetaDataPtr != NULL_PTR))
        {
            /*set priority of meta data*/
            pduInfo.MetaDataPtr[J1939DCM_META_DATA_PRI_OFFSET] =
                (uint8)(J1939Dcm_CommonContext.msgContext.priorioty << J1939DCM_META_DATA_PRI_SHIFT);
        }
        SchM_Exit_J1939Dcm_MessageContext();
        /*transmit the PDU with or without meta data*/
        if (TRUE == valid)
        {
            ret = PduR_J1939DcmTransmit(J1939Dcm_PBCfgPtr->txPduRef[txPduIdx], &pduInfo);
        }
    } /*state ON LINE*/
    else
    {
        /*OFF line*/
    }
    return ret;
}

#if (J1939DCM_DM01_SUPPORT == STD_ON)
/*DM01 PG confirmed, handle it with the DM01 conditions*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_DM01Confirmation(PduIdType txPduId)
{
    /*check if the DM01 context is waiting for a confirmation*/
    if ((J1939DCM_PHASE_RESPONSE == J1939Dcm_DM01Context.phase) && (txPduId == J1939Dcm_DM01Context.msgContext.txPduId))
    {
        /*handle differently according the transmitting started by periodic,
         * DTC status triggered or on request*/
        switch (J1939Dcm_DM01Context.bufState)
        {
        case J1939DCM_DM01_BUF_PERIODIC:
        /*confirm current node-channel transmitting, the next main function
         * execution will move to the next node or node-channel if need*/
        case J1939DCM_DM01_BUF_TRIGGER:
            /*confirm current node-channel transmitting, the next main function
             * execution will move to the next channel of the node if need*/
            J1939Dcm_DM01Context.phase = J1939DCM_PHASE_RESPONSE_CONFIRMED;
            break;
        case J1939DCM_DM01_BUF_REQUEST:
            SchM_Enter_J1939Dcm_MessageContext();
            /*release the buffer and context*/
            J1939Dcm_DM01Context.bufState = J1939DCM_DM01_BUF_FREE;
            J1939Dcm_DM01Context.phase = J1939DCM_PHASE_IDLE;
            J1939Dcm_InitMessageContext(&(J1939Dcm_DM01Context.msgContext), J1939DCM_DM01_MSG);
            SchM_Exit_J1939Dcm_MessageContext();
            break;
        default:
            /*will never reached*/
            break;
        }
    }
    else
    {
        /*report DET error*/
        (void)Det_ReportRuntimeError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_TPTXCONFIRMATION,
            J1939DCM_E_INVALID_STATE);
    }
}

/*Handle DM01 process in main function*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleDM01(void)
{
    uint8 node, index;
    uint8 chnlIdx = J1939DCM_CONST_NUMBER_255;
    SchM_Enter_J1939Dcm_MessageContext();
    /*handle DTC status trigger condition*/
    if (J1939Dcm_DM01Context.triggerInterval > 0u)
    {
        /*update trigger interval timer*/
        J1939Dcm_DM01Context.triggerInterval--;
    }
    /*if DTC status triggered and check the buffer, if it is free, lock the
     * buffer for DTC status trigger processing*/
    if (((boolean)TRUE == J1939Dcm_DM01Context.triggered) && (J1939DCM_DM01_BUF_FREE == J1939Dcm_DM01Context.bufState))
    {
        J1939Dcm_DM01Context.triggered = FALSE;
        J1939Dcm_DM01Context.bufState = J1939DCM_DM01_BUF_TRIGGER;
        J1939Dcm_DM01Context.phase = J1939DCM_PHASE_RECEIVED;
        J1939Dcm_DM01Context.msgContext.da = J1939DCM_ADDRESS_GLOBAL;
        node = J1939Dcm_DM01Context.triggerNode;
        J1939Dcm_DM01Context.msgContext.node = node;
        J1939Dcm_DM01Context.msgContext.pgn = J1939DCM_PGN_DM01;
        J1939Dcm_DM01Context.msgContext.sa = J1939Dcm_PBCfgPtr->nodeCfg[node].address;
    }
    /*handle period trigger condition*/
    if (J1939Dcm_DM01Context.periodCounter > 0u)
    {
        J1939Dcm_DM01Context.periodCounter--;
        if (0u == J1939Dcm_DM01Context.periodCounter)
        {
            /*one second period is expired, flag it and restart the timer*/
            J1939Dcm_DM01Context.periodExpired = TRUE;
            J1939Dcm_DM01Context.periodCounter = J1939Dcm_TimeoutOneSecond;
        }
    }
    /*if last period is expired, check if the DM01 buffer is free*/
    if (((boolean)TRUE == J1939Dcm_DM01Context.periodExpired)
        && (J1939DCM_DM01_BUF_FREE == J1939Dcm_DM01Context.bufState))
    {
        /*lock the DM01 buffer for periodic processing*/
        J1939Dcm_DM01Context.periodExpired = FALSE;
        /*get the first node-channel for processing*/
        for (index = 0; (J1939DCM_CONST_NUMBER_255 == chnlIdx) && (index < J1939DCM_NODE_NUMBER_MAX); index++)
        {
            node = J1939Dcm_GetNextDM01Node(index);
            if (J1939DCM_CONST_NUMBER_255 != node)
            {
                index = node; /* PRQA S 2469 */ /* VL_J1939Dcm_2469 */
            }
            else
            {
                break;
            }
            chnlIdx = J1939Dcm_GetNextDM01Channel(node, 0);
        }

        if ((node < J1939DCM_NODE_NUMBER_MAX) && (chnlIdx < J1939DCM_CHANNEL_NUMBER_MAX))
        {
            J1939Dcm_DM01Context.bufState = J1939DCM_DM01_BUF_PERIODIC;
            J1939Dcm_DM01Context.phase = J1939DCM_PHASE_RECEIVED;
            J1939Dcm_DM01Context.msgContext.da = J1939DCM_ADDRESS_GLOBAL;
            J1939Dcm_DM01Context.msgContext.node = node;
            J1939Dcm_DM01Context.msgContext.chnlIdx = chnlIdx;
            J1939Dcm_DM01Context.msgContext.pgn = J1939DCM_PGN_DM01;
            J1939Dcm_DM01Context.msgContext.sa = J1939Dcm_PBCfgPtr->nodeCfg[node].address;
        }
    }
    SchM_Exit_J1939Dcm_MessageContext();
    /*handle DM01 processing action*/
    J1939Dcm_HandleDM01Process();
}

/*handle DM01 processing action*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleDM01Process(void)
{
    Std_ReturnType ret = E_NOT_OK;
    uint8 chnlIdx;
    J1939Dcm_DMxProcessorType dmProcessor = NULL_PTR;
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgcontextPtr;
    if (J1939DCM_DM01_BUF_FREE != J1939Dcm_DM01Context.bufState)
    {
        switch (J1939Dcm_DM01Context.phase)
        {
        case J1939DCM_PHASE_RECEIVED:
            /*start DM01 processing*/
            msgcontextPtr = &(J1939Dcm_DM01Context.msgContext);
            if ((boolean)FALSE == J1939Dcm_DemRunning)
            {
                dmProcessor = J1939Dcm_DM01Context.processor;
                SchM_Enter_J1939Dcm_MessageContext();
                /*lock DEM operation*/
                J1939Dcm_DemRunning = TRUE;
                SchM_Exit_J1939Dcm_MessageContext();
            }
            if (NULL_PTR != dmProcessor)
            {
                SchM_Enter_J1939Dcm_MessageContext();
                J1939Dcm_DM01Context.phase = J1939DCM_PHASE_PROCESSING;
                SchM_Exit_J1939Dcm_MessageContext();
                dmProcessor(msgcontextPtr);
            }
            else
            {
                SchM_Enter_J1939Dcm_MessageContext();
                J1939Dcm_DM01Context.phase = J1939DCM_PHASE_PROCESSING;
                SchM_Exit_J1939Dcm_MessageContext();
                J1939Dcm_InternalSendACK(
                    msgcontextPtr,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                    J1939RM_ACK_CANNOT_RESPOND,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                    J1939DCM_DM01_MSG);
                /*error happened, not consistent*/
                SchM_Enter_J1939Dcm_MessageContext();
                J1939Dcm_InitDM01Context();
                SchM_Exit_J1939Dcm_MessageContext();
            }
            break;
        case J1939DCM_PHASE_PROCESSING:
            SchM_Enter_J1939Dcm_MessageContext();
            /*DM01 processing is pending*/
            dmProcessor = J1939Dcm_DM01Context.processor;
            msgcontextPtr = &(J1939Dcm_DM01Context.msgContext);
            SchM_Exit_J1939Dcm_MessageContext();
            if (NULL_PTR != dmProcessor)
            {
                dmProcessor(msgcontextPtr);
            }
            else
            {
                /*error happened, not consistent*/
                SchM_Enter_J1939Dcm_MessageContext();
                J1939Dcm_InitDM01Context();
                SchM_Exit_J1939Dcm_MessageContext();
            }
            break;
        case J1939DCM_PHASE_PROCESS_DONE:
            SchM_Enter_J1939Dcm_MessageContext();
            /*DM01 processed done for the current node, start transmitting*/
            /*release DEM operation*/
            J1939Dcm_DemRunning = FALSE;
            /*request or other process completed, start transmitting data*/
            J1939Dcm_DM01Context.dataLength = J1939Dcm_DM01Context.msgContext.bufOffset;
            J1939Dcm_DM01Context.msgContext.bufOffset = 0;
            /*start transmitting on the first channel of the node*/
            chnlIdx = J1939Dcm_GetNextDM01Channel(J1939Dcm_DM01Context.msgContext.node, 0);
            SchM_Exit_J1939Dcm_MessageContext();
            if (J1939DCM_CHANNEL_NUMBER_MAX > chnlIdx)
            {
                SchM_Enter_J1939Dcm_MessageContext();
                J1939Dcm_DM01Context.msgContext.chnlIdx = chnlIdx;
                J1939Dcm_DM01Context.msgContext.txPduId =
                    J1939Dcm_GetTxPduByNodeChannelPgn(J1939Dcm_DM01Context.msgContext.node, chnlIdx, J1939DCM_PGN_DM01);
                SchM_Exit_J1939Dcm_MessageContext();
                /*start transmitting*/
                ret = J1939Dcm_TransmitDM01();
            }
            if (E_OK == ret)
            {
                /*transmit accepted*/
                SchM_Enter_J1939Dcm_MessageContext();
                J1939Dcm_DM01Context.phase = J1939DCM_PHASE_RESPONSE;
                SchM_Exit_J1939Dcm_MessageContext();
            }
            else
            {
                /*transmit not accepted, assume it is finished no matter success
                 * or not, move to the next node-channel if is processing for
                 * periodic or DTC status, if is processing request, release
                 * buffer and context*/
                if (J1939DCM_DM01_BUF_REQUEST == J1939Dcm_DM01Context.bufState)
                {
                    msgcontextPtr = &(J1939Dcm_DM01Context.msgContext);
                    /*Send NACK for DM01 request*/
                    J1939Dcm_InternalSendACK(
                        msgcontextPtr,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                        J1939RM_ACK_CANNOT_RESPOND,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                        J1939DCM_DM01_MSG);
                }
                else
                {
                    SchM_Enter_J1939Dcm_MessageContext();
                    /*move to next node-channel*/
                    J1939Dcm_DM01Context.phase = J1939DCM_PHASE_RESPONSE_CONFIRMED;
                    SchM_Exit_J1939Dcm_MessageContext();
                }
            }
            break;
        case J1939DCM_PHASE_RESPONSE_CONFIRMED:
            /*the last node-channel transmitting completed, move to next one
             * if needed*/
            J1939Dcm_HandleConfirmedDM01();
            break;
        default:
            /*nothing to in main function in other phases*/
            break;
        }
    }
    else
    {
        /* do nothing */
    }
}

/*handle process after DM01 confirmed*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleConfirmedDM01(void)
{
    Std_ReturnType ret;
    uint8 node;
    uint8 chnlIdx;
    /*move to next channel of the current node.*/
    chnlIdx = J1939Dcm_GetNextDM01Channel(
        J1939Dcm_DM01Context.msgContext.node,
        J1939Dcm_DM01Context.msgContext.chnlIdx + J1939DCM_CONST_NUMBER_1);
    if (chnlIdx >= J1939DCM_CHANNEL_NUMBER_MAX)
    {
        /*if no more channel for this node, and the current processing is
         * triggered by DTC status change, release the buffer and context.
         * If the current processing is triggered by periodic event, move
         * to the next node.*/
        if (J1939DCM_DM01_BUF_TRIGGER == J1939Dcm_DM01Context.bufState)
        {
            SchM_Enter_J1939Dcm_MessageContext();
            /*release the buffer and context occupied by DTC status
             * change process*/
            J1939Dcm_DM01Context.phase = J1939DCM_PHASE_IDLE;
            J1939Dcm_DM01Context.bufState = J1939DCM_DM01_BUF_FREE;
            J1939Dcm_InitMessageContext(&(J1939Dcm_DM01Context.msgContext), J1939DCM_DM01_MSG);
            SchM_Exit_J1939Dcm_MessageContext();
        }
        else
        {
            /*processing for periodic triggered*/
            SchM_Enter_J1939Dcm_MessageContext();
            node = J1939Dcm_GetNextDM01Node(J1939Dcm_DM01Context.msgContext.node + J1939DCM_CONST_NUMBER_1);
            if (node < J1939DCM_NODE_NUMBER_MAX)
            {
                /*move to the new node*/
                J1939Dcm_DM01Context.msgContext.node = node;
                J1939Dcm_DM01Context.msgContext.sa = J1939Dcm_PBCfgPtr->nodeCfg[node].address;
                J1939Dcm_DM01Context.phase = J1939DCM_PHASE_RECEIVED;
            }
            else
            {
                /*if no more node for periodic processing, release the buffer and context*/
                J1939Dcm_DM01Context.phase = J1939DCM_PHASE_IDLE;
                J1939Dcm_DM01Context.bufState = J1939DCM_DM01_BUF_FREE;
                J1939Dcm_InitMessageContext(&(J1939Dcm_DM01Context.msgContext), J1939DCM_DM01_MSG);
            }
            SchM_Exit_J1939Dcm_MessageContext();
        } /*End of periodic moving to next node*/
    }
    else
    {
        SchM_Enter_J1939Dcm_MessageContext();
        /*start transmitting DM01 data on another channel of this node*/
        J1939Dcm_DM01Context.msgContext.txPduId =
            J1939Dcm_GetTxPduByNodeChannelPgn(J1939Dcm_DM01Context.msgContext.node, chnlIdx, J1939DCM_PGN_DM01);
        J1939Dcm_DM01Context.msgContext.chnlIdx = chnlIdx;
        J1939Dcm_DM01Context.msgContext.bufOffset = 0;
        SchM_Exit_J1939Dcm_MessageContext();
        /*start transmitting*/
        ret = J1939Dcm_TransmitDM01();
        if (E_OK == ret)
        {
            /*transmit accepted*/
            SchM_Enter_J1939Dcm_MessageContext();
            J1939Dcm_DM01Context.phase = J1939DCM_PHASE_RESPONSE;
            SchM_Exit_J1939Dcm_MessageContext();
        }
        else
        {
            /*transmit not accepted, assume it is finished no matter success or not, move to the next node-channel */
            SchM_Enter_J1939Dcm_MessageContext();
            /*move to next node-channel*/
            J1939Dcm_DM01Context.phase = J1939DCM_PHASE_RESPONSE_CONFIRMED;
            SchM_Exit_J1939Dcm_MessageContext();
        }
    } /*End of new transmitting on new channel of current node*/
}

/*request PDUR to start transmitting DM01 data*/
static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_TransmitDM01(void)
{
    PduInfoType pduInfo;
    uint8 metaData[J1939DCM_META_DATA_LEN_MAX];
    PduIdType txPduIdx;
    uint8 sa;
    uint8 da;
    uint8 node;
    uint8 chnlIdx;
    boolean valid = TRUE;
    Std_ReturnType ret = E_NOT_OK;
    node = J1939Dcm_DM01Context.msgContext.node;
    chnlIdx = J1939Dcm_DM01Context.msgContext.chnlIdx;
    if (J1939DCM_STATE_ONLINE == J1939Dcm_NodeChannelState[node][chnlIdx])
    {
        SchM_Enter_J1939Dcm_MessageContext();
        txPduIdx = J1939Dcm_DM01Context.msgContext.txPduId;
        /*construct PDU-INFO according to the DM maximum length*/
        if (J1939Dcm_DMTxPduCfg[txPduIdx].dmMaxLen > J1939DCM_CONST_NUMBER_8)
        {
            /*use TP process transmit DM data*/
            /*data length in PDU-INFO is the DM total length*/
            pduInfo.SduLength = J1939Dcm_DM01Context.dataLength;
            if (J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > 0u)
            {
                pduInfo.SduDataPtr = NULL_PTR;
                pduInfo.MetaDataPtr = metaData;
            }
            else
            {
                /*no meta data*/
                pduInfo.SduDataPtr = NULL_PTR;
                pduInfo.MetaDataPtr = NULL_PTR;
            }
        }
        else
        {
            /*use IF process transmit DM data*/
            /*Check actual data length*/
            if (J1939Dcm_DM01Context.dataLength > J1939DCM_CONST_NUMBER_8)
            {
                valid = FALSE;
            }
            /*data length in PDU-INFO is the DM total length*/
            pduInfo.SduLength = J1939Dcm_DM01Context.dataLength;
            pduInfo.SduDataPtr = J1939Dcm_DM01Context.msgContext.bufferPtr;
            pduInfo.MetaDataPtr = metaData;
        }
        /*set meta data information for PDU*/
        if ((J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > 0u) && (pduInfo.MetaDataPtr != NULL_PTR))
        {
            /*set SA of meta data*/
            if (J1939DCM_DM01_BUF_REQUEST == J1939Dcm_DM01Context.bufState)
            {
                sa = J1939Dcm_PBCfgPtr->nodeCfg[J1939Dcm_DM01Context.msgContext.node].address;
            }
            else
            {
                sa = J1939Dcm_DM01Context.msgContext.sa;
            }
            pduInfo.MetaDataPtr[J1939DCM_META_DATA_SA_OFFSET] = sa;
        }
        if ((J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > J1939DCM_META_DATA_DA_OFFSET) && (pduInfo.MetaDataPtr != NULL_PTR))
        {
            /*set DA of meta data*/
            if (J1939DCM_DM01_BUF_REQUEST == J1939Dcm_DM01Context.bufState)
            {
                if (J1939DCM_ADDRESS_GLOBAL == J1939Dcm_DM01Context.msgContext.da)
                {
                    /*global request*/
                    da = J1939DCM_ADDRESS_GLOBAL;
                }
                else
                {
                    /*destination specific request*/
                    da = J1939Dcm_DM01Context.msgContext.sa;
                }
            }
            else
            {
                da = J1939Dcm_DM01Context.msgContext.da;
            }
            pduInfo.MetaDataPtr[J1939DCM_META_DATA_DA_OFFSET] = da;
        }
        if ((J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > J1939DCM_META_DATA_PRI_OFFSET)
            && (pduInfo.MetaDataPtr != NULL_PTR))
        {
            /*set priority of meta data*/
            pduInfo.MetaDataPtr[J1939DCM_META_DATA_PRI_OFFSET] =
                (uint8)(J1939Dcm_DM01Context.msgContext.priorioty << J1939DCM_META_DATA_PRI_SHIFT);
        }
        SchM_Exit_J1939Dcm_MessageContext();
        /*transmit the PDU with or without meta data*/
        if (TRUE == valid)
        {
            ret = PduR_J1939DcmTransmit(J1939Dcm_PBCfgPtr->txPduRef[txPduIdx], &pduInfo);
        }
    } /*state ON-LINE*/
    else
    {
        /*off line*/
    }
    return ret;
}

/*get the next node for DM01 processing*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_GetNextDM01Node(uint8 node)
{
    boolean found = FALSE;
    uint8 nodeIdx;
    uint8 chnlIdx;
    uint8 index;
    uint8 lNode = node;
    for (index = 0; ((boolean)FALSE == found) && (index < J1939DCM_TX_PDU_NUMBER_MAX); index++)
    {
        nodeIdx = J1939Dcm_DMTxPduCfg[index].node;
        chnlIdx = J1939Dcm_DMTxPduCfg[index].channel;
        if ((J1939DCM_PGN_DM01 == J1939Dcm_DMTxPduCfg[index].dmSID) && (nodeIdx >= lNode)
            && ((boolean)TRUE == J1939Dcm_NodeChannelRef[nodeIdx][chnlIdx])
            && (J1939DCM_STATE_ONLINE == J1939Dcm_NodeChannelState[nodeIdx][chnlIdx]))
        {
            lNode = nodeIdx;
            found = TRUE;
        }
    }
    if ((boolean)FALSE == found)
    {
        lNode = J1939DCM_CONST_NUMBER_255;
    }
    return lNode;
}

/*move to next channel of the current node.*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_GetNextDM01Channel(uint8 node, uint8 chnlIdx)
{
    boolean found = FALSE;
    uint8 tmpIdx;
    uint8 index;
    uint8 lChnlIdx = chnlIdx;
    for (index = 0; ((boolean)FALSE == found) && (index < J1939DCM_TX_PDU_NUMBER_MAX); index++)
    {
        tmpIdx = J1939Dcm_DMTxPduCfg[index].channel;
        if ((J1939DCM_PGN_DM01 == J1939Dcm_DMTxPduCfg[index].dmSID) && (J1939Dcm_DMTxPduCfg[index].node == node)
            && ((boolean)TRUE == J1939Dcm_NodeChannelRef[node][tmpIdx]) && (tmpIdx >= lChnlIdx)
            && (J1939DCM_STATE_ONLINE == J1939Dcm_NodeChannelState[node][tmpIdx]))
        {
            lChnlIdx = tmpIdx;
            found = TRUE;
        }
    }
    if ((boolean)FALSE == found)
    {
        lChnlIdx = J1939DCM_CONST_NUMBER_255;
    }
    return lChnlIdx;
}

#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/

#if (J1939DCM_DM35_SUPPORT == STD_ON)
/*DM35 PG confirmed, handle it with the DM35 conditions*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_DM35Confirmation(PduIdType txPduId)
{
    uint8 node, chnlIdx;
    const J1939Dcm_MsgContextType* contextPtr;
    J1939Dcm_DM35StatusType* DM35StatusPtr;
    node = J1939Dcm_DMTxPduCfg[txPduId].node;
    chnlIdx = J1939Dcm_DMTxPduCfg[txPduId].channel;
    contextPtr = &(J1939Dcm_DM35Context[node][chnlIdx].msgContext);
    DM35StatusPtr = &(J1939Dcm_DM35Context[node][chnlIdx]);
    /*check if the DM35 context is waiting for a confirmation*/
    if ((J1939DCM_PHASE_RESPONSE == DM35StatusPtr->phase) && (txPduId == contextPtr->txPduId))
    {
        /*handle differently according the transmitting started by periodic,
         * DTC status triggered or on request*/
        switch (DM35StatusPtr->bufState)
        {
        case J1939DCM_DM35_BUF_PERIODIC:
            SchM_Enter_J1939Dcm_MessageContext();
            /* confirm current node-channel transmitting, the next main function
             * execution will move to the next node or node-channel if need*/
            DM35StatusPtr->bufState = J1939DCM_DM35_BUF_FREE;
            DM35StatusPtr->phase = J1939DCM_PHASE_IDLE;
            SchM_Exit_J1939Dcm_MessageContext();
            break;
        case J1939DCM_DM35_BUF_TRIGGER:
            SchM_Enter_J1939Dcm_MessageContext();
            /*confirm current node-channel transmitting, the next main function
             * execution will move to the next channel of the node if need*/
            DM35StatusPtr->bufState = J1939DCM_DM35_BUF_FREE;
            DM35StatusPtr->phase = J1939DCM_PHASE_RESPONSE_CONFIRMED;
            SchM_Exit_J1939Dcm_MessageContext();
            break;
        case J1939DCM_DM35_BUF_REQUEST:
            SchM_Enter_J1939Dcm_MessageContext();
            /*release the buffer and context*/
            DM35StatusPtr->bufState = J1939DCM_DM35_BUF_FREE;
            DM35StatusPtr->phase = J1939DCM_PHASE_IDLE;
            DM35StatusPtr->periodCounter = J1939Dcm_TimeoutOneSecond;
            SchM_Exit_J1939Dcm_MessageContext();
            break;
        default:
            /*will never reached*/
            break;
        }
    }
    else
    {
        /*report DET error*/
        (void)Det_ReportRuntimeError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_TPTXCONFIRMATION,
            J1939DCM_E_INVALID_STATE);
    }
}

/* Handle DM35 process in main function */
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleDM35(void)
{
    uint8 iloop, jloop;
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) contextPtr;
    P2VAR(J1939Dcm_DM35StatusType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) DM35StatusPtr;
    for (iloop = 0; iloop < J1939DCM_NODE_NUMBER_MAX; iloop++)
    {
        for (jloop = 0; jloop < J1939DCM_CHANNEL_NUMBER_MAX; jloop++)
        {
            DM35StatusPtr = &(J1939Dcm_DM35Context[iloop][jloop]);
            contextPtr = &(J1939Dcm_DM35Context[iloop][jloop].msgContext);
            SchM_Enter_J1939Dcm_MessageContext();
            /* Check if the RQST request was received and that the buffer state is 'FREE' */
            if ((TRUE == DM35StatusPtr->triggered) && (J1939DCM_DM35_BUF_REQUEST == DM35StatusPtr->bufState))
            {
                /* Clear the received status flag for RQST request */
                DM35StatusPtr->triggered = FALSE;
                /* Clear the count value of the one second timer to zero */
                DM35StatusPtr->periodCounter = 0u;
            }
            /* handle period trigger condition */
            if (DM35StatusPtr->periodCounter > 0u)
            {
                DM35StatusPtr->periodCounter--;
                /* Check if one second time has been reached */
                if (0u == DM35StatusPtr->periodCounter)
                {
                    /* one second period is expired, flag it and restart the timer */
                    DM35StatusPtr->periodExpired = TRUE;
                    DM35StatusPtr->periodCounter = J1939Dcm_TimeoutOneSecond;
                }
                /* Check if last period is expired, check if the DM35 buffer is 'FREE' */
                if ((TRUE == DM35StatusPtr->periodExpired) && (J1939DCM_DM35_BUF_FREE == DM35StatusPtr->bufState))
                {
                    /*lock the DM35 buffer for periodic processing*/
                    DM35StatusPtr->periodExpired = FALSE;
                    DM35StatusPtr->bufState = J1939DCM_DM35_BUF_PERIODIC;
                    DM35StatusPtr->phase = J1939DCM_PHASE_RECEIVED;
                    contextPtr->da = J1939DCM_ADDRESS_GLOBAL;
                    contextPtr->node = iloop;
                    contextPtr->chnlIdx = jloop;
                    contextPtr->pgn = J1939DCM_PGN_DM35;
                    contextPtr->sa = J1939Dcm_PBCfgPtr->nodeCfg[iloop].address;
                }
            }
            SchM_Exit_J1939Dcm_MessageContext();
            /*handle DM35 processing action*/
            J1939Dcm_HandleDM35Process(iloop, jloop);
        }
    }
}

/*handle DM35 processing action*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleDM35Process(uint8 node, uint8 chnlIdx)
{
    Std_ReturnType ret = E_NOT_OK;
    J1939Dcm_DMxProcessorType dmProcessor = NULL_PTR;
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgcontextPtr;
    P2VAR(J1939Dcm_DM35StatusType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) DM35StatusPtr;
    DM35StatusPtr = &(J1939Dcm_DM35Context[node][chnlIdx]);
    if (J1939DCM_DM35_BUF_FREE != DM35StatusPtr->bufState)
    {
        switch (DM35StatusPtr->phase)
        {
        case J1939DCM_PHASE_RECEIVED:
            SchM_Enter_J1939Dcm_MessageContext();
            /*start DM35 processing*/
            if (FALSE == J1939Dcm_DemRunning)
            {
                dmProcessor = DM35StatusPtr->processor;
                msgcontextPtr = &(DM35StatusPtr->msgContext);
                /*lock DEM operation*/
                J1939Dcm_DemRunning = TRUE;
            }
            SchM_Exit_J1939Dcm_MessageContext();
            if (NULL_PTR != dmProcessor)
            {
                SchM_Enter_J1939Dcm_MessageContext();
                DM35StatusPtr->phase = J1939DCM_PHASE_PROCESSING;
                SchM_Exit_J1939Dcm_MessageContext();
                dmProcessor(msgcontextPtr);
            }
            else
            {
                SchM_Enter_J1939Dcm_MessageContext();
                msgcontextPtr = &(DM35StatusPtr->msgContext);
                DM35StatusPtr->phase = J1939DCM_PHASE_PROCESSING;
                SchM_Exit_J1939Dcm_MessageContext();
                J1939Dcm_InternalSendACK(
                    msgcontextPtr,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                    J1939RM_ACK_CANNOT_RESPOND,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                    J1939DCM_DM35_MSG);
                SchM_Enter_J1939Dcm_MessageContext();
                /*error happened, not consistent*/
                J1939Dcm_InitDM35Context(node, chnlIdx);
                SchM_Exit_J1939Dcm_MessageContext();
            }
            break;
        case J1939DCM_PHASE_PROCESSING:
            SchM_Enter_J1939Dcm_MessageContext();
            /*DM35 processing is pending*/
            dmProcessor = DM35StatusPtr->processor;
            msgcontextPtr = &(DM35StatusPtr->msgContext);
            SchM_Exit_J1939Dcm_MessageContext();
            if (NULL_PTR != dmProcessor)
            {
                dmProcessor(msgcontextPtr);
            }
            else
            {
                SchM_Enter_J1939Dcm_MessageContext();
                /*error happened, not consistent*/
                J1939Dcm_InitDM35Context(node, chnlIdx);
                SchM_Exit_J1939Dcm_MessageContext();
            }
            break;
        case J1939DCM_PHASE_PROCESS_DONE:
            /*DM35 processed done for the current node, start transmitting*/
            SchM_Enter_J1939Dcm_MessageContext();
            /*release DEM operation*/
            J1939Dcm_DemRunning = FALSE;
            msgcontextPtr = &(DM35StatusPtr->msgContext);
            /*request or other process completed, start transmitting data*/
            DM35StatusPtr->dataLength = msgcontextPtr->bufOffset;
            msgcontextPtr->bufOffset = 0u;
            SchM_Exit_J1939Dcm_MessageContext();
            if (J1939DCM_CHANNEL_NUMBER_MAX > chnlIdx)
            {
                /*start transmitting*/
                ret = J1939Dcm_TransmitDM35(node, chnlIdx);
            }
            if (E_OK == ret)
            {
                SchM_Enter_J1939Dcm_MessageContext();
                /*transmit accepted*/
                DM35StatusPtr->phase = J1939DCM_PHASE_RESPONSE;
                SchM_Exit_J1939Dcm_MessageContext();
            }
            else
            {
                /*transmit not accepted, assume it is finished no matter success
                 * or not, move to the next node-channel if is processing for
                 * periodic or DTC status, if is processing request, release
                 * buffer and context*/
                if (J1939DCM_DM35_BUF_REQUEST == DM35StatusPtr->bufState)
                {
                    /*Send NACK for DM35 request*/
                    J1939Dcm_InternalSendACK(
                        msgcontextPtr,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                        J1939RM_ACK_CANNOT_RESPOND,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                        J1939DCM_DM35_MSG);
                }
                else
                {
                    SchM_Enter_J1939Dcm_MessageContext();
                    /*move to next node-channel*/
                    DM35StatusPtr->phase = J1939DCM_PHASE_RESPONSE_CONFIRMED;
                    SchM_Exit_J1939Dcm_MessageContext();
                }
            }
            break;
        case J1939DCM_PHASE_RESPONSE_CONFIRMED:
            /*the last node-channel transmitting completed, move to next one if needed*/
            J1939Dcm_HandleConfirmedDM35(node, chnlIdx);
            break;
        default:
            /*nothing to in main function in other phases*/
            break;
        }
    }
    else
    {
        /* do nothing */
    }
}

/*handle process after DM35 confirmed*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_HandleConfirmedDM35(uint8 node, uint8 chnlIdx)
{
    Std_ReturnType ret;
    P2VAR(J1939Dcm_DM35StatusType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) DM35StatusPtr;
    DM35StatusPtr = &(J1939Dcm_DM35Context[node][chnlIdx]);
    SchM_Enter_J1939Dcm_MessageContext();
    DM35StatusPtr->msgContext.bufOffset = 0u;
    SchM_Exit_J1939Dcm_MessageContext();
    /*start transmitting*/
    ret = J1939Dcm_TransmitDM35(node, chnlIdx);
    SchM_Enter_J1939Dcm_MessageContext();
    if (E_OK == ret)
    {
        /*transmit accepted*/
        DM35StatusPtr->phase = J1939DCM_PHASE_RESPONSE;
    }
    else
    {
        /*transmit not accepted, assume it is finished no matter success or not, move to the next node-channel */
        /*move to next node-channel*/
        DM35StatusPtr->phase = J1939DCM_PHASE_RESPONSE_CONFIRMED;
    }
    SchM_Exit_J1939Dcm_MessageContext();
}

/*request PDUR to start transmitting DM35 data*/
static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_TransmitDM35(uint8 node, uint8 chnlIdx)
{
    PduInfoType pduInfo;
    uint8 metaData[J1939DCM_META_DATA_LEN_MAX];
    PduIdType txPduIdx;
    uint8 sa;
    uint8 da;
    boolean valid = TRUE;
    Std_ReturnType ret = E_NOT_OK;
    const J1939Dcm_MsgContextType* contextPtr;
    const J1939Dcm_DM35StatusType* DM35StatusPtr;
    if (J1939DCM_STATE_ONLINE == J1939Dcm_NodeChannelState[node][chnlIdx])
    {
        SchM_Enter_J1939Dcm_MessageContext();
        DM35StatusPtr = &(J1939Dcm_DM35Context[node][chnlIdx]);
        contextPtr = &(J1939Dcm_DM35Context[node][chnlIdx].msgContext);
        txPduIdx = contextPtr->txPduId;
        /*construct PDU-INFO according to the DM maximum length*/
        if (J1939Dcm_DMTxPduCfg[txPduIdx].dmMaxLen > J1939DCM_CONST_NUMBER_8)
        {
            /*use TP process transmit DM data*/
            /*data length in PDU-INFO is the DM total length*/
            pduInfo.SduLength = DM35StatusPtr->dataLength;
            if (J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > 0u)
            {
                pduInfo.SduDataPtr = NULL_PTR;
                pduInfo.MetaDataPtr = metaData;
            }
            else
            {
                /*no meta data*/
                pduInfo.SduDataPtr = NULL_PTR;
                pduInfo.MetaDataPtr = NULL_PTR;
            }
        }
        else
        {
            /*use IF process transmit DM data*/
            /*Check actual data length*/
            if (DM35StatusPtr->dataLength > J1939DCM_CONST_NUMBER_8)
            {
                valid = FALSE;
            }
            /*data length in PDU-INFO is the DM total length*/
            pduInfo.SduLength = DM35StatusPtr->dataLength;
            pduInfo.SduDataPtr = contextPtr->bufferPtr;
            pduInfo.MetaDataPtr = metaData;
        }
        /*set meta data information for PDU*/
        if ((J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > 0u) && (pduInfo.MetaDataPtr != NULL_PTR))
        {
            /*set SA of meta data*/
            if (J1939DCM_DM35_BUF_REQUEST == DM35StatusPtr->bufState)
            {
                sa = J1939Dcm_PBCfgPtr->nodeCfg[contextPtr->node].address;
            }
            else
            {
                sa = contextPtr->sa;
            }
            pduInfo.MetaDataPtr[J1939DCM_META_DATA_SA_OFFSET] = sa;
        }
        if ((J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > J1939DCM_META_DATA_DA_OFFSET) && (pduInfo.MetaDataPtr != NULL_PTR))
        {
            /*set DA of meta data*/
            if (J1939DCM_DM35_BUF_REQUEST == DM35StatusPtr->bufState)
            {
                if (J1939DCM_ADDRESS_GLOBAL == contextPtr->da)
                {
                    /*global request*/
                    da = J1939DCM_ADDRESS_GLOBAL;
                }
                else
                {
                    /*destination specific request*/
                    da = contextPtr->sa;
                }
            }
            else
            {
                da = contextPtr->da;
            }
            pduInfo.MetaDataPtr[J1939DCM_META_DATA_DA_OFFSET] = da;
        }
        if ((J1939Dcm_DMTxPduCfg[txPduIdx].metaLen > J1939DCM_META_DATA_PRI_OFFSET)
            && (pduInfo.MetaDataPtr != NULL_PTR))
        {
            /*set priority of meta data*/
            pduInfo.MetaDataPtr[J1939DCM_META_DATA_PRI_OFFSET] =
                (uint8)(contextPtr->priorioty << J1939DCM_META_DATA_PRI_SHIFT);
        }
        SchM_Exit_J1939Dcm_MessageContext();
        /*transmit the PDU with or without meta data*/
        if ((boolean)TRUE == valid)
        {
            ret = PduR_J1939DcmTransmit(J1939Dcm_PBCfgPtr->txPduRef[txPduIdx], &pduInfo);
        }
    } /*state ON-LINE*/
    else
    {
        SchM_Enter_J1939Dcm_MessageContext();
        /*off line*/
        J1939Dcm_InitDM35Context(node, chnlIdx);
        SchM_Exit_J1939Dcm_MessageContext();
    }
    return ret;
}

#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/

/*Get DM processing function by the specific DM PGN*/
/* PRQA S 6010 ++ */ /* VL_MTR_J1939Dcm_STCYC */
static FUNC(J1939Dcm_DMxProcessorType, J1939DCM_CODE) J1939Dcm_GetProcessorByPgn(uint32 pgn)
/* PRQA S 6010 -- */
{
    J1939Dcm_DMxProcessorType result = NULL_PTR;
    switch (pgn)
    {
    case J1939DCM_PGN_DM01:
#if (J1939DCM_DM01_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM01Processor;
#endif /* J1939DCM_DM01_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM02:
#if (J1939DCM_DM02_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM02Processor;
#endif /* J1939DCM_DM02_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM03:
#if (J1939DCM_DM03_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM03Processor;
#endif /* J1939DCM_DM03_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM04:
#if (J1939DCM_DM04_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM04Processor;
#endif /* J1939DCM_DM04_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM05:
#if (J1939DCM_DM05_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM05Processor;
#endif /* J1939DCM_DM05_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM06:
#if (J1939DCM_DM06_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM06Processor;
#endif /* J1939DCM_DM06_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM11:
#if (J1939DCM_DM11_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM11Processor;
#endif /* J1939DCM_DM11_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM12:
#if (J1939DCM_DM12_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM12Processor;
#endif /* J1939DCM_DM12_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM13:
#if (J1939DCM_DM13_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM13Processor;
#endif /* J1939DCM_DM13_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM19:
#if (J1939DCM_DM19_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM19Processor;
#endif /* J1939DCM_DM19_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM20:
#if (J1939DCM_DM20_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM20Processor;
#endif /* J1939DCM_DM20_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM21:
#if (J1939DCM_DM21_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM21Processor;
#endif /* J1939DCM_DM21_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM23:
#if (J1939DCM_DM23_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM23Processor;
#endif /* J1939DCM_DM22_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM24:
#if (J1939DCM_DM24_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM24Processor;
#endif /* J1939DCM_DM24_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM25:
#if (J1939DCM_DM25_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM25Processor;
#endif /* J1939DCM_DM25_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM26:
#if (J1939DCM_DM26_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM26Processor;
#endif /* J1939DCM_DM26_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM28:
#if (J1939DCM_DM28_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM28Processor;
#endif /* J1939DCM_DM28_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM29:
#if (J1939DCM_DM29_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM29Processor;
#endif /* J1939DCM_DM29_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM31:
#if (J1939DCM_DM31_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM31Processor;
#endif /* J1939DCM_DM31_SUPPORT == STD_ON */
        break;
    case J1939DCM_PGN_DM35:
#if (J1939DCM_DM35_SUPPORT == STD_ON)
        result = &J1939Dcm_InternalDM35Processor;
#endif /* J1939DCM_DM35_SUPPORT == STD_ON */
        break;
    default:
        /*non supported PGN*/
        break;
    }
    return result;
}

#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
/*check module state and parameter for INIT API*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_ChkInitParam(P2CONST(J1939Dcm_ConfigType, AUTOMATIC, J1939DCM_APPL_DATA) configPtr)
{
    boolean result = TRUE;
    if ((boolean)TRUE == J1939Dcm_InitStatus)
    {
        result = FALSE;
        /*report DET error*/
        (void)Det_ReportError(J1939DCM_MODULE_ID, J1939DCM_INSTANCE_ID, J1939DCM_SERVICE_ID_INIT, J1939DCM_E_REINIT);
    }
    else
    {
        if (NULL_PTR == configPtr)
        {
            result = FALSE;
            /*report DET error*/
            (void)Det_ReportError(
                J1939DCM_MODULE_ID,
                J1939DCM_INSTANCE_ID,
                J1939DCM_SERVICE_ID_INIT,
                J1939DCM_E_PARAM_POINTER);
        }
    }
    return result;
}

/*check parameter for SetState API*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_ChkSetStateParam(NetworkHandleType channel, uint8 node, J1939Dcm_StateType newState)
{
    boolean result;
    result = J1939Dcm_ChkModuleState(J1939DCM_SERVICE_ID_SET_STATE);
    if ((boolean)TRUE == result)
    {
        if (node >= J1939DCM_NODE_NUMBER_MAX)
        {
            result = FALSE;
            /*report DET error*/
            (void)Det_ReportError(
                J1939DCM_MODULE_ID,
                J1939DCM_INSTANCE_ID,
                J1939DCM_SERVICE_ID_SET_STATE,
                J1939DCM_E_INVALID_NODE);
        }
        else
        {
            if ((J1939DCM_STATE_OFFLINE != newState) && (J1939DCM_STATE_ONLINE != newState))
            {
                result = FALSE;
                /*report DET error*/
                (void)Det_ReportError(
                    J1939DCM_MODULE_ID,
                    J1939DCM_INSTANCE_ID,
                    J1939DCM_SERVICE_ID_SET_STATE,
                    J1939DCM_E_INVALID_STATE);
            }
            else
            {
                /*check channel validity*/
                result = J1939Dcm_CheckChannel(node, channel, J1939DCM_SERVICE_ID_SET_STATE);
            }
        }
    }
    return result;
}

/*check parameters for RequestIndication API*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_ChkRequestIndiParam(uint8 node, NetworkHandleType channel, uint32 requestedPgn)
{
    boolean result;
    uint8 chnlIdx;
    result = J1939Dcm_ChkModuleState(J1939DCM_SERVICE_ID_REQUESTINDICATION);
    if ((boolean)TRUE == result)
    {
        if (node >= J1939DCM_NODE_NUMBER_MAX)
        {
            result = FALSE;
            /*report DET error*/
            (void)Det_ReportError(
                J1939DCM_MODULE_ID,
                J1939DCM_INSTANCE_ID,
                J1939DCM_SERVICE_ID_REQUESTINDICATION,
                J1939DCM_E_INVALID_NODE);
        }
        else
        {
            /*check channel validity*/
            result = J1939Dcm_CheckChannel(node, channel, J1939DCM_SERVICE_ID_REQUESTINDICATION);
            if ((boolean)TRUE == result)
            {
                chnlIdx = J1939Dcm_GetIdxOfChannel(channel);
                if (J1939DCM_STATE_OFFLINE == J1939Dcm_NodeChannelState[node][chnlIdx])
                {
                    result = FALSE;
                    /*report DET error, ignore the request*/
                    (void)Det_ReportError(
                        J1939DCM_MODULE_ID,
                        J1939DCM_INSTANCE_ID,
                        J1939DCM_SERVICE_ID_REQUESTINDICATION,
                        J1939DCM_E_INVALID_STATE);
                }
                else
                {
                    /*check the requested PGN*/
                    result = J1939Dcm_CheckRequestedPgn(node, channel, requestedPgn);
                }
            }
        }
    }
    return result;
}

#if (                                                                                                           \
    (J1939DCM_DM07_SUPPORT == STD_ON) || (J1939DCM_DM13_SUPPORT == STD_ON) || (J1939DCM_DM14_SUPPORT == STD_ON) \
    || (J1939DCM_DM17_SUPPORT == STD_ON))
/*check parameters for RxIndication API*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_ChkRxIndiParam(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939DCM_APPL_DATA) PduInfoPtr)
{
    boolean result;
    uint8 node;
    uint8 chnlIdx;
    result = J1939Dcm_ChkModuleState(J1939DCM_SERVICE_ID_RXINDICATION);
    if ((boolean)TRUE == result)
    {
        if ((NULL_PTR == PduInfoPtr) || (NULL_PTR == PduInfoPtr->SduDataPtr) || (NULL_PTR == PduInfoPtr->MetaDataPtr))
        {
            result = FALSE;
            /*report DET error*/
            (void)Det_ReportError(
                J1939DCM_MODULE_ID,
                J1939DCM_INSTANCE_ID,
                J1939DCM_SERVICE_ID_RXINDICATION,
                J1939DCM_E_PARAM_POINTER);
        }
        else if (
            (J1939DCM_RX_PDU_NUMBER_MAX <= RxPduId) || (J1939Dcm_DMRxPduCfg[RxPduId].node >= J1939DCM_NODE_NUMBER_MAX)
            || (J1939Dcm_DMRxPduCfg[RxPduId].dmMaxLen > J1939DCM_CONST_NUMBER_8))
        {
            result = FALSE;
            /*report DET error*/
            (void)Det_ReportError(
                J1939DCM_MODULE_ID,
                J1939DCM_INSTANCE_ID,
                J1939DCM_SERVICE_ID_RXINDICATION,
                J1939DCM_E_INVALID_PDU_SDU_ID);
        }
        else
        {
            node = J1939Dcm_DMRxPduCfg[RxPduId].node;
            chnlIdx = J1939Dcm_DMRxPduCfg[RxPduId].channel;
            if (J1939DCM_STATE_OFFLINE == J1939Dcm_NodeChannelState[node][chnlIdx])
            {
                result = FALSE;
                /*report DET error, ignore the request*/
                (void)Det_ReportError(
                    J1939DCM_MODULE_ID,
                    J1939DCM_INSTANCE_ID,
                    J1939DCM_SERVICE_ID_RXINDICATION,
                    J1939DCM_E_INVALID_STATE);
            }
        }
    }
    return result;
}
#endif /*J1939DCM_DM07_SUPPORT == STD_ON   \
        || J1939DCM_DM13_SUPPORT == STD_ON \
        || J1939DCM_DM14_SUPPORT == STD_ON \
        || J1939DCM_DM17_SUPPORT == STD_ON*/

/*check parameter for TxConfirmation API*/
static FUNC(boolean, J1939DCM_CODE) J1939Dcm_ChkTxConfParam(PduIdType TxPduId)
{
    boolean result;
    result = J1939Dcm_ChkModuleState(J1939DCM_SERVICE_ID_TXCONFIRMATION);
    if ((boolean)TRUE == result)
    {
        if (J1939DCM_TX_PDU_NUMBER_MAX <= TxPduId)
        {
            result = FALSE;
            /*report DET error*/
            (void)Det_ReportError(
                J1939DCM_MODULE_ID,
                J1939DCM_INSTANCE_ID,
                J1939DCM_SERVICE_ID_TXCONFIRMATION,
                J1939DCM_E_INVALID_PDU_SDU_ID);
        }
        else if (
            (J1939Dcm_DMTxPduCfg[TxPduId].node >= J1939DCM_NODE_NUMBER_MAX)
            || (J1939Dcm_DMTxPduCfg[TxPduId].dmMaxLen > J1939DCM_CONST_NUMBER_8))
        {
            result = FALSE;
            /*report DET error*/
            (void)Det_ReportError(
                J1939DCM_MODULE_ID,
                J1939DCM_INSTANCE_ID,
                J1939DCM_SERVICE_ID_TXCONFIRMATION,
                J1939DCM_E_INVALID_STATE);
        }
        else
        {
            /*No error exist, continue*/
        }
    }
    return result;
}

/*check module state*/
static FUNC(boolean, J1939DCM_CODE) J1939Dcm_ChkModuleState(uint8 serviceId)
{
    boolean result = TRUE;
    if ((boolean)FALSE == J1939Dcm_InitStatus)
    {
        result = FALSE;
        /*report DET error*/
        (void)Det_ReportError(J1939DCM_MODULE_ID, J1939DCM_INSTANCE_ID, serviceId, J1939DCM_E_UNINIT);
    }
    return result;
}

/*check channel validity for node*/
static FUNC(boolean, J1939DCM_CODE) J1939Dcm_CheckChannel(uint8 node, NetworkHandleType channel, uint8 serviceId)
{
    boolean result = FALSE;
    uint8 chnlIdx;
    /*Return channel index if it exists. Otherwise return 255*/
    chnlIdx = J1939Dcm_GetIdxOfChannel(channel);
    /*channel exist, check if node-channel configured or not*/
    if ((J1939DCM_CONST_NUMBER_255 != chnlIdx) && ((boolean)TRUE == J1939Dcm_NodeChannelRef[node][chnlIdx]))
    {
        result = TRUE;
    }
    if ((boolean)FALSE == result)
    {
        /*report DET error*/
        (void)Det_ReportError(J1939DCM_MODULE_ID, J1939DCM_INSTANCE_ID, serviceId, J1939DCM_E_INVALID_CHANNEL);
    }
    return result;
}

/*check the requested PGN*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_CheckRequestedPgn(uint8 node, NetworkHandleType channel, uint32 requestedPgn)
{
    uint8 chnlIdx;
    boolean found = FALSE;
    uint8 index;
    chnlIdx = J1939Dcm_GetIdxOfChannel(channel);
    for (index = 0; ((boolean)FALSE == found) && (index < J1939DCM_TX_PDU_NUMBER_MAX); index++)
    {
        if ((J1939Dcm_DMTxPduCfg[index].channel == chnlIdx) && (J1939Dcm_DMTxPduCfg[index].node == node)
            && (J1939Dcm_DMTxPduCfg[index].dmSID == requestedPgn))
        {
            found = TRUE;
        }
    }
    if ((boolean)FALSE == found)
    {
        /*report DET error, ignore the request*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_REQUESTINDICATION,
            J1939DCM_E_INVALID_PGN);
    }
    return found;
}

#if (J1939DCM_DM01_SUPPORT == STD_ON)
/*check the node validity, only if DM01 supported in this node*/
static FUNC(boolean, J1939DCM_CODE) J1939Dcm_CheckNodeDM01(uint8 node)
{
    boolean result = FALSE;
    uint8 index = 0;
    uint8 chnlIdx;
    if (node < J1939DCM_NODE_NUMBER_MAX)
    {
        while ((index < J1939DCM_TX_PDU_NUMBER_MAX) && ((boolean)FALSE == result))
        {
            if ((J1939Dcm_DMTxPduCfg[index].dmSID == J1939DCM_PGN_DM01) && (J1939Dcm_DMTxPduCfg[index].node == node))
            {
                chnlIdx = J1939Dcm_DMTxPduCfg[index].channel;
                if ((boolean)TRUE == J1939Dcm_NodeChannelRef[node][chnlIdx])
                {
                    result = TRUE;
                }
            }
            index++;
        }
    }
    return result;
}
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/

static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_CheckCopyTxData(
    PduIdType id,
    P2CONST(PduInfoType, AUTOMATIC, J1939DCM_APPL_DATA) info,
    P2CONST(PduLengthType, AUTOMATIC, J1939DCM_APPL_DATA) availableDataPtr)
{
    Std_ReturnType result = E_NOT_OK;

    if ((boolean)FALSE == J1939Dcm_InitStatus)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_COPYTXDATA,
            J1939DCM_E_UNINIT);
    }
    else if (J1939DCM_TX_PDU_NUMBER_MAX <= id)
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_COPYTXDATA,
            J1939DCM_E_INVALID_PDU_SDU_ID);
    }
    else if (
        (J1939Dcm_DMTxPduCfg[id].node >= J1939DCM_NODE_NUMBER_MAX)
        || (J1939Dcm_DMTxPduCfg[id].dmMaxLen <= J1939DCM_CONST_NUMBER_8))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_COPYTXDATA,
            J1939DCM_E_INVALID_STATE);
    }
    else if (
        (NULL_PTR == availableDataPtr) || (NULL_PTR == info)
        || ((0u != info->SduLength) && (NULL_PTR == info->SduDataPtr)))
    {
        /*report DET error*/
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_COPYTXDATA,
            J1939DCM_E_PARAM_POINTER);
    }
    else
    {
        result = E_OK;
    }

    return result;
}
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
