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
 * @file              : Os_Event_Cfg.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:21
 * @customer          : iSoft
 * @description       : Configuration parameter of OS
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef OS_EVENT_CFG_H
#define OS_EVENT_CFG_H

/* =================================================== inclusions =================================================== */

/* ===================================================== macros ===================================================== */

/* ================================================ type definitions ================================================ */

/* ========================================== internal function declarations ======================================== */

/* ============================================ internal data definitions =========================================== */

/* ============================================ external data definitions =========================================== */

/* ========================================== external function definitions ========================================= */

/* ========================================== internal function definitions ========================================= */
#define     CFG_EVENT_MAX							5U
#define     iSoft_Auto_OsEvent_NvM_DRE_nvData_NvMBlock_AngleOffset     							((Os_EventType)0x1ULL)
#define     iSoft_Auto_OsEvent_NvM_DRE_nvData_NvMBlock_CtCddMotPos     							((Os_EventType)0x2ULL)
#define     iSoft_Auto_OsEvent_NvM_DRE_nvData_NvMBlock_DID_0xF190_VIN     							((Os_EventType)0x4ULL)
#define     iSoft_Auto_OsEvent_EcuM_MainFunction_currentMode     							((Os_EventType)0x1ULL)
#define     iSoft_Auto_OsEvent_Dcm_MainFunction_modeSwitchPort_DcmEcuReset     							((Os_EventType)0x2ULL)

#endif /* OS_EVENT_CFG_H */
