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
**  FILENAME    : J1939Dcm_InternalDM23.c                                     **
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

#if (J1939DCM_DM23_SUPPORT == STD_ON)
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
static VAR(boolean, J1939DCM_VAR_CLEARED_BOOLEAN) J1939Dcm_DM23started; /* PRQA S 3218 */ /* VL_J1939Dcm_3218 */
#define J1939DCM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*processor function for DM23*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM23Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Std_ReturnType ret;
    boolean processDone = FALSE;

    if ((boolean)FALSE == J1939Dcm_DM23started)
    {
        /*start DM23 process, setting filter and get lamp status*/
        ret = J1939Dcm_DMxDEMDTCStatusStart(msgContext, DEM_J1939DTC_PREVIOUSLY_ACTIVE, DEM_DTC_KIND_EMISSION_REL_DTCS);
        if (E_OK == ret)
        {
            J1939Dcm_DM23started = TRUE;
        }
        else
        {
            /*error happened*/
            J1939Dcm_InternalSendACK(
                msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                J1939RM_ACK_NEGATIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                J1939DCM_COMMON_MSG);
        }
    }

    if ((boolean)TRUE == J1939Dcm_DM23started)
    {
        /*calling the Dem_J1939DcmGetNextFilteredDTC*/
        ret = J1939Dcm_DMxDEMDTCStatusProcessNext(msgContext, &processDone, J1939DCM_COMMON_MSG);

        if (E_OK != ret)
        {
            /*error happened*/
            J1939Dcm_InternalSendACK(
                msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                J1939RM_ACK_NEGATIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                J1939DCM_COMMON_MSG);
            J1939Dcm_DM23started = FALSE;
        }
        else if ((boolean)TRUE == processDone)
        {
            /*DM23 process finished*/
            J1939Dcm_InternalProcessDone(
                msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                J1939RM_ACK_POSITIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                J1939DCM_COMMON_MSG);
            J1939Dcm_DM23started = FALSE;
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

#endif /*J1939DCM_DM23_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
