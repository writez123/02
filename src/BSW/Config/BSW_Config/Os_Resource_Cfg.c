/**
 * COPYRIGHT
 * ---------------------------------------------------------------------------------------------------------------------
 * Copyright (c) iSOFT INFRASTRUCTURE SOFTWARE CO., LTD. This software is proprietary to
 * iSOFT INFRASTRUCTURE SOFTWARE CO., LTD., and all rights are reserved by iSOFT INFRASTRUCTURE SOFTWARE CO., LTD.
 * Without the express written permission of the company, no organization or individual may copy, install, trial,
 * distribute, or reverse engineer this software. For terms of use and further details, please refer to the End User
 * License Agreement (EULA) or contact us business@i-soft.com.cn for more assistance.
 *
 * This file contains code from iSoft, which is licensed under the LGPL-2.1. However, due to a special exception,
 * you are not required to comply with the provisions of section 6a of LGPL-2.1. Specifically, you may distribute
 * your software, including this file, under terms of your choice, including proprietary licenses, without needing to
 * provide the source code or object code as specified in section 6a. For more details, please refer to the project's
 * LICENSE and EXCEPTION files and the specific exception statement.
 * ---------------------------------------------------------------------------------------------------------------------
 * FILE DESCRIPTION
 * ---------------------------------------------------------------------------------------------------------------------
 * @MCU               : FC7240F2MDS
 * @file              : Os_Resource_Cfg.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:21
 * @customer          : iSoft
 * @description       : Configuration parameter of OS
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

/* =================================================== inclusions =================================================== */
#include "Os_Resource.h"
#include "Os_Appl.h"

/* ===================================================== macros ===================================================== */

/* ================================================ type definitions ================================================ */

/* ========================================== internal function declarations ======================================== */

/* ============================================ internal data definitions =========================================== */

/* ============================================ external data definitions =========================================== */

/* ========================================== external function definitions ========================================= */

/* ========================================== internal function definitions ========================================= */
#define OS_START_SEC_VAR_CLEARED_GLOBAL_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1533 ++ */  /* VL_QAC_OneRefSymbol */
Os_ResourceType Os_ICBisrC2ResourceStack[CFG_ISR2_MAX][CFG_STD_RESOURCE_MAX];
/* PRQA S 1533 -- */
#define OS_STOP_SEC_VAR_CLEARED_GLOBAL_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_VAR_CLEARED_GLOBAL_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1533 ++ */  /* VL_QAC_OneRefSymbol */
Os_ResourceType Os_TCBTaskResourceStack[CFG_TASK_MAX][CFG_STD_RESOURCE_MAX];
/* PRQA S 1533 -- */
#define OS_STOP_SEC_VAR_CLEARED_GLOBAL_UNSPECIFIED
#include "Os_MemMap.h"




#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_iSoft_Auto_OsTask_Init[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_BSW_179_1ms_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_BSW_159_2ms_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_BSW_139_5ms_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_BSW_119_10ms_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_SWC_175_1ms_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_SWC_155_2ms_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_SWC_135_5ms_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_SWC_115_10ms_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_SWC_95_20ms_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_SWC_75_50ms_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_SWC_55_100ms_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_OsTask_Trusted_SWC_15_NvM_Core0[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_iSoft_Auto_OsTask_ModeManager_DEFAULT[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_iSoft_Auto_DEFAULT_OsTask_Init[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0x1U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"



#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1533 ++ */  /* VL_QAC_OneRefSymbol */
const uint16* const Os_TaskResourceAccessMask[CFG_TASK_MAX] =
/* PRQA S 1533 -- */
{
    Os_ResourceAccessMask_OsTask_Trusted_SWC_15_NvM_Core0,
    Os_ResourceAccessMask_iSoft_Auto_OsTask_ModeManager_DEFAULT,
    Os_ResourceAccessMask_iSoft_Auto_OsTask_Init,
    Os_ResourceAccessMask_OsTask_Trusted_BSW_179_1ms_Core0,
    Os_ResourceAccessMask_OsTask_Trusted_BSW_159_2ms_Core0,
    Os_ResourceAccessMask_OsTask_Trusted_BSW_139_5ms_Core0,
    Os_ResourceAccessMask_OsTask_Trusted_BSW_119_10ms_Core0,
    Os_ResourceAccessMask_OsTask_Trusted_SWC_175_1ms_Core0,
    Os_ResourceAccessMask_OsTask_Trusted_SWC_155_2ms_Core0,
    Os_ResourceAccessMask_OsTask_Trusted_SWC_135_5ms_Core0,
    Os_ResourceAccessMask_OsTask_Trusted_SWC_115_10ms_Core0,
    Os_ResourceAccessMask_OsTask_Trusted_SWC_95_20ms_Core0,
    Os_ResourceAccessMask_OsTask_Trusted_SWC_75_50ms_Core0,
    Os_ResourceAccessMask_OsTask_Trusted_SWC_55_100ms_Core0,
    Os_ResourceAccessMask_iSoft_Auto_DEFAULT_OsTask_Init,
	NULL_PTR, /* IdleTask_Core0 */
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_FTU4_IRQn[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 4152, 3132 ++ */ /* VL_Os_4152, VL_Os_3132 */
/* PRQA S 0779, 0789 ++*/ /* VL_Os_0779, VL_Os_0789 */
static const uint16 Os_ResourceAccessMask_FTU2_IRQn[1] =
/* PRQA S 0779, 0789 --*/
/* PRQA S 4152, 3132 -- */
{
    0U,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"


#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1533 ++ */  /* VL_QAC_OneRefSymbol */
const uint16* const Os_IsrResourceAccessMask[CFG_ISR_MAX] =
/* PRQA S 1533 -- */
{
    NULL_PTR,   /* SystemTimerCore0 */
    Os_ResourceAccessMask_FTU4_IRQn,
    Os_ResourceAccessMask_FTU2_IRQn,
    NULL_PTR,   /* Isr1 */
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1533, 1531 ++ */  /* VL_QAC_OneRefSymbol */
const Os_ResourceCfgType Os_ResourceCfg[CFG_STD_RESOURCE_MAX] =
/* PRQA S 1533, 1531 -- */
{
    {
        OS_CORE_ID_0,
        14U,	/*ceiling*/
        OS_RES_OCCUPIED_BY_TASK,	/*resourceOccupyType*/
    },
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"


#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1533 ++ */  /* VL_QAC_OneRefSymbol */
const Os_ResourceType Os_ResScheduler_Inf[OS_AUTOSAR_CORES] =
/* PRQA S 1533 -- */
{
	RES_SCHEDULER_CORE0
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
const uint16 Os_CfgStdResourceMax_Inf[OS_AUTOSAR_CORES] =
{
	/* Core0 */
	CFG_STD_RESOURCE_MAX_CORE0
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_RCBType Os_RCB_RES_RESEDULER_CORE0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"


#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1531 ++ */ /* VL_QAC_OneRefSymbol */
Os_RCBType* const Os_RCB[CFG_STD_RESOURCE_MAX] =
/* PRQA S 1531 -- */
{
    &Os_RCB_RES_RESEDULER_CORE0,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1531, 1533 ++ */ /* VL_QAC_OneRefSymbol */
const Os_ResourceRangeType Os_StdResIdRange[OS_AUTOSAR_CORES] =
/* PRQA S 1531, 1533 -- */
{
    /* Core0 */
    {CFG_STD_RESOURCE_ID_CORE0_BEGIN, CFG_STD_RESOURCE_ID_CORE0_END},
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 6520, 6620, 6540 EOF */ /* VL_MTR_Os_STVAR, VL_MTR_Os_STSCT, VL_MTR_Os_STTPP */
