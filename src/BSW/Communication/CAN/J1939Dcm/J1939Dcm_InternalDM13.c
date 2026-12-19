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
**  FILENAME    : J1939Dcm_InternalDM13.c                                     **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : DM13 process implementation                                 **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision Control History                              **
**                                                                            **
**      <VERSION>     <DATE>     <AUTHOR>     <REVISION LOG>                  **
**      V2.0.0       2020-8-19     tai.zou      First version                 **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Dcm_Internal.h"

#if (J1939DCM_DM13_SUPPORT == STD_ON)
#include "BswM_J1939Dcm.h"
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
/*For each of the 2-bit fields in the Stop Start Broadcast command, they are
 * interpreted as follows*/
#define J1939DCM_DM13_BROADCAST_CMD_MASK      (uint8)0x03
#define J1939DCM_DM13_BROADCAST_CMD_STOP      (uint8)0
#define J1939DCM_DM13_BROADCAST_CMD_START     (uint8)1
#define J1939DCM_DM13_BROADCAST_CMD_RESERVED  (uint8)2
#define J1939DCM_DM13_BROADCAST_CMD_NO_ACTION (uint8)3

/*CMD bytes*/
#define J1939DCM_DM13_CMD_BYTE1 0
#define J1939DCM_DM13_CMD_BYTE2 1
#define J1939DCM_DM13_CMD_BYTE3 2

/*bit offset in byte for networks*/
#define J1939DCM_DM13_CURRENT_LINK_OFFSET   (uint8)6
#define J1939DCM_DM13_CURRENT_LINK_MASK     (uint8)(J1939DCM_DM13_BROADCAST_CMD_MASK << J1939DCM_DM13_CURRENT_LINK_OFFSET)

#define J1939DCM_DM13_J1587_OFFSET          (uint8)4
#define J1939DCM_DM13_J1587_MASK            (uint8)(J1939DCM_DM13_BROADCAST_CMD_MASK << J1939DCM_DM13_J1587_OFFSET)

#define J1939DCM_DM13_J1922_OFFSET          (uint8)2
#define J1939DCM_DM13_J1922_MASK            (uint8)(J1939DCM_DM13_BROADCAST_CMD_MASK << J1939DCM_DM13_J1922_OFFSET)

#define J1939DCM_DM13_J1939_NETWORK1_MASK   (uint8)0x03

#define J1939DCM_DM13_J1939_NETWORK2_OFFSET (uint8)6
#define J1939DCM_DM13_J1939_NETWORK2_MASK \
    (uint8)(J1939DCM_DM13_BROADCAST_CMD_MASK << J1939DCM_DM13_J1939_NETWORK2_OFFSET)

#define J1939DCM_DM13_ISO9141_OFFSET        (uint8)4
#define J1939DCM_DM13_ISO9141_MASK          (uint8)(J1939DCM_DM13_BROADCAST_CMD_MASK << J1939DCM_DM13_ISO9141_OFFSET)

#define J1939DCM_DM13_J1850_OFFSET          (uint8)2
#define J1939DCM_DM13_J1850_MASK            (uint8)(J1939DCM_DM13_BROADCAST_CMD_MASK << J1939DCM_DM13_J1850_OFFSET)

#define J1939DCM_DM13_OTHER_PORT_MASK       (uint8)0x03

#define J1939DCM_DM13_J1939_NETWORK3_OFFSET (uint8)6
#define J1939DCM_DM13_J1939_NETWORK3_MASK \
    (uint8)(J1939DCM_DM13_BROADCAST_CMD_MASK << J1939DCM_DM13_J1939_NETWORK3_OFFSET)

#define J1939DCM_DM13_NETWORK1_OFFSET_PROPRIETARY (uint8)4
#define J1939DCM_DM13_NETWORK1_MASK_PROPRIETARY \
    (uint8)(J1939DCM_DM13_BROADCAST_CMD_MASK << J1939DCM_DM13_NETWORK1_OFFSET_PROPRIETARY)

#define J1939DCM_DM13_NETWORK2_OFFSET_PROPRIETARY (uint8)2
#define J1939DCM_DM13_NETWORK2_MASK_PROPRIETARY \
    (uint8)(J1939DCM_DM13_BROADCAST_CMD_MASK << J1939DCM_DM13_NETWORK2_OFFSET_PROPRIETARY)

#define J1939DCM_DM13_J1939_NETWORK4_MASK (uint8)0x03

/******Macro for hold signal*********/
#define J1939DCM_DM13_HOLD_SIGNAL_BYTE     3u
#define J1939DCM_DM13_HOLD_SIGNAL_OFFSET   (uint8)4u
#define J1939DCM_DM13_HOLD_SIGNAL_MASK     (uint8)0xF0

#define J1939DCM_DM13_HOLD_SIGNAL_ALL      (uint8)0u
#define J1939DCM_DM13_HOLD_SIGNAL_MODIFIED (uint8)1u
#define J1939DCM_DM13_HOLD_SIGNAL_INVALID  (uint8)0xfu

/*****MAcro for Suspend Signal*******/
#define J1939DCM_DM13_SUSPEND_SIGNAL_BYTE       3
#define J1939DCM_DM13_LSB_BYTE_SUSPEND_DURATION 4
#define J1939DCM_DM13_MSB_BYTE_SUSPEND_DURATION 5
#define J1939DCM_DM13_MASK_SUSPEND_SIGNAL       (uint8)0x0F
#define J1939DCM_DM13_INVALID_SUSPEND_SIGNAL    (uint8)0xfu

#define J1939DCM_DM13_INF_ALL_SUSPEND_SIGNAL    (uint8)0
#define J1939DCM_DM13_INF_SOME_SUSPEND_SIGNAL   (uint8)1
#define J1939DCM_DM13_TMP_ALL_SUSPEND_SIGNAL    (uint8)2
#define J1939DCM_DM13_TMP_SOME_SUSPEND_SIGNAL   (uint8)3
#define J1939DCM_DM13_RESUME_SUSPEND_SIGNAL     (uint8)0x0E

/*broad cast status bit*/
#define J1939DCM_DM13_ALL_NORMAL_BROADCAST    (uint16)0xFFFF
#define J1939DCM_DM13_STATUS_NORMAL_BROADCAST (uint16)1
#define J1939DCM_DM13_STATUS_STOP_BROADCAST   (uint16)0
#define J1939DCM_DM13_HOLD_TIMEOUT_IN_SECOND  (uint8)6

#define J1939DCM_DM13_BIT_SET                 (uint16)1

/*******************************************************************************
**                      Private Type Definitions                              **
*******************************************************************************/

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*handle the broadcast command for the specified node*/
static FUNC(boolean, J1939DCM_CODE) J1939Dcm_Dm13HandleNodeBroadcastCmd(
    uint8 nodeIdx,
    P2CONST(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext);

/*handle all nodes broadcast command*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_Dm13HandleGlobalBroadcastCmd(P2CONST(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                              msgContext);
/*handle the hold signal*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_Dm13HandleHoldSignal(uint8 holdSignal);

/*handle current link broadcast command*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_Dm13HandleCurrLinkCmd(uint8 nodeIdx, uint8 chnlIdx, uint8 broadcastCmd);

/*handle broadcast command for specified network*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_Dm13HandleCmd(uint8 nodeIdx, J1939Dcm_BusTypeType busType, uint8 broadcastCmd);

/*reset all the channel of the node to normal*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_ResetChannelStatusOfNode(uint8 nodeIdx);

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
#define J1939DCM_START_SEC_VAR_INIT_16
#include "J1939Dcm_MemMap.h"
/*network broad cast status, one bit for one network. 1 for normal, 0 for stop*/
static VAR(uint16, J1939DCM_VAR_INIT_16) J1939Dcm_Dm13BroadCastStatus = J1939DCM_DM13_ALL_NORMAL_BROADCAST;
#define J1939DCM_STOP_SEC_VAR_INIT_16
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
/*network broad cast status modified status, TRUE for modified, FALSE for not
 * modified*/
static VAR(boolean, J1939DCM_VAR_CLEARED_BOOLEAN) J1939Dcm_Dm13BroadCastModified[J1939DCM_NODE_NUMBER_MAX];
#define J1939DCM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_VAR_CLEARED_16
#include "J1939Dcm_MemMap.h"
/*network broad cast timer for stopping hold, in counter of main function*/
static VAR(uint16, J1939DCM_VAR_CLEARED_16) J1939Dcm_Dm13BrdcastTimer[J1939DCM_NODE_NUMBER_MAX];
#define J1939DCM_STOP_SEC_VAR_CLEARED_16
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_VAR_CLEARED_PTR
#include "J1939Dcm_MemMap.h"
/*PB configuration sub member comMChnlRef point */
static P2CONST(NetworkHandleType, J1939DCM_VAR_CLEARED_32, J1939DCM_APPL_DATA) J1939Dcm_ComMRefPBCfgPtr;
#define J1939DCM_STOP_SEC_VAR_CLEARED_PTR
#include "J1939Dcm_MemMap.h"

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*initialize DM13 broadcast status*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InitDM13(P2CONST(NetworkHandleType, AUTOMATIC, J1939DCM_APPL_DATA) comMRefCfgPtr)
{
    J1939Dcm_ComMRefPBCfgPtr = comMRefCfgPtr;
    J1939Dcm_Dm13BroadCastStatus = J1939DCM_DM13_ALL_NORMAL_BROADCAST;
}

/*processor function for DM13*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM13Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    uint8 holdSignal;
    uint8 suspendSignal;
    uint8 nodeIdx;
    boolean accepted = FALSE;
    boolean ret;
    uint8 broadcastCmd;

    /*get hold signal value*/
    holdSignal = (uint8)(msgContext->bufferPtr[J1939DCM_DM13_HOLD_SIGNAL_BYTE] >> J1939DCM_DM13_HOLD_SIGNAL_OFFSET);
    /* get Suspend Signal */
    suspendSignal =
        (uint8)(msgContext->bufferPtr[J1939DCM_DM13_SUSPEND_SIGNAL_BYTE] & J1939DCM_DM13_MASK_SUSPEND_SIGNAL);
    if ((J1939DCM_DM13_HOLD_SIGNAL_INVALID == holdSignal) && (suspendSignal == J1939DCM_DM13_INVALID_SUSPEND_SIGNAL))
    {
        /*get current link broadcast command*/
        broadcastCmd = (uint8)((msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE1] & J1939DCM_DM13_CURRENT_LINK_MASK)
                               >> J1939DCM_DM13_CURRENT_LINK_OFFSET);
        if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
        {
            J1939Dcm_Dm13HandleCurrLinkCmd(msgContext->node, msgContext->chnlIdx, broadcastCmd);
            accepted = TRUE;
        }

        if (J1939DCM_ADDRESS_GLOBAL == msgContext->da)
        {
            /*handle all nodes for the specified network*/
            ret = J1939Dcm_Dm13HandleGlobalBroadcastCmd(msgContext);
            accepted = accepted | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
        }
        else
        {
            /*get node index by the address*/
            nodeIdx = J1939Dcm_GetNodeIdxByAddress(msgContext->da);

            if (nodeIdx < J1939DCM_NODE_NUMBER_MAX)
            {
                /*this command is accepted*/
                /*handle the broadcast command for the specified node*/
                ret = J1939Dcm_Dm13HandleNodeBroadcastCmd(nodeIdx, msgContext);
                accepted = accepted | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
            }
        }

        if ((boolean)TRUE == accepted)
        {
            /*notify BSWM*/
            BswM_J1939DcmBroadcastStatus(J1939Dcm_Dm13BroadCastStatus);
        }
    }
    /* hold signal shall sure each communications port to Do not Care/take no action (leave as is)(11b) */
    else if (
        ((0xffu == msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE1])
         && (0xffu == msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE2])
         && (0xffu == msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE3]))
        && ((holdSignal == J1939DCM_DM13_HOLD_SIGNAL_ALL) || (holdSignal == J1939DCM_DM13_HOLD_SIGNAL_MODIFIED)))
    {
        /*handle the hold signal*/
        J1939Dcm_Dm13HandleHoldSignal(holdSignal);
    }
    else
    {
        /* nothing */
    }

    J1939Dcm_InternalProcessDone(
        msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
        J1939RM_ACK_POSITIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
        J1939DCM_COMMON_MSG);
}

/*main function for DM13 handling of timer*/
FUNC(void, J1939DCM_CODE) J1939Dcm_InternalDM13MainFunction(void)
{
    uint8 nodeIdx;
    boolean found = FALSE;

    for (nodeIdx = 0; nodeIdx < J1939DCM_NODE_NUMBER_MAX; nodeIdx++)
    {
        if (0u != J1939Dcm_Dm13BrdcastTimer[nodeIdx])
        {
            J1939Dcm_Dm13BrdcastTimer[nodeIdx]--;
            if (0u == J1939Dcm_Dm13BrdcastTimer[nodeIdx])
            {
                /*timer timeout*/
                found = TRUE;

                /*reset all the channel of the node to normal*/
                J1939Dcm_ResetChannelStatusOfNode(nodeIdx);
                J1939Dcm_Dm13BroadCastModified[nodeIdx] = FALSE;
            }
        }
    }

    if ((boolean)TRUE == found)
    {
        /*notify BSWM*/
        BswM_J1939DcmBroadcastStatus(J1939Dcm_Dm13BroadCastStatus);
    }
}

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*handle all nodes broadcast command*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_Dm13HandleGlobalBroadcastCmd(P2CONST(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                              msgContext)
{
    uint8 nodeIdx;
    boolean result = FALSE;
    boolean ret;

    for (nodeIdx = 0; nodeIdx < J1939DCM_NODE_NUMBER_MAX; nodeIdx++)
    {
        ret = J1939Dcm_Dm13HandleNodeBroadcastCmd(nodeIdx, msgContext);
        result = result | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
    }

    return result;
}

/*handle the broadcast command for the specified node*/
static FUNC(boolean, J1939DCM_CODE) J1939Dcm_Dm13HandleNodeBroadcastCmd(
    uint8 nodeIdx,
    P2CONST(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    uint8 broadcastCmd;
    boolean result = FALSE;
    boolean ret;

    /*get J1587 broadcast command*/
    broadcastCmd = (uint8)((msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE1] & J1939DCM_DM13_J1587_MASK)
                           >> J1939DCM_DM13_J1587_OFFSET);
    if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
    {
        ret = J1939Dcm_Dm13HandleCmd(nodeIdx, J1939DCM_J1587, broadcastCmd);
        result = /*result | */ ret;
    }
    /*get J1922 broadcast command*/
    broadcastCmd = (uint8)((msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE1] & J1939DCM_DM13_J1922_MASK)
                           >> J1939DCM_DM13_J1922_OFFSET);
    if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
    {
        ret = J1939Dcm_Dm13HandleCmd(nodeIdx, J1939DCM_J1922, broadcastCmd);
        result = result | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
    }

    /*get J1939 network #1 broadcast command*/
    broadcastCmd = (uint8)(msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE1] & J1939DCM_DM13_J1939_NETWORK1_MASK);
    if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
    {
        ret = J1939Dcm_Dm13HandleCmd(nodeIdx, J1939DCM_J1939_NETWORK_1, broadcastCmd);
        result = result | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
    }

    /*get J1939 network #2 broadcast command*/
    broadcastCmd = (uint8)((msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE2] & J1939DCM_DM13_J1939_NETWORK2_MASK)
                           >> J1939DCM_DM13_J1939_NETWORK2_OFFSET);
    if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
    {
        ret = J1939Dcm_Dm13HandleCmd(nodeIdx, J1939DCM_J1939_NETWORK_2, broadcastCmd);
        result = result | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
    }

    /*get ISO9141 broadcast command*/
    broadcastCmd = (uint8)((msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE2] & J1939DCM_DM13_ISO9141_MASK)
                           >> J1939DCM_DM13_ISO9141_OFFSET);
    if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
    {
        ret = J1939Dcm_Dm13HandleCmd(nodeIdx, J1939DCM_ISO9141, broadcastCmd);
        result = result | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
    }

    /*get J1850 broadcast command*/
    broadcastCmd = (uint8)((msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE2] & J1939DCM_DM13_J1850_MASK)
                           >> J1939DCM_DM13_J1850_OFFSET);
    if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
    {
        ret = J1939Dcm_Dm13HandleCmd(nodeIdx, J1939DCM_J1850, broadcastCmd);
        result = result | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
    }

    /*get other manufacture specified port broadcast command*/
    broadcastCmd = (uint8)(msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE2] & J1939DCM_DM13_OTHER_PORT_MASK);
    if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
    {
        ret = J1939Dcm_Dm13HandleCmd(nodeIdx, J1939DCM_OTHER, broadcastCmd);
        result = result | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
    }

    /*get J1939 network #3 broadcast command*/
    broadcastCmd = (uint8)((msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE3] & J1939DCM_DM13_J1939_NETWORK3_MASK)
                           >> J1939DCM_DM13_J1939_NETWORK3_OFFSET);
    if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
    {
        ret = J1939Dcm_Dm13HandleCmd(nodeIdx, J1939DCM_J1939_NETWORK_3, broadcastCmd);
        result = result | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
    }

    /*get proprietary network #1 broadcast command*/
    broadcastCmd = (uint8)((msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE3] & J1939DCM_DM13_NETWORK1_MASK_PROPRIETARY)
                           >> J1939DCM_DM13_NETWORK1_OFFSET_PROPRIETARY);
    if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
    {
        ret = J1939Dcm_Dm13HandleCmd(nodeIdx, J1939DCM_PROPRIETARY_NETWORK_1, broadcastCmd);
        result = result | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
    }

    /*get proprietary network #2 broadcast command*/
    broadcastCmd = (uint8)((msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE3] & J1939DCM_DM13_NETWORK2_MASK_PROPRIETARY)
                           >> J1939DCM_DM13_NETWORK2_OFFSET_PROPRIETARY);
    if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
    {
        ret = J1939Dcm_Dm13HandleCmd(nodeIdx, J1939DCM_PROPRIETARY_NETWORK_2, broadcastCmd);
        result = result | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
    }

    /*get J1939 network #4 broadcast command*/
    broadcastCmd = (uint8)(msgContext->bufferPtr[J1939DCM_DM13_CMD_BYTE3] & J1939DCM_DM13_J1939_NETWORK4_MASK);
    if (J1939DCM_DM13_BROADCAST_CMD_RESERVED != broadcastCmd)
    {
        ret = J1939Dcm_Dm13HandleCmd(nodeIdx, J1939DCM_J1939_NETWORK_4, broadcastCmd);
        result = result | ret; /* PRQA S 4502, 4430 */ /* VL_J1939Dcm_4502, VL_J1939Dcm_4430 */
    }
    return result;
}

/*handle the hold signal*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_Dm13HandleHoldSignal(uint8 holdSignal)
{
    uint8 nodeIdx;

    if (J1939DCM_DM13_HOLD_SIGNAL_ALL == holdSignal)
    {
        /*hold for all devices*/
        for (nodeIdx = 0; nodeIdx < J1939DCM_NODE_NUMBER_MAX; nodeIdx++)
        {
            if (0u != J1939Dcm_Dm13BrdcastTimer[nodeIdx])
            {
                /*re-start the supervision timeout for 6 seconds*/
                J1939Dcm_Dm13BrdcastTimer[nodeIdx] = J1939Dcm_TimeoutOneSecond * J1939DCM_DM13_HOLD_TIMEOUT_IN_SECOND;
            }
        }
    }
    else
    {
        /*only hold the modified devices*/
        for (nodeIdx = 0; nodeIdx < J1939DCM_NODE_NUMBER_MAX; nodeIdx++)
        {
            if ((0u != J1939Dcm_Dm13BrdcastTimer[nodeIdx])
                && ((boolean)TRUE == J1939Dcm_Dm13BroadCastModified[nodeIdx]))
            {
                /*re-start the supervision timeout for 6 seconds*/
                J1939Dcm_Dm13BrdcastTimer[nodeIdx] = J1939Dcm_TimeoutOneSecond * J1939DCM_DM13_HOLD_TIMEOUT_IN_SECOND;
            }
        }
    }
}

/*handle current link broadcast command*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_Dm13HandleCurrLinkCmd(uint8 nodeIdx, uint8 chnlIdx, uint8 broadcastCmd)
{
    NetworkHandleType networkIndex = J1939Dcm_ComMRefPBCfgPtr[chnlIdx];
    switch (broadcastCmd)
    {
    case J1939DCM_DM13_BROADCAST_CMD_START:
        /*start current link broadcast */
        J1939Dcm_Dm13BroadCastStatus =
            (uint16)(J1939Dcm_Dm13BroadCastStatus | (J1939DCM_DM13_STATUS_NORMAL_BROADCAST << networkIndex));

        /*stop hold timer*/
        if (0u != J1939Dcm_Dm13BrdcastTimer[nodeIdx])
        {
            J1939Dcm_Dm13BrdcastTimer[nodeIdx] = 0;
        }
        /*clear modified flag*/
        J1939Dcm_Dm13BroadCastModified[nodeIdx] = FALSE;
        break;
    case J1939DCM_DM13_BROADCAST_CMD_STOP:
        /*stop current link broadcast*/
        J1939Dcm_Dm13BroadCastStatus =
            (uint16)(J1939Dcm_Dm13BroadCastStatus & (~(J1939DCM_DM13_STATUS_NORMAL_BROADCAST << networkIndex)));

        /*start hold timer*/
        J1939Dcm_Dm13BrdcastTimer[nodeIdx] = J1939Dcm_TimeoutOneSecond * J1939DCM_DM13_HOLD_TIMEOUT_IN_SECOND;

        /*set modified flag*/
        J1939Dcm_Dm13BroadCastModified[nodeIdx] = TRUE;
        break;
    case J1939DCM_DM13_BROADCAST_CMD_NO_ACTION:
        /*leave as it*/
        /*clear modified flag*/
        J1939Dcm_Dm13BroadCastModified[nodeIdx] = FALSE;
        break;
    default:
        /*reserved*/
        break;
    }
}

/*handle broadcast command for specified network*/
static FUNC(boolean, J1939DCM_CODE)
    J1939Dcm_Dm13HandleCmd(uint8 nodeIdx, J1939Dcm_BusTypeType busType, uint8 broadcastCmd)
{
    uint8 chnlIdx;
    boolean found = FALSE;

    for (chnlIdx = 0; chnlIdx < J1939DCM_CHANNEL_NUMBER_MAX; chnlIdx++)
    {
        if (((boolean)TRUE == J1939Dcm_NodeChannelRef[nodeIdx][chnlIdx])
            && (J1939Dcm_channelBusType[chnlIdx] == busType))
        {
            /*node-channel found*/
            found = TRUE;
            NetworkHandleType networkIndex = J1939Dcm_ComMRefPBCfgPtr[chnlIdx];

            /*update network broadcast status*/
            if (J1939DCM_DM13_BROADCAST_CMD_START == broadcastCmd)
            {
                /*set to normal*/
                J1939Dcm_Dm13BroadCastStatus =
                    (uint16)(J1939Dcm_Dm13BroadCastStatus | (J1939DCM_DM13_STATUS_NORMAL_BROADCAST << networkIndex));
            }
            else if (J1939DCM_DM13_BROADCAST_CMD_STOP == broadcastCmd)
            {
                /*stop broadcast*/
                J1939Dcm_Dm13BroadCastStatus =
                    (uint16)(J1939Dcm_Dm13BroadCastStatus & (~(J1939DCM_DM13_STATUS_NORMAL_BROADCAST << networkIndex)));
            }
            else
            {
                /*leave as it*/
            }
        }
    } /*END of for*/

    if ((boolean)TRUE == found)
    {
        /*start or stop timeout for node*/
        if (J1939DCM_DM13_BROADCAST_CMD_START == broadcastCmd)
        {
            J1939Dcm_Dm13BrdcastTimer[nodeIdx] = 0;
            J1939Dcm_Dm13BroadCastModified[nodeIdx] = FALSE;
        }
        else if (J1939DCM_DM13_BROADCAST_CMD_STOP == broadcastCmd)
        {
            J1939Dcm_Dm13BrdcastTimer[nodeIdx] = J1939Dcm_TimeoutOneSecond * J1939DCM_DM13_HOLD_TIMEOUT_IN_SECOND;
            J1939Dcm_Dm13BroadCastModified[nodeIdx] = TRUE;
        }
        else
        {
            /*leave as it*/
        }
    }

    return found;
}

/*reset all the channel of the node to normal*/
static FUNC(void, J1939DCM_CODE) J1939Dcm_ResetChannelStatusOfNode(uint8 nodeIdx)
{
    uint8 chnlIdx;

    for (chnlIdx = 0; chnlIdx < J1939DCM_CHANNEL_NUMBER_MAX; chnlIdx++)
    {
        if ((boolean)TRUE == J1939Dcm_NodeChannelRef[nodeIdx][chnlIdx])
        {
            NetworkHandleType networkIndex = J1939Dcm_ComMRefPBCfgPtr[chnlIdx];

            J1939Dcm_Dm13BroadCastStatus =
                (uint16)(J1939Dcm_Dm13BroadCastStatus | (J1939DCM_DM13_STATUS_NORMAL_BROADCAST << networkIndex));
        }
    }
}

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

#endif /*J1939DCM_DM13_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
