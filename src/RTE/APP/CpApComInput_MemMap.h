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
 * @file              : CpApComInput_MemMap.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApComInput_MemMap Header file
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#define MEMMAP_ERROR

/* Total section items: 5 */
#if defined(START_WITH_IF)
#undef MEMMAP_ERROR

/*Index:0  Section name :RCtApComInput_10ms | CODE_DEFAULT*/
#elif defined RCtApComInput_10ms_START_SEC_CODE_DEFAULT
#undef RCtApComInput_10ms_START_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifndef MEMMAP_ERROR_SEC_NO_MATCH
#define MEMMAP_ERROR_SEC_NO_MATCH
#else
#error "CpApComInput_MemMap.h, section is used consecutively many times."
#endif
#define RCtApComInput_10ms_START_SEC_CODE_DEFAULT_NO_MATCH
#define START_SEC_CODE_DEFAULT


#elif defined RCtApComInput_10ms_STOP_SEC_CODE_DEFAULT
#undef RCtApComInput_10ms_STOP_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifdef RCtApComInput_10ms_START_SEC_CODE_DEFAULT_NO_MATCH
#undef RCtApComInput_10ms_START_SEC_CODE_DEFAULT_NO_MATCH
#else
#error "CpApComInput_MemMap.h, no matching section was used."
#endif
#ifdef MEMMAP_ERROR_SEC_NO_MATCH
#undef MEMMAP_ERROR_SEC_NO_MATCH
#endif
#define STOP_SEC_CODE_DEFAULT

/*Index:1  Section name :RCtApComInput_1ms | CODE_DEFAULT*/
#elif defined RCtApComInput_1ms_START_SEC_CODE_DEFAULT
#undef RCtApComInput_1ms_START_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifndef MEMMAP_ERROR_SEC_NO_MATCH
#define MEMMAP_ERROR_SEC_NO_MATCH
#else
#error "CpApComInput_MemMap.h, section is used consecutively many times."
#endif
#define RCtApComInput_1ms_START_SEC_CODE_DEFAULT_NO_MATCH
#define START_SEC_CODE_DEFAULT


#elif defined RCtApComInput_1ms_STOP_SEC_CODE_DEFAULT
#undef RCtApComInput_1ms_STOP_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifdef RCtApComInput_1ms_START_SEC_CODE_DEFAULT_NO_MATCH
#undef RCtApComInput_1ms_START_SEC_CODE_DEFAULT_NO_MATCH
#else
#error "CpApComInput_MemMap.h, no matching section was used."
#endif
#ifdef MEMMAP_ERROR_SEC_NO_MATCH
#undef MEMMAP_ERROR_SEC_NO_MATCH
#endif
#define STOP_SEC_CODE_DEFAULT

/*Index:2  Section name :RCtApComInput_50ms | CODE_DEFAULT*/
#elif defined RCtApComInput_50ms_START_SEC_CODE_DEFAULT
#undef RCtApComInput_50ms_START_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifndef MEMMAP_ERROR_SEC_NO_MATCH
#define MEMMAP_ERROR_SEC_NO_MATCH
#else
#error "CpApComInput_MemMap.h, section is used consecutively many times."
#endif
#define RCtApComInput_50ms_START_SEC_CODE_DEFAULT_NO_MATCH
#define START_SEC_CODE_DEFAULT


#elif defined RCtApComInput_50ms_STOP_SEC_CODE_DEFAULT
#undef RCtApComInput_50ms_STOP_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifdef RCtApComInput_50ms_START_SEC_CODE_DEFAULT_NO_MATCH
#undef RCtApComInput_50ms_START_SEC_CODE_DEFAULT_NO_MATCH
#else
#error "CpApComInput_MemMap.h, no matching section was used."
#endif
#ifdef MEMMAP_ERROR_SEC_NO_MATCH
#undef MEMMAP_ERROR_SEC_NO_MATCH
#endif
#define STOP_SEC_CODE_DEFAULT

/*Index:3  Section name :RCtApComInput_5ms | CODE_DEFAULT*/
#elif defined RCtApComInput_5ms_START_SEC_CODE_DEFAULT
#undef RCtApComInput_5ms_START_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifndef MEMMAP_ERROR_SEC_NO_MATCH
#define MEMMAP_ERROR_SEC_NO_MATCH
#else
#error "CpApComInput_MemMap.h, section is used consecutively many times."
#endif
#define RCtApComInput_5ms_START_SEC_CODE_DEFAULT_NO_MATCH
#define START_SEC_CODE_DEFAULT


#elif defined RCtApComInput_5ms_STOP_SEC_CODE_DEFAULT
#undef RCtApComInput_5ms_STOP_SEC_CODE_DEFAULT
#undef MEMMAP_ERROR
#ifdef RCtApComInput_5ms_START_SEC_CODE_DEFAULT_NO_MATCH
#undef RCtApComInput_5ms_START_SEC_CODE_DEFAULT_NO_MATCH
#else
#error "CpApComInput_MemMap.h, no matching section was used."
#endif
#ifdef MEMMAP_ERROR_SEC_NO_MATCH
#undef MEMMAP_ERROR_SEC_NO_MATCH
#endif
#define STOP_SEC_CODE_DEFAULT
#endif /* START_WITH_IF */

#if defined MEMMAP_ERROR
#error "CpApComInput_MemMap.h, wrong pragma command"
#endif

#if defined MEMMAP_TO_OS
#undef MEMMAP_TO_OS
#include "Os_Mp_MemMap.h"
#else
#include "MemMap.h"
#endif /* MEMMAP_TO_OS */
