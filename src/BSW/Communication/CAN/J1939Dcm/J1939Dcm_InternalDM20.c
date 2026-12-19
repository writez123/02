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
**  FILENAME    : J1939Dcm_InternalDM20.c                                     **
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

#if (J1939DCM_DM20_SUPPORT == STD_ON)
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
#define J1939DCM_DM20_LSB_IGN_CYCLE_COUNTER    0u
#define J1939DCM_DM20_MSB_IGN_CYCLE_COUNTER    1u

#define J1939DCM_DM20_LSB_OBD_MONITOR_COND     2u
#define J1939DCM_DM20_MSB_OBD_MONITOR_COND     3u

#define J1939DCM_DM20_AB_LENGTH_DATA_PART      4u
#define J1939DCM_DM20_CDE_LENGTH_DATA_PART     7u

#define J1939DCM_DM20_SPN_LSB_OFFSET           0u
#define J1939DCM_DM20_SPN_MID_OFFSET           1u
#define J1939DCM_DM20_SPN_MSB_OFFSET           2u

#define J1939DCM_DM20_LSB_OFFSET_MONITOR_NUM   3u
#define J1939DCM_DM20_MSB_OFFSET_MONITOR_NUM   4u

#define J1939DCM_DM20_DENOM_LSB_OFFSET_MONITOR 5u
#define J1939DCM_DM20_DENOM_MSB_OFFSET_MONITOR 6u
/*******************************************************************************
**                      Private Type Definitions                              **
*******************************************************************************/

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*start Ratio filter processing*/
static FUNC(Std_ReturnType, J1939DCM_CODE)
    J1939Dcm_Dm20StartRatioFilter(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                      msgContext);

/*DM20 Ratio processing for get filtered DTC*/
static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_DM20RatioProcessNext(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) processDonePtr);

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
static VAR(boolean, J1939DCM_VAR_CLEARED_BOOLEAN) J1939Dcm_DM20started; /* PRQA S 3218 */ /* VL_J1939Dcm_3218 */
#define J1939DCM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*processor function for DM20*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM20Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Std_ReturnType ret;
    boolean processDone;

    if ((boolean)FALSE == J1939Dcm_DM20started)
    {
        /*On start of Ratio sequence, the J1939DCM shall call the
         * Dem_J1939DcmSetRatioFilter with the requested node*/
        ret = J1939Dcm_Dm20StartRatioFilter(msgContext);

        if (E_OK == ret)
        {
            J1939Dcm_DM20started = TRUE;
        }
        else
        {
            /*send negative acknowledgment*/
            J1939Dcm_InternalSendACK(
                msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                J1939RM_ACK_NEGATIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                J1939DCM_COMMON_MSG);
        }
    }

    if ((boolean)TRUE == J1939Dcm_DM20started)
    {
        /*continue the sequence by subsequent calling the
         * Dem_J1939DcmGetNextFilteredRatio*/
        ret = J1939Dcm_DM20RatioProcessNext(msgContext, &processDone);

        if (E_OK != ret)
        {
            /*error happened*/
            J1939Dcm_InternalSendACK(
                msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                J1939RM_ACK_NEGATIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                J1939DCM_COMMON_MSG);
            J1939Dcm_DM20started = FALSE;
        }
        else if ((boolean)TRUE == processDone)
        {
            /*DM20 process finished*/
            J1939Dcm_InternalProcessDone(
                msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                J1939RM_ACK_POSITIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                J1939DCM_COMMON_MSG);
            J1939Dcm_DM20started = FALSE;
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
/*start Ratio filter processing*/
static FUNC(Std_ReturnType, J1939DCM_CODE)
    J1939Dcm_Dm20StartRatioFilter(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                      msgContext)
{
    Std_ReturnType result = E_NOT_OK;
    Dem_ReturnSetFilterType ret;
    uint16 ignCycCounter;
    uint16 monitorCond;

    ret = Dem_J1939DcmSetRatioFilter(&ignCycCounter, &monitorCond, J1939Dcm_Config.globalNode[msgContext->node]);
    if (DEM_FILTER_ACCEPTED == ret)
    {
        SchM_Enter_J1939Dcm_MessageContext();
        /*parameter 'Ignition_Cycle_Counter ' and
         * 'OBD_Monitoring_Conditions_Encountered ' shall be encoded into
         * the response message*/
        msgContext->bufferPtr[J1939DCM_DM20_LSB_IGN_CYCLE_COUNTER] = (uint8)ignCycCounter;
        msgContext->bufferPtr[J1939DCM_DM20_MSB_IGN_CYCLE_COUNTER] = (uint8)(ignCycCounter >> J1939DCM_CONST_NUMBER_8);

        msgContext->bufferPtr[J1939DCM_DM20_LSB_OBD_MONITOR_COND] = (uint8)monitorCond;
        msgContext->bufferPtr[J1939DCM_DM20_MSB_OBD_MONITOR_COND] = (uint8)(monitorCond >> J1939DCM_CONST_NUMBER_8);

        msgContext->bufOffset = J1939DCM_DM20_AB_LENGTH_DATA_PART;
        SchM_Exit_J1939Dcm_MessageContext();
        result = E_OK;
    }
    return result;
}

/*DM20 Ratio processing for get filtered DTC*/
static FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_DM20RatioProcessNext(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) processDonePtr)
{
    Std_ReturnType result = E_OK;
    Dem_ReturnGetNextFilteredElementType ratioRet = DEM_FILTERED_OK;
    uint16 spn;
    uint16 numerator;
    uint16 denominator;
    uint8 ratioPerMain = 0;

    /*calling the Dem_J1939DcmGetNextFilteredRatio*/
    while ((ratioPerMain < J1939DCM_MAX_RATIOS_PER_MAIN_FUNCTION) && (DEM_FILTERED_OK == ratioRet))
    {
        ratioRet = Dem_J1939DcmGetNextFilteredRatio(&spn, &numerator, &denominator);
        if (DEM_FILTERED_OK == ratioRet)
        {
            ratioPerMain++;
            /*Bound Check*/
            if ((msgContext->bufOffset) > (J1939DCM_COMMON_BUFFER_SIZE - J1939DCM_DM20_CDE_LENGTH_DATA_PART))
            {
                ratioRet = DEM_FILTERED_NO_MATCHING_ELEMENT;
                break;
            }
            SchM_Enter_J1939Dcm_MessageContext();
            /*encode 'SPN'*/
#if (J1939DCM_DM20_SPN_LSB_OFFSET != 0u)
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM20_SPN_LSB_OFFSET] = (uint8)spn;
#else
            msgContext->bufferPtr[msgContext->bufOffset] = (uint8)spn;
#endif /* J1939DCM_DM20_SPN_LSB_OFFSET != 0u */
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM20_SPN_MID_OFFSET] =
                (uint8)(spn >> J1939DCM_CONST_NUMBER_8);
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM20_SPN_MSB_OFFSET] = 0x0u;
            /*encode 'numerator'*/
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM20_LSB_OFFSET_MONITOR_NUM] = (uint8)numerator;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM20_MSB_OFFSET_MONITOR_NUM] =
                (uint8)(numerator >> J1939DCM_CONST_NUMBER_8);
            /*encode 'denominator'*/
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM20_DENOM_LSB_OFFSET_MONITOR] = (uint8)denominator;
            msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM20_DENOM_MSB_OFFSET_MONITOR] =
                (uint8)(denominator >> J1939DCM_CONST_NUMBER_8);
            msgContext->bufOffset = msgContext->bufOffset + J1939DCM_DM20_CDE_LENGTH_DATA_PART;
            SchM_Exit_J1939Dcm_MessageContext();
        }
    }

    if (DEM_FILTERED_NO_MATCHING_ELEMENT == ratioRet)
    {
        /*process finished*/
        *processDonePtr = TRUE;
    }
    else if ((DEM_FILTERED_PENDING == ratioRet) || (DEM_FILTERED_OK == ratioRet))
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

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

#endif /*J1939DCM_DM20_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
