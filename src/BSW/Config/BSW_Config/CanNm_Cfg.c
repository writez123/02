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
 *  @file               : CanNm_Cfg.c
 *  @author             : iSoft
 *  @date               : 2026-06-05 15:53:38
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "CanNm.h"
#include "CanIf_PBcfg.h"
#include "ComM_Cfg.h"
#include "PduR_Cfg.h"

/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/

#define CANNM_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "CanNm_MemMap.h"

static CONST(CanNm_RxPduType, CANNM_CONST) CanNm_RxPduData[CANNM_RX_PDU_NUMBER] =
{
    {
        0u,                     /* RxPduId */
    },
};

static CONST(CanNm_TxPduType, CANNM_CONST) CanNm_TxPduData[CANNM_TX_PDU_NUMBER] =
{
    {
        0u,                      /* TxConfirmationPduId*/
        CANIF_TXPDU_CAN0_NM_Tx_ECU,                     /* CanNmTxPduRef */
        FALSE                    /*TxPduIsTriggerTrans*/
    },
};

static CONST(CanNm_ChannelConfigType, CANNM_CONST)
CanNm_ChannelCfgData[CANNM_NUMBER_OF_CHANNEL]=
{
    {
        TRUE,                   /* CanNmActiveWakeupBitEnabled */
        FALSE,                  /* CanNmAllNmMessagesKeepAwake */
        4u,                   /* CanNmImmediateNmCycleTime */
        10u,                    /* CanNmImmediateNmTransmissions */
        2u,                   /* CanNmMsgCycleOffset */
        200u,                  /* CanNmMsgCycleTime */
        100u,                   /* CanNmMsgTimeoutTime */
        TRUE,                   /* CanNmNodeDetectionEnabled */
        TRUE,                   /* CanNmNodeIdEnabled */
        161u,                     /* CanNmNodeId */
        CANNM_PDU_BYTE_1,       /* CanNmPduCbvPosition */
        CANNM_PDU_BYTE_0,       /* CanNmPduNidPosition */
        TRUE,                   /* CanNmPnEnabled */
        FALSE,                   /* CanNmPnEraCalcEnabled */
        FALSE,                   /* CanNmPnHandleMultipleNetworkRequests */
        602u,                  /* CanNmRepeatMessageTime */
        TRUE,                  /* CanNmRepeatMsgIndEnabled */
        FALSE,                  /* CanNmStayInPbsEnabled */
        600u,                  /* CanNmTimeoutTime */
        300u,                 /* CanNmWaitBusSleepTime */
        ComMChannel_0,                     /* CanNmComMNetworkHandleRef */
        &CanNm_RxPduData[0],    /* CanNmRxPdu */
        1u,                     /* RxPduNum */
        &CanNm_TxPduData[0],    /* CanNmTxPdu */
    },

};

static CONST(CanNm_PnFilterMaskByteType, CANNM_CONST) CanNm_PnFilterMaskByteData[6]=
{
    {
        0x0u,
        0x2
    },
    {
        0x1u,
        0x20
    },
    {
        0x2u,
        0x0
    },
    {
        0x3u,
        0x0
    },
    {
        0x4u,
        0x0
    },
    {
        0x5u,
        0x0
    },
};

static const CanNm_PnInfoConfigType CanNm_PnInfoData =
{
    6u,                         /* CanNmPnInfoLength */
    2u,                         /* CanNmPnInfoOffset */
    6u,                          /* CanNmPnFilterMaskByteNum */
    CanNm_PnFilterMaskByteData  /* CanNmPnFilterMaskByte */
};
/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
const CanNm_ConfigType CanNm_Config =
{
    0x5u,                         /*MainFunctionPeriod*/
    500u,                      /* CanNmPnResetTime */
    PDUR_SRCPDU_CanNmEiraRx,
    CanNm_ChannelCfgData,       /* CanNmChannelConfig */
    &CanNm_PnInfoData           /* CanNmPnInfo */
};

#define CANNM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "CanNm_MemMap.h"
/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/

