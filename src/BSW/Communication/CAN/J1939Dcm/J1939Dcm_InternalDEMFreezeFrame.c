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
**  FILENAME    : J1939Dcm_InternalDEMFreezeFrame.c                           **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : Freeze frame process implementation for DMx                 **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Dcm_Internal.h"

#if ((J1939DCM_DM04_SUPPORT == STD_ON) || (J1939DCM_DM25_SUPPORT == STD_ON))
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
/*offset for freeze frame length information*/
#define J1939DCM_FREEZE_FRAME_LENGTH_OFFSET 0u

/*offset for DTC least byte*/
#define J1939DCM_FREEZE_FRAME_SPN_LSB_OFFSET 1u

/*offset for DTC middle byte*/
#define J1939DCM_FREEZE_FRAME_SPN_MID_OFFSET 2u

/*offset for DTC significant byte*/
#define J1939DCM_FREEZE_FRAME_SPN_MSB_OFFSET 3u

/*offset for DTC occurrence counter*/
#define J1939DCM_FREEZE_FRAME_SPN_OC_OFFSET 4u

/*offset for freeze frame other data information*/
#define J1939DCM_FREEZE_FRAME_OTHER_DATA_OFFSET  5u

#define J1939DCM_OTHER_DATA1_OFFSET_FREEZE_FRAME 6u
#define J1939DCM_OTHER_DATA2_OFFSET_FREEZE_FRAME 7u

/*******************************************************************************
**                      Private Type Definitions                              **
*******************************************************************************/

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/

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
#define J1939DCM_START_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"
/*processed freeze frame total counter*/
static VAR(uint8, J1939DCM_VAR_CLEARED_8) J1939Dcm_DMxFreezeFrameCounter;
#define J1939DCM_STOP_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"
/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*Initialize for Freeze frame status*/
FUNC(void, J1939DCM_CODE) J1939Dcm_InitFreezeframeStatus(void)
{
    J1939Dcm_DMxFreezeFrameCounter = 0;
}

/*DMx processing for get filtered freeze frame, with freeze frame kind set to
 * FREEZEFREAM or EXPANDED_FREEZEFRAME*/
FUNC(Std_ReturnType, J1939DCM_CODE)
J1939Dcm_DMxDEMFreezeFrameProcessNext(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) processDonePtr)
{
    Std_ReturnType result = E_OK;
    Dem_ReturnGetNextFilteredElementType frameRet = DEM_FILTERED_OK;
    uint8 framePerMain = 0;
    uint32 dtc;
    uint8 dtcOC;
    uint16 bufSize;

    while ((DEM_FILTERED_OK == frameRet) && (framePerMain < J1939DCM_MAX_FREEZEFRAMES_PER_MAIN_FUNCTION))
    {
        bufSize = J1939DCM_COMMON_BUFFER_SIZE - msgContext->bufOffset - J1939DCM_FREEZE_FRAME_OTHER_DATA_OFFSET;
        frameRet = Dem_J1939DcmGetNextFreezeFrame(
            &dtc,
            &dtcOC,
            &(msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_OTHER_DATA_OFFSET]),
            &bufSize);

        if (DEM_FILTERED_OK == frameRet)
        {
            SchM_Enter_J1939Dcm_MessageContext();
            framePerMain++;
            J1939Dcm_DMxFreezeFrameCounter++;
            /*Calculate the (expanded) freeze frame length*/
            bufSize = bufSize + J1939DCM_FREEZE_FRAME_OTHER_DATA_OFFSET - J1939DCM_FREEZE_FRAME_SPN_LSB_OFFSET;
            /*Encode (expanded) freeze frame data into response*/
#if (J1939DCM_FREEZE_FRAME_LENGTH_OFFSET != 0u)
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_LENGTH_OFFSET] = (uint8)bufSize;
#else
            msgContext->bufferPtr[msgContext->bufOffset] = (uint8)bufSize;
#endif /* J1939DCM_FREEZE_FRAME_LENGTH_OFFSET !=0u */
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_SPN_LSB_OFFSET] = (uint8)dtc;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_SPN_MID_OFFSET] =
                (uint8)(dtc >> J1939DCM_CONST_NUMBER_8);
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_SPN_MSB_OFFSET] =
                (uint8)(dtc >> J1939DCM_CONST_NUMBER_16);
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_SPN_OC_OFFSET] = dtcOC;
            /*Update offset value*/
            msgContext->bufOffset = msgContext->bufOffset + bufSize + J1939DCM_FREEZE_FRAME_SPN_LSB_OFFSET;
            SchM_Exit_J1939Dcm_MessageContext();
        }
    }

    if (DEM_FILTERED_NO_MATCHING_ELEMENT == frameRet)
    {
        /*process finished*/
        *processDonePtr = TRUE;
        SchM_Enter_J1939Dcm_MessageContext();
        if (0u == J1939Dcm_DMxFreezeFrameCounter)
        {
#if (J1939DCM_FREEZE_FRAME_LENGTH_OFFSET != 0u)
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_LENGTH_OFFSET] = 0;
#else
            msgContext->bufferPtr[msgContext->bufOffset] = 0;
#endif /* J1939DCM_FREEZE_FRAME_LENGTH_OFFSET !=0u */
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_SPN_LSB_OFFSET] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_SPN_MID_OFFSET] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_SPN_MSB_OFFSET] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_SPN_OC_OFFSET] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_FREEZE_FRAME_OTHER_DATA_OFFSET] =
                J1939DCM_CONST_NUMBER_255;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_OTHER_DATA1_OFFSET_FREEZE_FRAME] =
                J1939DCM_CONST_NUMBER_255;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_OTHER_DATA2_OFFSET_FREEZE_FRAME] =
                J1939DCM_CONST_NUMBER_255;
            msgContext->bufOffset = J1939DCM_CONST_NUMBER_8;
        }
        /*reset the total counter*/
        J1939Dcm_DMxFreezeFrameCounter = 0;
        SchM_Exit_J1939Dcm_MessageContext();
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
        result = E_NOT_OK;
        /*reset the total counter*/
        J1939Dcm_DMxFreezeFrameCounter = 0;
    }

    return result;
}

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/

#endif /*J1939DCM_DM04_SUPPORT == STD_ON || J1939DCM_DM25_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
