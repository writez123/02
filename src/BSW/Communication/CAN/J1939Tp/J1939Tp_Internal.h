/**
 * Copyright (C) 2008-2025 isoft Infrastructure Software Co., Ltd.
 * SPDX-License-Identifier: LGPL-2.1-only-with-exception
 *
 * This library is free software; you can redistribute it and/or modify it under the terms of the
 * GNU Lesser General Public License as published by the Free Software Foundation; version 2.1.
 * This library is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Lesser General Public License for more details.
 * You should have received a copy of the GNU Lesser General Public License along with this library;
 * if not, write to the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 * or see <https://www.gnu.org/licenses/>.
 */
/*
********************************************************************************
**                                                                            **
**  FILENAME    : J1939Tp_Internal.h                                          **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : Module internal type definition and API delcaration, e.x.   **
**                pre-compile configure type definitions                      **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/

#ifndef J1939TP_INTERNAL_H
#define J1939TP_INTERNAL_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "CanIf.h"
#include "SchM_J1939Tp.h"
#include "J1939Tp.h"
#include "J1939Tp_Cbk.h"
#include "PduR_J1939Tp.h"
#include "Det.h"

/*******************************************************************************
**                     Internal Global Symbols                                **
*******************************************************************************/
/*Published information elements*/
#define J1939TP_AR_RELEASE_MAJOR_VERSION    (uint8)4
#define J1939TP_AR_RELEASE_MINOR_VERSION    (uint8)2
#define J1939TP_AR_RELEASE_REVISION_VERSION (uint8)2

#define J1939TP_SW_MAJOR_VERSION            (uint8)2
#define J1939TP_SW_MINOR_VERSION            (uint8)0
#define J1939TP_SW_PATCH_VERSION            (uint8)16

#define J1939TP_INSTANCE_ID                 (uint8)0

/*global SA/DA address number */
#define J1939TP_ADDRESS_GLOBAL (uint8)255

/*null address*/
#define J1939TP_ADDRESS_NULL (uint8)254

#define J1939TP_PRIO_DEFAULT (uint8)6

/*PDU format boundary PGN.PGNs with PDU-Format < 240 (format 1) identify
 * point-to-point messages, while PGNs with PDU-Format >= 240 (format 2)
 * identify broadcast messages.*/
#define J1939TP_PGN_PF_BOUNDARY         (uint8)240

#define J1939TP_PG_LEN_MAX              (uint16)1785

#define J1939TP_META_LEN_MAX            (uint8)4

#define J1939TP_MAX_CTS_TX_RETRY_TIMERS 3u

/*Default Meta data layout*/
#if (HIGH_BYTE_FIRST == CPU_BYTE_ORDER)
#define J1939TP_META_SA_OFFSET      3u
#define J1939TP_META_DA_OFFSET      2u
#define J1939TP_META_RESERVE_OFFSET 1u
#define J1939TP_META_PRI_OFFSET     0u
#else /* HIGH_BYTE_FIRST != CPU_BYTE_ORDER */
#define J1939TP_META_SA_OFFSET      0u
#define J1939TP_META_DA_OFFSET      1u
#define J1939TP_META_RESERVE_OFFSET 2u
#define J1939TP_META_PRI_OFFSET     3u
#endif /* HIGH_BYTE_FIRST == CPU_BYTE_ORDER */

#define J1939TP_META_PRI_DEFAULT    (uint8)7
#define J1939TP_META_PRI_BIT_OFFSET (uint8)2

#if !defined J1939TP_CONNECT_TIMEOUT_DET
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
#define J1939TP_CONNECT_TIMEOUT_DET 1
#else /* J1939TP_DEV_ERROR_DETECT != STD_ON */
#define J1939TP_CONNECT_TIMEOUT_DET 0
#endif /* J1939TP_DEV_ERROR_DETECT == STD_ON */
#endif /* !defined J1939TP_CONNECT_TIMEOUT_DET */

#define J1939TP_CONST_NUMBER_100 (uint8)100
#define J1939TP_CONST_NUMBER_255 (uint8)255
#define J1939TP_CONST_NUMBER_8   (uint8)8
#define J1939TP_CONST_NUMBER_4   (uint8)4
#define J1939TP_CONST_NUMBER_1   (uint8)1
#define J1939TP_CONST_NUMBER_16  (uint8)16

/*MACROs for TP_CM*/
#define J1939TP_CM_CTRL_BYTE_OFFSET (uint8)0
#define J1939TP_CM_CTRL_BYTE_RTS    (uint8)16
#define J1939TP_CM_CTRL_BYTE_CTS    (uint8)17
#define J1939TP_CM_CTRL_BYTE_ENDACK (uint8)19
#define J1939TP_CM_CTRL_BYTE_ABRT   (uint8)255
#define J1939TP_CM_CTRL_BYTE_BAM    (uint8)32

/*MACROs for TP.CM_RTS*/
#define J1939TP_CM_RTS_MSG_SIZE_LSB   (uint8)1
#define J1939TP_CM_RTS_MSG_SIZE_MSB   (uint8)2
#define J1939TP_CM_RTS_MSG_PACKET_NUM (uint8)3
#define J1939TP_CM_RTS_MAX_PACKET_NUM (uint8)4
#define J1939TP_CM_RTS_PGN_LSB        (uint8)5
#define J1939TP_CM_RTS_PGN_MID        (uint8)6
#define J1939TP_CM_RTS_PGN_MSB        (uint8)7

/*MACROs for TP.CM_CTS*/
#define J1939TP_CM_CTS_MSG_PACKET_NUM  (uint8)1
#define J1939TP_CM_CTS_NEXT_PACKET_NUM (uint8)2
#define J1939TP_CM_CTS_RESERVED_1      (uint8)3
#define J1939TP_CM_CTS_RESERVED_2      (uint8)4
#define J1939TP_CM_CTS_PGN_LSB         (uint8)5
#define J1939TP_CM_CTS_PGN_MID         (uint8)6
#define J1939TP_CM_CTS_PGN_MSB         (uint8)7

/*MACROs for TP.CM_ENDACK*/
#define J1939TP_CM_ENDACK_MSG_SIZE_LSB   (uint8)1
#define J1939TP_CM_ENDACK_MSG_SIZE_MSB   (uint8)2
#define J1939TP_CM_ENDACK_MSG_PACKET_NUM (uint8)3
#define J1939TP_CM_ENDACK_RESERVED       (uint8)4
#define J1939TP_CM_ENDACK_PGN_LSB        (uint8)5
#define J1939TP_CM_ENDACK_PGN_MID        (uint8)6
#define J1939TP_CM_ENDACK_PGN_MSB        (uint8)7

/*MACROs for TP.CM_Abort*/
#define J1939TP_CM_ABRT_REASON     (uint8)1
#define J1939TP_CM_ABRT_RESERVED_1 (uint8)2
#define J1939TP_CM_ABRT_RESERVED_2 (uint8)3
#define J1939TP_CM_ABRT_RESERVED_3 (uint8)4
#define J1939TP_CM_ABRT_PGN_LSB    (uint8)5
#define J1939TP_CM_ABRT_PGN_MID    (uint8)6
#define J1939TP_CM_ABRT_PGN_MSB    (uint8)7
#define J1939TP_CM_ABRT_REASON_1   (uint8)1
#define J1939TP_CM_ABRT_REASON_2   (uint8)2
#define J1939TP_CM_ABRT_REASON_3   (uint8)3
#define J1939TP_CM_ABRT_REASON_4   (uint8)4
#define J1939TP_CM_ABRT_REASON_5   (uint8)5
#define J1939TP_CM_ABRT_REASON_6   (uint8)6
#define J1939TP_CM_ABRT_REASON_7   (uint8)7
#define J1939TP_CM_ABRT_REASON_FF  (uint8)255

/*MACROs for TP.CM_BAM*/
#define J1939TP_CM_BAM_MSG_SIZE_LSB   (uint8)1
#define J1939TP_CM_BAM_MSG_SIZE_MSB   (uint8)2
#define J1939TP_CM_BAM_MSG_PACKET_NUM (uint8)3
#define J1939TP_CM_BAM_RESERVED       (uint8)4
#define J1939TP_CM_BAM_PGN_LSB        (uint8)5
#define J1939TP_CM_BAM_PGN_MID        (uint8)6
#define J1939TP_CM_BAM_PGN_MSB        (uint8)7

/*MACROs for TP.DT*/
#define J1939TP_DT_SN                  (uint8)0
#define J1939TP_DT_DATA_START          (uint8)1
#define J1939TP_DT_PACKET_LEN          (PduLengthType)7

#define J1939TP_COMSTACK_PDUID_INVALID (PduIdType)0xFFFF

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
/******pre-compile configuration parameter type definitions************/
/*type definition for RX/TX protocol type*/
typedef enum
{
    J1939TP_PROTOCOL_NONE,
    J1939TP_PROTOCOL_BAM,
    J1939TP_PROTOCOL_CMDT
} J1939Tp_ProtocolTypeType;

/*NPDU type, e.x. CM-NPDU, DT-NPDU, direct NPDU*/
typedef enum
{
    J1939TP_NPDU_TYPE_CM,
    J1939TP_NPDU_TYPE_DT,
    J1939TP_NPDU_TYPE_DIRECT
} J1939Tp_NPduTypeType;

/*type definition for RX/TX NPDU*/
typedef struct
{
    J1939Tp_NPduTypeType type;
    uint8 rxChannel; /*RX channel use this NPDU*/
    uint8 txChannel; /*TX channel use this NPDU*/
} J1939Tp_NPduPCCfgType;

/*type definition for RX/TX PG configure*/
typedef struct
{
    boolean dynLen;         /*PGN with variable length or not*/
    uint32 pgn;             /*PGN*/
    PduIdType directPduIdx; /*direct NPDU for the PG*/
} J1939Tp_PgPCCfgType;

/*type definition for RX channel*/
typedef struct
{
#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
    boolean rxCanCellSupport; /*Enable receive cancellation for this channel*/
#endif
#if (J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON)
    boolean rxBlockSizeDyn; /*Enable dynamic calculation of "number of packets
                             that can be sent" value in TP.CM_CTS*/
#endif
#if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
#if (J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON)
    uint8 rxDynBufferRatio;            /*Percentage of available buffer used for retry*/
#endif                                 /*J1939TP_RX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON*/
    boolean rxRetrySupport;            /*Enable triggering repetition of failed transmission*/
#endif                                 /*J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON*/
    uint8 rxPacketsPerBlock;           /*Number of TP.DT frames the receiving allows the
                                       sender to send before waiting for another CM_CTS*/
    J1939Tp_ProtocolTypeType protocol; /*Protocol type used by this channel*/
    uint8 numOfPg;                     /*number of PG received in this channel*/
    P2CONST(J1939Tp_PgPCCfgType, TYPEDEF, J1939TP_CONST_UNSPECIFIED) rxPgs;
} J1939Tp_RxChannelPCCfgType;

/*type definition for TX channel*/
typedef struct
{
#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
    boolean txCanCellSupport; /*Enable transmit cancellation for this channel*/
#endif
#if (J1939TP_TX_CHANNEL_DYNAMIC_BS_SUPPORT == STD_ON)
    boolean txBlockSizeDyn; /*Enable dynamic calculation of "maximum number of
                              packets that can be sent" value in TP.CM_RTS*/
#endif
    uint8 txMaxBlockPackets; /*Maximum number of TP.DT frames the transmitting
                              J1939Tp module is ready to send before waiting
                              for another TP.CM_CTS*/
#if (J1939TP_TX_CHANNEL_RETRY_SUPPORT == STD_ON)
    boolean txRetrySupport; /*Enable triggering repetition of failed transmission*/
#endif
    J1939Tp_ProtocolTypeType protocol; /*Protocol type used by this channel*/
    uint8 numOfPg;                     /*number of PG transmit in this channel*/
    P2CONST(J1939Tp_PgPCCfgType, TYPEDEF, J1939TP_CONST_UNSPECIFIED) txPgs;
} J1939Tp_TxChannelPCCfgType;

/*****End of pre-compile configuration parameter type definitions******/

/********Runtime type definitions**************************************/
/*J1939TP module state*/
typedef enum
{
    J1939TP_OFF = 0,
    J1939TP_ON
} J1939Tp_StateType;

/*runtime information for RX connection occupation status and list status*/
typedef struct
{
    uint8 previous; /*the previous element in list*/
    uint8 next;     /*the next element in list*/
} J1939Tp_ListElementType;

/*type definition of the connection handle type*/
typedef enum
{
    J1939TP_CONNECTION_NONE,
    J1939TP_CONNECTION_CMDT,
    J1939TP_CONNECTION_BAM,
    J1939TP_CONNECTION_DIRECT
} J1939Tp_ConnectionRunTypeType;

/*type for running timer in connection*/
typedef enum
{
    J1939TP_TIMER_NONE,
    J1939TP_TIMER_TX_CFM,
    J1939TP_TIMER_TR,
    J1939TP_TIMER_TH,
    J1939TP_TIMER_T1,
    J1939TP_TIMER_T2,
    J1939TP_TIMER_T3,
    J1939TP_TIMER_T4
} J1939Tp_TimerTypeType;

/*common runtime information for RX/TX connection*/
typedef struct
{
    uint8 chnlIdx;                         /*channel index the connection belongs to*/
    uint8 sa;                              /*SA of the SDU handled by this connection*/
    uint8 da;                              /*DA of the SDU handled by this connection*/
    uint8 prio;                            /*priority of the SDU*/
    PduIdType sduIdx;                      /*the index of SDU handled by this connection*/
    uint32 pgn;                            /*the PGN*/
    PduLengthType totalLen;                /*total length of the SDU*/
    uint8 totalPacket;                     /*total packet number for the SDU*/
    uint8 maxPackets;                      /*maximum number of packets configured or received from RTS*/
    J1939Tp_ConnectionRunTypeType runType; /*process type of the connection now*/
    uint8 nextPacketNo;                    /*packet number of the next packet*/
    uint8 currrentBS;                      /*BS of this SDU process*/
    uint8 pkCntInBlock;                    /*already sent package number in this block*/
    J1939Tp_TimerTypeType timerType;       /*type of timer in running*/
    uint16 timerCnt;                       /*remaining timer count, 0 is expired or not started*/
    boolean ctsWTUsed;                     /*if a waiting CTS sent or received*/
    uint16 timer4RequestBuf;               /*Timer for request buffer during CTS(0)*/
#if (J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON)
    uint8 retryErrorCnt;
    boolean retryFlag; /*Retry flag for SN error*/
    uint16 retryTimer; /*Retry timer for SN error*/
#endif                 /*J1939TP_RX_CHANNEL_RETRY_SUPPORT == STD_ON*/
} J1939Tp_ConnectionCommStatusType;

/*state type definition for RX connection*/
typedef enum
{
    J1939TP_RX_CONNECTION_IDLE,
    J1939TP_RX_CONNECTION_START,
    J1939TP_RX_CONNECTION_RQST_BUF,
    J1939TP_RX_CONNECTION_V4_FC_CFM,
    J1939TP_RX_CONNECTION_BLOCK_RECEIVING,
    J1939TP_RX_CONNECTION_BLOCK_END,
    J1939TP_RX_CONNECTION_END,
    J1939TP_RX_CONNECTION_V4_ACK_CFM,
    J1939TP_RX_CONNECTION_ACK_CFMED
} J1939Tp_RxConnectionStateType;

/*state type definition for TX connection*/
typedef enum
{
    J1939TP_TX_CONNECTION_IDLE,
    J1939TP_TX_CONNECTION_START,
    J1939TP_TX_CONNECTION_RQST_BUF,
    J1939TP_TX_CONNECTION_V4_RTS_BAM_CFM,
    J1939TP_TX_CONNECTION_BLOCK_V4FC,
    J1939TP_TX_CONNECTION_BLOCK_TRANSMITTING,
    J1939TP_TX_CONNECTION_BLOCK_V4CFM,
    J1939TP_TX_CONNECTION_END,
    J1939TP_TX_CONNECTION_ACK_RECEIVED
} J1939Tp_TxConnectionStateType;

/*runtime information for RX connection state machine*/
typedef struct
{
    J1939Tp_ConnectionCommStatusType commInfo; /*connection common information*/
    J1939Tp_RxConnectionStateType state;       /*processing state of the SDU*/
} J1939Tp_RxConnectionStatusType;

/* runtime infomation for sa and da */
typedef struct
{
    uint8 J1939Tp_Sa;
    uint8 J1939Tp_Da;
    uint8 J1939Tp_Pri;
    J1939Tp_ConnectionRunTypeType J1939Tp_runType;
    uint16 J1939Tp_SduLen;
} J1939Tp_AddrInfoType;

/*runtime information for TX connection state machine*/
typedef struct
{
    J1939Tp_ConnectionCommStatusType commInfo; /*connection common information*/
    J1939Tp_TxConnectionStateType state;       /*processing state of the SDU*/
    PduLengthType retryCnt;                    /*retry offset from the block current position*/
} J1939Tp_TxConnectionStatusType;

/*type definition for RX/TX channel runtime status*/
typedef struct
{
    uint8 tpConnNum;       /*number of TP connection in this channel*/
    uint8 directConnNum;   /*number of direct connection in this channel*/
    uint8 connectListHead; /*head of the connection list of this channel*/
} J1939Tp_ChannelStatusType;

/******End of runtime type definitions*********************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/***********pre-compile configure data declarations**************************/
#if (J1939TP_RX_CHANNEL_NUMBER_MAX > 0)
/*Pre-compile configuration for RX channels*/
extern CONST(J1939Tp_RxChannelPCCfgType, J1939TP_CONST_UNSPECIFIED)
    J1939Tp_RxChnnelPCCfgs[J1939TP_RX_CHANNEL_NUMBER_MAX];
#endif /*J1939TP_RX_CHANNEL_NUMBER_MAX > 0*/

#if (J1939TP_TX_CHANNEL_NUMBER_MAX > 0)
/*Pre-compile configuration for TX channels*/
extern CONST(J1939Tp_TxChannelPCCfgType, J1939TP_CONST_UNSPECIFIED)
    J1939Tp_TxChnnelPCCfgs[J1939TP_TX_CHANNEL_NUMBER_MAX];
#endif /*J1939TP_TX_CHANNEL_NUMBER_MAX > 0*/

#if (J1939TP_RX_NPDU_NUMBER_MAX > 0)
/*Pre-compile configuration for RX NPDU*/
extern CONST(J1939Tp_NPduPCCfgType, J1939TP_CONST_UNSPECIFIED) J1939Tp_RxNPduPCCfgs[J1939TP_RX_NPDU_NUMBER_MAX];
#endif /*J1939TP_RX_NPDU_NUMBER_MAX > 0*/

#if (J1939TP_TX_NPDU_NUMBER_MAX > 0)
/*Pre-compile configuration for TX NPDU*/
extern CONST(J1939Tp_NPduPCCfgType, J1939TP_CONST_UNSPECIFIED) J1939Tp_TxNPduPCCfgs[J1939TP_TX_NPDU_NUMBER_MAX];
#endif /*J1939TP_TX_NPDU_NUMBER_MAX > 0*/

#if (J1939TP_RX_SDU_NUMBER_MAX > 0)
/*pre-compile configuration for RX SDU and channel*/
extern CONST(uint8, J1939TP_CONST_8) J1939Tp_RxSduChannelPCCfgs[J1939TP_RX_SDU_NUMBER_MAX];
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0*/

#if (J1939TP_TX_SDU_NUMBER_MAX > 0)
/*pre-compile configuration for TX SDU and channel*/
extern CONST(uint8, J1939TP_CONST_8) J1939Tp_TxSduChannelPCCfgs[J1939TP_TX_SDU_NUMBER_MAX];
#endif /*J1939TP_TX_SDU_NUMBER_MAX > 0*/

/***********internal runtime global variable*********************/
/*global variable to store the PB configuration pointer*/
extern P2CONST(J1939Tp_ConfigType, J1939TP_VAR_CLEARED_32, J1939TP_APPL_DATA) J1939Tp_PBCfgPtr;

#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*module initialize state*/
extern VAR(J1939Tp_StateType, J1939TP_VAR_CLEARED_UNSPECIFIED) J1939Tp_ModuleState;
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/

#if (J1939TP_RX_SDU_NUMBER_MAX > 0)
/*TP parameter BS value for RX SDU at runtime, can change by API
 * J1939Tp_ChangeParameter*/
extern VAR(uint8, J1939TP_VAR_NO_INIT_8) J1939Tp_RxSduTpParameter[J1939TP_RX_SDU_NUMBER_MAX];
#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0*/

/*******************************************************************************
**                      Internal Global Functions                             **
*******************************************************************************/
/*MACRO function: Copy memory*/
#define J1939Tp_MemCpy(destPtr, srcPtr, dataLen) \
    do                                           \
    {                                            \
        (dataLen)--;                             \
        (destPtr)[dataLen] = (srcPtr)[dataLen];  \
    } while ((dataLen) > 0u)

/*MACRO function: Set memory*/
#define J1939Tp_MemSet(destPtr, value, dataLen) \
    do                                          \
    {                                           \
        (dataLen)--;                            \
        (destPtr)[dataLen] = (value);           \
    } while ((dataLen) > 0u)

#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*handle timeout event for RX/TX connection*/
extern FUNC(void, J1939TP_CODE) J1939Tp_ConnectionTimeout(J1939Tp_TimerTypeType timerType);
#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/
/*********************************************************************
*****************Internal public functions for RX ********************
**********************************************************************/
#if (                                                                                                          \
    (J1939TP_RX_SDU_NUMBER_MAX > 0) && (J1939TP_RX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_RX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_RX_CONNECTION_NUMBER_MAX > 0))

/*module initialize for RX*/
extern FUNC(void, J1939TP_CODE) J1939Tp_RxInit(void);

/*check if the RX SDU is processing in the channel*/
extern FUNC(boolean, J1939TP_CODE) J1939Tp_IsRxSduProcessing(uint8 chnlIdx, PduIdType rxSduId);

#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
/*cancel the receiving SDU in channel*/
extern FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CancelReceivingChnlSdu(uint8 chnlIdx, PduIdType rxSduId);
#endif

/*receive TP.CM_DT frame*/
extern FUNC(void, J1939TP_CODE)
    J1939Tp_DtNpduRxIndication(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);

/*receive direct NPDU frame*/
extern FUNC(void, J1939TP_CODE)
    J1939Tp_DirectNpduRxIndication(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);

/*check and filter the Received TP.CM_BAM PDU*/
extern FUNC(boolean, J1939TP_CODE)
    J1939Tp_FilterRxCmBam(uint8 chnlIdx, P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr);

/*handle TP.CM_BAM reception for RX channel*/
extern FUNC(void, J1939TP_CODE) J1939Tp_HandleCmBamReception(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr);

/*check and filter the received TP.CM_XXX of CMDT connection for RX channel*/
extern FUNC(boolean, J1939TP_CODE)
    J1939Tp_FilterRxCmRxChnl(uint8 chnlIdx, P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr);

/*handle TP.CM_RTS reception for RX channel*/
extern FUNC(void, J1939TP_CODE) J1939Tp_HandleCmRtsReception(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr);

/*handle TP.CM_ABRT reception for RX channel*/
extern FUNC(boolean, J1939TP_CODE) J1939Tp_HandleRxCmAbrtRxChnl(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr);

/*try to handle RX channel TP.CM_XX confirmation*/
extern FUNC(boolean, J1939TP_CODE) J1939Tp_HandleCmCfmRxChnl(uint8 chnlIdx);

/*main function for reception of channels*/
extern FUNC(void, J1939TP_CODE) J1939Tp_MainFunctionRx(void);

/*****development checking functions**********************/
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*check PB configuration validation for RX channel*/
extern FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckRxChannelPBCfg(P2CONST(J1939Tp_ConfigType, AUTOMATIC, J1939TP_APPL_DATA) configPtr);

#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
/*check parameter for API J1939Tp_CancelReceive*/
extern FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckCancelReceiveParameter(PduIdType rxSduId);
#endif

/*check received TP.CM_RTS*/
extern FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckTpCmRTS(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);

/*check received TP.CM_BAM*/
extern FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckTpCmBAM(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);

/*check PGN support by channel or not*/
extern FUNC(boolean, J1939TP_CODE) J1939Tp_RxPgnSupportByChnl(uint8 chnlIdx, uint32 pgn);

#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/

/*check parameter for API J1939Tp_RxIndication, the NPDU is direct NPDU*/
extern FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckDirectRxIndicationParameter(
    PduIdType rxPduId,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);

/*check parameter for API J1939Tp_RxIndication, the NPDU is TP.DT*/
extern FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckDTRxIndicationParameter(
    PduIdType rxPduId,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);

#endif /*J1939TP_RX_SDU_NUMBER_MAX > 0       \
        && J1939TP_RX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_RX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_RX_CONNECTION_NUMBER_MAX > 0*/

/*********************************************************************
****************Internal public functions for TX**********************
**********************************************************************/
#if (                                                                                                          \
    (J1939TP_TX_SDU_NUMBER_MAX > 0) && (J1939TP_TX_CHANNEL_NUMBER_MAX > 0) && (J1939TP_TX_NPDU_NUMBER_MAX > 0) \
    && (J1939TP_TX_CONNECTION_NUMBER_MAX > 0))

/*module initialize for TX*/
extern FUNC(void, J1939TP_CODE) J1939Tp_TxInit(void);

/*check if the same SDU is processing in the channel*/
extern FUNC(boolean, J1939TP_CODE) J1939Tp_IsTxSduProcessing(uint8 chnlIdx, PduIdType txSduId);

/*check the channel full or not*/
extern FUNC(boolean, J1939TP_CODE) J1939Tp_IsTxChannelFull(uint8 chnlIdx, PduLengthType sduLen);

/*get a new free TX connection to accept transmit request*/
extern FUNC(uint8, J1939TP_CODE) J1939Tp_GetFreeTxConnection(
    uint8 J1939Tp_TxChanelIndex,
    P2CONST(J1939Tp_AddrInfoType, AUTOMATIC, J1939TP_APPL_DATA) addrInfoPtr);

/*Get address information through txSduId and SduLength*/
extern FUNC(void, J1939TP_CODE) J1939Tp_TxCalcInfo(
    PduIdType txSduId,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) txInfoPtr,
    P2VAR(J1939Tp_AddrInfoType, AUTOMATIC, J1939TP_APPL_DATA) addrInfoPtr);

/*accept the transmit request by a specific TX connection*/
extern FUNC(void, J1939TP_CODE) J1939Tp_AcceptTxRequest(
    PduIdType txSduId,
    uint8 connIdx,
    P2CONST(J1939Tp_AddrInfoType, AUTOMATIC, J1939TP_APPL_DATA) addrInfoPtr);

#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
/*cancel the transmitting SDU in channel*/
extern FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CancelTransmittingChnlSdu(uint8 chnlIdx, PduIdType txSduId);
#endif

/*check and filter the received TP.CM_XXX of CMDT connection for TX channel*/
extern FUNC(boolean, J1939TP_CODE)
    J1939Tp_FilterRxCmTxChnl(uint8 chnlIdx, P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr);

/*handle TP.CM_CTS reception for TX channel*/
extern FUNC(void, J1939TP_CODE) J1939Tp_HandleCmCtsReception(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr);

/*handle TP.CM_EndOfMsgAck for TX channel*/
extern FUNC(void, J1939TP_CODE) J1939Tp_HandleCmEndAckReception(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr);

/*handle TP.CM_ABRT reception for TX channel*/
extern FUNC(boolean, J1939TP_CODE) J1939Tp_HandleRxCmAbrtTxChnl(
    uint8 chnlIdx,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) metaInfoPtr,
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) dataInfoPtr);

/*try to handle TX channel TP.CM_XX confirmation*/
extern FUNC(boolean, J1939TP_CODE) J1939Tp_HandleCmCfmTxChnl(uint8 chnlIdx);

/*try to handle TX channel TP.DT confirmation*/
extern FUNC(boolean, J1939TP_CODE) J1939Tp_HandleDtCfmTxChnl(uint8 chnlIdx);

/*try to handle TX channel direct NPDU confirmation*/
extern FUNC(boolean, J1939TP_CODE) J1939Tp_HandleDirectCfmTxChnl(uint8 chnlIdx, PduIdType txNPduId);

/*main function for transmitting of channels*/
extern FUNC(void, J1939TP_CODE) J1939Tp_MainFunctionTx(void);

/**********development checking functions*****************/
#if (J1939TP_DEV_ERROR_DETECT == STD_ON)
/*check PB configuration validation for TX channel*/
extern FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckTxChannelPBCfg(P2CONST(J1939Tp_ConfigType, AUTOMATIC, J1939TP_APPL_DATA) configPtr);

/*check parameter of API J1939Tp_Transmit*/
extern FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckTransmitParameter(PduIdType txSduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) txInfoPtr);

#if (defined(J1939TP_CANCELLATION_SUPPORT) && (J1939TP_CANCELLATION_SUPPORT == STD_ON))
/*check parameter of API J1939Tp_CancelTransmit*/
extern FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CheckCancelTransmitParameter(PduIdType txSduId);
#endif

/*check received TP.CM_CTS*/
extern FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckTpCmCTS(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);

/*check received TP.CM_ENDACK*/
extern FUNC(Std_ReturnType, J1939TP_CODE)
    J1939Tp_CheckTpCmACK(PduIdType rxPduId, P2CONST(PduInfoType, AUTOMATIC, J1939TP_APPL_DATA) pduInfoPtr);

/*check the PGN support by channel or not*/
extern FUNC(boolean, J1939TP_CODE) J1939Tp_TxPgnSupportByChnl(uint8 chnlIdx, uint32 pgn);

#endif /*J1939TP_DEV_ERROR_DETECT == STD_ON*/

#endif /*J1939TP_TX_SDU_NUMBER_MAX > 0       \
        && J1939TP_TX_CHANNEL_NUMBER_MAX > 0 \
        && J1939TP_TX_NPDU_NUMBER_MAX > 0    \
        && J1939TP_TX_CONNECTION_NUMBER_MAX > 0*/

#endif /* J1939TP_INTERNAL_H */
