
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
**  FILENAME    : Rte_WdgM_Type.h                                             **
**                                                                            **
**  Created on  : 2024-12-20 14:19:55                                         **
**  Tool Version: 2.2.0                                                       **
**  Vendor      : I-soft                                                      **
**  DESCRIPTION : Application Types Header File for                           **
**                SWC-WdgM                                                    **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform R19-11                      **
**                                                                            **
*******************************************************************************/
#ifndef RTE_WDGM_TYPE_H
#define RTE_WDGM_TYPE_H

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
#ifndef WDGM_GLOBAL_STATUS_OK
#define WDGM_GLOBAL_STATUS_OK 0U
#endif
#ifndef WDGM_GLOBAL_STATUS_FAILED
#define WDGM_GLOBAL_STATUS_FAILED 1U
#endif
#ifndef WDGM_GLOBAL_STATUS_EXPIRED
#define WDGM_GLOBAL_STATUS_EXPIRED 2U
#endif
#ifndef WDGM_GLOBAL_STATUS_STOPPED
#define WDGM_GLOBAL_STATUS_STOPPED 3U
#endif
#ifndef WDGM_GLOBAL_STATUS_DEACTIVATED
#define WDGM_GLOBAL_STATUS_DEACTIVATED 4U
#endif
#ifndef WDGM_LOCAL_STATUS_OK
#define WDGM_LOCAL_STATUS_OK 0U
#endif
#ifndef WDGM_LOCAL_STATUS_FAILED
#define WDGM_LOCAL_STATUS_FAILED 1U
#endif
#ifndef WDGM_LOCAL_STATUS_EXPIRED
#define WDGM_LOCAL_STATUS_EXPIRED 2U
#endif
#ifndef WDGM_LOCAL_STATUS_DEACTIVATED
#define WDGM_LOCAL_STATUS_DEACTIVATED 4U
#endif
#define WdgM_SupervisedEntityIdType_LowerLimit 0U
#define WdgM_SupervisedEntityIdType_UpperLimit 65535U
#define WdgM_GlobalStatusType_LowerLimit 0U
#define WdgM_GlobalStatusType_UpperLimit 255U
#define WdgM_ModeType_LowerLimit 0U
#define WdgM_ModeType_UpperLimit 255U
#define WdgM_LocalStatusType_LowerLimit 0U
#define WdgM_LocalStatusType_UpperLimit 255U
#define WdgM_CheckpointIdType_LowerLimit 0U
#define WdgM_CheckpointIdType_UpperLimit 65535U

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
#endif /* RTE_WDGM_TYPE_H */
