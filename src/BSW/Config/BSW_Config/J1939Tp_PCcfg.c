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
 *  @file               : J1939Tp_PCcfg.c
 *  @author             : iSoft
 *  @date               : 2026-06-10 19:34:11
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
#include "J1939Tp_Internal.h"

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

#define J1939TP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Tp_MemMap.h"
/* PRQA S 3408,1504++ */ /*VL_J1939Tp_3408, VL_J1939Tp_1504 */
CONST(J1939Tp_PgPCCfgType, J1939TP_CONST_UNSPECIFIED)
J1939Tp_Chn0RxPgPCCfgs[1] =
{
    {
        TRUE,  /* dynLen */
        0x5000, /* pgn */
        0x2 /* directPduIdx */
    }
};
CONST(J1939Tp_PgPCCfgType, J1939TP_CONST_UNSPECIFIED)
J1939Tp_Chn0TxPgPCCfgs[1] =
{
    {
        TRUE,  /* dynLen */
        0xFECA, /* pgn */
        0x2 /* directPduIdx */
    }
};
CONST(J1939Tp_PgPCCfgType, J1939TP_CONST_UNSPECIFIED)
J1939Tp_Chn1TxPgPCCfgs[1] =
{
    {
        TRUE,  /* dynLen */
        0x4000, /* pgn */
        0x5 /* directPduIdx */
    }
};
/* PRQA S 3408, 1504 -- */
#define J1939TP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Tp_MemMap.h"
#define J1939TP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Tp_MemMap.h"
/*Pre-compile configuration for RX channels*/

/*******************************************************************************
**                      Global Constant Definitions                           **
*******************************************************************************/

CONST(J1939Tp_RxChannelPCCfgType, J1939TP_CONST_UNSPECIFIED)
J1939Tp_RxChnnelPCCfgs[J1939TP_RX_CHANNEL_NUMBER_MAX] =
{
    {
        #if (J1939TP_CANCELLATION_SUPPORT == STD_ON)
        FALSE, /* rxCancelSupport */
        #endif/* J1939TP_CANCELLATION_SUPPORT == STD_ON */
        #if (J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON)
        FALSE, /* rxBlockSizeDyn */
        #endif /* J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON */
        #if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
        #if (J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON)
        0, /* rxDynBufferRatio */
        #endif /*J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON*/
        TRUE, /* rxRetrySupport */
        #endif /* J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON */
        16, /*Number of TP.DT frames the receiving allows the sender to send before waiting for another CM_CTS*/
        J1939TP_PROTOCOL_CMDT, /*Protocol type used by this channel*/
        1,           /*number of PG received in this channel*/
        &J1939Tp_Chn0RxPgPCCfgs[0]  /* rxPgs array */
    }
};
#define J1939TP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Tp_MemMap.h"
/*J1939TP_RX_CHANNEL_NUMBER_MAX > 0*/

/*Pre-compile configuration for TX channels*/
#define J1939TP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Tp_MemMap.h"
CONST(J1939Tp_TxChannelPCCfgType, J1939TP_CONST_UNSPECIFIED)
J1939Tp_TxChnnelPCCfgs[J1939TP_TX_CHANNEL_NUMBER_MAX] =
{
    {
        #if (J1939TP_CANCELLATION_SUPPORT == STD_ON)
        FALSE, /* txCancelSupport */
        #endif /* J1939TP_CANCELLATION_SUPPORT == STD_ON */
        #if (J1939TP_TX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON)
        FALSE, /* txBlockSizeDyn */
        #endif /* J1939TP_TX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON  */
        255, /* txMaxBlockPackets */
        #if (J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON)
        FALSE, /*Enable triggering repetition of failed transmission*/
        #endif /* J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON */
        J1939TP_PROTOCOL_BAM, /*Protocol type used by this channel*/
        1,           /*number of PG transmit in this channel*/
        &J1939Tp_Chn0TxPgPCCfgs[0], /* txPgs array */
    },
    {
        #if (J1939TP_CANCELLATION_SUPPORT == STD_ON)
        FALSE, /* txCancelSupport */
        #endif /* J1939TP_CANCELLATION_SUPPORT == STD_ON */
        #if (J1939TP_TX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON)
        FALSE, /* txBlockSizeDyn */
        #endif /* J1939TP_TX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON  */
        255, /* txMaxBlockPackets */
        #if (J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON)
        TRUE, /*Enable triggering repetition of failed transmission*/
        #endif /* J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON */
        J1939TP_PROTOCOL_CMDT, /*Protocol type used by this channel*/
        1,           /*number of PG transmit in this channel*/
        &J1939Tp_Chn1TxPgPCCfgs[0], /* txPgs array */
    }
};
#define J1939TP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Tp_MemMap.h"
/*J1939TP_TX_CHANNEL_NUMBER_MAX > 0*/ 

/*Pre-compile configuration for RX NPDU*/
#define J1939TP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Tp_MemMap.h"
CONST(J1939Tp_NPduPCCfgType, J1939TP_CONST_UNSPECIFIED)
J1939Tp_RxNPduPCCfgs[J1939TP_RX_NPDU_NUMBER_MAX] =
{
    {
        J1939TP_NPDU_TYPE_CM, /* NPdu type */
        0, /* rxChannel */
        0x1  /* txChannel */
    },
    {
        J1939TP_NPDU_TYPE_DT, /* NPdu type */
        0, /* rxChannel */
        0xff  /* txChannel */
    },
    {/* 0x5000 */
        J1939TP_NPDU_TYPE_DIRECT, /* NPdu type */
        0, /* rxChannel */
        0xff  /* txChannel */
    }
};
#define J1939TP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Tp_MemMap.h"
/*J1939TP_RX_NPDU_NUMBER_MAX > 0*/ 

/*Pre-compile configuration for TX NPDU*/
#define J1939TP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Tp_MemMap.h"
CONST(J1939Tp_NPduPCCfgType, J1939TP_CONST_UNSPECIFIED)
J1939Tp_TxNPduPCCfgs[J1939TP_TX_NPDU_NUMBER_MAX] =
{
    {
        J1939TP_NPDU_TYPE_CM, /* NPdu type */
        0xff,  /* rxChannel */
        0 /* txChannel */
    },
    {
        J1939TP_NPDU_TYPE_DT, /* NPdu type */
        0xff,  /* rxChannel */
        0 /* txChannel */
    },
    {/* 0xFECA */
        J1939TP_NPDU_TYPE_DIRECT, /* NPdu type */
        0xff,  /* rxChannel */
        0 /* txChannel */
    },
    {
        J1939TP_NPDU_TYPE_CM, /* NPdu type */
        0x0,  /* rxChannel */
        1 /* txChannel */
    },
    {
        J1939TP_NPDU_TYPE_DT, /* NPdu type */
        0xff,  /* rxChannel */
        1 /* txChannel */
    },
    {/* 0x4000 */
        J1939TP_NPDU_TYPE_DIRECT, /* NPdu type */
        0xff,  /* rxChannel */
        1 /* txChannel */
    }
};
#define J1939TP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "J1939Tp_MemMap.h"
/*J1939TP_TX_NPDU_NUMBER_MAX > 0*/ 
/* PRQA S 1502 ++ */ /* VL_J1939Tp_1502 */
/*pre-compile configuration for RX SDU and channel*/
#define J1939TP_START_SEC_CONFIG_DATA_8
#include "J1939Tp_MemMap.h"
CONST(uint8, J1939TP_CONST_8)
J1939Tp_RxSduChannelPCCfgs[J1939TP_RX_SDU_NUMBER_MAX] =
{
    0
};
#define J1939TP_STOP_SEC_CONFIG_DATA_8
#include "J1939Tp_MemMap.h"
/*J1939TP_RX_SDU_NUMBER_MAX > 0*/ 

/*pre-compile configuration for TX SDU and channel*/
#define J1939TP_START_SEC_CONFIG_DATA_8
#include "J1939Tp_MemMap.h"
CONST(uint8, J1939TP_CONST_8)
J1939Tp_TxSduChannelPCCfgs[J1939TP_TX_SDU_NUMBER_MAX] =
{
    0,
    1
};
#define J1939TP_STOP_SEC_CONFIG_DATA_8
#include "J1939Tp_MemMap.h"
/*J1939TP_TX_SDU_NUMBER_MAX > 0*/ 
/* PRQA S 1502 -- */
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

