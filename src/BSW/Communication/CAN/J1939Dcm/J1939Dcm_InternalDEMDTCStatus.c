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
**  FILENAME    : J1939Dcm_InternalDEMDTCStatus.c                             **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : DEM DTC status process for DMx                              **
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

#if (                                                                                                           \
    (J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM02_SUPPORT == STD_ON) || (J1939DCM_DM06_SUPPORT == STD_ON) \
    || (J1939DCM_DM12_SUPPORT == STD_ON))
#include "Dem.h"
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/

/*DM01 data structure*/
#define J1939DCM_DMX_LAMPSTATUS_BYTE1 (uint8)0
#define J1939DCM_DMX_LAMPSTATUS_BYTE2 (uint8)1
#define J1939DCM_DMX_LAMPSTATUS_LEN   (uint8)2

#define J1939DCM_DMX_SPN_LSB_OFFSET   0u
#define J1939DCM_DMX_SPN_MID_OFFSET   1u
#define J1939DCM_DMX_SPN_MSB_OFFSET   2u
#define J1939DCM_DMX_OC_CM_OFFSET     3u
#define J1939DCM_DMX_DTC_SPN_OC_LEN   4u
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

/*processed DTC counter*/
static VAR(uint16, J1939DCM_VAR_CLEARED_8) J1939Dcm_DMxDTCCounter;

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
/*initialize DEM DTC status handle status*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InitDemDTCStatus(void)
{
    J1939Dcm_DMxDTCCounter = 0;
}

/*first step for DMx DTC status processing*/
FUNC(Std_ReturnType, J1939DCM_CODE)
J1939Dcm_DMxDEMDTCStatusStart(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
    Dem_J1939DcmDTCStatusFilterType DTCStatusFilter,
    Dem_DTCKindType DTCKind)
{
    Std_ReturnType ret = E_NOT_OK;
    Dem_ReturnSetFilterType filterRet;
    Dem_J1939DcmLampStatusType lampStatus;

    filterRet =
        Dem_J1939DcmSetDTCFilter(DTCStatusFilter, DTCKind, J1939Dcm_Config.globalNode[msgContext->node], &lampStatus);

    if (DEM_FILTER_ACCEPTED == filterRet)
    {
        /*encode lamp status into response*/
        SchM_Enter_J1939Dcm_MessageContext();
        /*The high byte is the Byte 1 in the response message*/
        msgContext->bufferPtr[J1939DCM_DMX_LAMPSTATUS_BYTE1] = (uint8)(lampStatus >> J1939DCM_CONST_NUMBER_8);
        /*The low byte is the Byte 2 of the response message*/
        //msgContext->bufferPtr[J1939DCM_DMX_LAMPSTATUS_BYTE2] = (uint8)lampStatus;  
        msgContext->bufferPtr[J1939DCM_DMX_LAMPSTATUS_BYTE2] = 0xFFu;  
        msgContext->bufOffset = J1939DCM_DMX_LAMPSTATUS_LEN;
        J1939Dcm_DMxDTCCounter = 0;
        SchM_Exit_J1939Dcm_MessageContext();
        ret = E_OK;
    }

    return ret;
}

/*DMx DTC status processing for get filtered DTC*/
FUNC(Std_ReturnType, J1939DCM_CODE)
J1939Dcm_DMxDEMDTCStatusProcessNext(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) processDonePtr,
    J1939Dcm_MessageType msg_type)
{
    Std_ReturnType result = E_OK;
    Dem_ReturnGetNextFilteredElementType dtcRet = DEM_FILTERED_OK;
    uint32 dtc;
    uint8 dtcOC;
    uint8 dtcPerMain = 0;

    /*calling the Dem_J1939DcmGetNextFilteredDTC*/
    while ((J1939Dcm_DMxDTCCounter < msgContext->maxDtcAcquire) && (dtcPerMain < J1939DCM_MAX_DTCS_PER_MAIN_FUNCTION)
           && (DEM_FILTERED_OK == dtcRet))
    {
        dtcRet = Dem_J1939DcmGetNextFilteredDTC(&dtc, &dtcOC);
        if (DEM_FILTERED_OK == dtcRet)
        {
            PduLengthType bufSize;
            dtcPerMain++;
            /*Bound Check*/
            if (J1939DCM_COMMON_MSG == msg_type)
            {
                /*Call by common DM processor. Check the remain common buffer*/
                bufSize = J1939DCM_COMMON_BUFFER_SIZE;
            }
            else if (J1939DCM_DM01_MSG == msg_type)
            {
                /*Call by DM01 processor. Check the remain DM01 buffer*/
                bufSize = J1939DCM_DM01_BUFFER_SIZE;
            }
            else if (J1939DCM_DM35_MSG == msg_type)
            {
                bufSize = J1939DCM_DM35_BUFFER_SIZE;
            }
            else
            {
                /* do nothing */
                bufSize = J1939DCM_COMMON_BUFFER_SIZE;
            }
            if ((msgContext->bufOffset) > (bufSize - J1939DCM_DMX_DTC_SPN_OC_LEN))
            {
                dtcRet = DEM_FILTERED_NO_MATCHING_ELEMENT;
                break;
            }
            SchM_Enter_J1939Dcm_MessageContext();
            J1939Dcm_DMxDTCCounter++;
#if (J1939DCM_DMX_SPN_LSB_OFFSET != 0u)
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DMX_SPN_LSB_OFFSET] = (uint8)dtc;
#else
            msgContext->bufferPtr[msgContext->bufOffset] = (uint8)(dtc >> J1939DCM_CONST_NUMBER_16);
#endif /* J1939DCM_DMX_SPN_LSB_OFFSET != 0u */

            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DMX_SPN_MID_OFFSET] = (uint8)(dtc >> J1939DCM_CONST_NUMBER_8);
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DMX_SPN_MSB_OFFSET] = (uint8)dtc;  
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DMX_OC_CM_OFFSET] = dtcOC;
            msgContext->bufOffset = msgContext->bufOffset + J1939DCM_DMX_DTC_SPN_OC_LEN;
            SchM_Exit_J1939Dcm_MessageContext();
        }
    }
    if (DEM_FILTERED_NO_MATCHING_ELEMENT == dtcRet)
    {
        /*process finished*/
        *processDonePtr = TRUE;
        if (0u == J1939Dcm_DMxDTCCounter)
        {
            SchM_Enter_J1939Dcm_MessageContext();
            /*there are zero active faults*/
            msgContext->bufferPtr[msgContext->bufOffset /* + J1939DCM_DMX_SPN_LSB_OFFSET */] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DMX_SPN_MID_OFFSET] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DMX_SPN_MSB_OFFSET] = 0;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DMX_OC_CM_OFFSET] = 0;
            msgContext->bufOffset = msgContext->bufOffset + J1939DCM_DMX_DTC_SPN_OC_LEN;
            SchM_Exit_J1939Dcm_MessageContext();
        }
        if (J1939DCM_CONST_NUMBER_1 >= J1939Dcm_DMxDTCCounter)
        {
            SchM_Enter_J1939Dcm_MessageContext();
            /*stuff FF */
            msgContext->bufferPtr[msgContext->bufOffset] = J1939DCM_CONST_NUMBER_255;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_CONST_NUMBER_1] = J1939DCM_CONST_NUMBER_255;
            msgContext->bufOffset = J1939DCM_CONST_NUMBER_8;
            SchM_Exit_J1939Dcm_MessageContext();
        }
    }
    else if (msgContext->maxDtcAcquire == J1939Dcm_DMxDTCCounter)
    {
        /*maximum DTC reached, stop processing more*/
        *processDonePtr = TRUE;
    }
    else if ((DEM_FILTERED_PENDING == dtcRet) || (DEM_FILTERED_OK == dtcRet))
    {
        /*In this case, the execution is postponed to the next
         * J1939Dcm_MainFunction call*/
        *processDonePtr = FALSE;
    }
    else
    {
        /*error happened*/
        result = E_NOT_OK;
    }

    return result;
}

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/

#endif /*J1939DCM_DM01_SUPPORT == STD_ON   \
        || J1939DCM_DM02_SUPPORT == STD_ON \
        || J1939DCM_DM06_SUPPORT == STD_ON \
        || J1939DCM_DM12_SUPPORT == STD_ON*/
/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
