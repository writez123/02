
/*******************************************************************************
**                                                                            **
** Copyright (C) iSOFT   (2024)                                               **
**                                                                            **
** All rights reserved.                                                       **
**                                                                            **
** This document contains proprietary information belonging to iSOFT.         **
** Passing on and copying of this document, and communication                 **
** of its contents is not permitted without prior written authorization.      **
**                                                                            **
********************************************************************************
**                                                                            **
**  FILENAME    : Rte_NvM_Type.h                                              **
**                                                                            **
**  Created on  : 2024-12-13 15:43:32                                         **
**  Tool Version: 2.2.0                                                       **
**  Vendor      : I-soft                                                      **
**  DESCRIPTION : Application Types Header File for                           **
**                SWC-NvM                                                     **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform R19-11                      **
**                                                                            **
*******************************************************************************/
#ifndef RTE_NVM_TYPE_H
#define RTE_NVM_TYPE_H

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_Type.h"
/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/
/* ActivationReason */



/* Enumeration Data Types */
#ifndef NVM_READ_BLOCK
#define NVM_READ_BLOCK 0x00U
#endif
#ifndef NVM_WRITE_BLOCK
#define NVM_WRITE_BLOCK 0x01U
#endif
#ifndef NVM_RESTORE_BLOCK_DEFAULTS
#define NVM_RESTORE_BLOCK_DEFAULTS 0x02U
#endif
#ifndef NVM_ERASE_NV_BLOCK
#define NVM_ERASE_NV_BLOCK 0x03U
#endif
#ifndef NVM_INVALIDATE_NV_BLOCK
#define NVM_INVALIDATE_NV_BLOCK 0x04U
#endif
#ifndef NVM_READ_ALL_BLOCK
#define NVM_READ_ALL_BLOCK 0x05U
#endif
#ifndef NVM_INIT_READ_BLOCK
#define NVM_INIT_READ_BLOCK 0x00U
#endif
#ifndef NVM_INIT_RESTORE_BLOCK_DEFAULTS
#define NVM_INIT_RESTORE_BLOCK_DEFAULTS 0x01U
#endif
#ifndef NVM_INIT_READ_ALL_BLOCK
#define NVM_INIT_READ_ALL_BLOCK 0x02U
#endif
#ifndef NVM_INIT_FIRST_INIT_ALL
#define NVM_INIT_FIRST_INIT_ALL 0x03U
#endif
#ifndef NVM_REQ_OK
#define NVM_REQ_OK 0x00U
#endif
#ifndef NVM_REQ_NOT_OK
#define NVM_REQ_NOT_OK 0x01U
#endif
#ifndef NVM_REQ_PENDING
#define NVM_REQ_PENDING 0x02U
#endif
#ifndef NVM_REQ_INTEGRITY_FAILED
#define NVM_REQ_INTEGRITY_FAILED 0x03U
#endif
#ifndef NVM_REQ_BLOCK_SKIPPED
#define NVM_REQ_BLOCK_SKIPPED 0x04U
#endif
#ifndef NVM_REQ_NV_INVALIDATED
#define NVM_REQ_NV_INVALIDATED 0x05U
#endif
#ifndef NVM_REQ_CANCELED
#define NVM_REQ_CANCELED 0x06U
#endif
#ifndef NVM_REQ_RESTORED_FROM_ROM
#define NVM_REQ_RESTORED_FROM_ROM 0x08U
#endif
#define NvM_BlockRequestType_LowerLimit 0U
#define NvM_BlockRequestType_UpperLimit 255U
#define NvM_InitBlockRequestType_LowerLimit 0U
#define NvM_InitBlockRequestType_UpperLimit 255U
#define UInt8_LowerLimit 0U
#define UInt8_UpperLimit 255U
#define NvM_RequestResultType_LowerLimit 0U
#define NvM_RequestResultType_UpperLimit 255U

/* Implementation Data Type symbols */
      
/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Declaration                               **
*******************************************************************************/

/*******************************************************************************
**                      Global Functions                                      **
*******************************************************************************/
#ifdef __cplusplus
} /* extern "C" */
#endif 
#endif /* RTE_NVM_TYPE_H */
