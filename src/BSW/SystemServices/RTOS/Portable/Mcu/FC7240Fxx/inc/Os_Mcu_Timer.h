/*******************************************************************************
**                                                                            **
** Copyright (C) iSOFT   (2016-2023)                                          **
**                                                                            **
** All rights reserved.                                                       **
**                                                                            **
** This document contains proprietary information belonging to iSOFT.         **
** Passing on and copying of this document, and communication                 **
** of its contents is not permitted without prior written authorization.      **
**                                                                            **
********************************************************************************
**                                                                            **
**  FILENAME    :  Os_Mcu_Timer.h                                                **
**                                                                            **
**  Created on  :                                                             **
**  Author      :  i-soft-os                                                  **
**  Vendor      :                                                             **
**  DESCRIPTION :                                                             **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform r19                         **
**  Version :   AUTOSAR classic Platform R19--Function Safety                 **
**                                                                            **
*******************************************************************************/
#ifndef MCU_TIMER_H
#define MCU_TIMER_H

/*=======[I N C L U D E S]=================================================*/
#include "Os_Arch_Processor.h"
#include "Os_Cfg.h"

/*=======[M A C R O S]=====================================================*/

#define Os_McuClearSysTimer(coreId)         Os_ArchClearSysTimer(coreId)          
#define Os_TmProtFaultProc()

#if (TRUE == CFG_TIMING_PROTECTION_ENABLE || TRUE == CFG_LOAD_RATIO_CALC_ENABLE)
#define OS_HAL_SYSTEM_TIMER_MAX_TICK_VALUE (0xFFFFFFFFU)
#define OS_HAL_TP_MAX_INCREMENT_VALUE (0x80000000U)
#define OS_NS_PER_SEC           1000000000ULL   /* 1s = 1,000,000,000ns */
#define OS_NS_PER_MS            1000000ULL  /* 1ms = 1,000,000ns */
#define OS_MS_PER_TICK          CFG_REG_OSTIMER_VALUE_CORE0  /* 1 ms = xxx ticks */
#define OS_HAL_SYSTEM_TIMER_REG_PER_MS_VALUE          OS_MS_PER_TICK  /* 1 ms = xxx ticks */
extern uint64 SoftCounter;
/* Tick to ns */
#define OS_TIMER_TICKS_TO_NS(ticks) \
    ((uint64)(((ticks) * OS_NS_PER_SEC) / CFG_SYSTEM_TIMER_FREQ))


#define OS_TIMER_GET_ELAPSED_TICKS()      ((CFG_REG_OSTIMER_VALUE_CORE0 - 0x1u) - (OS_SYSTICK_COUNTER_REG))

#endif /* TRUE == CFG_LOAD_RATIO_CALC_ENABLE */
typedef uint32 Os_Hal_TpType;
#if (TRUE == CFG_TIMING_PROTECTION_ENABLE)
/******************************************************************************/
/*
 * Brief                <Initialize a time-protected clock for each CPU running OS>
 * Service ID   :       <None>
 * Sync/Async   :       <Synchronous>
 * Reentrancy           <Non Reentrant>
 * param[in]            <None>
 * param[out]           <None>
 * param[in/out]        <None>
 * return               <None>
 * CallByAPI            <Os_Hal_InitCPU>
 * REQ ID               <None>
 */
/******************************************************************************/
extern void Os_McuInitTimingProtTimer(Os_CoreIdType coreId);

/******************************************************************************/
/*
 * Brief                <SystemClock set>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Non Reentrant>
 * Param-Name[in]       <None>
 * Param-Name[out]      <None>
 * Param-Name[in/out]   <None>
 * Return               <None>
 * PreCondition         <None>
 * CallByAPI            <Os_Hal_MultiCoreInit>
 * REQ ID               <None>
 */
/******************************************************************************/
extern void Os_McuClearTmProtTimer(Os_CoreIdType coreId);

extern uint64 Os_Hal_TpGetTimePass(Os_CoreIdType coreId);
extern void Os_Hal_TpSetCompare(Os_CoreIdType coreId, uint32 Increment);
#endif /* TRUE == CFG_TIMING_PROTECTION_ENABLE */


/*=======[I N T E R N A L   D A T A]========================================*/

/*=======[I N T E R N A L   F U N C T I O N   D E C L A R A T I O N S]======*/

/*=======[I N T E R N A L   D A T A]========================================*/

/*=======[I N T E R N A L   F U N C T I O N   D E C L A R A T I O N S]======*/

#endif /* MCU_TIMER_H */
/*=======[E N D   O F   F I L E]==============================================*/
