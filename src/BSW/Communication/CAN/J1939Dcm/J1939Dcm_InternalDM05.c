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
**  FILENAME    : J1939Dcm_InternalDM05.c                                     **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : DM5 process implementation                                  **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Dcm_Internal.h"

#if (J1939DCM_DM05_SUPPORT == STD_ON)
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
#define J1939DCM_DM05_DATA_BYTE0_OFFSET 0
#define J1939DCM_DM05_DATA_BYTE1_OFFSET 1
#define J1939DCM_DM05_DATA_BYTE2_OFFSET 2
#define J1939DCM_DM05_DATA_BYTE3_OFFSET 3
#define J1939DCM_DM05_DATA_BYTE4_OFFSET 4
#define J1939DCM_DM05_DATA_BYTE5_OFFSET 5
#define J1939DCM_DM05_DATA_BYTE6_OFFSET 6
#define J1939DCM_DM05_DATA_BYTE7_OFFSET 7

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
/*processor function for DM05*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM05Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Std_ReturnType ret;
    Dem_J1939DcmDiagnosticReadiness1Type dataValue;

    msgContext->bufOffset = 0;
    ret = Dem_J1939DcmReadDiagnosticReadiness1(&dataValue, J1939Dcm_Config.globalNode[msgContext->node]);
    if (E_OK == ret)
    {
        SchM_Enter_J1939Dcm_MessageContext();
        /*encoded into the DM05 layout according to SAE J1939-73, and start data transmitting*/
        msgContext->bufferPtr[J1939DCM_DM05_DATA_BYTE0_OFFSET] = dataValue.ActiveTroubleCodes;
        msgContext->bufferPtr[J1939DCM_DM05_DATA_BYTE1_OFFSET] = dataValue.PreviouslyActiveDiagnosticTroubleCodes;
        msgContext->bufferPtr[J1939DCM_DM05_DATA_BYTE2_OFFSET] = dataValue.OBDCompliance;
        msgContext->bufferPtr[J1939DCM_DM05_DATA_BYTE3_OFFSET] = dataValue.ContinuouslyMonitoredSystemsSupport_Status;
        msgContext->bufferPtr[J1939DCM_DM05_DATA_BYTE4_OFFSET] =
            (uint8)(dataValue.NonContinuouslyMonitoredSystemsSupport);
        msgContext->bufferPtr[J1939DCM_DM05_DATA_BYTE5_OFFSET] =
            (uint8)(dataValue.NonContinuouslyMonitoredSystemsSupport >> J1939DCM_CONST_NUMBER_8);
        msgContext->bufferPtr[J1939DCM_DM05_DATA_BYTE6_OFFSET] =
            (uint8)(dataValue.NonContinuouslyMonitoredSystemsStatus);
        msgContext->bufferPtr[J1939DCM_DM05_DATA_BYTE7_OFFSET] =
            (uint8)(dataValue.NonContinuouslyMonitoredSystemsStatus >> J1939DCM_CONST_NUMBER_8);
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
        /*Send negative acknowledgment*/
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

#endif /*J1939DCM_DM05_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
