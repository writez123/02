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
**  FILENAME    : J1939Dcm_InternalDM31.c                                     **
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

#if (J1939DCM_DM31_SUPPORT == STD_ON)
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
#define J1939DCM_DM31_ONE_LOOP_LEN (uint8)6

/*DM31 data structure*/
#define J1939DCM_DM31_SPN_LSB_OFFSET   0u
#define J1939DCM_DM31_SPN_MID_OFFSET   1u
#define J1939DCM_DM31_SPN_MSB_OFFSET   2u
#define J1939DCM_DM31_OC_CM_OFFSET     3u
#define J1939DCM_DM31_LAMPSTATUS_BYTE1 4u
#define J1939DCM_DM31_LAMPSTATUS_BYTE2 5u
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
/*flag to indication process started or not*/
#define J1939DCM_START_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
static VAR(boolean, J1939DCM_VAR_CLEARED_BOOLEAN) J1939Dcm_DM31started; /* PRQA S 3218 */ /* VL_J1939Dcm_3218 */
#define J1939DCM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"
/*processed DTC counter*/
static VAR(uint8, J1939DCM_VAR_CLEARED_8) J1939Dcm_DM31DTCCounter; /* PRQA S 3218 */ /* VL_J1939Dcm_3218 */
#define J1939DCM_STOP_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"
/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*processor function for DM31*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM31Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Dem_ReturnGetNextFilteredElementType dtcRet = DEM_FILTERED_OK;
    uint8 dtcPerMain = 0;
    Dem_J1939DcmLampStatusType lampStatus;
    uint32 dtc;
    uint8 dtcOC;

    if ((boolean)FALSE == J1939Dcm_DM31started)
    {
        /*call the function Dem_J1939DcmFirstDTCwithLampStatus to start the
         * data streaming*/
        Dem_J1939DcmFirstDTCwithLampStatus(J1939Dcm_Config.globalNode[msgContext->node]);
        SchM_Enter_J1939Dcm_MessageContext();
        msgContext->bufOffset = 0;
        SchM_Exit_J1939Dcm_MessageContext();
        J1939Dcm_DM31DTCCounter = 0;
        J1939Dcm_DM31started = TRUE;
    }

    /*calling the Dem_J1939DcmGetNextDTCwithLampStatus*/
    while ((dtcPerMain < J1939DCM_MAX_DTCS_PER_MAIN_FUNCTION) && (DEM_FILTERED_OK == dtcRet))
    {
        dtcRet = Dem_J1939DcmGetNextDTCwithLampStatus(&lampStatus, &dtc, &dtcOC);
        if (DEM_FILTERED_OK == dtcRet)
        {
            dtcPerMain++;
            /*Bound Check*/
            if ((msgContext->bufOffset) > (J1939DCM_COMMON_BUFFER_SIZE - J1939DCM_DM31_ONE_LOOP_LEN))
            {
                dtcRet = DEM_FILTERED_NO_MATCHING_ELEMENT;
                break;
            }
            SchM_Enter_J1939Dcm_MessageContext();
            J1939Dcm_DM31DTCCounter++;
            /*dtc*/
#if (J1939DCM_DM31_SPN_LSB_OFFSET != 0u)
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM31_SPN_LSB_OFFSET] = (uint8)dtc;
#else
            msgContext->bufferPtr[msgContext->bufOffset] = (uint8)dtc;
#endif /* J1939DCM_DM31_SPN_LSB_OFFSET != 0u */

            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM31_SPN_MID_OFFSET] =
                (uint8)(dtc >> J1939DCM_CONST_NUMBER_8);
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM31_SPN_MSB_OFFSET] =
                (uint8)(dtc >> J1939DCM_CONST_NUMBER_16);
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM31_OC_CM_OFFSET] = dtcOC;
            /*lamp status*/
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM31_LAMPSTATUS_BYTE1] =
                (uint8)(lampStatus >> J1939DCM_CONST_NUMBER_8);
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM31_LAMPSTATUS_BYTE2] = (uint8)lampStatus;

            msgContext->bufOffset = msgContext->bufOffset + J1939DCM_DM31_ONE_LOOP_LEN;

            SchM_Exit_J1939Dcm_MessageContext();
        }
    }

    if (DEM_FILTERED_NO_MATCHING_ELEMENT == dtcRet)
    {
        /*process finished*/
        if (0u == J1939Dcm_DM31DTCCounter)
        {
            SchM_Enter_J1939Dcm_MessageContext();
            /*there are zero active faults*/
            msgContext->bufferPtr[msgContext->bufOffset /* + J1939DCM_DM31_SPN_LSB_OFFSET*/] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM31_SPN_MID_OFFSET] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM31_SPN_MSB_OFFSET] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM31_OC_CM_OFFSET] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM31_LAMPSTATUS_BYTE1] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM31_LAMPSTATUS_BYTE2] = J1939DCM_CONST_NUMBER_255;
            msgContext->bufOffset = J1939DCM_DM31_ONE_LOOP_LEN;
            SchM_Exit_J1939Dcm_MessageContext();
        }

        if (J1939DCM_CONST_NUMBER_1 >= J1939Dcm_DM31DTCCounter)
        {
            SchM_Enter_J1939Dcm_MessageContext();
            /*stuff FF */
            msgContext->bufferPtr[msgContext->bufOffset] = J1939DCM_CONST_NUMBER_255;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_CONST_NUMBER_1] = J1939DCM_CONST_NUMBER_255;
            msgContext->bufOffset = J1939DCM_CONST_NUMBER_8;
            SchM_Exit_J1939Dcm_MessageContext();
        }

        J1939Dcm_DM31started = FALSE;
        J1939Dcm_InternalProcessDone(
            msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
            J1939RM_ACK_POSITIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
            J1939DCM_COMMON_MSG);
    }
    else if ((DEM_FILTERED_PENDING == dtcRet) || (DEM_FILTERED_OK == dtcRet))
    {
        /*In this case, the execution is postponed to the next
         * J1939Dcm_MainFunction call*/
    }
    else
    {
        /*error happened*/
        J1939Dcm_DM31started = FALSE;
        J1939Dcm_InternalSendACK(
            msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
            J1939RM_ACK_NEGATIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
            J1939DCM_COMMON_MSG);
    }
}

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/

#endif /*J1939DCM_DM31_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
