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
 *  @file               : J1939Nm_Lcfg.c
 *  @author             : iSoft
 *  @date               : 2026-10-26 17:51:59
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Nm.h"
#include "ComM_Cfg.h"
#include "CanIf_PBcfg.h"
/*******************************************************************************
**                      Global Constant Definitions                           **
*******************************************************************************/
/*Duration of ticks that are used to time BusOff delays after conflicting
 * address claims. This parameter must be synchronized with the main function
 * period of the CAN State Manager. Unit MS*/

#define J1939NM_START_SEC_CONFIG_DATA_8
#include "J1939Nm_MemMap.h"

#if (STD_ON == J1939NM_BUSOFF_DELAY_TICK_PERIOD)
/*Duration of ticks that are used to time BusOff delays after conflicting
 * address claims. This parameter must be synchronized with the main function
 * period of the CAN State Manager. Unit MS*/
 /* PRQA S 1533++ */ /* VL_QAC_OneRefSymbol  */
CONST(uint8, J1939NM_CONST_8) J1939Nm_BusOffDelayTickPeriod = 10;
/* PRQA S 1533-- */
#endif /* STD_ON == J1939NM_BUSOFF_DELAY_TICK_PERIOD */

/*Call cycle of J1939Nm_MainFunction, in MS.*/
CONST(uint8, J1939NM_CONST_8) J1939Nm_MainFunctionPeriod = 10; /* ms */
#define J1939NM_STOP_SEC_CONFIG_DATA_8
#include "J1939Nm_MemMap.h"

#define J1939NM_START_SEC_CONFIG_DATA_16
#include "J1939Nm_MemMap.h"
    /*Time to wait for a confirmation after transmission of a message. The behavior
     * when the time elapses depends on the transmitted message. This value is in
     * the count of 'J1939NmMainFunctionPeriod' cycles*/
CONST(uint16, J1939NM_CONST_16) J1939Nm_TxConfirmationTimeout = 0xa;
#define J1939NM_STOP_SEC_CONFIG_DATA_16
#include "J1939Nm_MemMap.h"

#define J1939NM_START_SEC_CONFIG_DATA_BOOLEAN
#include "J1939Nm_MemMap.h"
/*Reference to the channels those nodes have access to*/
CONST(boolean, J1939NM_CONST_BOOLEAN)
J1939Nm_NodeChannelRef[J1939NM_NODE_NUMBER_MAX][J1939NM_CHANNEL_NUMBER_MAX] =
{
    {
        TRUE
    }
};
#define J1939NM_STOP_SEC_CONFIG_DATA_BOOLEAN
#include "J1939Nm_MemMap.h"

#define J1939NM_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Nm_MemMap.h"
/*Channel link time configurations*/
CONST(J1939Nm_ChannelLcfgType, J1939NM_CONST_UNSPECIFIED)
    J1939Nm_ChnlLcfg[J1939NM_CHANNEL_NUMBER_MAX] =
{
    {
        ComMChannel_0,  /* networkHandle */
        0u, /* txPduRef */
        0,  /* txPduMetaLength */
        0  /* rxPduMetaLength */
    }
};
#define J1939NM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Nm_MemMap.h"

