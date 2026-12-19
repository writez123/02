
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
**  FILENAME    : Rte_CpApNvmInterface_Type.h                                 **
**                                                                            **
**  Created on  : 2024-12-30 15:19:01                                         **
**  Tool Version: 2.2.0                                                       **
**  Vendor      : I-soft                                                      **
**  DESCRIPTION : Application Types Header File for                           **
**                SWC-CpApNvmInterface                                        **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform R19-11                      **
**                                                                            **
*******************************************************************************/
#ifndef RTE_CPAPNVMINTERFACE_TYPE_H
#define RTE_CPAPNVMINTERFACE_TYPE_H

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
#ifndef DEM_EVENT_STATUS_PASSED
#define DEM_EVENT_STATUS_PASSED 0x00U
#endif
#ifndef DEM_EVENT_STATUS_FAILED
#define DEM_EVENT_STATUS_FAILED 0x01U
#endif
#ifndef DEM_EVENT_STATUS_PREPASSED
#define DEM_EVENT_STATUS_PREPASSED 0x02U
#endif
#ifndef DEM_EVENT_STATUS_PREFAILED
#define DEM_EVENT_STATUS_PREFAILED 0x03U
#endif
#ifndef DEM_EVENT_STATUS_FDC_THRESHOLD_REACHED
#define DEM_EVENT_STATUS_FDC_THRESHOLD_REACHED 0x04U
#endif
#define sint16_LowerLimit -32768
#define sint16_UpperLimit 32767
#define uint8_LowerLimit 0U
#define uint8_UpperLimit 255U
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
#endif /* RTE_CPAPNVMINTERFACE_TYPE_H */
