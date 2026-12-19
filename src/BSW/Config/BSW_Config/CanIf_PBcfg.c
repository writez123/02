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
 *  @file               : CanIf_PBcfg.c
 *  @author             : iSoft
 *  @date               : 2026-05-29 18:20:17
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "CanIf_Internal.h"
#include "CanNm_Cbk.h"
#include "PduR_CanIf.h"
#include "XcpOnCan_Cbk.h"
#include "CanTp_Cbk.h"
#include "CanTp_PBcfg.h"
#include "J1939Tp_Cbk.h"
#include "CanTSyn_Cbk.h"

/*******************************************************************************
**                      Macros                                                **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
#define CANIF_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"
static CONST(PduIdType, CANIF_PBCFG_CONST) CanIf_HrhRxPduRef[] =
{
    CANIF_RXPDU_CANIF_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x200 */
    CANIF_RXPDU_CANIF_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x200 */
    CANIF_RXPDU_CANIF_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x200 */
    CANIF_RXPDU_CANIF_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x200 */
    CANIF_RXPDU_CANIF_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x200 */
    CANIF_RXPDU_CANIF_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x200 */
    CANIF_RXPDU_CANIF_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x200 */
    CANIF_RXPDU_CANIF_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x200 */
    CANIF_RXPDU_CANIF_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x200 */
    CANIF_RXPDU_CAN0_NM_Rx_ECU, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x500 */
    CANIF_RXPDU_XCP_RX_CAN1_Rx_0x601_XCP_Master_0x601, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x600 */
    CANIF_RXPDU_CANIF_PHY_RX_CAN_0x708, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x600 */
    CANIF_RXPDU_CANIF_FUN_RX_CAN_0x7DF, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x600 */
    CANIF_RXPDU_J1939_CANIF_CAN1_Rx_18501032_SF, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x700 */
    CANIF_RXPDU_J1939_CANIF_CAN1_Rx_18EB3210_VCU2ECU_DT, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x700 */
    CANIF_RXPDU_J1939_CANIF_CAN1_Rx_18EC3210_VCU2ECU_CM_CTS_RTS, /* CANIF_CONTROLLER_0_CAN1_Rx_BASE_0x700 */
};
#define CANIF_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"
static CONST(CanIfHrhCfgType,CANIF_PBCFG_CONST) CanIf_HrhCfgData[CANIF_HRH_NUMBER] =
{
    {
        CANIF_CANDRV_0_CANIF_CONTROLLER_0_ECU,

        0u,
        9u,
        CANIF_BASIC_CAN,

        &CanIf_HrhRxPduRef[0],

    },
    {
        CANIF_CANDRV_0_CANIF_CONTROLLER_0_ECU,

        1u,
        1u,
        CANIF_BASIC_CAN,

        &CanIf_HrhRxPduRef[9],

    },
    {
        CANIF_CANDRV_0_CANIF_CONTROLLER_0_ECU,

        2u,
        3u,
        CANIF_BASIC_CAN,

        &CanIf_HrhRxPduRef[10],

    },
    {
        CANIF_CANDRV_0_CANIF_CONTROLLER_0_ECU,

        3u,
        3u,
        CANIF_BASIC_CAN,

        &CanIf_HrhRxPduRef[13],

    },
};
#define CANIF_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"
static CONST(CanIfHthCfgType,CANIF_PBCFG_CONST) CanIf_HthCfgData[CANIF_HTH_NUMBER] =
{
    {
        CANIF_CANDRV_0_CANIF_CONTROLLER_0_ECU,
        4u,
        CANIF_BASIC_CAN,
    },
    {
        CANIF_CANDRV_0_CANIF_CONTROLLER_0_ECU,
        5u,
        CANIF_BASIC_CAN,
    },
};
#define CANIF_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"
static CONST(CanIfRxCanIdRangeRefType,CANIF_CONST) CanIf_RxCanIdRange[] =
{
    {
        0x500u,
        0x5ffu,
    },
};
#define CANIF_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"
/* PRQA S 1533 ++ */ /* VL_QAC_OneRefSymbol */
CanIfRxPduUserRxIndicationNameApiType CanIf_UpRxIndicationArray[CANIF_RXINDICATION_FUNC_NUMBER] =
/* PRQA S 1533 -- */ /* VL_QAC_OneRefSymbol */
{
        &PduR_CanIfRxIndication,
        &J1939Tp_RxIndication,
        &Xcp_CanIfRxIndication,
        &CanTp_RxIndication,
        &CanNm_RxIndication,
        &CanTSyn_RxIndication,
};
#define CANIF_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"
static CONST(CanIf_RxPduConfigType,CANIF_PBCFG_CONST) CanIf_RxPduConfigData[CANIF_RXPDU_NUMBER] =
{
    {
        /*0  CANIF_RXPDU_CANIF_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx  736*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        0,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_0, /* CanIfRxPduHrhId */
        PDUR_SRCPDU_CANIF_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx,    /* CanIfUpPduId */

        24u,  /* CanIfRxPduDlc */
        0x2e0u, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*1  CANIF_RXPDU_CANIF_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx  720*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        5,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_0, /* CanIfRxPduHrhId */
        CANTSYN_CANIF_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx,   /* CanIfUpPduId */

        8u,   /* CanIfRxPduDlc */
        0x2d0u, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*2  CANIF_RXPDU_CANIF_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx  704*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        0,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_0, /* CanIfRxPduHrhId */
        PDUR_SRCPDU_CANIF_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx,  /* CanIfUpPduId */

        20u,  /* CanIfRxPduDlc */
        0x2c0u, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*3  CANIF_RXPDU_CANIF_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx  689*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        0,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_0, /* CanIfRxPduHrhId */
        PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx,  /* CanIfUpPduId */

        16u,  /* CanIfRxPduDlc */
        0x2b1u, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*4  CANIF_RXPDU_CANIF_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx  688*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        0,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_0, /* CanIfRxPduHrhId */
        PDUR_SRCPDU_CANIF_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx,  /* CanIfUpPduId */

        12u,  /* CanIfRxPduDlc */
        0x2b0u, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*5  CANIF_RXPDU_CANIF_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx  672*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        0,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_0, /* CanIfRxPduHrhId */
        PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx,   /* CanIfUpPduId */

        24u,  /* CanIfRxPduDlc */
        0x2a0u, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*6  CANIF_RXPDU_CANIF_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx  673*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        0,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_0, /* CanIfRxPduHrhId */
        PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx,    /* CanIfUpPduId */

        32u,  /* CanIfRxPduDlc */
        0x2a1u, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*7  CANIF_RXPDU_CANIF_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx  674*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        0,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_0, /* CanIfRxPduHrhId */
        PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx,    /* CanIfUpPduId */

        48u,  /* CanIfRxPduDlc */
        0x2a2u, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*8  CANIF_RXPDU_CANIF_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx  675*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        0,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_0, /* CanIfRxPduHrhId */
        PDUR_SRCPDU_CANIF_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx,   /* CanIfUpPduId */

        64u,  /* CanIfRxPduDlc */
        0x2a3u, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*9  CANIF_RXPDU_CAN0_NM_Rx_ECU  null*/
        TRUE,   /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        4,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_1, /* CanIfRxPduHrhId */
        CanNmConf_CanNmRxPdu_CanNmRxPdu_0,    /* CanIfUpPduId */

        8u,   /* CanIfRxPduDlc */
        0x0u,   /* CanIfRxPduCanIdMasked */
        0x0u,   /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */

        &CanIf_RxCanIdRange[0],   /* CanIfRxCanIdRangeRef */
},
    {
        /*10  CANIF_RXPDU_XCP_RX_CAN1_Rx_0x601_XCP_Master_0x601  1537*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        2,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_2, /* CanIfRxPduHrhId */
        XCP_XCP_RX_CAN1_Rx_0x601_XCP_Master_0x601,    /* CanIfUpPduId */

        8u,   /* CanIfRxPduDlc */
        0x601u, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*11  CANIF_RXPDU_CANIF_FUN_RX_CAN_0x7DF  2015*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        3,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_2, /* CanIfRxPduHrhId */
        CANTP_CANIF_FUN_RX_CAN_0x7DF, /* CanIfUpPduId */

        0u,   /* CanIfRxPduDlc */
        0x7dfu, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*12  CANIF_RXPDU_CANIF_PHY_RX_CAN_0x708  1800*/
        FALSE,  /* CanIfRxPduForNM */
        FALSE,  /* RxMetaDataEnable */
        FALSE,    /* CanIfRxPduDataLengthCheck */

        3,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_2, /* CanIfRxPduHrhId */
        CANTP_CANIF_PHY_RX_CAN_0x708, /* CanIfUpPduId */

        64u,  /* CanIfRxPduDlc */
        0x708u, /* CanIfRxPduCanIdMasked */
        0x7ffu, /* CanIfRxPduCanIdMask */
        CANIF_RX_STANDARD_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*13  CANIF_RXPDU_J1939_CANIF_CAN1_Rx_18EC3210_VCU2ECU_CM_CTS_RTS  418132496*/
        FALSE,  /* CanIfRxPduForNM */
        TRUE,   /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        1,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_3, /* CanIfRxPduHrhId */
        J1939TP_RXFC_NPDU_0,  /* CanIfUpPduId */

        8u,   /* CanIfRxPduDlc */
        0x18ec3210u,    /* CanIfRxPduCanIdMasked */
        0x1fffffffu,    /* CanIfRxPduCanIdMask */
        CANIF_RX_EXTENDED_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*14  CANIF_RXPDU_J1939_CANIF_CAN1_Rx_18EB3210_VCU2ECU_DT  418066960*/
        FALSE,  /* CanIfRxPduForNM */
        TRUE,   /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        1,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_3, /* CanIfRxPduHrhId */
        J1939TP_RXDT_NPDU_0,  /* CanIfUpPduId */

        8u,   /* CanIfRxPduDlc */
        0x18eb3210u,    /* CanIfRxPduCanIdMasked */
        0x1fffffffu,    /* CanIfRxPduCanIdMask */
        CANIF_RX_EXTENDED_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
    {
        /*15  CANIF_RXPDU_J1939_CANIF_CAN1_Rx_18501032_SF  407908880*/
        FALSE,  /* CanIfRxPduForNM */
        TRUE,   /* RxMetaDataEnable */

        TRUE, /* CanIfRxPduDataLengthCheck */

        1,     /* CanIfUpRxIndicationApiIndex */
        CANIF_HOH0_HRH_3, /* CanIfRxPduHrhId */
        J1939TP_RXDIRECT_NPDU_0,  /* CanIfUpPduId */

        8u,   /* CanIfRxPduDlc */
        0x18503210u,    /* CanIfRxPduCanIdMasked */
        0x1fffffffu,    /* CanIfRxPduCanIdMask */
        CANIF_RX_EXTENDED_FD_CAN,   /* CanIfRxPduCanIdType */
        NULL_PTR, /* CanIfRxCanIdRangeRef */
},
};
#define CANIF_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"
/* PRQA S 1533 ++ */ /* VL_QAC_OneRefSymbol */
CanIfTxPduUserTxConfirmationNameApiType CanIf_UpTxConfirmationArray[CANIF_TXCONFIRMATION_FUNC_NUMBER] =
/* PRQA S 1533 -- */ /* VL_QAC_OneRefSymbol */
{
        &CanTp_TxConfirmation,
        &CanNm_TxConfirmation,
        &Xcp_CanIfTxConfirmation,
        &PduR_CanIfTxConfirmation,
        &J1939Tp_TxConfirmation,
};
#define CANIF_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"
static CONST(CanIf_TxPduConfigType,CANIF_PBCFG_CONST) CanIf_TxPduConfigData[CANIF_TXPDU_NUMBER] =
{
    {
        /* 0  CANIF_TXPDU_CAN0_NM_Tx_ECU */

        FALSE,
        8u,

        1u,
        CANIF_HOH0_HTH_0,
        CanNmConf_CanNmTxPdu_CanNmTxPdu,
        0u,

        CANIF_PDUID_TYPE_INVALID,

        0x5a1u,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_STATIC,
    },
    {
        /* 1  CANIF_TXPDU_CANIF_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx */

        FALSE,
        24u,

        3u,
        CANIF_HOH0_HTH_0,
        PDUR_DESTPDU_CANIF_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx,
        0u,

        0,

        0x3e0u,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 2  CANIF_TXPDU_CANIF_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx */

        FALSE,
        8u,

        3u,
        CANIF_HOH0_HTH_0,
        PDUR_DESTPDU_CANIF_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx,
        0u,

        1,

        0x3d0u,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 3  CANIF_TXPDU_CANIF_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx */

        FALSE,
        20u,

        3u,
        CANIF_HOH0_HTH_0,
        PDUR_DESTPDU_CANIF_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx,
        0u,

        2,

        0x3c0u,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 4  CANIF_TXPDU_CANIF_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx */

        FALSE,
        16u,

        3u,
        CANIF_HOH0_HTH_1,
        PDUR_DESTPDU_CANIF_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx,
        1u,

        3,

        0x3b1u,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 5  CANIF_TXPDU_CANIF_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx */

        FALSE,
        12u,

        3u,
        CANIF_HOH0_HTH_1,
        PDUR_DESTPDU_CANIF_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx,
        1u,

        4,

        0x3b0u,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 6  CANIF_TXPDU_CANIF_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx */

        FALSE,
        24u,

        3u,
        CANIF_HOH0_HTH_1,
        PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx,
        1u,

        5,

        0x3a0u,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 7  CANIF_TXPDU_CANIF_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx */

        FALSE,
        32u,

        3u,
        CANIF_HOH0_HTH_1,
        PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx,
        1u,

        6,

        0x3a1u,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 8  CANIF_TXPDU_CANIF_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx */

        FALSE,
        48u,

        3u,
        CANIF_HOH0_HTH_1,
        PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx,
        1u,

        7,

        0x3a2u,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 9  CANIF_TXPDU_CANIF_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx */

        FALSE,
        64u,

        3u,
        CANIF_HOH0_HTH_1,
        PDUR_DESTPDU_CANIF_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx,
        1u,

        8,

        0x3a3u,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 10  CANIF_TXPDU_XCP_TX_CAN1_Tx_0x60F_XCP_Slave_0x60F */

        FALSE,
        8u,

        2u,
        CANIF_HOH0_HTH_1,
        XCP_XCP_TX_CAN1_Tx_0x60F_XCP_Slave_0x60F,
        1u,

        9,

        0x60fu,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 11  CANIF_TXPDU_CANIF_TX_CAN_0x709 */

        FALSE,
        64u,

        0u,
        CANIF_HOH0_HTH_1,
        CANTP_CANIF_TX_CAN_0x709,
        1u,

        10,

        0x709u,
        0x7ffu,
        CANIF_TX_STANDARD_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 12  CANIF_TXPDU_J1939_CANIF_CAN1_Tx_0x18FECA32_DM1 */

        FALSE,
        8u,

        4u,
        CANIF_HOH0_HTH_1,
        J1939TP_TXDIRECT_NPDU_0,
        1u,

        11,

        0x18feca32u,
        0x1fffffffu,
        CANIF_TX_EXTENDED_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 13  CANIF_TXPDU_J1939_CANIF_CAN1_Tx_0x18ECFF32_BAM_CM */

        FALSE,
        8u,

        4u,
        CANIF_HOH0_HTH_1,
        J1939TP_TXCM_NPDU_0,
        1u,

        12,

        0x18ecff32u,
        0x1fffffffu,
        CANIF_TX_EXTENDED_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 14  CANIF_TXPDU_J1939_CANIF_CAN1_Tx_0x18EBFF32_BAM_DT */

        FALSE,
        8u,

        4u,
        CANIF_HOH0_HTH_1,
        J1939TP_TXDT_NPDU_0,
        1u,

        13,

        0x18ebff32u,
        0x1fffffffu,
        CANIF_TX_EXTENDED_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 15  CANIF_TXPDU_J1939_CANIF_CAN1_Tx_18401032_SF */

        TRUE,
        8u,

        4u,
        CANIF_HOH0_HTH_1,
        J1939TP_TXDIRECT_NPDU_1,
        1u,

        14,

        0x18401032u,
        0x1fffffffu,
        CANIF_TX_EXTENDED_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 16  CANIF_TXPDU_J1939_CANIF_CAN1_Tx_18EC1032_ECU2VCU_CM_RTS_CTS */

        TRUE,
        8u,

        4u,
        CANIF_HOH0_HTH_1,
        J1939TP_TXCM_NPDU_1,
        1u,

        15,

        0x18ec1032u,
        0x1fffffffu,
        CANIF_TX_EXTENDED_FD_CAN,
        CANID_DYNAMIC,
    },
    {
        /* 17  CANIF_TXPDU_J1939_CANIF_CAN1_Tx_18EB1032_ECU2VCU_DT */

        TRUE,
        8u,

        4u,
        CANIF_HOH0_HTH_1,
        J1939TP_TXDT_NPDU_1,
        1u,

        16,

        0x18eb1032u,
        0x1fffffffu,
        CANIF_TX_EXTENDED_FD_CAN,
        CANID_DYNAMIC,
    },
};
#define CANIF_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_VAR_NO_INIT_8
#include "CanIf_MemMap.h"
static uint8 TxPduBuffer[2640];
#define CANIF_STOP_SEC_VAR_NO_INIT_8
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_VAR_INIT_UNSPECIFIED
#include "CanIf_MemMap.h"
static VAR(CanIf_TxPduBufferType, CANIF_VAR) CanIf_TxPduBuffer[] =
{
     /* CANIF_TXBUFFER_CONTROLLER_0_CAN1_Tx_BASE_MB0, Length is 24, size is 30 */
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[0]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[24]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[48]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[72]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[96]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[120]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[144]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[168]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[192]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[216]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[240]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[264]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[288]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[312]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[336]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[360]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[384]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[408]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[432]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[456]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[480]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[504]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[528]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[552]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[576]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[600]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[624]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[648]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[672]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[696]},
     /* CANIF_TXBUFFER_CONTROLLER_0_CAN1_Tx_BASE_MB1, Length is 64, size is 30 */
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[720]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[784]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[848]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[912]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[976]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1040]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1104]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1168]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1232]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1296]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1360]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1424]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1488]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1552]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1616]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1680]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1744]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1808]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1872]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[1936]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[2000]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[2064]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[2128]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[2192]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[2256]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[2320]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[2384]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[2448]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[2512]},
     {FALSE, 0u, CANIF_PDUID_TYPE_INVALID, 0xffffffffu, &TxPduBuffer[2576]},
};
#define CANIF_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_VAR_INIT_UNSPECIFIED
#include "CanIf_MemMap.h"
VAR(CanIf_TxBufferType, CANIF_VAR) CanIf_TxBuffer[CANIF_TXBUFFER_NUMBER] =
{
    {&CanIf_TxPduBuffer[0]},
    {&CanIf_TxPduBuffer[30]},
};
#define CANIF_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CONFIG_DATA_8
#include "CanIf_MemMap.h"
static CONST(uint8,CANIF_PBCFG_CONST) CanIf_TxBufferSizeCfg[CANIF_TXBUFFER_NUMBER] ={30,30};
#define CANIF_STOP_SEC_CONFIG_DATA_8
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"
CONST(CanIf_ConfigType,CANIF_PBCFG_CONST) CanIf_InitCfgSet =
{
    CANIF_TXBUFFER_NUMBER,  /* CanIfTxBufferSize */
    CANIF_RXPDU_NUMBER,  /* CanIfRxPduNumber */
    CANIF_TXPDU_NUMBER, /* CanIfTxPduNumber */
    CANIF_HRH_NUMBER,   /* CanIfHrhNumber */
    CANIF_HTH_NUMBER,   /* CanIfHthNumber */
    CanIf_HrhCfgData,   /* CanIfHrhCfgRef */
    CanIf_HthCfgData,  /* CanIfHthCfgRef */CanIf_RxPduConfigData,   /* CanIfRxPduConfigRef */   CanIf_TxPduConfigData,    /* CanIfTxPduConfigRef */  CanIf_TxBufferSizeCfg,  /* CanIfBufferSize */
};
#define CANIF_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"

#if (STD_OFF == CANIF_RXINDICATION_AUTOSAR_PARAMETER)

#define CANIF_START_SEC_PBCONFIG_DATA_16
#include "CanIf_MemMap.h"
static CONST(uint16,CANIF_CONST_PBCFG) CanIf_Can0Hoh2HrhId[4u] =
{
    0x0u,0x1u,0x2u,0x3u
};
#define CANIF_STOP_SEC_PBCONFIG_DATA_16
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"
/* PRQA S 1533 ++ */ /* VL_QAC_OneRefSymbol */
CONST(CanIf_CanHOH2HRHType,CANIF_PBCFG_CONST) CanIf_CanHoh2Hrh[1] =
/* PRQA S 1533 -- */ /* VL_QAC_OneRefSymbol */
{
    {
        CanIf_Can0Hoh2HrhId,
        4u
    },
};
#define CANIF_STOP_SEC_PBCONFIG_DATA_UNSPECIFIED
#include "CanIf_MemMap.h"
#endif/*STD_OFF == CANIF_RXINDICATION_AUTOSAR_PARAMETER*/
/*******************************************************************************
**                      End of file                                           **
*******************************************************************************/

