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
 * @file              : Os_Core_CfgData.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:21
 * @customer          : iSoft
 * @description       : Configuration parameter of OS
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

#ifndef OS_CORE_CFGDATA_H
#define OS_CORE_CFGDATA_H

/* =================================================== inclusions =================================================== */
#include "Os_Mcu_Irq.h"
#include "Os_Types.h"

/* ===================================================== macros ===================================================== */

/* ================================================ type definitions ================================================ */

/* ========================================== internal function declarations ======================================== */

/* ============================================ internal data definitions =========================================== */

/* ============================================ external data definitions =========================================== */

/* ========================================== external function definitions ========================================= */

/* ========================================== internal function definitions ========================================= */
/* PRQA S 1512 ++ */ /* VL_Os_1512 */
extern void Os_ISR_SystemTimer_Core_0_Handler0(void);
extern void Os_ISR_FTU4_IRQn_Handler(void);
extern void Os_ISR_FTU2_IRQn_Handler(void);
extern void Os_ISR_ADC0_IRQn_Handler(void);
/* PRQA S 1512 -- */

extern const Os_IntInstallType Os_IntInstall[CFG_ISR_MAX];

#endif /* OS_CORECFG_H */
/*=======[E N D   O F   F I L E]==============================================*/
