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
**  FILENAME    : J1939Dcm_InternalDM03.c                                     **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : process implementation for DM03                             **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Dcm_Internal.h"

#if (J1939DCM_DM03_SUPPORT == STD_ON)
/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*processor function for DM03*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM03Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Dem_ReturnClearDTCType ret;

    /*trigger Dem_J1939DcmClearDTC with parameter DTCTypeFilter set to
     * DEM_J1939DTC_CLEAR_PREVIOUSLY_ACTIVE*/
    ret = Dem_J1939DcmClearDTC(DEM_J1939DTC_CLEAR_PREVIOUSLY_ACTIVE, J1939Dcm_Config.globalNode[msgContext->node]);

    switch (ret)
    {
    case DEM_CLEAR_PENDING:
        /*re-trigger Dem_J1939DcmClearDTC in next call of main function*/
        break;
    case DEM_CLEAR_OK:
        /*Send positive acknowledgment*/
        J1939Dcm_InternalSendACK(
            msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
            J1939RM_ACK_POSITIVE,
#endif
            J1939DCM_COMMON_MSG);
        break;
    default:
        /*send negative acknowledgment*/
        J1939Dcm_InternalSendACK(
            msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
            J1939RM_ACK_NEGATIVE,
#endif
            J1939DCM_COMMON_MSG);
        break;
    }
}

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

#endif /*J1939DCM_DM03_SUPPORT == STD_ON*/
/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
