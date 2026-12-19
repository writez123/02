/*******************************************************************************
**                                                                            **
** Copyright (C) iSOFT   (2023)                                               **
**                                                                            **
** All rights reserved.                                                       **
**                                                                            **
** This document contains proprietary information belonging to iSOFT.         **
** Passing on and copying of this document, and communication                 **
** of its contents is not permitted without prior written authorization.      **
**                                                                            **
********************************************************************************
**                                                                            **
**  FILENAME    : Mcu_Timer.c                                                 **
**                                                                            **
**  Created on  :                                                             **
**  Author      : i-soft-os                                                   **
**  Vendor      :                                                             **
**  DESCRIPTION : Interrupt Request Managment                                 **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform r19                         **
**  Version :   AUTOSAR classic Platform R19--Function Safety                 **
**                                                                            **
*******************************************************************************/

/*=======[I N C L U D E S]====================================================*/
#include "Os_Mcu_Timer.h"
/*=======[M A C R O S]========================================================*/

#define OS_FC_TSTMP_CHL             0
#define FC_TSTMP1_BASE              (0x4002D000U)
#define FC_TSTMP1_VALL              OS_REG32(((FC_TSTMP1_BASE)))
#define FC_TSTMP1_VALH              OS_REG32(((FC_TSTMP1_BASE) + 4u))
#define FC_TSTMP1_MOD_INTEN         OS_REG32(((FC_TSTMP1_BASE) + 0x8u))
#define FC_TSTMP1_MOD_STATUS        OS_REG32(((FC_TSTMP1_BASE) + 0xCu))
#define FC_TSTMP1_MOD0_SETVAL       OS_REG32(((FC_TSTMP1_BASE) + 0x10u))

#define FC_TSTMP_INTEN_bit(x)          (1 << x)
#define FC_TSTMP_MODE_bit(x)           (1 << ((x) + 8))
#define FC_TSTMP_EN_bit(x)             (1 << ((x) + 16))
#define FC_TSTMP_CLK_bit(x)             (1 << ((x) + 24))
/*=======[T Y P E   D E F I N I T I O N S]====================================*/

/*=======[E X T E R N A L   D A T A]==========================================*/

/*=======[E X T E R N A L   F U N C T I O N   D E C L A R A T I O N S]========*/

/*=======[I N T E R N A L   D A T A]==========================================*/

#if (TRUE == CFG_TIMING_PROTECTION_ENABLE) || (TRUE == CFG_SYSTEM_TIMER_ENABLE)

#define OS_START_SEC_VAR_CLEARED_GLOBAL_UNSPECIFIED
#include "Os_MemMap.h"
static uint64 Os_ArchTpLastReadValue[CFG_CORE_MAX];
#define OS_STOP_SEC_VAR_CLEARED_GLOBAL_UNSPECIFIED
#include "Os_MemMap.h"
#endif

/*=======[I N T E R N A L   F U N C T I O N   D E C L A R A T I O N S]========*/

/*=======[F U N C T I O N   I M P L E M E N T A T I O N S]====================*/

#if (TRUE == CFG_TIMING_PROTECTION_ENABLE)
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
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
void Os_McuInitTimingProtTimer(Os_CoreIdType coreId)
{
    uint32 th, tl;
    /* TSTMP1  */
    FC_TSTMP1_MOD0_SETVAL = OS_HAL_TP_MAX_INCREMENT_VALUE;
    FC_TSTMP1_MOD_INTEN |=  (FC_TSTMP_INTEN_bit(OS_FC_TSTMP_CHL) | FC_TSTMP_MODE_bit(OS_FC_TSTMP_CHL) | FC_TSTMP_EN_bit(OS_FC_TSTMP_CHL));

    tl = FC_TSTMP1_VALL;
    th = FC_TSTMP1_VALH;

    Os_ArchTpLastReadValue[coreId] = ((uint64)th << 32) | tl;
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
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
void Os_McuClearTmProtTimer(Os_CoreIdType coreId)
{
    (void)coreId;
    FC_TSTMP1_MOD_STATUS = 1;
    FC_TSTMP1_MOD_INTEN &= ~FC_TSTMP_EN_bit(OS_FC_TSTMP_CHL);
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Time protection get time pass, since last read>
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
uint64 Os_Hal_TpGetTimePass(Os_CoreIdType coreId)
{
    uint64 TimePass, tnow;
    uint32 th, tl;

    tl = FC_TSTMP1_VALL;
    th = FC_TSTMP1_VALH;

    tnow = ((uint64)th << 32) | tl;

    TimePass = tnow - Os_ArchTpLastReadValue[coreId];

    Os_ArchTpLastReadValue[coreId] = tnow;
    return TimePass;
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Time protection set compare register>
 * Service ID   :       <None>
 * Sync/Async   :       <Synchronous>
 * Reentrancy           <Non Reentrant>
 * param[in]            <None>
 * param[out]           <None>
 * param[in/out]        <None>
 * return               <None>
 * CallByAPI            <Os_ArchInitCPU>
 * REQ ID               <None>
 */
/******************************************************************************/
void Os_Hal_TpSetCompare(Os_CoreIdType coreId, uint32 Increment) /* PRQA S 1532 */ /* VL_Os_1532 */
{
    FC_TSTMP1_MOD_INTEN &= ~FC_TSTMP_EN_bit(OS_FC_TSTMP_CHL);
    FC_TSTMP1_MOD0_SETVAL = Increment;
    FC_TSTMP1_MOD_INTEN |= FC_TSTMP_EN_bit(OS_FC_TSTMP_CHL);
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"


#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Disable All interrupt But Timing Protect interrupt>
 * Service ID           <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <None Reentrant>
 * param-Name[in]       <None>
 * param-Name[out]      <None>
 * param-Name[in/out]   <None>
 * return               <None>
 * PreCondition         <None>
 * CallByAPI            <None>
 * REQ ID               <None>
 */
/******************************************************************************/
void Os_Hal_DisableAllInt_ButTimingProtInt(Os_CoreIdType CoreId)
{
    uint32               IsrSrc;
    uint16               i;
    uint16               idStartRange = (uint16)Os_IsrIdRange[CoreId].AllIsr.IsrStart;
    uint16               idEndRange   = (uint16)Os_IsrIdRange[CoreId].AllIsr.IsrEnd;
    for (i = idStartRange; i < idEndRange; i++)
    {
        IsrSrc = Os_IsrCfg[i].IsrSrc;
        if (OS_ISR_TSTMP1_IRQn != IsrSrc && OS_ISR_ADC0_IRQn != IsrSrc)
        {
            OS_INTERRUPT_DISABLE(IsrSrc);
            /* PRQA S 0303, 3345, 3442, 1252*/ /* VL_Os_0303 */ /* VL_Os_3345 */ /* VL_Os_3442 */ /* VL_Os_1252 */
        }
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Enable All interrupt But Timing Protect interrupt>
 * Service ID           <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <None Reentrant>
 * param-Name[in]       <None>
 * param-Name[out]      <None>
 * param-Name[in/out]   <None>
 * return               <None>
 * PreCondition         <None>
 * CallByAPI            <None>
 * REQ ID               <None>
 */
/******************************************************************************/
void Os_Hal_EnableAllInt_ButTimingProtInt(Os_CoreIdType CoreId)
{
    uint32               IsrSrc;
    uint16               i;
    uint16               idStartRange = (uint16)Os_IsrIdRange[CoreId].AllIsr.IsrStart;
    uint16               idEndRange   = (uint16)Os_IsrIdRange[CoreId].AllIsr.IsrEnd;
    for (i = idStartRange; i < idEndRange; i++)
    {
        IsrSrc = Os_IsrCfg[i].IsrSrc;
        if (OS_ISR_TSTMP1_IRQn != IsrSrc &&  OS_ISR_ADC0_IRQn != IsrSrc)
        {
            OS_INTERRUPT_ENABLE(IsrSrc);
            /* PRQA S 0303, 3345, 3442, 1252*/ /* VL_Os_0303 */ /* VL_Os_3345 */ /* VL_Os_3442 */ /* VL_Os_1252 */
        }
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"


#endif /* TRUE == CFG_TIMING_PROTECTION_ENABLE */


/*=======[E N D   O F   F I L E]==============================================*/