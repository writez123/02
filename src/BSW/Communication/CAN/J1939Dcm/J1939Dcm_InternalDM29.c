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
**  FILENAME    : J1939Dcm_InternalDM29.c                                     **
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

#if (J1939DCM_DM29_SUPPORT == STD_ON)
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
#define J1939DCM_DM29_FILTER_MAX (uint8)5

#define J1939DCM_DM29_DATA_BYTE6 (uint8)5
#define J1939DCM_DM29_DATA_BYTE7 (uint8)6
#define J1939DCM_DM29_DATA_BYTE8 (uint8)7
/*******************************************************************************
**                      Private Type Definitions                              **
*******************************************************************************/

/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*get filtered number of DTC*/
static FUNC(Dem_ReturnGetNumberOfFilteredDTCType, J1939DCM_CODE) J1939Dcm_Dm29GetFilteredNumOfDTC(
    Dem_J1939DcmDTCStatusFilterType filter,
    Dem_DTCKindType kind,
    P2CONST(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext);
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
#define J1939DCM_START_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"
/*store the current loop number for processing*/
static VAR(uint8, J1939DCM_VAR_CLEARED_8) J1939Dcm_Dm29LoopNum;
#define J1939DCM_STOP_SEC_VAR_CLEARED_8
#include "J1939Dcm_MemMap.h"

/*flag to indication process started or not*/
#define J1939DCM_START_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
static VAR(boolean, J1939DCM_VAR_CLEARED_BOOLEAN) J1939Dcm_DM29started; /* PRQA S 3218 */ /* VL_J1939Dcm_3218 */
#define J1939DCM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*processor function for DM29*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM29Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Dem_ReturnGetNumberOfFilteredDTCType numRet = DEM_NUMBER_OK;

    if ((boolean)FALSE == J1939Dcm_DM29started)
    {
        J1939Dcm_DM29started = TRUE;
        J1939Dcm_Dm29LoopNum = 0;
    }

    while ((J1939Dcm_Dm29LoopNum < J1939DCM_DM29_FILTER_MAX) && (DEM_NUMBER_PENDING != numRet))
    {
        switch (J1939Dcm_Dm29LoopNum)
        {
        case 0u:
            /*Pending DTCs*/
            numRet = J1939Dcm_Dm29GetFilteredNumOfDTC(DEM_J1939DTC_PENDING, DEM_DTC_KIND_EMISSION_REL_DTCS, msgContext);
            break;
        case 1u:
            /*All Pending DTCs*/
            numRet = J1939Dcm_Dm29GetFilteredNumOfDTC(DEM_J1939DTC_PENDING, DEM_DTC_KIND_ALL_DTCS, msgContext);
            break;
        case 2u:
            /*MIL-On DTCs*/
            numRet = J1939Dcm_Dm29GetFilteredNumOfDTC(DEM_J1939DTC_ACTIVE, DEM_DTC_KIND_EMISSION_REL_DTCS, msgContext);
            break;
        case 3u:
            /*Previously MIL-On DTCs*/
            numRet = J1939Dcm_Dm29GetFilteredNumOfDTC(
                DEM_J1939DTC_PREVIOUSLY_ACTIVE,
                DEM_DTC_KIND_EMISSION_REL_DTCS,
                msgContext);
            break;
        case 4u:
            /*Permanent DTCs*/
            numRet =
                J1939Dcm_Dm29GetFilteredNumOfDTC(DEM_J1939DTC_PERMANENT, DEM_DTC_KIND_EMISSION_REL_DTCS, msgContext);
            break;
        default:
            /*never reached*/
            break;
        }
    }

    if (J1939DCM_DM29_FILTER_MAX == J1939Dcm_Dm29LoopNum)
    {
        SchM_Enter_J1939Dcm_MessageContext();
        /*filter completed*/
        msgContext->bufferPtr[J1939DCM_DM29_DATA_BYTE6] = J1939DCM_CONST_NUMBER_255;
        msgContext->bufferPtr[J1939DCM_DM29_DATA_BYTE7] = J1939DCM_CONST_NUMBER_255;
        msgContext->bufferPtr[J1939DCM_DM29_DATA_BYTE8] = J1939DCM_CONST_NUMBER_255;

        msgContext->bufOffset = J1939DCM_CONST_NUMBER_8;
        J1939Dcm_DM29started = FALSE;
        SchM_Exit_J1939Dcm_MessageContext();

        J1939Dcm_InternalProcessDone(
            msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
            J1939RM_ACK_POSITIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
            J1939DCM_COMMON_MSG);
    }
}

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*get filtered number of DTC*/
static FUNC(Dem_ReturnGetNumberOfFilteredDTCType, J1939DCM_CODE) J1939Dcm_Dm29GetFilteredNumOfDTC(
    Dem_J1939DcmDTCStatusFilterType filter,
    Dem_DTCKindType kind,
    P2CONST(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Dem_ReturnGetNumberOfFilteredDTCType result = DEM_NUMBER_FAILED;
    Dem_ReturnSetFilterType ret;
    Dem_J1939DcmLampStatusType lampStatus;
    uint16 numOfDTC;

    ret = Dem_J1939DcmSetDTCFilter(filter, kind, J1939Dcm_Config.globalNode[msgContext->node], &lampStatus);
    SchM_Enter_J1939Dcm_MessageContext();
    if (DEM_FILTER_ACCEPTED == ret)
    {
        result = Dem_J1939DcmGetNumberOfFilteredDTC(&numOfDTC);
        if (DEM_NUMBER_OK == result)
        {
            /*fill the number and move to next*/
            msgContext->bufferPtr[J1939Dcm_Dm29LoopNum] = (uint8)numOfDTC;
            J1939Dcm_Dm29LoopNum++;
        }
        else if (DEM_NUMBER_FAILED == result)
        {
            /*fill the number and move to next*/
            msgContext->bufferPtr[J1939Dcm_Dm29LoopNum] = 0;
            J1939Dcm_Dm29LoopNum++;
        }
        else
        {
            /*DEM_NUMBER_PENDING, execute next round*/
        }
    }
    else
    {
        /*error happened, move to next*/
        msgContext->bufferPtr[J1939Dcm_Dm29LoopNum] = 0;
        J1939Dcm_Dm29LoopNum++;
    }
    SchM_Exit_J1939Dcm_MessageContext();
    return result;
}

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

#endif /*J1939DCM_DM29_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
