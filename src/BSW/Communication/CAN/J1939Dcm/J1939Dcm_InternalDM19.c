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
**  FILENAME    : J1939Dcm_InternalDM19.c                                     **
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

#if (J1939DCM_DM19_SUPPORT == STD_ON)
/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
#define J1939DCM_DM19_CALIBRATION_ID_LENGTH (uint8)16

#define J1939DCM_DM19_CVN_LENGTH            (uint8)4

#define J1939DCM_DM19_CVN_BYTE0             0u
#define J1939DCM_DM19_CVN_BYTE1             1u
#define J1939DCM_DM19_CVN_BYTE2             2u
#define J1939DCM_DM19_CVN_BYTE3             3u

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
static VAR(boolean, J1939DCM_VAR_CLEARED_BOOLEAN) J1939Dcm_DM19started; /* PRQA S 3218 */ /* VL_J1939Dcm_3218 */
#define J1939DCM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "J1939Dcm_MemMap.h"
/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
#define J1939DCM_START_SEC_CODE
#include "J1939Dcm_MemMap.h"
/*processor function for DM19*/
FUNC(void, J1939DCM_CODE)
J1939Dcm_InternalDM19Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext)
{
    Std_ReturnType ret;
    uint32 cvn;

    if ((boolean)FALSE == J1939Dcm_DM19started)
    {
        msgContext->bufOffset = 0;
        J1939Dcm_DM19started = TRUE;
    }

    /*trigger the operation GetCalibrationVerificationNumber*/
    ret = (*J1939Dcm_CalibrationInformation)(
        &cvn,
        &(msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM19_CVN_LENGTH]));

    if ((E_OK == ret) || (E_NEXT == ret))
    {
        SchM_Enter_J1939Dcm_MessageContext();
        /*encode the return parameter 'CalibrationVerificationNumber' and
         * 'CalibrationID' into the DM19 layout*/
#if (J1939DCM_DM19_CVN_BYTE0 != 0u)
        msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM19_CVN_BYTE0] = (uint8)cvn;
#else
        msgContext->bufferPtr[msgContext->bufOffset] = (uint8)cvn;
#endif /* J1939DCM_DM19_CVN_BYTE0 !=  0u */
        msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM19_CVN_BYTE1] =
            (uint8)(cvn >> J1939DCM_CONST_NUMBER_8);
        msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM19_CVN_BYTE2] =
            (uint8)(cvn >> J1939DCM_CONST_NUMBER_16);
        msgContext->bufferPtr[msgContext->bufOffset + J1939DCM_DM19_CVN_BYTE3] =
            (uint8)(cvn >> J1939DCM_CONST_NUMBER_24);

        msgContext->bufOffset = msgContext->bufOffset + J1939DCM_DM19_CVN_LENGTH + J1939DCM_DM19_CALIBRATION_ID_LENGTH;
        SchM_Exit_J1939Dcm_MessageContext();

        if (E_OK == ret)
        {
            /*transmit response*/
            J1939Dcm_InternalProcessDone(
                msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
                J1939RM_ACK_POSITIVE,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
                J1939DCM_COMMON_MSG);
            J1939Dcm_DM19started = FALSE;
        }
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
        J1939Dcm_DM19started = FALSE;
    }
}

#define J1939DCM_STOP_SEC_CODE
#include "J1939Dcm_MemMap.h"

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/

#endif /*J1939DCM_DM19_SUPPORT == STD_ON*/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
