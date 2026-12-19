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
 * @file              : Os_Core_Cfg.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:21
 * @customer          : iSoft
 * @description       : Configuration parameter of OS
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

/* =================================================== inclusions =================================================== */
#include "Os_Core.h"
#include "Os_Mcu_Irq.h"
#include "Os_Adapt.h"

/* ===================================================== macros ===================================================== */

/* ================================================ type definitions ================================================ */

/* ========================================== internal function declarations ======================================== */

/* ============================================ internal data definitions =========================================== */

/* ============================================ external data definitions =========================================== */

/* ========================================== external function definitions ========================================= */

/* ========================================== internal function definitions ========================================= */
/* ------------------Interrupt install-------------------- */
#define OS_START_SEC_CODE_FAST
#include "Os_MemMap.h"
/* PRQA S 1532, 1503 ++ */ /* VL_QAC_OneFunRef */
void Os_IntHandler(void)
/* PRQA S 1532, 1503 -- */
{
    Os_UnhandledIrq();
    /* Just ignore this interrupt.  */
    while(1){} /* PRQA S 2740, 2870 */ /* VL_Os_2740 *//* VL_Os_2870 */
}
#define OS_STOP_SEC_CODE_FAST
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1533, 1502 ++ */ /* VL_QAC_OneRefSymbol */
const Os_IntInstallType Os_IntInstall[CFG_ISR_MAX] =
/* PRQA S 1533, 1502 -- */
{
    {
        3U, /*IntPrio*/
        Os_ISR_SystemTimer_Core_0_Handler0, /*ISR*/
    },
    {
        1U, /*IntPrio*/
        Os_ISR_FTU4_IRQn_Handler, /*ISR*/
    },
    {
        1U, /*IntPrio*/
        Os_ISR_FTU2_IRQn_Handler, /*ISR*/
    },
    {
        8U, /*IntPrio*/
        Os_ISR_ADC0_IRQn_Handler, /*ISR*/
    },
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

/*=======[E N D   O F   F I L E]==============================================*/
