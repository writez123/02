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
 *  @file               : BswM_LCfg.c
 *  @author             : iSoft
 *  @date               : 2026-11-11 17:02:11
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/
/*  <VERSION>    <DATE>        <AUTHOR>        <REVISION LOG>
 *  V1.0.0       2020-03-24  qinchun.yang    R19_11 BswM initial version.
 *  V1.0.1       2023-05-22  Jian.Jiang      R19_11 BswM QAC rectification.
 */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "BswM_Internal.h"
#include "BswM_User_Callout.h"
/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_DCM_Normal_Rx_Enable_CH0_Core0_Par0(void);
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_DCM_Normal_Rx_Disable_CanChannel_0_Core0_Par0(void);
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_DCM_Normal_Tx_Enable_CanChannel_0_Core0_Par0(void);
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_DCM_Normal_Tx_Disable_CanChannel_0_Core0_Par0(void);
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_EcuM_RunState_Core0_Par0(void);
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_BswM_WriteALLFinish_Core0_Par0(void);
/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/
/* PRQA S 3415 ++ */ /* VL_BswM_3415 */
/* BswMConfig*/
/********BswMEventRequestPort**********/
#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RqstPortLcCfgType, BSWM_CONST) BswM_EvRqst_ComMInitReset_LCfg_Core0_Par0[1u] =
{
    {
        NULL_PTR,    /*belongToRlue*/
        0u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMEventRequestProcessing*/
    }
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_EventRqstPortLCfgType, BSWM_CONST) BswM_EvRqstLCfg_Core0_Par0 =
{
    &(BswM_EvRqst_ComMInitReset_LCfg_Core0_Par0[0]),    /*BswMComMInitiateReset*/
    NULL_PTR,    /*BswMDcmApplicationUpdatedIndication*/
    NULL_PTR,    /*BswMModeSwitchErrorEvent*/
    NULL_PTR,
    NULL_PTR,    /*BswMNmCarWakeUpIndication*/
    NULL_PTR,
    NULL_PTR,    /*BswMWdgMRequestPartitionReset*/
    NULL_PTR,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

/*********************BswMModeRequestPort******************/
#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_CanSMInd0Rule_Core0_Par0[15u] =
{
    6u,
    7u,
    8u,
    9u,
    10u,
    11u,
    12u,
    14u,
    15u,
    17u,
    18u,
    19u,
    20u,
    22u,
    23u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RqstPortLcCfgType, BSWM_CONST) BswM_CansmInd_LCfg_Core0_Par0[1u] =
{
    /*RP_CANSMInd : BswMCanSMIndication*/
    {
        &(BswM_CanSMInd0Rule_Core0_Par0[0]),        /*belongToRlue*/
        15u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(NetworkHandleType, BSWM_CONST) BswM_CansmIndChRef_Core0_Par0[1u] =
{
    ComMChannel_0,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RqstPortLcCfgType, BSWM_CONST) BswM_ComMInd_LCfg_Core0_Par0[1u] =
{
    /*RP_ComM_CH0 : BswMComMIndication*/
    {
        NULL_PTR,    /*belongToRlue*/
        0u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(NetworkHandleType, BSWM_CONST) BswM_ComMIndChRef_Core0_Par0[1u] =
{
    ComMChannel_0,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_ComMPncRqstInd0Rule_Core0_Par0[9u] =
{
    14u,
    15u,
    16u,
    17u,
    18u,
    28u,
    29u,
    30u,
    31u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_ComMPncRqstInd1Rule_Core0_Par0[9u] =
{
    19u,
    20u,
    21u,
    22u,
    23u,
    24u,
    25u,
    26u,
    27u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RqstPortLcCfgType, BSWM_CONST) BswM_ComMPncRqst_LCfg_Core0_Par0[2u] =
{
    /*BswMComMPncRequest*/
    {
        &(BswM_ComMPncRqstInd0Rule_Core0_Par0[0]),        /*belongToRlue*/
        9u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
    /*BswMComMPncRequest*/
    {
        &(BswM_ComMPncRqstInd1Rule_Core0_Par0[0]),        /*belongToRlue*/
        9u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(NetworkHandleType, BSWM_CONST) BswM_ComMPncRef_Core0_Par0[2u] =
{
    ComMPnc_29,
    ComMPnc_17,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_DcmComModeRqstInd0Rule_Core0_Par0[14u] =
{
    0u,
    1u,
    2u,
    3u,
    4u,
    5u,
    24u,
    25u,
    26u,
    27u,
    28u,
    29u,
    30u,
    31u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RqstPortLcCfgType, BSWM_CONST) BswM_DcmComModeRqst_LCfg_Core0_Par0[1u] =
{
    /*RP_DcmReq : BswMDcmComModeRequest*/
    {
        &(BswM_DcmComModeRqstInd0Rule_Core0_Par0[0]),        /*belongToRlue*/
        14u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(NetworkHandleType, BSWM_CONST) BswM_DcmChRef_Core0_Par0[1u] =
{
    ComMChannel_0,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_EcuMState0Rule_Core0_Par0[8u] =
{
    34u,
    35u,
    36u,
    37u,
    38u,
    39u,
    40u,
    41u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RqstPortLcCfgType, BSWM_CONST) BswM_EcuMState_LCfg_Core0_Par0[1u] =
{
    /*RP_EcuMInd : BswMEcuMIndication*/
    {
        &(BswM_EcuMState0Rule_Core0_Par0[0]),        /*belongToRlue*/
        8u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_EcuMRunRqst0Rule_Core0_Par0[3u] =
{
    33u,
    37u,
    38u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_EcuMRunRqst1Rule_Core0_Par0[4u] =
{
    32u,
    33u,
    36u,
    37u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RqstPortLcCfgType, BSWM_CONST) BswM_EcuMRunRqst_LCfg_Core0_Par0[2u] =
{
    /*RP_EcuM_ReqPostRun : BswMEcuMRUNRequestIndication*/
    {
        &(BswM_EcuMRunRqst0Rule_Core0_Par0[0]),        /*belongToRlue*/
        3u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
    /*RP_EcuM_ReqRun : BswMEcuMRUNRequestIndication*/
    {
        &(BswM_EcuMRunRqst1Rule_Core0_Par0[0]),        /*belongToRlue*/
        4u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(EcuM_StateType, BSWM_CONST) BswM_EcuMRunRqstRef_Core0_Par0[2u] =
{
    ECUM_STATE_APP_POST_RUN,
    ECUM_STATE_APP_RUN,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_GeneRqstInd0Rule_Core0_Par0[6u] =
{
    9u,
    10u,
    17u,
    18u,
    22u,
    23u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_GeneRqstInd1Rule_Core0_Par0[1u] =
{
    13u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_GeneRqstInd2Rule_Core0_Par0[3u] =
{
    36u,
    39u,
    40u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RqstPortLcCfgType, BSWM_CONST) BswM_GeneRqst_LCfg_Core0_Par0[3u] =
{
    /*RP_CANSMBusOff_CH0 : BswMGenericRequest*/
    {
        &(BswM_GeneRqstInd0Rule_Core0_Par0[0]),        /*belongToRlue*/
        6u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
    /*RP_GerericComControl : BswMGenericRequest*/
    {
        &(BswM_GeneRqstInd1Rule_Core0_Par0[0]),        /*belongToRlue*/
        1u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
    /*RP_KL15State : BswMGenericRequest*/
    {
        &(BswM_GeneRqstInd2Rule_Core0_Par0[0]),        /*belongToRlue*/
        3u,                    /*belongToRlueNum*/
        BSWM_DEFERRED    /*BswMRequestProcessing*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_UserType, BSWM_CONST) BswM_GenRqstUserRef_Core0_Par0[3u] =
{
    240,
    66,
    15,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_NvmJobInd0Rule_Core0_Par0[3u] =
{
    39u,
    40u,
    41u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RqstPortLcCfgType, BSWM_CONST) BswM_NvmJobInd_LCfg_Core0_Par0[2u] =
{
    /*RP_NvmWriteAll : BswMNvMJobModeIndication*/
    {
        &(BswM_NvmJobInd0Rule_Core0_Par0[0]),        /*belongToRlue*/
        3u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
    /*RP_NvmReadAll : BswMNvMJobModeIndication*/
    {
        NULL_PTR,    /*belongToRlue*/
        0u,                    /*belongToRlueNum*/
        BSWM_IMMEDIATE    /*BswMRequestProcessing*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(NvM_MultiBlockRequestType, BSWM_CONST)BswM_NvmService_Core0_Par0[2u] =
{
    NVM_WRITE_ALL,
    NVM_READ_ALL,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ModeRqstPortLCfgType, BSWM_CONST) BswM_ModeRqstLCfg_Core0_Par0 =
{

    &(BswM_CansmInd_LCfg_Core0_Par0[0]),    /*BswMCanSMIndication*/
    &(BswM_CansmIndChRef_Core0_Par0[0]),    /*BswMCanSMChannelRef*/
    &(BswM_ComMInd_LCfg_Core0_Par0[0]),    /*BswMComMIndication*/
    &(BswM_ComMIndChRef_Core0_Par0[0]),    /*BswMComMChannelRef*/
    &(BswM_ComMPncRqst_LCfg_Core0_Par0[0]),    /*BswMComMPncRequest*/
    &(BswM_ComMPncRef_Core0_Par0[0]),    /*BswMComMPncRef*/
    &(BswM_DcmComModeRqst_LCfg_Core0_Par0[0]),    /*BswMDcmComModeRequest*/
    &(BswM_DcmChRef_Core0_Par0[0]),    /*BswMDcmComMChannelRef*/
    &(BswM_EcuMState_LCfg_Core0_Par0[0]),
    NULL_PTR,    /*BswMEcuMWakeupSource*/
    NULL_PTR,    /*BswMEcuMWakeupSrcRef*/
    &(BswM_EcuMRunRqst_LCfg_Core0_Par0[0]),    /*BswMEcuMRUNRequestIndication*/
    &(BswM_EcuMRunRqstRef_Core0_Par0[0]),    /*BswMEcuMRUNRequestProtocolPort*/
    &(BswM_GeneRqst_LCfg_Core0_Par0[0]),    /*BswMGenericRequest*/
    &(BswM_GenRqstUserRef_Core0_Par0[0]),    /*BswMModeRequesterId*/
    NULL_PTR,    /*BswMJ1939DcmBroadcastStatus*/
    NULL_PTR,    /*BswMJ1939DcmChannelRef*/
    NULL_PTR,    /*BswMJ1939NmIndication*/
    NULL_PTR,    /*BswMJ1939NmChannelRef*/
    NULL_PTR,    /*BswMJ1939NmNodeRef*/
    &(BswM_NvmJobInd_LCfg_Core0_Par0[0]),    /*BswMNvMJobModeIndication*/
    &(BswM_NvmService_Core0_Par0[0]),    /*BswMNvmService*/
    NULL_PTR,    /*BswMNvMRequest*/
    NULL_PTR,    /*BswMNvMBlockRef*/
    NULL_PTR,    /*BswMSwcModeNotification*/
    NULL_PTR,    /*BswMSwcModeNotificationModeDeclarationGroupPrototypeRef*/
    NULL_PTR,    /*BswMSwcModeRequest*/
    NULL_PTR,    /*BswMSwcModeRequestVariableDataPrototypeRef*/
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

/*********Rules**********/ 

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule0Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((DCM_ENABLE_RX_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_DISABLE_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_TX_NORM_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_DISABLE_TX_NORM_NM == BswM_GetDcmCurModeStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule0TrueActList_Core0_Par0[1u] =
{
    6u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule1Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((DCM_DISABLE_RX_TX_NORMAL == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_ENABLE_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_ENABLE_TX_NORM_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_TX_NORM_NM == BswM_GetDcmCurModeStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule1TrueActList_Core0_Par0[1u] =
{
    7u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule2Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((DCM_ENABLE_RX_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_ENABLE_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_TX_NORM_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_ENABLE_TX_NORM_NM == BswM_GetDcmCurModeStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule2TrueActList_Core0_Par0[1u] =
{
    8u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule3Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((DCM_ENABLE_RX_DISABLE_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_TX_NORMAL == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_DISABLE_TX_NORM_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_TX_NORM_NM == BswM_GetDcmCurModeStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule3TrueActList_Core0_Par0[1u] =
{
    9u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule4Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((DCM_ENABLE_RX_TX_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_ENABLE_TX_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_TX_NORM_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_ENABLE_TX_NORM_NM == BswM_GetDcmCurModeStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule4TrueActList_Core0_Par0[1u] =
{
    10u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule5Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((DCM_ENABLE_RX_DISABLE_TX_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_TX_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_DISABLE_TX_NORM_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_TX_NORM_NM == BswM_GetDcmCurModeStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule5TrueActList_Core0_Par0[1u] =
{
    11u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule6Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    if(CANSM_BSWM_FULL_COMMUNICATION == BswM_GetCanSmIndStatus(0))
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule6FalseActList_Core0_Par0[1u] =
{
    13u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule6TrueActList_Core0_Par0[1u] =
{
    12u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule7Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    if(CANSM_BSWM_NO_COMMUNICATION != BswM_GetCanSmIndStatus(0))
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule7FalseActList_Core0_Par0[1u] =
{
    15u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule7TrueActList_Core0_Par0[1u] =
{
    14u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule8Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    if(CANSM_BSWM_FULL_COMMUNICATION != BswM_GetCanSmIndStatus(0))
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule8TrueActList_Core0_Par0[1u] =
{
    34u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule9Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((CANSM_BSWM_FULL_COMMUNICATION == BswM_GetCanSmIndStatus(0))
    && (1u == BswM_GetGeneRqstStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule9TrueActList_Core0_Par0[1u] =
{
    33u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule10Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((CANSM_BSWM_FULL_COMMUNICATION == BswM_GetCanSmIndStatus(0))
    && (0u == BswM_GetGeneRqstStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule10TrueActList_Core0_Par0[1u] =
{
    35u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule11Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    if(CANSM_BSWM_NO_COMMUNICATION == BswM_GetCanSmIndStatus(0))
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule11TrueActList_Core0_Par0[1u] =
{
    0u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule12Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((CANSM_BSWM_BUS_OFF == BswM_GetCanSmIndStatus(0))
    || (CANSM_BSWM_SILENT_COMMUNICATION == BswM_GetCanSmIndStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule12TrueActList_Core0_Par0[1u] =
{
    1u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule13Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    if(1u == BswM_GetGeneRqstStatus(1))
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule13FalseActList_Core0_Par0[1u] =
{
    17u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule13TrueActList_Core0_Par0[1u] =
{
    16u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule14Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((CANSM_BSWM_NO_COMMUNICATION != BswM_GetCanSmIndStatus(0))
    && (COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule14FalseActList_Core0_Par0[1u] =
{
    21u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule14TrueActList_Core0_Par0[1u] =
{
    20u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule15Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(0))
    && (CANSM_BSWM_FULL_COMMUNICATION == BswM_GetCanSmIndStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule15FalseActList_Core0_Par0[1u] =
{
    19u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule15TrueActList_Core0_Par0[1u] =
{
    18u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule16Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    if(COMM_PNC_NO_COMMUNICATION == BswM_GetComMPncStatus(0))
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule16TrueActList_Core0_Par0[1u] =
{
    23u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule17Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(0))
    && (CANSM_BSWM_FULL_COMMUNICATION == BswM_GetCanSmIndStatus(0))
    && (1u == BswM_GetGeneRqstStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule17TrueActList_Core0_Par0[1u] =
{
    22u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule18Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(0))
    && (CANSM_BSWM_FULL_COMMUNICATION == BswM_GetCanSmIndStatus(0))
    && (0u == BswM_GetGeneRqstStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule18TrueActList_Core0_Par0[1u] =
{
    24u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule19Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(1))
    && (CANSM_BSWM_NO_COMMUNICATION != BswM_GetCanSmIndStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule19FalseActList_Core0_Par0[1u] =
{
    28u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule19TrueActList_Core0_Par0[1u] =
{
    27u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule20Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(1))
    && (CANSM_BSWM_FULL_COMMUNICATION == BswM_GetCanSmIndStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule20FalseActList_Core0_Par0[1u] =
{
    26u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule20TrueActList_Core0_Par0[1u] =
{
    25u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule21Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    if(COMM_PNC_NO_COMMUNICATION == BswM_GetComMPncStatus(1))
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule21TrueActList_Core0_Par0[1u] =
{
    30u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule22Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(1))
    && (CANSM_BSWM_FULL_COMMUNICATION == BswM_GetCanSmIndStatus(0))
    && (1u == BswM_GetGeneRqstStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule22TrueActList_Core0_Par0[1u] =
{
    29u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule23Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(1))
    && (CANSM_BSWM_FULL_COMMUNICATION == BswM_GetCanSmIndStatus(0))
    && (0u == BswM_GetGeneRqstStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule23TrueActList_Core0_Par0[1u] =
{
    31u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_DCM_Normal_Rx_Enable_CH0_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((DCM_ENABLE_RX_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_DISABLE_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_TX_NORM_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_DISABLE_TX_NORM_NM == BswM_GetDcmCurModeStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
      result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule24Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((BSWM_TRUE == BswM_RefLE_DCM_Normal_Rx_Enable_CH0_Core0_Par0())
    && (COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(1)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule24TrueActList_Core0_Par0[1u] =
{
    36u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_DCM_Normal_Rx_Disable_CanChannel_0_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((DCM_DISABLE_RX_TX_NORMAL == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_ENABLE_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_ENABLE_TX_NORM_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_TX_NORM_NM == BswM_GetDcmCurModeStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
      result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule25Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((BSWM_TRUE == BswM_RefLE_DCM_Normal_Rx_Disable_CanChannel_0_Core0_Par0())
    && (COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(1)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule25TrueActList_Core0_Par0[1u] =
{
    37u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_DCM_Normal_Tx_Enable_CanChannel_0_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((DCM_ENABLE_RX_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_ENABLE_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_TX_NORM_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_ENABLE_TX_NORM_NM == BswM_GetDcmCurModeStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
      result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule26Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((BSWM_TRUE == BswM_RefLE_DCM_Normal_Tx_Enable_CanChannel_0_Core0_Par0())
    && (COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(1)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule26TrueActList_Core0_Par0[1u] =
{
    38u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_DCM_Normal_Tx_Disable_CanChannel_0_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((DCM_ENABLE_RX_DISABLE_TX_NORM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_TX_NORMAL == BswM_GetDcmCurModeStatus(0))
    || (DCM_ENABLE_RX_DISABLE_TX_NORM_NM == BswM_GetDcmCurModeStatus(0))
    || (DCM_DISABLE_RX_TX_NORM_NM == BswM_GetDcmCurModeStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
      result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule27Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((BSWM_TRUE == BswM_RefLE_DCM_Normal_Tx_Disable_CanChannel_0_Core0_Par0())
    && (COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(1)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule27TrueActList_Core0_Par0[1u] =
{
    39u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule28Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((BSWM_TRUE == BswM_RefLE_DCM_Normal_Rx_Enable_CH0_Core0_Par0())
    && (COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule28TrueActList_Core0_Par0[1u] =
{
    40u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule29Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((BSWM_TRUE == BswM_RefLE_DCM_Normal_Rx_Disable_CanChannel_0_Core0_Par0())
    && (COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule29TrueActList_Core0_Par0[1u] =
{
    41u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule30Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((BSWM_TRUE == BswM_RefLE_DCM_Normal_Tx_Enable_CanChannel_0_Core0_Par0())
    && (COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule30TrueActList_Core0_Par0[1u] =
{
    42u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule31Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((BSWM_TRUE == BswM_RefLE_DCM_Normal_Tx_Disable_CanChannel_0_Core0_Par0())
    && (COMM_PNC_NO_COMMUNICATION != BswM_GetComMPncStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule31TrueActList_Core0_Par0[1u] =
{
    43u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule32Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    if(ECUM_RUNSTATUS_REQUESTED == BswM_GetEcuMRunRqstStatus(1))
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule33Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((ECUM_RUNSTATUS_RELEASED == BswM_GetEcuMRunRqstStatus(1))
    && (ECUM_RUNSTATUS_RELEASED == BswM_GetEcuMRunRqstStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule34Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    if(ECUM_STATE_STARTUP == BswM_GetEcuMState())
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule34TrueActList_Core0_Par0[1u] =
{
    44u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule35Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    if(ECUM_STATE_APP_RUN == BswM_GetEcuMState())
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule35TrueActList_Core0_Par0[1u] =
{
    45u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_EcuM_RunState_Core0_Par0(void)
{
     BswM_RuleStateType result = BSWM_FALSE;
     if(ECUM_STATE_RUN == BswM_GetEcuMState())
     {
       result = BSWM_TRUE;
     }
     return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule36Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((KL15_ON == BswM_GetGeneRqstStatus(2))
    && (ECUM_RUNSTATUS_REQUESTED == BswM_GetEcuMRunRqstStatus(1))
    && (BSWM_TRUE == BswM_RefLE_EcuM_RunState_Core0_Par0()))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule36TrueActList_Core0_Par0[1u] =
{
    46u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule37Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((ECUM_RUNSTATUS_RELEASED == BswM_GetEcuMRunRqstStatus(1))
    && (ECUM_STATE_APP_RUN == BswM_GetEcuMState())
    && (ECUM_RUNSTATUS_REQUESTED == BswM_GetEcuMRunRqstStatus(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule37TrueActList_Core0_Par0[1u] =
{
    3u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule38Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */    
    if((ECUM_RUNSTATUS_RELEASED == BswM_GetEcuMRunRqstStatus(0))
    && (ECUM_STATE_APP_POST_RUN == BswM_GetEcuMState()))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule38TrueActList_Core0_Par0[1u] =
{
    48u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_RefLE_BswM_WriteALLFinish_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */
    if((BSWM_TIMER_EXPIRED == BswM_GerTimerStatus(0))
    || (NVM_REQ_OK == BswM_GetCurNvmJobMode(0)))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
      result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule39Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */        
    if((ECUM_STATE_SHUTDOWN == BswM_GetEcuMState())
    && (KL15_OFF == BswM_GetGeneRqstStatus(2))
    && (BSWM_TRUE == BswM_RefLE_BswM_WriteALLFinish_Core0_Par0()))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule39TrueActList_Core0_Par0[1u] =
{
    49u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule40Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */        
    if((ECUM_STATE_SHUTDOWN == BswM_GetEcuMState())
    && (KL15_ON == BswM_GetGeneRqstStatus(2))
    && (BSWM_TRUE == BswM_RefLE_BswM_WriteALLFinish_Core0_Par0()))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule40TrueActList_Core0_Par0[1u] =
{
    50u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
static FUNC(BswM_RuleStateType, BSWM_CODE) BswM_Rule41Expression_Core0_Par0(void)
{
    BswM_RuleStateType result = BSWM_FALSE;
    /* PRQA S 3415 ++*/ /* VL_BswM_3415 */        
    if((ECUM_STATE_SHUTDOWN == BswM_GetEcuMState())
    && (BSWM_TRUE == BswM_RefLE_BswM_WriteALLFinish_Core0_Par0()))
    /* PRQA S 3415 --*/ /* VL_BswM_3415 */
    {
        result = BSWM_TRUE;
    }
    return result;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListIndexType, BSWM_CONST) BswM_Rule41TrueActList_Core0_Par0[1u] =
{
    53u
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleLcCfgType, BSWM_CONST) BswM_RuleLCfg_Core0_Par0[42u] =
{
    {
        BswM_Rule0Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        TRUE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule0TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule1Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule1TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule2Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule2TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule3Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule3TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule4Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule4TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule5Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule5TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule6Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        BswM_Rule6FalseActList_Core0_Par0, /*BswMRuleFalseActionList*/
        BswM_Rule6TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule7Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        BswM_Rule7FalseActList_Core0_Par0, /*BswMRuleFalseActionList*/
        BswM_Rule7TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule8Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule8TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule9Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule9TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule10Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule10TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule11Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule11TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule12Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule12TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule13Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_TRUE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        BswM_Rule13FalseActList_Core0_Par0, /*BswMRuleFalseActionList*/
        BswM_Rule13TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule14Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        BswM_Rule14FalseActList_Core0_Par0, /*BswMRuleFalseActionList*/
        BswM_Rule14TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule15Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        BswM_Rule15FalseActList_Core0_Par0, /*BswMRuleFalseActionList*/
        BswM_Rule15TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule16Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule16TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule17Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule17TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule18Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule18TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule19Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        BswM_Rule19FalseActList_Core0_Par0, /*BswMRuleFalseActionList*/
        BswM_Rule19TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule20Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        BswM_Rule20FalseActList_Core0_Par0, /*BswMRuleFalseActionList*/
        BswM_Rule20TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule21Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule21TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule22Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule22TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule23Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule23TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule24Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule24TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule25Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule25TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule26Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule26TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule27Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule27TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule28Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule28TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule29Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule29TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule30Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule30TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule31Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule31TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule32Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        NULL_PTR,    /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule33Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        NULL_PTR,    /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule34Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule34TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule35Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule35TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule36Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule36TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule37Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_UNDEFINED,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule37TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule38Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule38TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule39Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule39TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule40Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule40TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
    {
        BswM_Rule41Expression_Core0_Par0,        /*BswMRuleExpressionRef*/
        BSWM_FALSE,        /*BswMRuleInitState*/
        FALSE,    /*BswMNestedExecutionOnly*/
        NULL_PTR,    /*BswMRuleFalseActionList*/
        BswM_Rule41TrueActList_Core0_Par0, /*BswMRuleTrueActionList*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_RuleIndexType, BSWM_CONST) BswM_DefRuleLCfg_Core0_Par0[4u] =
{
    36u,
    39u,
    40u,
    41u,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

/********************ActionItem*******************/

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionType, BSWM_CONST) BswM_ActListItemsRefAction_Core0_Par0[99u] =
{
    {
        BSWM_USER_CALLOUT,
        0
    },
    {
        BSWM_USER_CALLOUT,
        1
    },
    {
        BSWM_ECUM_STATE_SWITCH,
        0
    },
    {
        BSWM_ECUM_STATE_SWITCH,
        1
    },
    {
        BSWM_NM_CONTROL,
        0
    },
    {
        BSWM_NM_CONTROL,
        1
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        0
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        7
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        12
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        1
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        8
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        13
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        9
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        14
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        2
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        10
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        15
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        4
    },
    {
        BSWM_NM_CONTROL,
        0
    },
    {
        BSWM_NM_CONTROL,
        1
    },
    {
        BSWM_DEADLINE_MONITOR_CONTROL,
        0
    },
    {
        BSWM_DEADLINE_MONITOR_CONTROL,
        1
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        0
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        1
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        0
    },
    {
        BSWM_DEADLINE_MONITOR_CONTROL,
        0
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        2
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        9
    },
    {
        BSWM_DEADLINE_MONITOR_CONTROL,
        2
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        7
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        14
    },
    {
        BSWM_DEADLINE_MONITOR_CONTROL,
        4
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        12
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        1
    },
    {
        BSWM_DEADLINE_MONITOR_CONTROL,
        1
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        4
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        10
    },
    {
        BSWM_DEADLINE_MONITOR_CONTROL,
        3
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        8
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        15
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        12
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        13
    },
    {
        BSWM_DEADLINE_MONITOR_CONTROL,
        2
    },
    {
        BSWM_DEADLINE_MONITOR_CONTROL,
        5
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        7
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        8
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        9
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        10
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        11
    },
    {
        BSWM_DEADLINE_MONITOR_CONTROL,
        4
    },
    {
        BSWM_DEADLINE_MONITOR_CONTROL,
        5
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        12
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        13
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        14
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        15
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        16
    },
    {
        BSWM_USER_CALLOUT,
        6
    },
    {
        BSWM_ECUM_GO_DOWN_HALT_POLL,
        0
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        2
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        4
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        6
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        12
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        13
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        14
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        15
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        7
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        8
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        9
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        10
    },
    {
        BSWM_ECUM_DRIVER_INIT_BSWM,
        0
    },
    {
        BSWM_USER_CALLOUT,
        2
    },
    {
        BSWM_RTE_START,
        0
    },
    {
        BSWM_USER_CALLOUT,
        9
    },
    {
        BSWM_COMM_ALLOW_COM,
        0
    },
    {
        BSWM_COMM_MODE_SWITCH,
        0
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        2
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        3
    },
    {
        BSWM_ECUM_DRIVER_INIT_BSWM,
        1
    },
    {
        BSWM_ECUM_STATE_SWITCH,
        0
    },
    {
        BSWM_ECUM_STATE_SWITCH,
        1
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        4
    },
    {
        BSWM_PDU_GROUP_SWITCH,
        5
    },
    {
        BSWM_USER_CALLOUT,
        8
    },
    {
        BSWM_USER_CALLOUT,
        10
    },
    {
        BSWM_USER_CALLOUT,
        3
    },
    {
        BSWM_TIMER_CONTROL,
        0
    },
    {
        BSWM_USER_CALLOUT,
        6
    },
    {
        BSWM_ECUM_STATE_SWITCH,
        3
    },
    {
        BSWM_TIMER_CONTROL,
        2
    },
    {
        BSWM_ECUM_SELECT_SHUTDOWN_TARGET,
        0
    },
    {
        BSWM_ECUM_GO_DOWN_HALT_POLL,
        0
    },
    {
        BSWM_TIMER_CONTROL,
        2
    },
    {
        BSWM_ECUM_SELECT_SHUTDOWN_TARGET,
        1
    },
    {
        BSWM_ECUM_GO_DOWN_HALT_POLL,
        0
    },
    {
        BSWM_TIMER_CONTROL,
        2
    },
    {
        BSWM_USER_CALLOUT,
        2
    },
    {
        BSWM_TIMER_CONTROL,
        0
    },
    {
        BSWM_USER_CALLOUT,
        4
    },
    {
        BSWM_USER_CALLOUT,
        9
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList0Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[0u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList1Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[1u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList2Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[2u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList3Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[3u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList4Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[4u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList5Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[5u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList6Ref_Core0_Par0[3u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[6u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[7u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[8u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList7Ref_Core0_Par0[3u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[9u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[10u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[11u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList8Ref_Core0_Par0[3u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[12u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[13u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[14u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList9Ref_Core0_Par0[3u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[15u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[16u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[17u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList10Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[18u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList11Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[19u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList12Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[20u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList13Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[21u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList14Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[22u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList15Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[23u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList16Ref_Core0_Par0[9u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[24u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[25u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[26u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[27u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[28u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[29u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[30u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[31u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[32u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList17Ref_Core0_Par0[9u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[33u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[34u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[35u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[36u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[37u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[38u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[39u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[40u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[41u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList18Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[42u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList19Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[43u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList20Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[44u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList21Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[45u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList22Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[46u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList23Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[47u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList24Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[48u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList25Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[49u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList26Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[50u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList27Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[51u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList28Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[52u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList29Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[53u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList30Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[54u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList31Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[55u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList32Ref_Core0_Par0[2u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[56u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[57u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList33Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[58u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList34Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[59u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList35Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[60u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList36Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[61u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList37Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[62u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList38Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[63u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList39Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[64u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList40Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[65u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList41Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[66u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList42Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[67u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList43Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[68u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList44Ref_Core0_Par0[3u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[69u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[70u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[71u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList45Ref_Core0_Par0[5u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[72u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[73u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[74u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[75u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[76u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList46Ref_Core0_Par0[2u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[77u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[78u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList47Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[79u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList48Ref_Core0_Par0[8u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[80u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[81u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[82u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[83u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[84u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[85u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[86u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[87u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList49Ref_Core0_Par0[3u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[88u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[89u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[90u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList50Ref_Core0_Par0[3u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[91u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[92u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[93u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList51Ref_Core0_Par0[3u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[94u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[95u])    /*avActType*/
    },
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[96u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList52Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[97u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemRefType, BSWM_CONST) BswM_ActList53Ref_Core0_Par0[1u] =
{
    {
        NULL_PTR,                                        /*actListRefIdx*/
        NULL_PTR,                                        /*ruleRefIdx*/
        &(BswM_ActListItemsRefAction_Core0_Par0[98u])    /*avActType*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListItemType, BSWM_CONST) BswM_ActionListItemsLCfg_Core0_Par0[99u] =
{
    {
        0u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList0Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        1u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList1Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        2u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList2Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        3u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList3Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        4u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList4Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        5u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList5Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        6u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList6Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        7u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList6Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        8u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList6Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        9u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList7Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        10u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList7Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        11u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList7Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        12u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList8Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        13u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList8Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        14u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList8Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        15u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList9Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        16u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList9Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        17u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList9Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        18u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList10Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        19u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList11Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        20u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList12Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        21u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList13Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        22u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList14Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        23u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList15Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        24u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList16Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        25u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList16Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        26u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList16Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        27u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList16Ref_Core0_Par0[3u])    /*actionRef*/
    },
    {
        28u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList16Ref_Core0_Par0[4u])    /*actionRef*/
    },
    {
        29u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList16Ref_Core0_Par0[5u])    /*actionRef*/
    },
    {
        30u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList16Ref_Core0_Par0[6u])    /*actionRef*/
    },
    {
        31u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList16Ref_Core0_Par0[7u])    /*actionRef*/
    },
    {
        32u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList16Ref_Core0_Par0[8u])    /*actionRef*/
    },
    {
        33u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList17Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        34u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList17Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        35u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList17Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        36u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList17Ref_Core0_Par0[3u])    /*actionRef*/
    },
    {
        37u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList17Ref_Core0_Par0[4u])    /*actionRef*/
    },
    {
        38u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList17Ref_Core0_Par0[5u])    /*actionRef*/
    },
    {
        39u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList17Ref_Core0_Par0[6u])    /*actionRef*/
    },
    {
        40u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList17Ref_Core0_Par0[7u])    /*actionRef*/
    },
    {
        41u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList17Ref_Core0_Par0[8u])    /*actionRef*/
    },
    {
        42u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList18Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        43u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList19Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        44u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList20Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        45u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList21Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        46u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList22Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        47u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList23Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        48u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList24Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        49u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList25Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        50u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList26Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        51u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList27Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        52u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList28Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        53u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList29Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        54u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList30Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        55u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList31Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        56u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList32Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        57u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList32Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        58u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList33Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        59u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList34Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        60u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList35Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        61u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList36Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        62u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList37Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        63u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList38Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        64u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList39Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        65u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList40Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        66u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList41Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        67u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList42Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        68u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList43Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        69u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList44Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        70u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList44Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        71u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList44Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        72u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList45Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        73u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList45Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        74u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList45Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        75u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList45Ref_Core0_Par0[3u])    /*actionRef*/
    },
    {
        76u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList45Ref_Core0_Par0[4u])    /*actionRef*/
    },
    {
        77u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList46Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        78u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList46Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        79u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList47Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        80u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList48Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        81u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList48Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        82u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList48Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        83u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList48Ref_Core0_Par0[3u])    /*actionRef*/
    },
    {
        84u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList48Ref_Core0_Par0[4u])    /*actionRef*/
    },
    {
        85u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList48Ref_Core0_Par0[5u])    /*actionRef*/
    },
    {
        86u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList48Ref_Core0_Par0[6u])    /*actionRef*/
    },
    {
        87u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList48Ref_Core0_Par0[7u])    /*actionRef*/
    },
    {
        88u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList49Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        89u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList49Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        90u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList49Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        91u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList50Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        92u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList50Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        93u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList50Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        94u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList51Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        95u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList51Ref_Core0_Par0[1u])    /*actionRef*/
    },
    {
        96u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList51Ref_Core0_Par0[2u])    /*actionRef*/
    },
    {
        97u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList52Ref_Core0_Par0[0u])    /*actionRef*/
    },
    {
        98u,    /*actionItemIdx*/
        FALSE,    /*abortOnFail*/
        NULL_PTR,    /*BswMReportFailRuntimeErrorId*/
        BSWM_ACTIONITEM_ACTION,    /*actionItemType*/
        &(BswM_ActList53Ref_Core0_Par0[0u])    /*actionRef*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionListLCfgType, BSWM_CONST) BswM_ActionListLCfg_Core0_Par0[54u] =
{
    /* AL_GenericCanSmBusOff_NO_COM_CH0 */
    {
        BSWM_TRIGGER,    /*executeType*/
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[0u])    /*actionItems*/
    },
    /* AL_GenericCanSmBusOff_BUSOFF_SILENT_CH0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[1u]),    /* actionItems */
    },
    /* AL_EcuM_SetStatus_APP_RUN */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[2u]),    /* actionItems */
    },
    /* AL_EcuM_SetStatus_POSTRUN */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[3u]),    /* actionItems */
    },
    /* AL_NmCtrol_Enable_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[4u]),    /* actionItems */
    },
    /* AL_NmCtrol_Disable_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[5u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Rx_Enable_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        3u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[6u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Rx_Disable_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        3u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[9u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Tx_Enable_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        3u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[12u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Tx_Disable_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        3u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[15u]),    /* actionItems */
    },
    /* AL_DCM_Nm_Tx_Enable_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[18u]),    /* actionItems */
    },
    /* AL_DCM_Nm_Tx_Disable_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[19u]),    /* actionItems */
    },
    /* AL_RxEnableDM_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[20u]),    /* actionItems */
    },
    /* AL_RxDisableDM_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[21u]),    /* actionItems */
    },
    /* AL_RxEnableGroupSwitch_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[22u]),    /* actionItems */
    },
    /* AL_RxDisableGroupSwitch_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[23u]),    /* actionItems */
    },
    /* AL_ComControl_ON */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        9u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[24u]),    /* actionItems */
    },
    /* AL_ComControl_OFF */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        9u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[33u]),    /* actionItems */
    },
    /* AL_RxDMEnable_ComMPnc_29 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[42u]),    /* actionItems */
    },
    /* AL_RxDMDisable_ComMPnc_29 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[43u]),    /* actionItems */
    },
    /* AL_RxEnable_ComMPnc_29 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[44u]),    /* actionItems */
    },
    /* AL_RxDisable_ComMPnc_29 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[45u]),    /* actionItems */
    },
    /* AL_TxEnable_ComMPnc_29 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[46u]),    /* actionItems */
    },
    /* AL_TxDisable_ComMPnc_29 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[47u]),    /* actionItems */
    },
    /* AL_TxEnableReInit_ComMPnc_29 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[48u]),    /* actionItems */
    },
    /* AL_RxDMEnable_ComMPnc_17 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[49u]),    /* actionItems */
    },
    /* AL_RxDMDisable_ComMPnc_17 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[50u]),    /* actionItems */
    },
    /* AL_RxEnable_ComMPnc_17 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[51u]),    /* actionItems */
    },
    /* AL_RxDisable_ComMPnc_17 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[52u]),    /* actionItems */
    },
    /* AL_TxEnable_ComMPnc_17 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[53u]),    /* actionItems */
    },
    /* AL_TxDisable_ComMPnc_17 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[54u]),    /* actionItems */
    },
    /* AL_TxEnableReInit_ComMPnc_17 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[55u]),    /* actionItems */
    },
    /* AL_EcuM_ReleasePostRun */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        2u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[56u]),    /* actionItems */
    },
    /* AL_TxEnable_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[58u]),    /* actionItems */
    },
    /* AL_TxDisable_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[59u]),    /* actionItems */
    },
    /* AL_TxEnableReInit_CanChannel_0 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[60u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Rx_Enable_Pnc_17 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[61u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Rx_Disable_Pnc_17 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[62u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Tx_Enable_Pnc_17 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[63u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Tx_Disable_Pnc_17 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[64u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Rx_Enable_Pnc_29 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[65u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Rx_Disable_Pnc_29 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[66u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Tx_Enable_Pnc_29 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[67u]),    /* actionItems */
    },
    /* AL_DCM_Normal_Tx_Disable_Pnc_29 */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[68u]),    /* actionItems */
    },
    /* AL_StartUp */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        3u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[69u]),    /* actionItems */
    },
    /* AL_Run */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        5u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[72u]),    /* actionItems */
    },
    /* AL_GoAppRun */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        2u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[77u]),    /* actionItems */
    },
    /* AL_GoPostRun */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[79u]),    /* actionItems */
    },
    /* AL_GoPrepareShutdown */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        8u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[80u]),    /* actionItems */
    },
    /* AL_GoDown */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        3u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[88u]),    /* actionItems */
    },
    /* AL_GoRest */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        3u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[91u]),    /* actionItems */
    },
    /* AL_ShutDownGoWakeUp */
    {
        BSWM_TRIGGER,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        3u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[94u]),    /* actionItems */
    },
    /* AL_PostRunToAppRun */
    {
        BSWM_CONDITION,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[97u]),    /* actionItems */
    },
    /* AL_KL15_Check */
    {
        BSWM_CONDITION,    /* executeType */
        NULL_PTR,    /*actListPrior*/
        1u,    /*BswMActionListItem*/
        &(BswM_ActionListItemsLCfg_Core0_Par0[98u]),    /* actionItems */
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

/********************Action*******************/
#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/*Action: ComM Allow COM*/
static CONST(BswM_ActionComMAllowComLCfgType, BSWM_CONST) BswM_AllowComMLCfg_Core0_Par0[2u] =
{
    /* BswMComMAllowCom*/
    {
        /* comAllowed */
        TRUE,
        /* channel */    
        ComMChannel_0,
    },
    /* BswMComMAllowCom*/
    {
        /* comAllowed */
        FALSE,
        /* channel */    
        ComMChannel_0,
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/*Action: ComM Mode Switch*/
static CONST(BswM_ActionComMModeSwitchLCfgType, BSWM_CONST) BswM_ComMModeSwiLCfg_Core0_Par0[1u] =
{
    /* BswMComMModeSwitch*/
    {
        /* BswMComMRequestedMode */
        COMM_FULL_COMMUNICATION,
        /* BswMComMUserRef */    
        ComMUser_0,
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ComIpduGruType, BSWM_CONST) BswM_ComEnAbleDmGruLCfg_Core0_Par0[3u] =
{
    Com_RxPduGroup_CONTROLLER_0_ECU,
    ComIPduGroup_PN29_Rx,
    ComIPduGroup_PN17_Rx,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ComIpduGruType, BSWM_CONST) BswM_ComDisAbleDmGruLCfg_Core0_Par0[3u] =
{
    Com_RxPduGroup_CONTROLLER_0_ECU,
    ComIPduGroup_PN29_Rx,
    ComIPduGroup_PN17_Rx,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/*Action: COM deadline monitor control*/
static CONST(BswM_ActionDMControlLCfgType, BSWM_CONST) BswM_ComDmCtrlLCfg_Core0_Par0[6u] =
{
    /* BswMDeadlineMonitoringControl*/
    {
        &(BswM_ComEnAbleDmGruLCfg_Core0_Par0[0U]),    /*enableRecDmGruId*/
        1u,        /*numOfEnableRecDmGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableRecDmGru*/
    },
    /* BswMDeadlineMonitoringControl*/
    {
        NULL_PTR,    /*enableRecDmGruId*/
        0u,        /*numOfEnableRecDmGru*/
        &(BswM_ComDisAbleDmGruLCfg_Core0_Par0[0U]), /*disableRecDmGruId*/
        1u,     /*numOfDisableRecDmGru*/
    },
    /* BswMDeadlineMonitoringControl*/
    {
        &(BswM_ComEnAbleDmGruLCfg_Core0_Par0[1U]),    /*enableRecDmGruId*/
        1u,        /*numOfEnableRecDmGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableRecDmGru*/
    },
    /* BswMDeadlineMonitoringControl*/
    {
        NULL_PTR,    /*enableRecDmGruId*/
        0u,        /*numOfEnableRecDmGru*/
        &(BswM_ComDisAbleDmGruLCfg_Core0_Par0[1U]), /*disableRecDmGruId*/
        1u,     /*numOfDisableRecDmGru*/
    },
    /* BswMDeadlineMonitoringControl*/
    {
        &(BswM_ComEnAbleDmGruLCfg_Core0_Par0[2U]),    /*enableRecDmGruId*/
        1u,        /*numOfEnableRecDmGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableRecDmGru*/
    },
    /* BswMDeadlineMonitoringControl*/
    {
        NULL_PTR,    /*enableRecDmGruId*/
        0u,        /*numOfEnableRecDmGru*/
        &(BswM_ComDisAbleDmGruLCfg_Core0_Par0[2U]), /*disableRecDmGruId*/
        1u,     /*numOfDisableRecDmGru*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ComIpduGruType, BSWM_CONST) BswM_ComEnAblePduGruLCfg_Core0_Par0[10u] =
{
    Com_RxPduGroup_CONTROLLER_0_ECU,
    Com_TxPduGroup_CONTROLLER_0_ECU,
    Com_RxPduGroup_CONTROLLER_0_ECU,
    Com_TxPduGroup_CONTROLLER_0_ECU,
    ComIPduGroup_PN29_Rx,
    ComIPduGroup_PN29_Tx,
    ComIPduGroup_PN29_Tx,
    ComIPduGroup_PN17_Rx,
    ComIPduGroup_PN17_Tx,
    ComIPduGroup_PN17_Tx,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ComIpduGruType, BSWM_CONST) BswM_ComDisAblePduGruLCfg_Core0_Par0[7u] =
{
    Com_RxPduGroup_CONTROLLER_0_ECU,
    Com_TxPduGroup_CONTROLLER_0_ECU,
    Com_RxPduGroup_CONTROLLER_0_ECU,
    ComIPduGroup_PN29_Rx,
    ComIPduGroup_PN29_Tx,
    ComIPduGroup_PN17_Rx,
    ComIPduGroup_PN17_Tx,
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/*Action: PDU Group Switch*/
static CONST(BswM_ActionPduGrpSwitchLCfgType, BSWM_CONST) BswM_ComPduGruCtrlLCfg_Core0_Par0[17u] =
{
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        &(BswM_ComEnAblePduGruLCfg_Core0_Par0[0U]),    /*enableIpduGruId*/
        1u,        /*numOfEnableIpduGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        NULL_PTR,    /*enableRecDmGruId*/
        0u,        /*numOfEnableIpduGru*/
        &(BswM_ComDisAblePduGruLCfg_Core0_Par0[0U]), /*disableIpduGruId*/
        1u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        &(BswM_ComEnAblePduGruLCfg_Core0_Par0[1U]),    /*enableIpduGruId*/
        1u,        /*numOfEnableIpduGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        &(BswM_ComEnAblePduGruLCfg_Core0_Par0[2U]),    /*enableIpduGruId*/
        1u,        /*numOfEnableIpduGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        NULL_PTR,    /*enableRecDmGruId*/
        0u,        /*numOfEnableIpduGru*/
        &(BswM_ComDisAblePduGruLCfg_Core0_Par0[1U]), /*disableIpduGruId*/
        1u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        NULL_PTR,    /*enableRecDmGruId*/
        0u,        /*numOfEnableIpduGru*/
        &(BswM_ComDisAblePduGruLCfg_Core0_Par0[2U]), /*disableIpduGruId*/
        1u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        TRUE,
        &(BswM_ComEnAblePduGruLCfg_Core0_Par0[3U]),    /*enableIpduGruId*/
        1u,        /*numOfEnableIpduGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        &(BswM_ComEnAblePduGruLCfg_Core0_Par0[4U]),    /*enableIpduGruId*/
        1u,        /*numOfEnableIpduGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        NULL_PTR,    /*enableRecDmGruId*/
        0u,        /*numOfEnableIpduGru*/
        &(BswM_ComDisAblePduGruLCfg_Core0_Par0[3U]), /*disableIpduGruId*/
        1u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        &(BswM_ComEnAblePduGruLCfg_Core0_Par0[5U]),    /*enableIpduGruId*/
        1u,        /*numOfEnableIpduGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        NULL_PTR,    /*enableRecDmGruId*/
        0u,        /*numOfEnableIpduGru*/
        &(BswM_ComDisAblePduGruLCfg_Core0_Par0[4U]), /*disableIpduGruId*/
        1u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        TRUE,
        &(BswM_ComEnAblePduGruLCfg_Core0_Par0[6U]),    /*enableIpduGruId*/
        1u,        /*numOfEnableIpduGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        &(BswM_ComEnAblePduGruLCfg_Core0_Par0[7U]),    /*enableIpduGruId*/
        1u,        /*numOfEnableIpduGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        NULL_PTR,    /*enableRecDmGruId*/
        0u,        /*numOfEnableIpduGru*/
        &(BswM_ComDisAblePduGruLCfg_Core0_Par0[5U]), /*disableIpduGruId*/
        1u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        &(BswM_ComEnAblePduGruLCfg_Core0_Par0[8U]),    /*enableIpduGruId*/
        1u,        /*numOfEnableIpduGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        FALSE,
        NULL_PTR,    /*enableRecDmGruId*/
        0u,        /*numOfEnableIpduGru*/
        &(BswM_ComDisAblePduGruLCfg_Core0_Par0[6U]), /*disableIpduGruId*/
        1u,     /*numOfDisableIpduGru*/
    },
    /* BswMPduGroupSwitch*/
    {
        TRUE,
        &(BswM_ComEnAblePduGruLCfg_Core0_Par0[9U]),    /*enableIpduGruId*/
        1u,        /*numOfEnableIpduGru*/
        NULL_PTR,    /*disableRecDmGruId*/
        0u,     /*numOfDisableIpduGru*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionEcuMDrvInitLCfgType, BSWM_CONST) BswM_EcuMDrvInitListLCfg_Core0_Par0[2u] =
{
    /* BswMEcuMDriverInitListBswM*/
    {
        EcuMDriverInitListBswM_0
    },
    /* BswMEcuMDriverInitListBswM*/
    {
        EcuMDriverInitListBswM_2
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionEcuMGoDownLCfgType, BSWM_CONST) BswM_EcuMGoDownHaltPollLCfg_Core0_Par0[1u] =
{
    /* BswMEcuMGoDownHaltPoll*/
    {
        EcuMFlexUserConfig
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionEcuMSelectShutTgtLCfgType, BSWM_CONST) BswM_EcuMSelectShutTgtLCfg_Core0_Par0[2u] =
{
    /* BswMEcuMSelectShutdownTargetOFF*/
    {
        /* target */
        ECUM_SHUTDOWN_TARGET_OFF,
        /* mode */
        0U,
    },
    /* BswMEcuMSelectShutdownTargetRest*/
    {
        /* target */
        ECUM_SHUTDOWN_TARGET_RESET,
        /* mode */
        0U,
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionEcuMStateSwitchLCfgType, BSWM_CONST) BswM_EcuMStateSwitchLCfg_Core0_Par0[4u] =
{
    /* BswMEcuMStateSwitch*/
    {
        /* ecuMState */
        ECUM_STATE_APP_RUN,
    },
    /* BswMEcuMStateSwitch*/
    {
        /* ecuMState */
        ECUM_STATE_APP_POST_RUN,
    },
    /* BswMEcuMStateSwitch*/
    {
        /* ecuMState */
        ECUM_STATE_SLEEP,
    },
    /* BswMEcuMStateSwitch*/
    {
        /* ecuMState */
        ECUM_STATE_SHUTDOWN,
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionNMControlLCfgType, BSWM_CONST) BswM_NmControlLCfg_Core0_Par0[2u] =
{
    /* BswMNMControl*/
    {
        /* action */
        BSWM_NM_ENABLE,
        /* channel */
        ComMChannel_0,
    },
    /* BswMNMControl*/
    {
        /* action */
        BSWM_NM_DISABLE,
        /* channel */
        ComMChannel_0,
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionTimerCtrlLCfgType, BSWM_CONST) BswM_TimerActionLCfg_Core0_Par0[3u] =
{
    /* BswMTimerControl*/
    {
        /* BswMTimerAction */
        BSWM_TIMER_START,
        /* BswMTimerValue */        
        1000,
        /* BswMTimerRef */
        0
    },
    /* BswMTimerControl*/
    {
        /* BswMTimerAction */
        BSWM_TIMER_START,
        /* BswMTimerValue */        
        1000,
        /* BswMTimerRef */
        0
    },
    /* BswMTimerControl*/
    {
        /* BswMTimerAction */
        BSWM_TIMER_STOP,
        /* BswMTimerValue */
        0,
        /* BswMTimerRef */
        0
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionUserCalloutLCfgType, BSWM_CONST) BswM_UserCallLCfg_Core0_Par0[11u] =
{
    /* BswMUserCallout*/
    {
        /* userCalloutFctPtr */
        GenericSwitch_CanSmBusOff_NoCom_CanChannel_0,
    },
    /* BswMUserCallout*/
    {
        /* userCalloutFctPtr */
        GenericSwitch_CanSmBusOff_BusOffSilent_CanChannel_0,
    },
    /* BswMUserCallout*/
    {
        /* userCalloutFctPtr */
        BswM_ReadAll,
    },
    /* BswMUserCallout*/
    {
        /* userCalloutFctPtr */
        BswM_WriteAll,
    },
    /* BswMUserCallout*/
    {
        /* userCalloutFctPtr */
        BswM_EcuM_RequestRun,
    },
    /* BswMUserCallout*/
    {
        /* userCalloutFctPtr */
        BswM_EcuM_ReleaseRun,
    },
    /* BswMUserCallout*/
    {
        /* userCalloutFctPtr */
        BswM_EcuM_ReleasePostRun,
    },
    /* BswMUserCallout*/
    {
        /* userCalloutFctPtr */
        BswM_EcuM_RequestPostRun,
    },
    /* BswMUserCallout*/
    {
        /* userCalloutFctPtr */
        BswM_WdgDisable,
    },
    /* BswMUserCallout*/
    {
        /* userCalloutFctPtr */
        BswM_KL15Check,
    },
    /* BswMUserCallout*/
    {
        /* userCalloutFctPtr */
        BswM_DemShutdown,
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_ActionItemsLCfgType, BSWM_CONST) BswM_ActionItemsLCfg_Core0_Par0 =
{
    &(BswM_AllowComMLCfg_Core0_Par0[0U]),    /*BswMComMAllowCom*/
    &(BswM_ComMModeSwiLCfg_Core0_Par0[0U]),    /*BswMComMModeSwitch*/
    &(BswM_ComDmCtrlLCfg_Core0_Par0[0U]),    /*BswMDeadlineMonitoringControl*/
    &(BswM_ComPduGruCtrlLCfg_Core0_Par0[0U]),    /*BswMPduGroupSwitch*/
    &(BswM_EcuMDrvInitListLCfg_Core0_Par0[0U]),    /*BswMEcuMDriverInitListBswM*/
    &(BswM_EcuMGoDownHaltPollLCfg_Core0_Par0[0U]),    /*BswMEcuMGoDownHaltPoll*/
    &(BswM_EcuMSelectShutTgtLCfg_Core0_Par0[0U]),    /*BswMEcuMSelectShutdownTarget*/
    &(BswM_EcuMStateSwitchLCfg_Core0_Par0[0U]),    /*BswMEcuMStateSwitch*/
    &(BswM_NmControlLCfg_Core0_Par0[0U]),    /*BswMNMControl*/
    &(BswM_TimerActionLCfg_Core0_Par0[0U]),    /*BswMTimerControl*/
    &(BswM_UserCallLCfg_Core0_Par0[0U]),    /*BswMUserCallout*/
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "BswM_MemMap.h"
static VAR(BswM_RuleRunTimeType, BSWM_VAR_CLEARED) BswM_RuleRunTime_Core0_Par0[42u];
#define BSWM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_PartitionLCfgType, BSWM_CONST) BswM_PartitionLCfg_Core0[1u] =
{
    {
        &BswM_EvRqstLCfg_Core0_Par0,    /*evRqstLCfg*/
        &BswM_ModeRqstLCfg_Core0_Par0,    /*modeRqstLCfg*/
        42u,    /*numOfRules*/
        &(BswM_RuleLCfg_Core0_Par0[0]),    /*ruleLCfg*/
        4u,    /*numOfDefRules*/
        &(BswM_DefRuleLCfg_Core0_Par0[0]),    /*defRuleRefLCfg*/
        54u,    /*numOfActionList*/
        &(BswM_ActionListLCfg_Core0_Par0[0]),    /*acListLCfg*/
        &BswM_ActionItemsLCfg_Core0_Par0,    /*acItemsLCfg*/
        &(BswM_RuleRunTime_Core0_Par0[0]),    /*ruleRutTimeStatus*/
    },
};
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "BswM_MemMap.h"
static CONST(BswM_LCfgType, BSWM_CONST) BswM_LCfg[1u] =
{
    {
        &(BswM_PartitionLCfg_Core0[0u]),
    },
};
#define BSWM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "BswM_MemMap.h"

/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
#define BSWM_START_SEC_CONST_PTR
#include "BswM_MemMap.h"
/*PRQA S 1533 ++*/ /*VL_QAC_OneRefSymbol*/
CONSTP2CONST(BswM_LCfgType, BSWM_CONST, BSWM_CONST) BswM_CoreLinkCfg = &(BswM_LCfg[0u]);
/*PRQA S 1533 --*/ /*VL_QAC_OneRefSymbol*/
#define BSWM_STOP_SEC_CONST_PTR
#include "BswM_MemMap.h"
/*PRQA S 6620 EOF*/ /*VL_MTR_BswM_STSCT*/

