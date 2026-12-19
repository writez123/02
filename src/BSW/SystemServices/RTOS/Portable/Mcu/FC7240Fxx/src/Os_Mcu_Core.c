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
**  FILENAME    :  Mcu_Core.c                                                 **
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

/*=======[I N C L U D E S]====================================================*/
#include "Os_Core_Cfg.h"
#include "Os_Mcu_Core.h"
#include "Os_Mcu_Irq.h"
#include "Os_Arch_Processor.h"
#include "Os_Arch_Irq.h"
#include "Os_Arch_Mpu.h"
#include "Os_Core_CfgData.h"
/*=======[M A C R O S]========================================================*/

/*=======[E X T E R N A L   D A T A]==========================================*/

/*=======[I N T E R N A L   D A T A]==========================================*/

#if (TRUE == CFG_MEMORY_PROTECTION_ENABLE) && (TRUE == CFG_CORE0_AUTOSAROS_ENABLE)
/* Stores MPU region register preset value of task */
static uint32 Os_TaskMpuRegionRbarValCore0[CFG_TASK_MAX_CORE0][OS_MPU_REGION_USEMAX_NUM] = {0u};
static uint32 Os_TaskMpuRegionRasrValCore0[CFG_TASK_MAX_CORE0][OS_MPU_REGION_USEMAX_NUM] = {0u};
/* Stores MPU region register preset value of isr2 */
static uint32 Os_Isr2MpuRegionRbarValCore0[CFG_ISR2_MAX_CORE0][OS_MPU_REGION_USEMAX_NUM] = {0u};
static uint32 Os_Isr2MpuRegionRasrValCore0[CFG_ISR2_MAX_CORE0][OS_MPU_REGION_USEMAX_NUM] = {0u};
#endif

/*=======[F U N C T I O N   I M P L E M E N T A T I O N S]====================*/

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void Os_McuInitInt(void)
{
    uint16               i;
    uint16               idStartRange = (uint16)Os_IsrIdRange[0].AllIsr.IsrStart;
    uint16               idEndRange   = (uint16)Os_IsrIdRange[0].AllIsr.IsrEnd;
    for (i = idStartRange; i < idEndRange; i++)
    {
        Os_ArchInterruptInstall(Os_IsrCfg[i].IsrSrc, Os_IntInstall[i].IntPrio, Os_IntInstall[i].Isr);
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Initialize the multicore processor>
 * Service ID   :       <None>
 * Sync/Async   :       <Synchronous>
 * Reentrancy           <Reentrant>
 * param[in]            <None>
 * param[out]           <None>
 * param[in/out]        <None>
 * return               <None>
 * CallByAPI            <StartOS>
 * REQ ID               <None>
 */
/******************************************************************************/
/* PRQA S 1532 ++ */ /* VL_QAC_OneFunRef */
void  Os_Hal_MultiCoreInit(Os_CoreIdType sysCore)
/* PRQA S 1532 -- */
{
    UNUSED_PARAMETER(sysCore);
    Os_Isr2_Ipl_Limit = OS_NVIC_CONVERT_SET_PRIO(CFG_ISR2_IPL_MAX_CORE0);
#if (TRUE == CFG_MEMORY_PROTECTION_ENABLE)
        Os_TaskMpuRegion.RegionRbarPtr = Os_TaskMpuRegionRbarValCore0;
        Os_TaskMpuRegion.RegionRasrPtr = Os_TaskMpuRegionRasrValCore0;
        Os_Isr2MpuRegion.RegionRbarPtr = Os_Isr2MpuRegionRbarValCore0;
        Os_Isr2MpuRegion.RegionRasrPtr = Os_Isr2MpuRegionRasrValCore0;
#endif

    Os_ArchInterruptInit();
    Os_McuInitInt();
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"

void Os_Hal_InitCPU(void)
{
#if defined(OS_ENABLE_FPU)
    Os_ArchFPU_Init();
#endif

#if (TRUE == CFG_SYSTEM_TIMER_ENABLE)
    Os_ArchInitSystemTimer(0);
#endif

#if (TRUE == CFG_TIMING_PROTECTION_ENABLE)
    Os_McuInitTimingProtTimer(0);
#endif
}

#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"


#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Os_Hal_StartCore>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Reentrant>
 * param-coreId[in]     <selects the core which to start>
 * Return               <None>
 * PreCondition         <None>
 * CallByAPI            <StartCore>
 */
/******************************************************************************/
void Os_Hal_StartCore(Os_CoreIdType coreId)
{
    (void)coreId;
    return ;
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"


#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Get the Core Mode>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Reentrant>
 * param-core[in]       <selects the core which to get mode>
 * Return               <Os_CoreModeType,the core mode>
 * PreCondition         <None>
 * CallByAPI            <Os_Hal_GetCoreMode>
 * REQ ID               <None>
 */
/******************************************************************************/
Os_CoreModeType Os_Hal_GetCoreMode(Os_CoreIdType coreId)
{
    UNUSED_PARAMETER(coreId);
    Os_CoreModeType coreMode = OS_CORE_MODE_UNKNOWN;
    return coreMode;
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Set the Core Mode>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Reentrant>
 * param-core[in]       <Selects the core which mode is set>
 * Return               <boolean,the result of setting>
 * PreCondition         <None>
 * CallByAPI            <ControlIdle>
 * REQ ID               <None>
 */
/******************************************************************************/
/* PRQA S 6030, 6010, 1532 ++*/ /* VL_MTR_Os_STMIF, VL_MTR_Os_STCYC, VL_QAC_OneFunRef */
boolean Os_Hal_SetCoreMode(Os_CoreIdType coreId, Os_CoreModeType coreMode)
/* PRQA S 6030, 6010, 1532 --*/
{
    boolean returnCode = TRUE;
    UNUSED_PARAMETER(coreId);
    UNUSED_PARAMETER(coreMode);
    return returnCode;
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <idle task>
 * Service ID   :       <None>
 * Sync/Async   :       <Synchronous>
 * Reentrancy           <Non Reentrant>
 * @param[in]           <None>
 * @param[out]          <None>
 * @param[in/out]       <None>
 * @return              <the priority value>
 * PreCondition         <None>
 * CallByAPI            <GetResource and so on >
 * REQ ID               <None>
 */
/******************************************************************************/
/* PRQA S 2870, 2740, 1532 ++ */ /* VL_Os_2870, VL_Os_2740, VL_QAC_OneFunRef */
#if (CFG_TASK_MAX_CORE0 > 0U)
void Os_TaskEntry_IdleCore0(void)
{
    while (1)
    {
        IdleHook_Core0();
    }
}
#endif /* CFG_TASK_MAX_CORE0 > 0U */
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <idle task>
 * Service ID   :       <None>
 * Sync/Async   :       <Synchronous>
 * Reentrancy           <Non Reentrant>
 * @param[in]           <None>
 * @param[out]          <None>
 * @param[in/out]       <None>
 * @return              <the priority value>
 * PreCondition         <None>
 * CallByAPI            <GetResource and so on >
 * REQ ID               <None>
 */
/******************************************************************************/
#if (CFG_TASK_MAX_CORE1 > 0U)
void Os_TaskEntry_IdleCore1(void)
{
    while (1)
    {
        IdleHook_Core1();
    }
}
#endif /* CFG_TASK_MAX_CORE1 > 0U */
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

/*=======[E N D   O F   F I L E]==============================================*/
