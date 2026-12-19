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
 *  @file               : J1939Tp_PBcfg.c
 *  @author             : iSoft
 *  @date               : 2026-05-14 12:32:41
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Tp.h"
#include "CanIf_PBcfg.h"
#include "PduR_Cfg.h"

/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/

/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/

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
**                      Private Constant Definitions                          **
*******************************************************************************/

#define J1939TP_START_SEC_CONST_PBCFG_16
#include "J1939Tp_MemMap.h"
static const PduIdType J1939Tp_Ch0RxPgPBSduIdxs[1]=
{
    0
};
#define J1939TP_STOP_SEC_CONST_PBCFG_16
#include "J1939Tp_MemMap.h"

#define J1939TP_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "J1939Tp_MemMap.h"
static const J1939Tp_PgPBCfgType J1939Tp_RxPgSdus[J1939TP_RX_CHANNEL_NUMBER_MAX] =
{
    {
        1, /* numOfSdu */
        &J1939Tp_Ch0RxPgPBSduIdxs[0]  /* sduIdxs */
    }
};
#define J1939TP_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "J1939Tp_MemMap.h"

#define J1939TP_START_SEC_CONST_PBCFG_16
#include "J1939Tp_MemMap.h"
static CONST(PduIdType, J1939TP_CONST_16) J1939Tp_Ch0TxPgPBSduIdxs[1]=
{
    0
};
#define J1939TP_STOP_SEC_CONST_PBCFG_16
#include "J1939Tp_MemMap.h"
#define J1939TP_START_SEC_CONST_PBCFG_16
#include "J1939Tp_MemMap.h"
static CONST(PduIdType, J1939TP_CONST_16) J1939Tp_Ch1TxPgPBSduIdxs[1]=
{
    1
};
#define J1939TP_STOP_SEC_CONST_PBCFG_16
#include "J1939Tp_MemMap.h"

#define J1939TP_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "J1939Tp_MemMap.h"
static CONST(J1939Tp_PgPBCfgType, J1939TP_CONST_UNSPECIFIED) J1939Tp_TxPgSdus[J1939TP_TX_CHANNEL_NUMBER_MAX] =
{
    {
        1, /* numOfSdu */
        &J1939Tp_Ch0TxPgPBSduIdxs[0]  /* sduIdxs */
    },
    {
        1, /* numOfSdu */
        &J1939Tp_Ch1TxPgPBSduIdxs[0]  /* sduIdxs */
    }
};
#define J1939TP_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "J1939Tp_MemMap.h"

/*******************************************************************************
**                      Global Constant Definitions                           **
*******************************************************************************/

#define J1939TP_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "J1939Tp_MemMap.h"
CONST(J1939Tp_ConfigType, J1939TP_CONST_UNSPECIFIED) J1939Tp_Config =
{
    /* rxNPduMetaLen */
    {
        0x4,
        0x4,
        0x4,
    },
    /* txNPduInfo */
    {
        {
            CANIF_TXPDU_J1939_CANIF_CAN1_Tx_0x18ECFF32_BAM_CM, /* txCanIfPduId */
            0 /* metaLen */
        },
        {
            CANIF_TXPDU_J1939_CANIF_CAN1_Tx_0x18EBFF32_BAM_DT, /* txCanIfPduId */
            0 /* metaLen */
        },
        {
            CANIF_TXPDU_J1939_CANIF_CAN1_Tx_0x18FECA32_DM1, /* txCanIfPduId */
            0 /* metaLen */
        },
        {
            CANIF_TXPDU_J1939_CANIF_CAN1_Tx_18EC1032_ECU2VCU_CM_RTS_CTS, /* txCanIfPduId */
            4 /* metaLen */
        },
        {
            CANIF_TXPDU_J1939_CANIF_CAN1_Tx_18EB1032_ECU2VCU_DT, /* txCanIfPduId */
            4 /* metaLen */
        },
        {
            CANIF_TXPDU_J1939_CANIF_CAN1_Tx_18401032_SF, /* txCanIfPduId */
            4 /* metaLen */
        }
    },
    /* rxChannels */
    {
        {
            FALSE,       /* isGeneric */
            50,          /* rxDa */
            16,            /* rxSa */
            0x3,          /* txCmNpduIdx */
            &J1939Tp_RxPgSdus[0]
        }
    },
    /* txChannels */
    {
        {
            FALSE,       /* isGeneric */
            255,          /* txDa */
            50,            /* txSa */
            0,          /* txCmNpduIdx */
            1,          /* txDtNpduIdx */
            &J1939Tp_TxPgSdus[0]
        },
        {
            FALSE,       /* isGeneric */
            16,          /* txDa */
            50,            /* txSa */
            3,          /* txCmNpduIdx */
            4,          /* txDtNpduIdx */
            &J1939Tp_TxPgSdus[1]
        }
    },
    /* rxSdus */
    {
        {/* 0x5000 */
            4,      /* metaLen */
            16,    /* sa */
            50,    /* da */
            0,      /* pgnIdx */
            0,      /* chnlIdx */
            PDUR_SRCPDU_J1939_TP_CAN1_Rx_18501032_LF       /* sduUperId */ /*SDU PDU ID in upper module*/
        }
    },
    /* txSdus */
    {
        {/* 0xFECA */
            4, /* metaLen */
            50,    /* sa */
            255,    /* da */
            0,      /* pgnIdx */
            0,      /* chnlIdx */
            PDUR_DESTPDU_J1939TP_CAN1_Tx_0x18FECA32_DM1 /* sduUperId */ /*SDU PDU ID in upper module*/
        },
        {/* 0x4000 */
            4, /* metaLen */
            50,    /* sa */
            16,    /* da */
            0,      /* pgnIdx */
            1,      /* chnlIdx */
            PDUR_DESTPDU_J1939_TP_CAN1_Tx_18401032_LF /* sduUperId */ /*SDU PDU ID in upper module*/
        }
    }
};
#define J1939TP_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "J1939Tp_MemMap.h"

/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/

