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
**  FILENAME    : J1939Dcm.h                                                  **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : API declaration and type definitions of J1939DCM            **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/* ================================================ misar justifications ============================================ */
/**
  \page ISOFT_MISRA_Exceptions  MISRA-C:2012 Compliance Exceptions
    ModeName:CanNm<br>
  RuleSorce:puhua_rules-2024.12.rcf

    \li VL_J1939Dcm_1753
      Reason:Customized external interface
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_J1939Dcm_2469
      Reason: Necessary variable information update, does not lead to a dead loop.
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_J1939Dcm_3218
      Reason: Data information that needs to be stored is extracted in order to facilitate storage mapping.
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_J1939Dcm_3673
      Reason: autosar design.
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_J1939Dcm_4430
      Reason: Necessary variable information update.
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_J1939Dcm_4502
      Reason: Necessary variable information update.
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_MTR_J1939Dcm_STPAR
      Reason: The external API of J1939Dcm is defined by the AUTOSAR standard, resulting in its metric being above the
  threshold
      Risk: For the target uC, the stack usage and runtime are too high
      Prevention: When testing the result code on the target uC, the user must check the stack usage in the project
  context

    \li VL_MTR_J1939Dcm_STCYC
      Reason: Due to the implementation requirements of some J1939 diagnostic event manager functions, the functions
  were not separated into sub-functions
      Risk: Understandability and testability become overly complex
      Prevention: Design and code review, and have a clear structure and annotated code.

 */

#ifndef J1939DCM_H
#define J1939DCM_H

#include "J1939Dcm_Types.h"
#include "J1939Dcm_Cfg.h"

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
/*Published information elements*/
#define J1939DCM_VENDOR_ID                     (uint16)62
#define J1939DCM_MODULE_ID                     (uint16)58
#define J1939DCM_H_AR_RELEASE_MAJOR_VERSION    (uint8)4
#define J1939DCM_H_AR_RELEASE_MINOR_VERSION    (uint8)2
#define J1939DCM_H_AR_RELEASE_REVISION_VERSION (uint8)2

/*Development errors used by the J1939DCM module*/
#define J1939DCM_E_INVALID_PDU_SDU_ID (uint8)0x01
#define J1939DCM_E_PARAM_POINTER      (uint8)0x11
#define J1939DCM_E_INIT_FAILED        (uint8)0x14
#define J1939DCM_E_UNINIT             (uint8)0x20
#define J1939DCM_E_REINIT             (uint8)0x21
#define J1939DCM_E_INVALID_STATE      (uint8)0x06
#define J1939DCM_E_INVALID_NODE       (uint8)0x08
#define J1939DCM_E_INVALID_CHANNEL    (uint8)0x0B
#define J1939DCM_E_INVALID_PGN        (uint8)0x0D
#define J1939DCM_E_BUFFER_TOO_SMALL   (uint8)0x0E

/*service id*/
#define J1939DCM_SERVICE_ID_INIT                 (uint8)0x01
#define J1939DCM_SERVICE_ID_DEINIT               (uint8)0x02
#define J1939DCM_SERVICE_ID_GET_VERSIONIFO       (uint8)0x03
#define J1939DCM_SERVICE_ID_MAINFUNCTION         (uint8)0x04
#define J1939DCM_SERVICE_ID_DEMTRIGERONDTCSTATUS (uint8)0x0a
#define J1939DCM_SERVICE_ID_SET_STATE            (uint8)0x0b
#define J1939DCM_SERVICE_ID_TXCONFIRMATION       (uint8)0x40
#define J1939DCM_SERVICE_ID_RXINDICATION         (uint8)0x42
#define J1939DCM_SERVICE_ID_REQUESTINDICATION    (uint8)0x43
#define J1939DCM_SERVICE_ID_COPYRXDATA           (uint8)0x44
#define J1939DCM_SERVICE_ID_TPRXINDICATION       (uint8)0x45
#define J1939DCM_SERVICE_ID_STARTOFRECEPTION     (uint8)0x46
#define J1939DCM_SERVICE_ID_COPYTXDATA           (uint8)0x47
#define J1939DCM_SERVICE_ID_TPTXCONFIRMATION     (uint8)0x48

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/*Module PB configuration*/
extern CONST(J1939Dcm_ConfigType, J1939DCM_CONST_UNSPECIFIED) J1939Dcm_Config;

/**********Link time configuration parameter declarations*************/
/*node-channel configure of J1939DCM module*/
extern CONST(boolean, J1939DCM_CONST_BOOLEAN)
    J1939Dcm_NodeChannelRef[J1939DCM_NODE_NUMBER_MAX][J1939DCM_CHANNEL_NUMBER_MAX];

#if (J1939DCM_RX_PDU_NUMBER_MAX > 0)
/*DMx-Node-Channel configuration for RXPDU*/
extern CONST(J1939Dcm_NodeChannelDMLCfgType, J1939DCM_CONST_UNSPECIFIED)
    J1939Dcm_DMRxPduCfg[J1939DCM_RX_PDU_NUMBER_MAX];
#endif /*J1939DCM_RX_PDU_NUMBER_MAX > 0*/

#if (J1939DCM_TX_PDU_NUMBER_MAX > 0)
/*DMx-Node-Channel configuration for TXPDU*/
extern CONST(J1939Dcm_NodeChannelDMLCfgType, J1939DCM_CONST_UNSPECIFIED)
    J1939Dcm_DMTxPduCfg[J1939DCM_TX_PDU_NUMBER_MAX];
#endif /*J1939DCM_TX_PDU_NUMBER_MAX > 0*/

/*count of main function cycle for 1 second timer*/
extern CONST(uint16, J1939DCM_CONST_16) J1939Dcm_TimeoutOneSecond;

#if (J1939DCM_DM19_SUPPORT == STD_ON)
/*service function configured*/
extern CONST(J1939Dcm_CVNInfoFnctType, J1939DCM_CONST_32) J1939Dcm_CalibrationInformation;
#endif /*J1939DCM_DM19_SUPPORT == STD_ON*/

/**********End of link time configuration parameter declarations*******/

/***************************Public API Declarations****************************/
/**
 * This function initializes the J1939 Diagnostic Communication Manager.
 * Service ID: 0x01
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): configPtr, Pointer to selected configuration structure
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_CODE)
J1939Dcm_Init(P2CONST(J1939Dcm_ConfigType, AUTOMATIC, J1939DCM_APPL_DATA) configPtr);

/**
 * This function resets the J1939 Diagnostic Communication Manager to the
 * uninitialized state.
 * Service ID: 0x02
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939DCM_CODE)
J1939Dcm_DeInit(void);

#if (J1939DCM_VERSION_INFO_API == STD_ON)
/**
 * Returns the version information of this module.
 * Service ID: 0x03
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): versioninfo, Pointer to where to store the version
 *                 information of this module
 * Return value: NA
 */
FUNC(void, J1939DCM_CODE)
J1939Dcm_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, J1939DCM_APPL_DATA) versioninfo);
#endif /*J1939DCM_VERSION_INFO_API == STD_ON*/

/**
 * Changes the communication state of J1939Dcm to offline or online.
 * Service ID: 0x0b
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): channel, Channel for which the state shall be changed
 *            node, Node for which the state shall be changed
 *            newState, New state the J1939Dcm shall enter
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: New communication state was set
 *     E_NOT_OK: Communication state was not changed due to wrong value in
 *      NewState or wrong initialization state of the module
 */
FUNC(Std_ReturnType, J1939DCM_CODE)
J1939Dcm_SetState(NetworkHandleType channel, uint8 node, J1939Dcm_StateType newState);

/*********************End of Public API Declarations**************************/

#endif /* J1939DCM_H */
