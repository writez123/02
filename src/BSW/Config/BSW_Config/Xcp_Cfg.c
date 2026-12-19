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
 *  @file               : Xcp_Cfg.c
 *  @author             : iSoft
 *  @date               : 2026-06-09 10:44:37
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#include "Xcp.h"
/*
 *  GetId CMD Config
 */
#define XCP_START_SEC_CONFIG_DATA_8
#include "Xcp_MemMap.h"
static CONST(uint8, XCP_CONST_PBCFG) IdInfo1[5] = {"test"};
#define XCP_STOP_SEC_CONFIG_DATA_8
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"
static CONST(Xcp_IdInfoType, XCP_CONST_PBCFG) Xcp_IdInfo[XCP_NUM_OF_ID] =
{
    {
        1, 0, sizeof(IdInfo1), &IdInfo1[0]
    }
};
#define XCP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"
static CONST(XcpDtoType, XCP_CONST_PBCFG) Xcp_Dto[1] =
{
    {
        0,/*XcpFirstPid*/
        &Xcp_Daq_Pdu[0] /*XcpDto2PduMapping*/
    },
};
#define XCP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"
static CONST(Xcp_DaqListConfigType, XCP_CONST_PBCFG) Xcp_DaqConfig[XCP_MAX_DAQ] =
{
    {
        0,/*XcpDaqListNumber*/
        DAQ, /* XcpDaqListtype */
        0,  /* XcpDaqSize */
        &Xcp_Dto[0],  /* XcpDto */
        NULL_PTR   /* XcpOdt */
    }
};
#define XCP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_VAR_CLEARED_8
#include "Xcp_MemMap.h"
static VAR(Xcp_AGType, XCP_VAR) Xcp_EvCh0Buffer[XCP_EVCHBUFFER_0_DEPTH];
#define XCP_STOP_SEC_VAR_CLEARED_8
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONFIG_DATA_8
#include "Xcp_MemMap.h"
static CONST(uint8, XCP_CONST_PBCFG) Xcp_Evch_0[MAX_EVCH_NAME_LENGTH] = { "EventChannel_0" };
#define XCP_STOP_SEC_CONFIG_DATA_8
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONFIG_DATA_16
#include "Xcp_MemMap.h"
static CONST(Xcp_DaqNumType, XCP_CONST_PBCFG) Xcp_EvCh0DaqList[1] = {0 };
#define XCP_STOP_SEC_CONFIG_DATA_16
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"
static CONST(Xcp_EvChConfigType, XCP_CONST_PBCFG) Xcp_EvChConfig[XCP_MAX_EVENT_CHANNEL] =
{
    {
        Xcp_Evch_0,
        sizeof(Xcp_Evch_0),
        XCP_EVENT_CONSIST_ODT,
        1, /*XcpEvChMaxDaqList*/
        0,/*XcpEvChNumber*/
        0,/*XcpEvChPriority*/
        10,/*XcpEvChTimeCycle*/
        TIMESTAMP_UNIT_1MS,/*XcpEvChTimeUnit*/
        DAQ,/*XcpEvChType*/
        XCP_EVCHBUFFER_0_DEPTH,
        &Xcp_EvCh0Buffer[0],
        &Xcp_EvCh0DaqList[0]
    }
};
#define XCP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_VAR_CLEARED_8
#include "Xcp_MemMap.h"
static VAR(uint8, XCP_VAR) Xcp_PageBuffer0[XCP_PAGE_BUF0_SIZE]; /* PRQA S 3678 */ /*VL_Xcp_3678*/
#define XCP_STOP_SEC_VAR_CLEARED_8
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONFIG_DATA_32
#include "Xcp_MemMap.h"
/*PRQA S 1533 ++*/ /*VL_QAC_OneRefSymbol*/
CONST(uint32, XCP_CONST) Xcp_MeaStartAddr = 0x21016000u;
CONST(uint32, XCP_CONST) Xcp_MeaLen = 0x1000;
/*PRQA S 1533 --*/ /*VL_QAC_OneRefSymbol*/
#define XCP_STOP_SEC_CONFIG_DATA_32
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"
static CONST(Xcp_PageInfoType, XCP_CONST_PBCFG) Xcp_PageInfo[XCP_MAX_SEGMENT] =
{
    {
        0x1000,
        0x21017000u,
        0x21017fffu,
        0x401f000u,
        0x401ffffu,
        /* PRQA S 0306 ++*/ /* VL_Xcp_0306 */
        (uint32)Xcp_PageBuffer0,
        /* PRQA S 0306 --*/ /* VL_Xcp_0306 */ 
    }
};

CONST(Xcp_SegmentInfoType,XCP_CONST_PBCFG) Xcp_SegmentInfo =
{
    XCP_MAX_SEGMENT,
    Xcp_PageInfo,
};
#define XCP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"
void Xcp_EventIndication_XcpEventChannel(void)
{
    Xcp_EventIndication(0);
}
#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"
/*PRQA S 1533 ++*/ /*VL_QAC_OneRefSymbol*/
CONST(Xcp_PCConfigType, XCP_CONST_PBCFG) Xcp_PConfig =
{
    &Xcp_DaqConfig[0],
    &Xcp_EvChConfig[0],
    XCP_NUM_OF_ID,
    &Xcp_IdInfo[0]
};
/*PRQA S 1533 --*/ /*VL_QAC_OneRefSymbol*/
/*PRQA S 6610 EOF*/ /*VL_MTR_Xcp_STCDN*/
#define XCP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Xcp_MemMap.h"
