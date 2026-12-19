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
 *  @file               : SecOC_Cfg.c
 *  @author             : iSoft
 *  @date               : 2026-05-29 14:03:29
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#include "SecOC_Cfg.h"
#include "SecOC_Types.h"
#include "PduR_Cfg.h"

#define SECOC_START_SEC_VAR_INIT_UNSPECIFIED
#include "SecOC_MemMap.h"
static VAR(uint8, SECOC_CFG_VAR) SecOC_AuthenticPduBuffer[SECOC_AUTHENTIC_PDU_BUFFER_LENGTH] = {0};
static VAR(uint8, SECOC_CFG_VAR) SecOC_SecuredPduBuffer[SECOC_SECURED_PDU_BUFFER_LENGTH] = {0};
static VAR(boolean, SECOC_CFG_VAR) SecOC_IgnoreVerificationResultIsEnabled = FALSE;

#define SECOC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "SecOC_MemMap.h"

#define SECOC_START_SEC_CONST_UNSPECIFIED
#include "SecOC_MemMap.h"

static CONST(SecOC_CsmJobType, SECOC_CONST) SecOC_CsmJobData[] =
{
    {
        1u,                                 /* SecOCJobId */
        SECOC_CRYPTO_PROCESSING_SYNC,       /* SecOCCryptoProcessingType */
        SECOC_CSMMAC                        /* SecOCCsmPrimitives */
    },
    {
        0u,                                 /* SecOCJobId */
        SECOC_CRYPTO_PROCESSING_SYNC,      /* SecOCCryptoProcessingType */
        SECOC_CSMMAC                       /* SecOCCsmPrimitives */
    },
};

static CONST(SecOC_RxAuthenticPduLayerType, SECOC_CONST) SecOC_RxAuthenticPduLayerData[SECOC_RX_PDU_NUM] =
{
    {
        PDUR_SRCPDU_SecOC_CAN1_Rx_0x2E0_Rx_Authentic,             /* SecOCRxPduRAsUpLayerId */
        SECOC_IFPDU,     /* SecOCPduType */
        6u             /* SecOCPduLength */
    }
};

static CONST(SecOC_RxSecuredPduType, SECOC_CONST) SecOC_RxSecuredPduData[] =
{
    {
        0u,                             /* SecOCAuthPduHeaderLength */
        SECOC_RXSECU_SecOC_CAN1_Rx_0x2E0_Rx_Secured,   /* SecOCRxSecuredLayerPduId */
        PDUR_DESTPDU_SecOC_CAN1_Rx_0x2E0_Rx_Secured,                            /* SecOCRxPduRAsLowerLayerPduId */
        TRUE,                           /* SecOCSecuredRxPduVerification */
        FALSE,                          /* SecOCDynamicLength */
        24u,                            /* SecOCPduLength */
        24u,                            /* SecOCRxSecuredPduBuffLength */
        &SecOC_SecuredPduBuffer[0u]    /* SecOCRxSecuredPduBufferRef */
    }
};

static CONST(SecOC_RxSecuredPduLayerType, SECOC_CONST) SecOC_RxSecuredPduLayerData[] =
{
    {
        &SecOC_RxSecuredPduData[0u],         /* SecOCRxSecuredPdu */
        NULL_PTR, /* SecOCRxSecuredPduCollection */
    }
};

static CONST(SecOC_RxPduProcessingType, SECOC_CONST) SecOC_RxPduProcessingData[SECOC_RX_PDU_NUM] =
{
    {
        0u,             /* SecOCAuthDataFreshnessLen */
        0u,             /* SecOCAuthDataFreshnessStartPosition */
        0u,             /* SecOCAuthenticationBuildAttempts */
        2u,             /* SecOCAuthenticationVerifyAttempts */
        128u,             /* SecOCAuthInfoTruncLength */
        0u,            /* SecOCDataId */
        0u,             /* SecOCFreshnessValueId */
        16u,             /* SecOCFreshnessValueLength */
        16u,             /* SecOCFreshnessValueTruncLength */
        SECOC_REJECT,    /* SecOCReceptionOverflowStrategy */
        0u,            /* SecOCReceptionQueueSize */
        NULL_PTR,   /* SecOCReceptionQueueRef */
        FALSE,           /* SecOCUseAuthDataFreshness */
        SECOC_NONE,     /* SecOCVerificationStatusPropagationMode */
        &SecOC_CsmJobData[0u], /* SecOCRxAuthServiceConfigRef */
        NULL_PTR,  /* SecOCSameBufferPduRef */
        &SecOC_RxAuthenticPduLayerData[0u], /* SecOCRxAuthenticPduLayer */
        NULL_PTR,    /* SecOCRxPduSecuredArea */
        &SecOC_RxSecuredPduLayerData[0u],    /* SecOCRxSecuredPduLayer */
        6u,             /* SecOCAuthenticPduBuffLength */
        &SecOC_AuthenticPduBuffer[0u],       /* SecOCAuthenticPduBufferRef */
        18u              /* SecOCAuthFrsInfoLength */
    }
};

static CONST(SecOC_TxAuthenticPduLayerType, SECOC_CONST) SecOC_TxAuthenticPduLayerData[SECOC_TX_PDU_NUM] =
{
    {
        SECOC_IFPDU,        /* SecOCPduType */
        SECOC_TXAUTH_SecOC_CAN1_Tx_0x3E0_Tx_Authentic,  /* SecOCTxAuthenticLayerPduId */
        PDUR_DESTPDU_SecOC_CAN1_Tx_0x3E0_Tx_Authentic                 /* SecOCTxPduRAsUpLayerId */
    }
};

static CONST(SecOC_TxSecuredPduType, SECOC_CONST) SecOC_TxSecuredPduData[] =
{
    {
        0u,         /* SecOCAuthPduHeaderLength */
        SECOC_TXSECU_SecOC_CAN1_Tx_0x3E0_Tx_Secured,   /* SecOCTxSecuredLayerPduId */
        PDUR_SRCPDU_SecOC_CAN1_Tx_0x3E0_Tx_Secured,        /* SecOCTxPduRAsLowerLayerId */
        24u,        /* SecOCTxSecuredPduBuffLength */
        &SecOC_SecuredPduBuffer[24u]  /* SecOCTxAuthenticPduBufferRef */
    }
};
static CONST(SecOC_TxSecuredPduLayerType, SECOC_CONST) SecOC_TxSecuredPduLayerData[SECOC_TX_PDU_NUM] =
{
    {
        &SecOC_TxSecuredPduData[0u],       /* SecOCTxSecuredPdu */
        NULL_PTR  /* SecOCTxSecuredPduCollection */
    }
};
static CONST(SecOC_TxPduProcessingType, SECOC_CONST) SecOC_TxPduProcessingData[SECOC_TX_PDU_NUM] =
{
    {
        2u,     /* SecOCAuthenticationBuildAttempts */
        128u,     /* SecOCAuthInfoTruncLength */
        0u,     /* SecOCDataId */
        0u,    /* SecOCFreshnessValueId */
        16u,    /* SecOCFreshnessValueLength */
        16u,     /* SecOCFreshnessValueTruncLength */
        FALSE,   /* SecOCProvideTxTruncatedFreshnessValue */
        FALSE,  /* SecOCUseTxConfirmation */
        NULL_PTR, /* SecOCSameBufferPduRef */
        &SecOC_CsmJobData[1u], /* SecOCTxAuthServiceConfigRef */
        &SecOC_TxAuthenticPduLayerData[0u], /* SecOCTxAuthenticPduLayer */
        NULL_PTR, /* SecOCTxPduSecuredArea */
        &SecOC_TxSecuredPduLayerData[0u],/* SecOCTxSecuredPduLayer */
        6u,     /* SecOCAuthenticPduBuffLength */
        &SecOC_AuthenticPduBuffer[6u], /* SecOCAuthenticPduBufferRef */
        18u      /* SecOCAuthFrsInfoLength */
    }
};

CONST(SecOC_ConfigType, SECOC_CONST) SecOC_ConfigData = /* PRQA S 3408 */ /* VL_SecOC_3408 */
{
    &SecOC_RxPduProcessingData[0u],         /* SecOCRxPduProcessing */
    NULL_PTR, /* SecOCSameBufferPduCollection */
    &SecOC_TxPduProcessingData[0u],         /* SecOCTxPduProcessing */
    NULL_PTR,                                /* SecOCVerificationStatusCallout */
    &SecOC_IgnoreVerificationResultIsEnabled,                             /* SecOCIgnoreVerificationResult */
};
#define SECOC_STOP_SEC_CONST_UNSPECIFIED
#include "SecOC_MemMap.h"

