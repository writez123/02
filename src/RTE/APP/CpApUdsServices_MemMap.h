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
 * @file              : CpApUdsServices_MemMap.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-11-02 15:16:16
 * @customer          : iSoft
 * @description       : CpApUdsServices_MemMap Header file
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#define MEMMAP_ERROR

/* Total section items: 4 */
#if defined(START_WITH_IF)
#undef MEMMAP_ERROR

/*Index:0  Section name :DcmReset_Runnable | CODE_DEFAULT*/
#elif defined DcmReset_Runnable_START_SEC_CODE_DEFAULT
#undef DcmReset_Runnable_START_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifndef MEMMAP_ERROR_SEC_NO_MATCH
#define MEMMAP_ERROR_SEC_NO_MATCH
#else
#error "CpApUdsServices_MemMap.h, section is used consecutively many times."
#endif
#define DcmReset_Runnable_START_SEC_CODE_DEFAULT_NO_MATCH
#define START_SEC_CODE_DEFAULT


#elif defined DcmReset_Runnable_STOP_SEC_CODE_DEFAULT
#undef DcmReset_Runnable_STOP_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifdef DcmReset_Runnable_START_SEC_CODE_DEFAULT_NO_MATCH
#undef DcmReset_Runnable_START_SEC_CODE_DEFAULT_NO_MATCH
#else
#error "CpApUdsServices_MemMap.h, no matching section was used."
#endif
#ifdef MEMMAP_ERROR_SEC_NO_MATCH
#undef MEMMAP_ERROR_SEC_NO_MATCH
#endif
#define STOP_SEC_CODE_DEFAULT

/*Index:1  Section name :RCtApUdsServices_100ms | CODE_DEFAULT*/
#elif defined RCtApUdsServices_100ms_START_SEC_CODE_DEFAULT
#undef RCtApUdsServices_100ms_START_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifndef MEMMAP_ERROR_SEC_NO_MATCH
#define MEMMAP_ERROR_SEC_NO_MATCH
#else
#error "CpApUdsServices_MemMap.h, section is used consecutively many times."
#endif
#define RCtApUdsServices_100ms_START_SEC_CODE_DEFAULT_NO_MATCH
#define START_SEC_CODE_DEFAULT


#elif defined RCtApUdsServices_100ms_STOP_SEC_CODE_DEFAULT
#undef RCtApUdsServices_100ms_STOP_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifdef RCtApUdsServices_100ms_START_SEC_CODE_DEFAULT_NO_MATCH
#undef RCtApUdsServices_100ms_START_SEC_CODE_DEFAULT_NO_MATCH
#else
#error "CpApUdsServices_MemMap.h, no matching section was used."
#endif
#ifdef MEMMAP_ERROR_SEC_NO_MATCH
#undef MEMMAP_ERROR_SEC_NO_MATCH
#endif
#define STOP_SEC_CODE_DEFAULT

/*Index:2  Section name :Rte_DiagCondition_Rte_DiagPreConditionCheck | CODE_DEFAULT*/
#elif defined Rte_DiagCondition_Rte_DiagPreConditionCheck_START_SEC_CODE_DEFAULT
#undef Rte_DiagCondition_Rte_DiagPreConditionCheck_START_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifndef MEMMAP_ERROR_SEC_NO_MATCH
#define MEMMAP_ERROR_SEC_NO_MATCH
#else
#error "CpApUdsServices_MemMap.h, section is used consecutively many times."
#endif
#define Rte_DiagCondition_Rte_DiagPreConditionCheck_START_SEC_CODE_DEFAULT_NO_MATCH
#define START_SEC_CODE_DEFAULT


#elif defined Rte_DiagCondition_Rte_DiagPreConditionCheck_STOP_SEC_CODE_DEFAULT
#undef Rte_DiagCondition_Rte_DiagPreConditionCheck_STOP_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifdef Rte_DiagCondition_Rte_DiagPreConditionCheck_START_SEC_CODE_DEFAULT_NO_MATCH
#undef Rte_DiagCondition_Rte_DiagPreConditionCheck_START_SEC_CODE_DEFAULT_NO_MATCH
#else
#error "CpApUdsServices_MemMap.h, no matching section was used."
#endif
#ifdef MEMMAP_ERROR_SEC_NO_MATCH
#undef MEMMAP_ERROR_SEC_NO_MATCH
#endif
#define STOP_SEC_CODE_DEFAULT
#endif /* START_WITH_IF */

#if defined MEMMAP_ERROR
#error "CpApUdsServices_MemMap.h, wrong pragma command"
#endif

#if defined MEMMAP_TO_OS
#undef MEMMAP_TO_OS
#include "Os_Mp_MemMap.h"
#else
#include "MemMap.h"
#endif /* MEMMAP_TO_OS */
