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
 *  @file               : ComM_PBCfg.c
 *  @author             : iSoft
 *  @date               : 2026-04-08 10:54:30
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*=================================================[inclusions]=======================================================*/
#include "ComM_Cfg.h"
#include "ComM_PBCfg.h"
#include "CanSM.h"
/*==========================================[external function definitions]===========================================*/
BEGIN_C_DECLS
/*=================================================[internal data]====================================================*/
#define COMM_START_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL CONST(uint8, COMM_CONST) ComM_UserDirectMapChanelTable[1] = {0u};
COMM_CONFIG_LOCAL CONST(uint8, COMM_CONST) ComM_UserMapAllChanelTable[3] = {
    0u,0u,0u
};
COMM_CONFIG_LOCAL CONST(uint8, COMM_CONST) ComM_UserInChanelIdexTable[1] = {0u};
#define COMM_STOP_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"
#define COMM_START_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL CONST(uint8, COMM_CONST) ComM_UserMapPncTable[2] = {0u,1u};
COMM_CONFIG_LOCAL CONST(uint8, COMM_CONST) ComM_UserInPncIdexTable[2] = {0u,0u};
#define COMM_STOP_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"

#define COMM_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL CONST(ComM_UserConfigType, COMM_CONST) ComM_UserCfg[COMM_USER_NUMBER] = {
    /* ComMUser_0 */
    {
        0u,/*userId*/
        &ComM_UserDirectMapChanelTable[0],/*directChList*/
        1u,/*directChListNum*/
        &ComM_UserMapAllChanelTable[0],/*mapAllChList*/
        1u,/*mapAllChListNum*/
        &ComM_UserInChanelIdexTable[0],/*userInChIdex*/
        NULL_PTR,/*pncList*/
        0u,/*pncListNum*/
        NULL_PTR,/*userInPncIdex*/
    },
    /* ComMUser_PN17 */
    {
        1u,/*userId*/
        NULL_PTR,/*directChList*/
        0u,/*directChListNum*/
        &ComM_UserMapAllChanelTable[1],/*mapAllChList*/
        1u,/*mapAllChListNum*/
        NULL_PTR,/*userInChIdex*/
        &ComM_UserMapPncTable[0],/*pncList*/
        1u,/*pncListNum*/
        &ComM_UserInPncIdexTable[0],/*userInPncIdex*/
    },
    /* ComMUser_PN29 */
    {
        2u,/*userId*/
        NULL_PTR,/*directChList*/
        0u,/*directChListNum*/
        &ComM_UserMapAllChanelTable[2],/*mapAllChList*/
        1u,/*mapAllChListNum*/
        NULL_PTR,/*userInChIdex*/
        &ComM_UserMapPncTable[1],/*pncList*/
        1u,/*pncListNum*/
        &ComM_UserInPncIdexTable[1],/*userInPncIdex*/
    },
};
#define COMM_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"

#define COMM_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL CONST(ComM_BusSmConfigType, COMM_CONST) ComM_BusSmCfgTable[1] = {
    {
        CanSM_RequestComMode,/*busSm_RequestComMode*/
        CanSM_GetCurrentComMode /*busSm_GetCurrentComMode*/
    },
};
#define COMM_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"
#define COMM_START_SEC_VAR_NO_INIT_8
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL VAR(uint8, AUTOMATIC) ComM_ReqMaskBuf_ComMChannel_0[1];
#define COMM_STOP_SEC_VAR_NO_INIT_8
#include "ComM_MemMap.h"

#define COMM_START_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL CONST(uint8, COMM_CONST) ComM_PncInChanelIdex_ComMChannel_0[2] =
{0x1u,0x2u};

COMM_CONFIG_LOCAL CONST(uint8, COMM_CONST) ComM_DcmNotifyId[1]={0x0u};
#define COMM_STOP_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"

#define COMM_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL CONST(ComM_ChannelConfigType, COMM_CONST) ComM_ChannelConfig[COMM_CHANNEL_NUMBER] = {
    /* ComMChannel_0 */
    {
        0u,/*inerChIdx*/
        COMM_BUS_TYPE_CAN,/*busType*/
        0u,/*busIndex*/
        &ComM_BusSmCfgTable[0],/*busSmCfgType*/
        COMM_NM_VARIANT_FULL,/*nmVariant*/
        3u,/*dcmInReqIdx*/
        &ComM_DcmNotifyId[0],/*dcmNotifyIdPtr*/
        &ComM_PncInChanelIdex_ComMChannel_0[0],/*pncInChIdex*/
        {0x4},/*cfgMask*/
        &ComM_ReqMaskBuf_ComMChannel_0[0],/*requestMask*/
        1u /*requestMaskLen*/
    }
};
#define COMM_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"

#define COMM_START_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"
#define COMM_STOP_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"

#define COMM_START_SEC_VAR_NO_INIT_8
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL VAR(uint8, AUTOMATIC) ComM_ReqMaskBufPnc_ComMPnc_17[1];
COMM_CONFIG_LOCAL VAR(uint8, AUTOMATIC) ComM_ReqMaskBufPnc_ComMPnc_29[1];

#define COMM_STOP_SEC_VAR_NO_INIT_8
#include "ComM_MemMap.h"

#define COMM_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL CONST(ComM_PncItemConfigType, COMM_CONST) ComM_PncItemCfgTable[2] = {
    /* ComMPnc_17 */
    {
        17u,/*pncId*/
        1u,/*pncOffsetId*/
        1u,/*pncMapChNum*/
        FALSE,/*pncWakeupSleepRequestEnabled*/
        0u,/*notifyBswMPncId*/
        &ComM_ReqMaskBufPnc_ComMPnc_17[0],/*requestMask*/
        1u,/*requestMaskLen*/
    },
    /* ComMPnc_29 */
    {
        29u,/*pncId*/
        13u,/*pncOffsetId*/
        1u,/*pncMapChNum*/
        FALSE,/*pncWakeupSleepRequestEnabled*/
        1u,/*notifyBswMPncId*/
        &ComM_ReqMaskBufPnc_ComMPnc_29[0],/*requestMask*/
        1u,/*requestMaskLen*/
    }
};
#define COMM_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"
#define COMM_START_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL CONST(uint8, COMM_CONST) ComM_PncToChannelMap[1][COMM_PN_INFO_LENGTH] = {
{0x2u,0x20u,0x0u,0x0u,0x0u,0x0u},/*ComMChannel_0 */
};
#define COMM_STOP_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"

#define COMM_START_SEC_CONST_PBCFG_PTR
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL CONSTP2CONST(ComM_ChannelConfigType, COMM_CONST, COMM_CONST) ComMPncChannelList[1] = {
&ComM_ChannelConfig[0]
};
#define COMM_STOP_SEC_CONST_PBCFG_PTR
#include "ComM_MemMap.h"

#define COMM_START_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"

COMM_CONFIG_LOCAL CONST(uint8, COMM_CONST) ComM_ComPncMaskEira_ComSignal_CanNmEira_Rx[6] = {0x2u,0x20u,0x0u,0x0u,0x0u,0x0u};
#define COMM_STOP_SEC_CONST_PBCFG_8
#include "ComM_MemMap.h"

#define COMM_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"

COMM_CONFIG_LOCAL CONST(ComM_ComEiraRxSignalConfigType, COMM_CONST) ComM_ComRxEiraSigTable[1] = {
    {
        0,/*sigId*/
        0u,/*offset*/
        6u,/*len*/
        ComM_ComPncMaskEira_ComSignal_CanNmEira_Rx,/*pncMask*/
    },
};
#define COMM_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"
#define COMM_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"
COMM_CONFIG_LOCAL CONST(ComM_PncConfigType, COMM_CONST) ComM_PncCfg = {
    2u,/*pncVectorOffset*/
    ComM_PncItemCfgTable,/*pncListCfgPtr*/
    2u,/*pncListNum*/
    ComM_PncToChannelMap,/*chanToPncMap*/
    1u,/*pncMapTotalChannelNum*/
    ComMPncChannelList,/*ChCfgPtr*/
    1u,/*comRxEiraSigNum*/
    ComM_ComRxEiraSigTable,/*comEiraRxSigPtr*/
};
#define COMM_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"

/*=================================================[external data]====================================================*/
#define COMM_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"
CONST(ComM_ConfigType, COMM_CONST) ComM_Config = {
    TRUE,/*ComMPncEnabled*/
    ComM_ChannelConfig,/*chCfgPtr*/
    &ComM_PncCfg,/*pncCfgPtr*/
    ComM_UserCfg,/*userCfgPtr*/
    COMM_USER_NUMBER,/*userCfgNum*/
};
#define COMM_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "ComM_MemMap.h"
END_C_DECLS

