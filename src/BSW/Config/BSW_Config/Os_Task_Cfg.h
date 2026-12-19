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
 * @file              : Os_Task_Cfg.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:21
 * @customer          : iSoft
 * @description       : Configuration parameter of OS
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef OS_TASK_CFG_H
#define OS_TASK_CFG_H

/* =================================================== inclusions =================================================== */

/* ===================================================== macros ===================================================== */
/* Scheduling policy: full preemptive, no preemptive, mixed preemptive */
#define     CFG_SCHED_POLICY                		OS_PREEMPTIVE_MIXED
/* number of task and resource priority in system */
#define     CFG_PRIORITY_MAX_CORE0					(15U)

/* All of the tasks */
#define		CFG_TASK_MAX							(16U)
#define		CFG_EXTENDED_TASK_MAX					(2U)
/* Core0 */
#define     CFG_TASK_MAX_CORE0              		(16U)
#define     CFG_EXTENDED_TASK_MAX_CORE0     		(2U)

/* ================================================ type definitions ================================================ */
/* PRQA S 0722, 0724, 1271, 1434, 0723, 0784 ++ *//* VL_Os_0722, VL_Os_0724, VL_Os_1271, VL_Os_1434, VL_Os_0723, VL_Os_0784 */
/* Task identifiers. */
typedef enum
{
    /* Extended Task */
    CFG_EXTEND_TASK_ID_CORE0_BEGIN = 0,
    OsTask_Trusted_SWC_15_NvM_Core0 = CFG_EXTEND_TASK_ID_CORE0_BEGIN,
    iSoft_Auto_OsTask_ModeManager_DEFAULT,
    CFG_EXTEND_TASK_ID_CORE0_END,
    /* Basic Task */
    CFG_BASIC_TASK_ID_CORE0_BEGIN = CFG_EXTEND_TASK_ID_CORE0_END,
    iSoft_Auto_OsTask_Init = CFG_BASIC_TASK_ID_CORE0_BEGIN,
    OsTask_Trusted_BSW_179_1ms_Core0,
    OsTask_Trusted_BSW_159_2ms_Core0,
    OsTask_Trusted_BSW_139_5ms_Core0,
    OsTask_Trusted_BSW_119_10ms_Core0,
    OsTask_Trusted_SWC_175_1ms_Core0,
    OsTask_Trusted_SWC_155_2ms_Core0,
    OsTask_Trusted_SWC_135_5ms_Core0,
    OsTask_Trusted_SWC_115_10ms_Core0,
    OsTask_Trusted_SWC_95_20ms_Core0,
    OsTask_Trusted_SWC_75_50ms_Core0,
    OsTask_Trusted_SWC_55_100ms_Core0,
    iSoft_Auto_DEFAULT_OsTask_Init,
    CFG_BASIC_TASK_ID_CORE0_END,
    /* Core0 Idle Task */
    OS_TASK_IDLE_CORE0 = CFG_BASIC_TASK_ID_CORE0_END,

    INVALID_TASK = 0xFFFFU,
} Os_TaskType;
/* PRQA S 0722, 0724, 1271, 1434, 0723, 0784 -- */

/* ========================================== internal function declarations ======================================== */

/* ============================================ internal data definitions =========================================== */

/* ============================================ external data definitions =========================================== */

/* ========================================== external function definitions ========================================= */

/* ========================================== internal function definitions ========================================= */

#endif /* OS_TASK_CFG_H */
