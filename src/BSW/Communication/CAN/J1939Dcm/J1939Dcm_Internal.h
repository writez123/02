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
**  FILENAME    : J1939Dcm_Internal.h                                         **
**                                                                            **
**  Created on  :                                                             **
**  Author      : stanleyluo                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION : Module internal header for internal type and PC parameter   **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform 4.2.2                       **
**                                                                            **
*******************************************************************************/
/*******************************************************************************
**                      Revision Control History                              **
**                                                                            **
**      <VERSION>     <DATE>     <AUTHOR>     <REVISION LOG>                  **
**      V2.0.0       2020-8-19     tai.zou      First version                 **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/

#ifndef J1939DCM_INTERNAL_H
#define J1939DCM_INTERNAL_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "J1939Dcm.h"
#include "SchM_J1939Dcm.h"
#if (STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM)
#include "J1939Rm.h"
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
#if (                                                                                                              \
    (J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM02_SUPPORT == STD_ON) || (J1939DCM_DM03_SUPPORT == STD_ON)    \
    || (J1939DCM_DM04_SUPPORT == STD_ON) || (J1939DCM_DM05_SUPPORT == STD_ON) || (J1939DCM_DM06_SUPPORT == STD_ON) \
    || (J1939DCM_DM11_SUPPORT == STD_ON) || (J1939DCM_DM12_SUPPORT == STD_ON) || (J1939DCM_DM20_SUPPORT == STD_ON) \
    || (J1939DCM_DM21_SUPPORT == STD_ON) || (J1939DCM_DM23_SUPPORT == STD_ON) || (J1939DCM_DM24_SUPPORT == STD_ON) \
    || (J1939DCM_DM25_SUPPORT == STD_ON) || (J1939DCM_DM26_SUPPORT == STD_ON) || (J1939DCM_DM28_SUPPORT == STD_ON) \
    || (J1939DCM_DM29_SUPPORT == STD_ON) || (J1939DCM_DM31_SUPPORT == STD_ON) || (J1939DCM_DM35_SUPPORT == STD_ON))
#include "Dem.h"
#endif
/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
#define J1939DCM_AR_RELEASE_MAJOR_VERSION    (uint8)4
#define J1939DCM_AR_RELEASE_MINOR_VERSION    (uint8)2
#define J1939DCM_AR_RELEASE_REVISION_VERSION (uint8)2

#define J1939DCM_SW_MAJOR_VERSION            (uint8)2
#define J1939DCM_SW_MINOR_VERSION            (uint8)0
#define J1939DCM_SW_PATCH_VERSION            (uint8)14

#define J1939DCM_INSTANCE_ID                 (uint8)0

/*Default Meta data layout*/
#define J1939DCM_META_DATA_LEN_MAX 4u

#if (HIGH_BYTE_FIRST == CPU_BYTE_ORDER)
#define J1939DCM_META_DATA_SA_OFFSET   3u
#define J1939DCM_META_DATA_DA_OFFSET   2u
#define J1939DCM_META_DATA_DONT_OFFSET 1u
#define J1939DCM_META_DATA_PRI_OFFSET  0u
#else /* HIGH_BYTE_FIRST != CPU_BYTE_ORDER */
#define J1939DCM_META_DATA_SA_OFFSET   0u
#define J1939DCM_META_DATA_DA_OFFSET   1u
#define J1939DCM_META_DATA_DONT_OFFSET 2u
#define J1939DCM_META_DATA_PRI_OFFSET  3u
#endif /* HIGH_BYTE_FIRST == CPU_BYTE_ORDER */

#define J1939DCM_META_DATA_PRI_SHIFT 2u

/*J1939 Global Address*/
#define J1939DCM_ADDRESS_GLOBAL (uint8)255

/*default priority*/
#define J1939DCM_PGN_PRIORITY_DEFAULT (uint8)6

/*J1939 NULL Address*/
#define J1939DCM_ADDRESS_NULL           (uint8)254

#define J1939DCM_CONST_NUMBER_255       (uint8)255
#define J1939DCM_CONST_NUMBER_1         (uint8)1
#define J1939DCM_CONST_NUMBER_8         (uint8)8
#define J1939DCM_CONST_NUMBER_16        (uint8)16
#define J1939DCM_CONST_NUMBER_24        (uint8)24

#define J1939DCM_MAX_DTC_ACQUIRE        (uint16)0xFFFF

#define J1939DCM_COMSTACK_PDUID_INVALID (PduIdType)0xFFFF

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
typedef enum
{
    J1939DCM_COMMON_MSG,
    J1939DCM_DM01_MSG,
    J1939DCM_DM35_MSG,
} J1939Dcm_MessageType;

/*pre-compile configuration parameter type definitions*/
#if (J1939DCM_DM24_SUPPORT == STD_ON)
/*pre-compile configuration for node*/
typedef struct
{
    uint8 numOfSPNDataStream; /*Multiplicity of SPN in data stream*/
    CONSTP2CONST(uint32, TYPEDEF, J1939DCM_CONST_32)
    SPNInDataStream; /*SPNs available in data stream for use in DM24*/
} J1939Dcm_NodePCCfgType;
#endif /*J1939DCM_DM24_SUPPORT == STD_ON*/

/*state of processing phases*/
typedef enum
{
    J1939DCM_PHASE_IDLE = 0,
    J1939DCM_PHASE_RECEIVING,
    J1939DCM_PHASE_RECEIVED,
    J1939DCM_PHASE_PROCESSING,
    J1939DCM_PHASE_PROCESS_DONE,
    J1939DCM_PHASE_RESPONSE,
    J1939DCM_PHASE_RESPONSE_CONFIRMED
} J1939Dcm_ProcessPhaseType;

/*common buffer state*/
typedef enum
{
    J1939DCM_COMM_BUF_FREE = 0, /*Common buffer is free*/
    J1939DCM_COMM_BUF_IF,       /*Common buffer is locked by IF command*/
    J1939DCM_COMM_BUF_TP,       /*Common buffer is locked by TP command*/
    J1939DCM_COMM_BUF_REQUEST,  /*Common buffer is locked by request*/
    J1939DCM_COMM_BUF_RESPONSE  /*Common buffer is locked by response DMx*/
} J1939Dcm_CommBufferStateType;

/*runtime information for message processing context*/
typedef struct
{
    PduIdType rxPduId;    /*RX PDU ID*/
    PduIdType txPduId;    /*TX PDU ID for confirmation*/
    uint32 pgn;           /*processing PGN*/
    uint8 node;           /*node*/
    uint8 chnlIdx;        /*processing channel*/
    uint8 sa;             /*request sa*/
    uint8 da;             /*request da*/
    uint8 priorioty;      /*priority of request or command*/
    uint16 maxDtcAcquire; /*max DTC acquire amount. It is used to limit the DTC acquire loop times of DEM*/
    P2VAR(uint8, TYPEDEF, J1939DCM_VAR_CLEARED_8)
    bufferPtr;                /*pointer to the buffer space*/
    PduLengthType bufOffset;  /*current offset of the buffer*/
    PduLengthType retryStart; /*start copy position for TP retry*/
} J1939Dcm_MsgContextType;

/*DM processing function prototype definition*/
typedef P2FUNC(void, J1939DCM_CODE, J1939Dcm_DMxProcessorType)(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext);

/*runtime status for common processing*/
typedef struct
{
    J1939Dcm_CommBufferStateType bufState; /*buffer state of common buffer*/
    PduLengthType dataLength;              /*total data length to transmit*/
    J1939Dcm_MsgContextType msgContext;    /*message context for common process*/
    J1939Dcm_ProcessPhaseType phase;       /*processing phase*/
    J1939Dcm_DMxProcessorType processor;   /*processor function for DM*/
} J1939Dcm_CommonStatusType;

#if (J1939DCM_DM01_SUPPORT == STD_ON)
/*DM01 buffer state*/
typedef enum
{
    J1939DCM_DM01_BUF_FREE = 0, /*DM01 buffer is free*/
    J1939DCM_DM01_BUF_REQUEST,  /*DM01 buffer is used for request*/
    J1939DCM_DM01_BUF_PERIODIC, /*DM01 buffer is used for periodic processing*/
    J1939DCM_DM01_BUF_TRIGGER   /*DM01 buffer is used for trigger processing*/
} J1939Dcm_DM01BufferStateType;

/*runtime status for DM01 processing*/
typedef struct
{
    J1939Dcm_DM01BufferStateType bufState; /*DM01 buffer state*/
    PduLengthType dataLength;              /*total data length to transmit*/
    J1939Dcm_MsgContextType msgContext;    /*message context for DM01*/
    J1939Dcm_ProcessPhaseType phase;       /*DM01 process phase*/
    J1939Dcm_DMxProcessorType processor;   /*DM01 process function*/
    boolean periodExpired;                 /*period expired or not*/
    uint16 periodCounter;                  /*periodic counter remaining*/
    boolean triggered;                     /*trigger happened or not*/
    uint8 triggerNode;                     /*trigger node*/
    uint32 triggerDTC;                     /*trigger DTC*/
    uint16 triggerInterval;                /*1s trigger interval remained from last trigger*/
} J1939Dcm_DM01StatusType;
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/

#if (J1939DCM_DM35_SUPPORT == STD_ON)
/*DM35 buffer state*/
typedef enum
{
    J1939DCM_DM35_BUF_FREE = 0, /*DM35 buffer is free*/
    J1939DCM_DM35_BUF_REQUEST,  /*DM35 buffer is used for request*/
    J1939DCM_DM35_BUF_PERIODIC, /*DM35 buffer is used for periodic processing*/
    J1939DCM_DM35_BUF_TRIGGER   /*DM35 buffer is used for trigger processing*/
} J1939Dcm_DM35BufferStateType;

/*runtime status for DM35 processing*/
typedef struct
{
    J1939Dcm_DM35BufferStateType bufState; /*DM35 buffer state*/
    PduLengthType dataLength;              /*total data length to transmit*/
    J1939Dcm_MsgContextType msgContext;    /*message context for DM01*/
    J1939Dcm_ProcessPhaseType phase;       /*DM35 process phase*/
    J1939Dcm_DMxProcessorType processor;   /*DM35 process function*/
    boolean triggered;                     /*trigger happened or not*/
    boolean periodExpired;                 /*period expired or not*/
    uint16 periodCounter;                  /*periodic counter remaining*/
} J1939Dcm_DM35StatusType;
#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/**********pre-compile configuration parameters*************/
/*bus type for channels*/
extern CONST(J1939Dcm_BusTypeType, J1939DCM_CONST_UNSPECIFIED) J1939Dcm_channelBusType[J1939DCM_CHANNEL_NUMBER_MAX];

#if (J1939DCM_DM24_SUPPORT == STD_ON)
/*SPNs In data stream configuration for Node*/
extern CONST(J1939Dcm_NodePCCfgType, J1939DCM_CONST_UNSPECIFIED) J1939Dcm_NodeSPNs[J1939DCM_NODE_NUMBER_MAX];
#endif /*J1939DCM_DM24_SUPPORT == STD_ON*/

/*******************************************************************************
**                      Global Functions                                      **
*******************************************************************************/

/*notify the J1939DCM DMx specific job process done*/
extern FUNC(void, J1939DCM_CODE) J1939Dcm_InternalProcessDone(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
    J1939Rm_AckCode ackCode,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
    J1939Dcm_MessageType msg_type);

/*Send DMx specific ACK */
extern FUNC(void, J1939DCM_CODE) J1939Dcm_InternalSendACK(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
#if (J1939DCM_ASSOCIATED_WITH_J1939RM == STD_ON)
    J1939Rm_AckCode ackCode,
#endif /* STD_ON == J1939DCM_ASSOCIATED_WITH_J1939RM */
    J1939Dcm_MessageType msg_type);

/*get node index by the specified address*/
extern FUNC(uint8, J1939DCM_CODE) J1939Dcm_GetNodeIdxByAddress(uint8 da);

/************DMx processor function declarations******************/
#if (J1939DCM_DM01_SUPPORT == STD_ON)
/*processor function for DM01*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM01Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM01_SUPPORT == STD_ON*/

#if (J1939DCM_DM02_SUPPORT == STD_ON)
/*processor function for DM02*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM02Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM02_SUPPORT == STD_ON*/

#if (J1939DCM_DM03_SUPPORT == STD_ON)
/*processor function for DM03*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM03Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM03_SUPPORT == STD_ON*/

#if (J1939DCM_DM04_SUPPORT == STD_ON)
/*processor function for DM04*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM04Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM04_SUPPORT == STD_ON*/

#if (J1939DCM_DM05_SUPPORT == STD_ON)
/*processor function for DM05*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM05Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM05_SUPPORT == STD_ON*/

#if (J1939DCM_DM06_SUPPORT == STD_ON)
/*processor function for DM06*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM06Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM06_SUPPORT == STD_ON*/

#if (J1939DCM_DM11_SUPPORT == STD_ON)
/*processor function for DM11*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM11Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM11_SUPPORT == STD_ON*/

#if (J1939DCM_DM12_SUPPORT == STD_ON)
/*processor function for DM12*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM12Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM12_SUPPORT == STD_ON*/

#if (J1939DCM_DM13_SUPPORT == STD_ON)
/*initialize DM13 broadcast status*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InitDM13(P2CONST(NetworkHandleType, AUTOMATIC, J1939DCM_APPL_DATA) comMRefCfgPtr);

/*processor function for DM13*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM13Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);

/*main function for DM13 handling of timer*/
extern FUNC(void, J1939DCM_CODE) J1939Dcm_InternalDM13MainFunction(void);
#endif /*J1939DCM_DM13_SUPPORT == STD_ON*/

#if (J1939DCM_DM19_SUPPORT == STD_ON)
/*processor function for DM19*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM19Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM19_SUPPORT == STD_ON*/

#if (J1939DCM_DM20_SUPPORT == STD_ON)
/*processor function for DM20*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM20Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM20_SUPPORT == STD_ON*/

#if (J1939DCM_DM21_SUPPORT == STD_ON)
/*processor function for DM21*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM21Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM21_SUPPORT == STD_ON*/

#if (J1939DCM_DM23_SUPPORT == STD_ON)
/*processor function for DM23*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM23Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM23_SUPPORT == STD_ON*/

#if (J1939DCM_DM24_SUPPORT == STD_ON)
/*processor function for DM24*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM24Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM24_SUPPORT == STD_ON*/

#if (J1939DCM_DM25_SUPPORT == STD_ON)
/*processor function for DM25*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM25Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM25_SUPPORT == STD_ON*/

#if (J1939DCM_DM26_SUPPORT == STD_ON)
/*processor function for DM26*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM26Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM26_SUPPORT == STD_ON*/

#if (J1939DCM_DM28_SUPPORT == STD_ON)
/*processor function for DM28*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM28Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM28_SUPPORT == STD_ON*/

#if (J1939DCM_DM29_SUPPORT == STD_ON)
/*processor function for DM29*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM29Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM29_SUPPORT == STD_ON*/

#if (J1939DCM_DM31_SUPPORT == STD_ON)
/*processor function for DM31*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM31Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM31_SUPPORT == STD_ON*/

#if (J1939DCM_DM35_SUPPORT == STD_ON)
/*processor function for DM35*/
extern FUNC(void, J1939DCM_CODE)
    J1939Dcm_InternalDM35Processor(P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED)
                                       msgContext);
#endif /*J1939DCM_DM35_SUPPORT == STD_ON*/
/************End of DMx processor function declarations***********/

/********DMx DTC status process functions************/
#if (                                                                                                              \
    (J1939DCM_DM01_SUPPORT == STD_ON) || (J1939DCM_DM02_SUPPORT == STD_ON) || (J1939DCM_DM06_SUPPORT == STD_ON)    \
    || (J1939DCM_DM12_SUPPORT == STD_ON) || (J1939DCM_DM23_SUPPORT == STD_ON) || (J1939DCM_DM28_SUPPORT == STD_ON) \
    || (J1939DCM_DM35_SUPPORT == STD_ON))
/*initialize DEM DTC status handle status*/
extern FUNC(void, J1939DCM_CODE) J1939Dcm_InitDemDTCStatus(void);

/*first step for DMx DTC status processing*/
extern FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_DMxDEMDTCStatusStart(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
    Dem_J1939DcmDTCStatusFilterType DTCStatusFilter,
    Dem_DTCKindType DTCKind);

/*DMx DTC status processing for get filtered DTC*/
extern FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_DMxDEMDTCStatusProcessNext(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) processDonePtr,
    J1939Dcm_MessageType msg_type);
#endif /*J1939DCM_DM01_SUPPORT == STD_ON   \
        || J1939DCM_DM02_SUPPORT == STD_ON \
        || J1939DCM_DM06_SUPPORT == STD_ON \
        || J1939DCM_DM12_SUPPORT == STD_ON \
        || J1939DCM_DM23_SUPPORT == STD_ON \
        || J1939DCM_DM28_SUPPORT == STD_ON \
        || J1939DCM_DM35_SUPPORT == STD_ON*/
/******End of DMx DTC status process functions*******/

/*********DMx Freeze frame process functions*********/
#if ((J1939DCM_DM04_SUPPORT == STD_ON) || (J1939DCM_DM25_SUPPORT == STD_ON))
/*Initialize for Freeze frame status*/
extern FUNC(void, J1939DCM_CODE) J1939Dcm_InitFreezeframeStatus(void);

/*DMx processing for get filtered freeze frame, with freeze frame kind set to
 * FREEZEFREAM or EXPANDED_FREEZEFRAME*/
extern FUNC(Std_ReturnType, J1939DCM_CODE) J1939Dcm_DMxDEMFreezeFrameProcessNext(
    P2VAR(J1939Dcm_MsgContextType, AUTOMATIC, J1939DCM_VAR_NO_INIT_UNSPECIFIED) msgContext,
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) processDonePtr);
#endif /*J1939DCM_DM04_SUPPORT == STD_ON \
        || J1939DCM_DM25_SUPPORT == STD_ON*/
/******End of DMx Freeze frame process functions*****/

/* PRQA S 1753 EOF */ /* VL_J1939Dcm_1753 */
/* temp */
extern Std_ReturnType Get_J1939Dcm_CalibrationInformation(
    P2VAR(uint32, TYPEDEF, J1939DCM_APPL_DATA) cvn,
    P2VAR(uint8, TYPEDEF, J1939DCM_APPL_DATA) CalibrationID);

#endif /* J1939DCM_INTERNAL_H */
