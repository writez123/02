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
**  FILENAME    : J1939Dcm_InternalDM25.c                                     **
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
**                      Includes                                              **
*******************************************************************************/
#include "J1939Dcm_Internal.h"

#if (J1939DCM_DM25_SUPPORT == STD_ON)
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
static VAR(boolean, J1939DCM_VAR_CLEARED_BOOLEAN) J1939Dcm_DM25started; /* PRQA S 3218 */ /* VL_J1939Dcm_3218 */
#define J1939DCM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*processor function for DM25*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM25Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Dem_ReturnSetFilterType ret;
    boolean processDone;
    Std_ReturnType nextRet;

    if ((boolean)FALSE == J1939Dcm_DM25started)
    {
        /*start freeze frame process*/
        ret = Dem_J1939DcmSetFreezeFrameFilter(
            DEM_J1939DCM_EXPANDED_FREEZEFRAME,
            J1939Dcm_Config.globalNode[msgContext->node]);
        if (DEM_FILTER_ACCEPTED == ret)
        {
            J1939Dcm_DM25started = TRUE;
            msgContext->bufOffset = 0;
        }
        else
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

    if ((boolean)TRUE == J1939Dcm_DM25started)
    {
        /*get next filtered element data information*/
        nextRet = J1939Dcm_DMxDEMFreezeFrameProcessNext(msgContext, &processDone);
        if (E_OK != nextRet)
        {
            /*error happened, send negative acknowledgment*/
            J1939Dcm_InternalSendACK(
                msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                J1939RM_ACK_NEGATIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                J1939DCM_COMMON_MSG);
            J1939Dcm_DM25started = FALSE;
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
            J1939Dcm_DM25started = FALSE;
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

#endif /*J1939DCM_DM25_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
