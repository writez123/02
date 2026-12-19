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
**  FILENAME    : J1939Nm.h                                                   **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : API declaration and type definitions of J1939NM             **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/* ================================================ misar justifications ============================================ */
/**
  \page ISOFT_MISRA_Exceptions  MISRA-C:2012 Compliance Exceptions
    ModeName:J1939Nm<br>
  RuleSorce:puhua_rules-2024.12.rcf

    \li VL_J1939Nm_1504
      Reason: Configuration data design is required.
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_J1939Nm_1505
      Reason: Integrated processing reservation
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_J1939Nm_3408
      Reason: Configuration data design is required.
      Risk: No risk.
      Prevention: Functional reliability guaranteed by design.

    \li VL_MTR_J1939Nm_STPAR
      Reason: The external API of J1939Nm is defined by the AUTOSAR standard, resulting in its metric being above the
  threshold
      Risk: For the target uC, the stack usage and runtime are too high
      Prevention: When testing the result code on the target uC, the user must check the stack usage in the project
  context

 */

#ifndef J1939NM_H
#define J1939NM_H

#include "J1939Nm_Cfg.h"
#include "NmStack_Types.h"
#include "J1939Nm_Types.h"
#if (STD_ON == J1939NM_ASSOCIATED_WITH_J1939RM)
#include "J1939Rm_Types.h"
#endif /* STD_ON == J1939NM_ASSOCIATED_WITH_J1939RM */

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
/*Published information elements*/
#define J1939NM_VENDOR_ID                     (uint16)62
#define J1939NM_MODULE_ID                     (uint16)34
#define J1939NM_H_AR_RELEASE_MAJOR_VERSION    (uint8)4
#define J1939NM_H_AR_RELEASE_MINOR_VERSION    (uint8)2
#define J1939NM_H_AR_RELEASE_REVISION_VERSION (uint8)2

#if (J1939NM_DEV_ERROR_DETECT == STD_ON)
/*Development errors used by the J1939 Network Management module*/
#define J1939NM_E_UNINIT             (uint8)0x01
#define J1939NM_E_REINIT             (uint8)0x02
#define J1939NM_E_INIT_FAILED        (uint8)0x03
#define J1939NM_E_PARAM_POINTER      (uint8)0x10
#define J1939NM_E_INVALID_PDU_SDU_ID (uint8)0x11
#define J1939NM_E_INVALID_NETWORK_ID (uint8)0x12
#define J1939NM_E_INVALID_PGN        (uint8)0x13
#define J1939NM_E_INVALID_PRIO       (uint8)0x14
#define J1939NM_E_INVALID_ADDRESS    (uint8)0x15
#define J1939NM_E_INVALID_NODE       (uint8)0x16

/*Service IDs*/
#define J1939NM_SERVICE_ID_INIT              (uint8)0x01
#define J1939NM_SERVICE_ID_DEINIT            (uint8)0x02
#define J1939NM_SERVICE_ID_GET_VERSION_INFO  (uint8)0x03
#define J1939NM_SERVICE_ID_MAINFUNCTION      (uint8)0x04
#define J1939NM_SERVICE_ID_NETWORK_REQUEST   (uint8)0x05
#define J1939NM_SERVICE_ID_NETWORK_RELEASE   (uint8)0x06
#define J1939NM_SERVICE_ID_GET_STATE         (uint8)0x0d
#define J1939NM_SERVICE_ID_GET_BUSOFF_DELAY  (uint8)0x10
#define J1939NM_SERVICE_ID_TXCONFIRMATION    (uint8)0x40
#define J1939NM_SERVICE_ID_RXINDICATION      (uint8)0x42
#define J1939NM_SERVICE_ID_REQUESTINDICATION (uint8)0x43

#endif /*J1939NM_DEV_ERROR_DETECT == STD_ON*/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/**********Pb configuration parameter declarations*************/
extern const J1939Nm_ConfigType J1939Nm_Config;

/**********Link time configuration parameter declarations*************/
/*Duration of ticks that are used to time BusOff delays after conflicting
 * address claims. This parameter must be synchronized with the main function
 * period of the CAN State Manager. Unit MS*/
extern CONST(uint8, J1939NM_CONST_8) J1939Nm_BusOffDelayTickPeriod;

/*Call cycle of J1939Nm_MainFunction, in MS.*/
extern CONST(uint8, J1939NM_CONST_8) J1939Nm_MainFunctionPeriod;

/*Time to wait for a confirmation after transmission of a message. The behavior
 * when the time elapses depends on the transmitted message. This value is in
 * the count of 'J1939NmMainFunctionPeriod' cycles*/
extern CONST(uint16, J1939NM_CONST_16) J1939Nm_TxConfirmationTimeout;

/*Reference to the channels those nodes have access to*/
extern CONST(boolean, J1939NM_CONST_BOOLEAN)
    J1939Nm_NodeChannelRef[J1939NM_NODE_NUMBER_MAX][J1939NM_CHANNEL_NUMBER_MAX];

/*Channel link time configurations*/
extern CONST(J1939Nm_ChannelLcfgType, J1939NM_CONST_UNSPECIFIED) J1939Nm_ChnlLcfg[J1939NM_CHANNEL_NUMBER_MAX];

/**********End of link time configuration parameter declarations*******/

/*****************************Public API Declarations**************************/
/**
 * This function initializes the J1939 Network Management module.
 * Service ID: 0x01
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): configPtr, Pointer to selected configuration structure
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939NM_CODE)
J1939Nm_Init(P2CONST(J1939Nm_ConfigType, AUTOMATIC, J1939NM_APPL_DATA) configPtr);

/**
 * This function resets the J1939 Network Management module to the uninitialized
 * state.
 * Service ID: 0x02
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: NA
 */
FUNC(void, J1939NM_CODE)
J1939Nm_DeInit(void);

#if (J1939NM_VERSIONINFO_API == STD_ON)
/**
 * Returns the version information of this module.
 * Service ID: 0x03
 * Sync/Async: Synchronous
 * Reentrancy: Non Reentrant
 * Parameters(IN): NA
 * Parameters(INOUT): NA
 * Parameters(OUT): versionInfo, Pointer to where to store the version
 *                    information of this module.
 * Return value: NA
 */
FUNC(void, J1939NM_CODE)
J1939Nm_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, J1939NM_APPL_DATA) versionInfo);
#endif /* J1939NM_VERSIONINFO_API == STD_ON */

/**
 * Request the network, since ECU needs to communicate on the bus.
 * Service ID: 0x05
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant (but not for the same NM-Channel)
 * Parameters(IN): nmChannelHandle, Identification of the NM-channel
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: No error
 *               E_NOT_OK: Requesting of network has failed
 */
FUNC(Std_ReturnType, J1939NM_CODE)
J1939Nm_NetworkRequest(NetworkHandleType nmChannelHandle);

/**
 * Release the network, since ECU doesn't have to communicate on the bus.
 * Service ID: 0x06
 * Sync/Async: Asynchronous
 * Reentrancy: Reentrant (but not for the same NM-Channel)
 * Parameters(IN): nmChannelHandle, Identification of the NM-channel
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: No error
 *               E_NOT_OK: Releasing of network has failed
 */
FUNC(Std_ReturnType, J1939NM_CODE)
J1939Nm_NetworkRelease(NetworkHandleType nmChannelHandle);

/**
 * Returns the state and the mode of the network management.
 * Service ID: 0x0d
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters(IN): NetworkHandle, Identification of the NM-channel
 * Parameters(INOUT): NA
 * Parameters(OUT): nmStatePtr,Pointer where state of the network management
 *                      shall be copied to.
 *                  nmModePtr, Pointer where the mode of the network management
 *                      shall be copied to.
 * Return value: E_OK: No error
 *               E_NOT_OK: Getting of NM state has failed
 */
FUNC(Std_ReturnType, J1939NM_CODE)
J1939Nm_GetState(
    NetworkHandleType NetworkHandle,
    P2VAR(Nm_StateType, AUTOMATIC, J1939NM_APPL_DATA) nmStatePtr,
    P2VAR(Nm_ModeType, AUTOMATIC, J1939NM_APPL_DATA) nmModePtr);

/**
 * This callout function returns the number of CanSM base cycles to wait
 * additionally to L1/L2 after a BusOff occurred.
 * Service ID: 0x10
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant for different networks
 * Parameters(IN): network, CAN network where a BusOff occurred
 * Parameters(INOUT): NA
 * Parameters(OUT): delayCyclesPtr,Number of CanSM base cycles to wait
 *                  additionally to L1/L2 after a BusOff occurred
 * Return value: NA
 */
FUNC(void, J1939NM_CODE)
J1939Nm_GetBusOffDelay(NetworkHandleType network, P2VAR(uint8, AUTOMATIC, J1939NM_APPL_DATA) delayCyclesPtr);

/**
 * Passive startup of the NM. It triggers the transition from Bus-Sleep Mode to
 * the Network Mode without requesting the network.
 * Service ID: 0x0f
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant (but not for the same NM-Channel)
 * Parameters(IN): nmChannelHandle, Identification of the NM-channel
 * Parameters(INOUT): NA
 * Parameters(OUT): NA
 * Return value: E_OK: No error
 *               E_NOT_OK: Passive startup of network management has failed
 */
FUNC(Std_ReturnType, J1939NM_CODE)
J1939Nm_PassiveStartUp(NetworkHandleType nmChannelHandle);

/**************************End of Public API Declarations*********************/

#endif /* J1939NM_H */
