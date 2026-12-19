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
**  FILENAME    : J1939Dcm_InternalDM21.c                                     **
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

#if (J1939DCM_DM21_SUPPORT == STD_ON)
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
#define J1939DCM_DM21_MIL_ACTIVE_LSB_DISTANCE  0u
#define J1939DCM_DM21_MIL_ACTIVE_MSB_DISTANCE  1u

#define J1939DCM_DM21_DTC_CLEARED_LSB_DISTANCE 2u
#define J1939DCM_DM21_DTC_CLEARED_MSB_DISTANCE 3u

#define J1939DCM_DM21_LSB_MINUTE_MIL_ACTIVE    4u
#define J1939DCM_DM21_MSB_MINUTE_MIL_ACTIVE    5u

#define J1939DCM_DM21_LSB_TIME_DTC_CLEARED     6u
#define J1939DCM_DM21_MSB_TIME_DTC_CLEARED     7u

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

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*processor function for DM21*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM21Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Dem_J1939DcmDiagnosticReadiness2Type readiness2Value;
    Std_ReturnType ret;

    /*start process*/
    msgContext->bufOffset = 0;

    /*call Dem_J1939DcmReadDiagnosticReadiness2 with the requested node*/
    ret = Dem_J1939DcmReadDiagnosticReadiness2(&readiness2Value, J1939Dcm_Config.globalNode[msgContext->node]);

    if (E_OK == ret)
    {
        SchM_Enter_J1939Dcm_MessageContext();
        /*'DataValue' shall be encoded into the DM21 layout*/
        /*Distance Traveled While MIL is Activated*/
        msgContext->bufferPtr[J1939DCM_DM21_MIL_ACTIVE_LSB_DISTANCE] =
            (uint8)readiness2Value.DistanceTraveledWhileMILisActivated;
        msgContext->bufferPtr[J1939DCM_DM21_MIL_ACTIVE_MSB_DISTANCE] =
            (uint8)(readiness2Value.DistanceTraveledWhileMILisActivated >> J1939DCM_CONST_NUMBER_8);

        /*Distance Since DTCs Cleared*/
        msgContext->bufferPtr[J1939DCM_DM21_DTC_CLEARED_LSB_DISTANCE] = (uint8)readiness2Value.DistanceSinceDTCsCleared;
        msgContext->bufferPtr[J1939DCM_DM21_DTC_CLEARED_MSB_DISTANCE] =
            (uint8)(readiness2Value.DistanceSinceDTCsCleared >> J1939DCM_CONST_NUMBER_8);

        /*Minutes Run by Engine While MIL is Activated*/
        msgContext->bufferPtr[J1939DCM_DM21_LSB_MINUTE_MIL_ACTIVE] =
            (uint8)readiness2Value.MinutesRunbyEngineWhileMILisActivated;
        msgContext->bufferPtr[J1939DCM_DM21_MSB_MINUTE_MIL_ACTIVE] =
            (uint8)(readiness2Value.MinutesRunbyEngineWhileMILisActivated >> J1939DCM_CONST_NUMBER_8);

        /*Time Since Diagnostic Trouble Codes Cleared*/
        msgContext->bufferPtr[J1939DCM_DM21_LSB_TIME_DTC_CLEARED] =
            (uint8)readiness2Value.TimeSinceDiagnosticTroubleCodesCleared;
        msgContext->bufferPtr[J1939DCM_DM21_MSB_TIME_DTC_CLEARED] =
            (uint8)(readiness2Value.TimeSinceDiagnosticTroubleCodesCleared >> J1939DCM_CONST_NUMBER_8);

        msgContext->bufOffset = J1939DCM_CONST_NUMBER_8;
        SchM_Exit_J1939Dcm_MessageContext();
        /*trigger response transmitting*/
        J1939Dcm_InternalProcessDone(
            msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
            J1939RM_ACK_POSITIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
            J1939DCM_COMMON_MSG);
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

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/

#endif /*J1939DCM_DM21_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
