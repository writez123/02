/*==============================================================================*/
/**
 *
 * Copyright (C) iSOFT   (2023)
 *
 * All rights reserved.
 *
 * This document contains proprietary information belonging to iSOFT.
 * Passing on and copying of this document, and communication
 * of its contents is not permitted without prior written authorization.
 * 
 ********************************************************************************
 * 
 *  @MCU                : FC7240F2MDS
 *  @file               : J1939Dcm_Lcfg.c
 *  @author             : iSoft
 *  @date               : 2026-05-11 13:36:28
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Dcm.h"
#include "J1939Dcm_Internal.h"

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/

/*******************************************************************************
**                      Global Constant Definitions                           **
*******************************************************************************/

#define J1939DCM_START_SEC_CONFIG_DATA_BOOLEAN
#include "J1939Dcm_MemMap.h"
/*node-channel configure of J1939DCM module*/
CONST(boolean, J1939DCM_CONST_BOOLEAN)
J1939Dcm_NodeChannelRef[J1939DCM_NODE_NUMBER_MAX][J1939DCM_CHANNEL_NUMBER_MAX] =
{
    { TRUE },
};
#define J1939DCM_STOP_SEC_CONFIG_DATA_BOOLEAN
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Dcm_MemMap.h"
/*DMx-Node-Channel configuration for TXPDU*/
CONST(J1939Dcm_NodeChannelDMLCfgType, J1939DCM_CONST_UNSPECIFIED)
J1939Dcm_DMTxPduCfg[J1939DCM_TX_PDU_NUMBER_MAX] =
{
    /* form all dmMaxlen consider max_dtc_call is 20 */
    /* J1939DCM_TX_PDU_0 */
    {
        /* dmSID */
        J1939DCM_PGN_DM01,
        /* node */
        0u,
        /* channel */
        0u,
        /* metaLen */
        4u,
        /* dmMaxLen */
        40u,
    },
};
#define J1939DCM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Dcm_MemMap.h"

#define J1939DCM_START_SEC_CONFIG_DATA_16
#include "J1939Dcm_MemMap.h"
/*count of main function cycle for 1 second timer*/
CONST(uint16, J1939DCM_CONST_16)
J1939Dcm_TimeoutOneSecond = 100u;
#define J1939DCM_STOP_SEC_CONFIG_DATA_16
#include "J1939Dcm_MemMap.h"

