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
**  FILENAME    : J1939Dcm_InternalDM26.c                                     **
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

#if (J1939DCM_DM26_SUPPORT == STD_ON)
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
#define J1939DCM_DM26_TIME_START_LSB_OFFSET        0
#define J1939DCM_DM26_TIME_START_MSB_OFFSET        1

#define J1939DCM_DM26_WARMUP_NUMBER_OFFSET         2

#define J1939DCM_DM26_CONTI_MONITOR_OFFSET         3

#define J1939DCM_DM26_NONCONTI_ENABLE_LSB_OFFSET   4
#define J1939DCM_DM26_NONCONTI_ENABLE_MSB_OFFSET   5

#define J1939DCM_DM26_LSB_OFFSET_NONCONTI_COMPLETE 6
#define J1939DCM_DM26_MSB_OFFSET_NONCONTI_COMPLETE 7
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
/*processor function for DM26*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM26Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Dem_J1939DcmDiagnosticReadiness3Type readiness3Value;
    Std_ReturnType ret;

    /*call Dem_J1939DcmReadDiagnosticReadiness3 with the requested node*/
    ret = Dem_J1939DcmReadDiagnosticReadiness3(&readiness3Value, J1939Dcm_Config.globalNode[msgContext->node]);

    if (E_OK == ret)
    {
        SchM_Enter_J1939Dcm_MessageContext();
        /*'DataValue' shall be encoded into the DM26 layout, and trigger
         * response transmitting*/
        msgContext->bufferPtr[J1939DCM_DM26_TIME_START_LSB_OFFSET] = (uint8)readiness3Value.TimeSinceEngineStart;
        msgContext->bufferPtr[J1939DCM_DM26_TIME_START_MSB_OFFSET] =
            (uint8)(readiness3Value.TimeSinceEngineStart >> J1939DCM_CONST_NUMBER_8);

        msgContext->bufferPtr[J1939DCM_DM26_WARMUP_NUMBER_OFFSET] = readiness3Value.NumberofWarmupsSinceDTCsCleared;

        msgContext->bufferPtr[J1939DCM_DM26_CONTI_MONITOR_OFFSET] =
            readiness3Value.ContinuouslyMonitoredSystemsEnableCompletedStatus;

        msgContext->bufferPtr[J1939DCM_DM26_NONCONTI_ENABLE_LSB_OFFSET] =
            (uint8)readiness3Value.NonContinuouslyMonitoredSystemsEnableStatus;
        msgContext->bufferPtr[J1939DCM_DM26_NONCONTI_ENABLE_MSB_OFFSET] =
            (uint8)(readiness3Value.NonContinuouslyMonitoredSystemsEnableStatus >> J1939DCM_CONST_NUMBER_8);

        msgContext->bufferPtr[J1939DCM_DM26_LSB_OFFSET_NONCONTI_COMPLETE] =
            (uint8)readiness3Value.NonContinuouslyMonitoredSystems;
        msgContext->bufferPtr[J1939DCM_DM26_MSB_OFFSET_NONCONTI_COMPLETE] =
            (uint8)(readiness3Value.NonContinuouslyMonitoredSystems >> J1939DCM_CONST_NUMBER_8);

        msgContext->bufOffset = J1939DCM_CONST_NUMBER_8;

        SchM_Exit_J1939Dcm_MessageContext();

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

#endif /*J1939DCM_DM26_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
