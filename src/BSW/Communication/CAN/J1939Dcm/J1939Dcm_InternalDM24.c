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
**  FILENAME    : J1939Dcm_InternalDM24.c                                     **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION :                                                             **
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
#if (J1939DCM_DM24_SUPPORT == STD_ON)

#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
#define J1939DCM_DM24_DATA_ONE_GROUP_LEN         (uint8)4

#define J1939DCM_DM24_SPN_LSB_OFFSET             0u
#define J1939DCM_DM24_SPN_MID_OFFSET             1u
#define J1939DCM_DM24_SPN_MSB_OFFSET             2u
#define J1939DCM_DM24_SPN_MSB_BIT_OFFSET         5u
#define J1939DCM_DM24_SPN_MSB_BIT_MASK           (uint8)0x07

#define J1939DCM_DM24_SPN_LENGTH_OFFSET          3u

#define J1939DCM_DM24_DATA_BYTE5_OFFSET          4u
#define J1939DCM_DM24_DATA_BYTE6_OFFSET          5u
#define J1939DCM_DM24_DATA_BYTE7_OFFSET          6u
#define J1939DCM_DM24_DATA_BYTE8_OFFSET          7u

#define J1939DCM_DM24_SUPPORT_TYPE_DEFAULT       0x1F

#define J1939DCM_DM24_SUPPORT_EX_FREEZE_FRAME    (uint8)0xFE
#define J1939DCM_DM24_SUPPORT_DATA_STREAM        (uint8)0xFD
#define J1939DCM_DM24_SUPPORT_SCALED_TEST_RESULT (uint8)0xFB

/*******************************************************************************
**                      Private Type Definitions                              **
*******************************************************************************/

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*start DM24 freeze frame process*/
static FUNC(Std_ReturnType, J1939DCM_CODE)
    J1939Dcm_Dm24ProcessStart(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext);

/*DM24 processing for get filtered freeze frame, with freeze frame kind set to
 * DEM_J1939DCM_SPNS_IN_EXPANDED_FREEZEFRAME, and handle data stream*/
static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_DM24DEMFreezeFrameProcessNext(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) processDonePtr);

/*Check if the supported SPN is in SPNsInDataStream*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_Dm24GetIndexSPNInDataStream(uint8 node, uint32 spn);

/*Append the remain SPNs in Data Stream to the response*/
static FUNC(void, J1939DCM_CODE)
    J1939Dcm_DM24AppendRemainSPNInDataStream(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                                 msgContext);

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
/*flag to indication process started or not*/
#define J1939DCM_START_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
static VAR(boolean, J1939DCM_VAR_CLEARED_BOOLEAN) J1939Dcm_DM24started;
#define J1939DCM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"

/*Save the index that have been used of SPNinDataStream.*/
#define J1939DCM_START_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"
/*SPN both in expanded freeze frame and data stream counter*/
static VAR(uint8, J1939DCM_VAR_CLEARED_8) J1939Dcm_DM24SPNInDataStreamCounter;
#define J1939DCM_STOP_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"

#if (J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX > 0)
#define J1939DCM_START_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"
/*Save index of SPN in data stream*/
static VAR(uint8, J1939DCM_VAR_CLEARED_8) J1939Dcm_DM24IndexUsed[J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX];
#define J1939DCM_STOP_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"
#endif /* J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX > 0*/
/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*processor function for DM24*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM24Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Dem_ReturnSetFilterType ret;
    boolean processDone;

    if ((boolean)FALSE == J1939Dcm_DM24started)
    {
        /*start freeze frame process*/
        ret = J1939Dcm_Dm24ProcessStart(msgContext);

        if (E_OK != ret)
        {
            /*Send negative acknowledgment*/
            J1939Dcm_InternalSendACK(
                msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                J1939RM_ACK_NEGATIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                J1939DCM_COMMON_MSG);
        }
    }

    if ((boolean)TRUE == J1939Dcm_DM24started)
    {
        /*get next filtered element data information*/
        ret = J1939Dcm_DM24DEMFreezeFrameProcessNext(msgContext, &processDone);
        if (E_OK != ret)
        {
            /*error happened, send negative acknowledgment*/
            J1939Dcm_InternalSendACK(
                msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                J1939RM_ACK_NEGATIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                J1939DCM_COMMON_MSG);
            J1939Dcm_DM24started = FALSE;
        }
        else if ((boolean)TRUE == processDone)
        {
            /*process finished successfully, start transmitting response*/
            J1939Dcm_InternalProcessDone(
                msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                J1939RM_ACK_POSITIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                J1939DCM_COMMON_MSG);
            J1939Dcm_DM24started = FALSE;
        }
        else
        {
            /*postponed to the next J1939Dcm_MainFunction call*/
        }
    }
}

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*start DM24 freeze frame process*/
static FUNC(Std_ReturnType, J1939DCM_CODE)
    J1939Dcm_Dm24ProcessStart(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Std_ReturnType result = E_NOT_OK;
    Dem_ReturnSetFilterType ret;

    /*set filter*/
    ret = Dem_J1939DcmSetFreezeFrameFilter(
        DEM_J1939DCM_SPNS_IN_EXPANDED_FREEZEFRAME,
        J1939Dcm_Config.globalNode[msgContext->node]);
    if (DEM_FILTER_ACCEPTED == ret)
    {
        J1939Dcm_DM24started = TRUE;
        J1939Dcm_DM24SPNInDataStreamCounter = 0;
        msgContext->bufOffset = 0;
        result = E_OK;
    }
    else
    {
        /*Can not set DEM Filter. Return E_NOT_OK*/
    }
    return result;
}

/*DM24 processing for get filtered freeze frame, with freeze frame kind set to
 * DEM_J1939DCM_SPNS_IN_EXPANDED_FREEZEFRAME, and handle data stream*/
static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_DM24DEMFreezeFrameProcessNext(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) processDonePtr)
{
    Std_ReturnType result = E_OK;
    Dem_ReturnGetNextFilteredElementType frameRet = DEM_FILTERED_OK;
    uint8 framePerMain = 0;
    uint32 spnSupported;
    uint8 spnDataLength;
    uint8 spnMsb;
    uint8 indexSPNInDataStream;
    uint16 offset;
    boolean found;

    while ((DEM_FILTERED_OK == frameRet) && (framePerMain < J1939DCM_MAX_FREEZEFRAMES_PER_MAIN_FUNCTION))
    {
        frameRet = Dem_J1939DcmGetNextSPNInFreezeFrame(&spnSupported, &spnDataLength);
        if (DEM_FILTERED_OK == frameRet)
        {
            framePerMain++;
            /*Bound Check*/
            if ((msgContext->bufOffset) > (J1939DCM_COMMON_BUFFER_SIZE - J1939DCM_DM24_DATA_ONE_GROUP_LEN))
            {
                frameRet = DEM_FILTERED_NO_MATCHING_ELEMENT;
                break;
            }
            SchM_Enter_J1939Dcm_MessageContext();
            /*Add new SPN and length to response*/
            offset = msgContext->bufOffset;
#if (J1939DCM_DM24_SPN_LSB_OFFSET != 0u)
            msgContext->bufferPtr[offset + J1939DCM_DM24_SPN_LSB_OFFSET] = (uint8)spnSupported;
#else
            msgContext->bufferPtr[offset] = (uint8)spnSupported;
#endif /* J1939DCM_DM24_SPN_LSB_OFFSET != 0u */
            msgContext->bufferPtr[offset + J1939DCM_DM24_SPN_MID_OFFSET] =
                (uint8)(spnSupported >> J1939DCM_CONST_NUMBER_8);
            /*Handle the byte of SPN most significant bits and SPN Support Type*/
            spnMsb = (uint8)(spnSupported >> J1939DCM_CONST_NUMBER_16);
            spnMsb = (uint8)((spnMsb & J1939DCM_DM24_SPN_MSB_BIT_MASK) << J1939DCM_DM24_SPN_MSB_BIT_OFFSET);
            /*Default not support expanded freeze frame, data stream and scaled test result. Set all support bits
             * as 1.*/
            spnMsb = spnMsb | (uint8)J1939DCM_DM24_SUPPORT_TYPE_DEFAULT;
            /*the bit 1 Supported in Expanded Freeze Frame in 'SPN support type' shall be set to 0*/
            spnMsb = spnMsb & (uint8)J1939DCM_DM24_SUPPORT_EX_FREEZE_FRAME;
            /*check if the SPN supported is in the configured node SPNInDataStream*/
            indexSPNInDataStream = J1939Dcm_Dm24GetIndexSPNInDataStream(msgContext->node, spnSupported);
            if (J1939DCM_CONST_NUMBER_255 != indexSPNInDataStream)
            {
                /*The bit 2 'Supported in Data Stream' in 'SPN support type' shall be set to 0*/
                spnMsb = spnMsb & J1939DCM_DM24_SUPPORT_DATA_STREAM;
                /*Check whether this SPN has been saved or not*/
                found = FALSE;
#if (J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX > 0)
                for (uint8 index = 0; (index < J1939Dcm_DM24SPNInDataStreamCounter) && ((boolean)FALSE == found);
                     index++)
                {
                    if (J1939Dcm_DM24IndexUsed[index] == indexSPNInDataStream)
                    {
                        found = TRUE;
                    }
                }
#endif /* J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX > 0 */
                if ((boolean)TRUE == found)
                {
                    /*This SPN has been saved. Do not save it again*/
                }
                else
                {
#if (J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX > 0)
                    /*Save this SPN index of SPNInDataStream*/
                    if (J1939Dcm_DM24SPNInDataStreamCounter < J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX)
                    {
                        J1939Dcm_DM24IndexUsed[J1939Dcm_DM24SPNInDataStreamCounter] = indexSPNInDataStream;
                        J1939Dcm_DM24SPNInDataStreamCounter++;
                    }
#endif /* J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX > 0 */
                }
            }
            else
            {
                /*This SPN does not support Data Stream*/
            }

            msgContext->bufferPtr[offset + J1939DCM_DM24_SPN_MSB_OFFSET] = spnMsb;

            /*'SPN Data Length'*/
            msgContext->bufferPtr[offset + J1939DCM_DM24_SPN_LENGTH_OFFSET] = spnDataLength;

            /*update total data length of response*/
            msgContext->bufOffset = offset + J1939DCM_DM24_DATA_ONE_GROUP_LEN;

            SchM_Exit_J1939Dcm_MessageContext();
        }
    }

    if (DEM_FILTERED_NO_MATCHING_ELEMENT == frameRet)
    {
        /*Append the remain SPNs in Data Stream to the response*/
        J1939Dcm_DM24AppendRemainSPNInDataStream(msgContext);
        SchM_Enter_J1939Dcm_MessageContext();
        /*Fill redundant bytes*/
        if (0u == msgContext->bufOffset)
        {
            msgContext->bufferPtr[J1939DCM_DM24_SPN_LSB_OFFSET] = 0;
            msgContext->bufferPtr[J1939DCM_DM24_SPN_MID_OFFSET] = 0;
            msgContext->bufferPtr[J1939DCM_DM24_SPN_MSB_OFFSET] = J1939DCM_DM24_SUPPORT_TYPE_DEFAULT;
            msgContext->bufferPtr[J1939DCM_DM24_SPN_LENGTH_OFFSET] = 0;
            msgContext->bufOffset = J1939DCM_DM24_DATA_ONE_GROUP_LEN;
        }
        if (J1939DCM_DM24_DATA_ONE_GROUP_LEN == msgContext->bufOffset)
        {
            offset = msgContext->bufOffset;
            msgContext->bufferPtr[offset + J1939DCM_DM24_SPN_LSB_OFFSET] = 0;
            msgContext->bufferPtr[offset + J1939DCM_DM24_SPN_MID_OFFSET] = 0;
            msgContext->bufferPtr[offset + J1939DCM_DM24_SPN_MSB_OFFSET] = J1939DCM_DM24_SUPPORT_TYPE_DEFAULT;
            msgContext->bufferPtr[offset + J1939DCM_DM24_SPN_LENGTH_OFFSET] = 0;
            msgContext->bufOffset = J1939DCM_CONST_NUMBER_8;
        }
        SchM_Exit_J1939Dcm_MessageContext();
        /*process finished*/
        *processDonePtr = TRUE;
    }
    else if ((DEM_FILTERED_PENDING == frameRet) || (DEM_FILTERED_OK == frameRet))
    {
        /*In this case, the execution is postponed to the next
         * J1939Dcm_MainFunction call*/
        *processDonePtr = FALSE;
    }
    else
    {
        /*error happened*/
#if (J1939DCM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(
            J1939DCM_MODULE_ID,
            J1939DCM_INSTANCE_ID,
            J1939DCM_SERVICE_ID_MAINFUNCTION,
            J1939DCM_E_BUFFER_TOO_SMALL);
#endif /*J1939DCM_DEV_ERROR_DETECT == STD_ON*/
        result = E_NOT_OK;
    }

    return result;
}

/*Check if the supported SPN is in SPNsInDataStream*/
static FUNC(uint8, J1939DCM_CODE) J1939Dcm_Dm24GetIndexSPNInDataStream(uint8 node, uint32 spn)
{
    uint8 index;
    uint8 numOfSPN;
    uint8 result = J1939DCM_CONST_NUMBER_255;

    numOfSPN = J1939Dcm_NodeSPNs[node].numOfSPNDataStream;
    for (index = 0; (J1939DCM_CONST_NUMBER_255 == result) && (index < numOfSPN); index++)
    {
        if (spn == J1939Dcm_NodeSPNs[node].SPNInDataStream[index])
        {
            result = index;
        }
    }

    return result;
}

/*Append the remain SPNs in Data Stream to the response*/
static FUNC(void, J1939DCM_CODE)
    J1939Dcm_DM24AppendRemainSPNInDataStream(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                                 msgContext)
{
    uint8 indexOfSPNInDataStream;
#if (J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX > 0)
    uint8 indexOfSPNUsed;
#endif
    uint8 numOfSPN;
    boolean found;
    uint16 offset;
    uint32 spnSupported;
    uint8 spnMsb;

    numOfSPN = J1939Dcm_NodeSPNs[msgContext->node].numOfSPNDataStream;
    /*Append the remain SPNs in Data Stream to the response*/
    for (indexOfSPNInDataStream = 0; indexOfSPNInDataStream < numOfSPN; indexOfSPNInDataStream++)
    {
        found = FALSE;
#if (J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX > 0)
        for (indexOfSPNUsed = 0; (indexOfSPNUsed < J1939Dcm_DM24SPNInDataStreamCounter) && ((boolean)FALSE == found);
             indexOfSPNUsed++)
        {
            /*Check whether the SPNs in Data Stream have already been append to response.*/
            if (J1939Dcm_DM24IndexUsed[indexOfSPNUsed] == indexOfSPNInDataStream)
            {
                found = TRUE;
            }
        }
#endif /* J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX > 0 */
        /*Bound Check*/
        if ((msgContext->bufOffset) > (J1939DCM_COMMON_BUFFER_SIZE - J1939DCM_DM24_DATA_ONE_GROUP_LEN))
        {
            break;
        }

        if ((boolean)TRUE == found)
        {
            /*This SPN has already been encoded into the response. It supports expanded freeze frame as well*/
        }
        else
        {
            SchM_Enter_J1939Dcm_MessageContext();
            /*Encode this SPN into response*/
            spnSupported = J1939Dcm_NodeSPNs[msgContext->node].SPNInDataStream[indexOfSPNInDataStream];
            offset = msgContext->bufOffset;

            msgContext->bufferPtr[offset /* + J1939DCM_DM24_SPN_LSB_OFFSET*/] = (uint8)spnSupported;
            msgContext->bufferPtr[offset + J1939DCM_DM24_SPN_MID_OFFSET] =
                (uint8)(spnSupported >> J1939DCM_CONST_NUMBER_8);
            spnMsb = (uint8)(spnSupported >> J1939DCM_CONST_NUMBER_16);
            spnMsb = (uint8)((spnMsb & J1939DCM_DM24_SPN_MSB_BIT_MASK) << J1939DCM_DM24_SPN_MSB_BIT_OFFSET);
            /*Default not support expanded freeze frame, data stream and scaled test result. Set all support bits
             * as 1.*/
            spnMsb = spnMsb | (uint8)J1939DCM_DM24_SUPPORT_TYPE_DEFAULT;
            /*the bit 2 'Supported in Data Stream' in 'SPN support type' shall be set as 0*/
            spnMsb = spnMsb & J1939DCM_DM24_SUPPORT_DATA_STREAM;
            msgContext->bufferPtr[offset + J1939DCM_DM24_SPN_MSB_OFFSET] = spnMsb;

            /*'SPN Data Length' shall be set as 0*/
            msgContext->bufferPtr[offset + J1939DCM_DM24_SPN_LENGTH_OFFSET] = 0;

            /*update total data length of response*/
            msgContext->bufOffset = offset + J1939DCM_DM24_DATA_ONE_GROUP_LEN;

            SchM_Exit_J1939Dcm_MessageContext();
        }
    }
}

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

#endif /*J1939DCM_DM24_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
