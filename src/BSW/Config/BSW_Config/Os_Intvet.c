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
 * @file              : Os_Intvet.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:20
 * @customer          : iSoft
 * @description       : Configuration parameter of OS
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

/* =================================================== inclusions =================================================== */
#include "Os_Arch_Processor.h"
#include "Os_Arch_Irq.h"
#include "Os_Interrupt.h"
#include "Os_Counter.h"
#include "Os_Rpc.h"
#include "Os_Tprot.h"
#include "Os_Sprot.h"
#include "Os_Kernel.h"

/* ===================================================== macros ===================================================== */
#define     OS_ARCH_INT_CORE0                  OS_ARCH_INT_CPU

/* ================================================ type definitions ================================================ */

/* ========================================== internal function declarations ======================================== */

/* ============================================ internal data definitions =========================================== */

/* ============================================ external data definitions =========================================== */

/* ========================================== external function definitions ========================================= */

/* ========================================== internal function definitions ========================================= */
/* PRQA S 1532, 3006, 0306, 2743, 3138, 3141, 3442, 6070, 3408, 1252, 1512, 3200, 3209 ++ */  /* VL_QAC_OneFunRef, VL_Os_3006, VL_Os_0306, VL_Os_2743, VL_Os_3138, VL_Os_3141, VL_Os_3442, VL_MTR_Os_STCAL, VL_Os_3408, VL_Os_1252, VL_Os_1512, VL_Os_3200, VL_Os_3209 */
/* --------------------CORE0-------------------- */
#define OS_START_SEC_CODE_FAST
#include "Os_MemMap.h"
void Os_ISR_SystemTimer_Core_0_Handler0(void) /* PRQA S 1512 */ /* VL_Os_1512 */
{
    /* PRQA S 0306, 1006, 2991, 1753, 1513, 1021 ++ */ /* VL_Os_0306, VL_Os_1006, VL_Os_2991, VL_Os_1753, VL_Os_1513, VL_Os_1021 */
    OS_ARCH_ISR2_PROLOGUE(CFG_SYS_TIMER_CORE0_ID);
    /* PRQA S 0306, 1006, 2991, 1753, 1513, 1021 -- */
    Os_McuClearSysTimer(OS_CORE_ID_0);
    Os_ArchSystemTimerCore0();
    /* PRQA S 0310, 0306, 1006, 1021 ++ */ /* VL_Os_0310, VL_Os_0306, VL_Os_1006, VL_Os_1021 */
    /* PRQA S 0404, 3415, 1753, 1513 ++ */ /* VL_Os_VolatileAccess, VL_Os_3415, VL_Os_1753, VL_Os_1513 */
    OS_ARCH_ISR2_EPILOGUE(CFG_SYS_TIMER_CORE0_ID);
    /* PRQA S 0404, 3415, 1753, 1513 -- */
    /* PRQA S 0310, 0306, 1006, 1021 -- */
}
#define OS_STOP_SEC_CODE_FAST
#include "Os_MemMap.h"

#define OS_START_SEC_CODE_FAST
#include "Os_MemMap.h"
void Os_ISR_FTU4_IRQn_Handler(void) /* PRQA S 1512 */ /* VL_Os_1512 */
{
    /* PRQA S 0306, 1006, 2991, 1753, 1513, 1021 ++ */ /* VL_Os_0306, VL_Os_1006, VL_Os_2991, VL_Os_1753, VL_Os_1513, VL_Os_1021 */
    OS_ARCH_ISR2_PROLOGUE(CFG_ISR_FTU4_IRQn_ID);
    /* PRQA S 0306, 1006, 2991, 1753, 1513, 1021 -- */
    ISR_FTU4_IRQn_Handler();
    /* PRQA S 0310, 0306, 1006, 1021 ++ */ /* VL_Os_0310, VL_Os_0306, VL_Os_1006, VL_Os_1021 */
    /* PRQA S 0404, 3415, 1753, 1513 ++ */ /* VL_Os_VolatileAccess, VL_Os_3415, VL_Os_1753, VL_Os_1513 */
    OS_ARCH_ISR2_EPILOGUE(CFG_ISR_FTU4_IRQn_ID);
    /* PRQA S 0404, 3415, 1753, 1513 -- */
    /* PRQA S 0310, 0306, 1006, 1021 -- */
}
#define OS_STOP_SEC_CODE_FAST
#include "Os_MemMap.h"
#define OS_START_SEC_CODE_FAST
#include "Os_MemMap.h"
void Os_ISR_FTU2_IRQn_Handler(void) /* PRQA S 1512 */ /* VL_Os_1512 */
{
    /* PRQA S 0306, 1006, 2991, 1753, 1513, 1021 ++ */ /* VL_Os_0306, VL_Os_1006, VL_Os_2991, VL_Os_1753, VL_Os_1513, VL_Os_1021 */
    OS_ARCH_ISR2_PROLOGUE(CFG_ISR_FTU2_IRQn_ID);
    /* PRQA S 0306, 1006, 2991, 1753, 1513, 1021 -- */
    ISR_FTU2_IRQn_Handler();
    /* PRQA S 0310, 0306, 1006, 1021 ++ */ /* VL_Os_0310, VL_Os_0306, VL_Os_1006, VL_Os_1021 */
    /* PRQA S 0404, 3415, 1753, 1513 ++ */ /* VL_Os_VolatileAccess, VL_Os_3415, VL_Os_1753, VL_Os_1513 */
    OS_ARCH_ISR2_EPILOGUE(CFG_ISR_FTU2_IRQn_ID);
    /* PRQA S 0404, 3415, 1753, 1513 -- */
    /* PRQA S 0310, 0306, 1006, 1021 -- */
}
#define OS_STOP_SEC_CODE_FAST
#include "Os_MemMap.h"
#define OS_START_SEC_CODE_FAST
#include "Os_MemMap.h"
void Os_ISR_ADC0_IRQn_Handler(void) /* PRQA S 1512 */ /* VL_Os_1512 */
{
    /* PRQA S 0306, 1006 ++ */ /* VL_Os_0306, VL_Os_1006 */
    OS_ARCH_ISR1_PROLOGUE(CFG_ISR_ADC0_IRQn_ID);
    ISR_ADC0_IRQn_Handler();
    OS_ARCH_ISR1_EPILOGUE(CFG_ISR_ADC0_IRQn_ID);
    /* PRQA S 0306, 1006 -- */
}
#define OS_STOP_SEC_CODE_FAST
#include "Os_MemMap.h"
/* PRQA S 1532, 3006, 0306, 2743, 3138, 3141, 3442, 6070, 3408, 1252, 1512, 3200, 3209 -- */
/*=======[E N D   O F   F I L E]==============================================*/
/* PRQA S 0553, 6510, 6520 EOF */ /* VL_QAC_UnUsedFiles, VL_MTR_Os_CONF, VL_MTR_Os_STVAR */
/* PRQA S 6610 EOF */ /* VL_MTR_Os_STCDN */
