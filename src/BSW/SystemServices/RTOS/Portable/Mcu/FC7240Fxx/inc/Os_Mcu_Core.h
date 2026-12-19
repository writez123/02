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
**  FILENAME    :  Os_Mcu_Core.h                                                 **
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

#ifndef MCU_CORE_H
#define MCU_CORE_H

/*=======[I N C L U D E S]====================================================*/
#include "Os_Types.h"
#include "Os_Arch_Processor.h"
#include "Os_Arch_Define.h"
/*=======[M A C R O S]=====================================================*/


#define CHAR_BIT                    (8u)
#define CFG_REGION_NUM              (16u)


typedef struct
{
    uint32* sarmstart;
    uint32* romstart;
    uint32* romend;
} Os_MemCopyType;


/* PRQA S 3472 ++*/ /* VL_Os_3472 */
#define OS_HAL_ADDRESS_IS_IN_ALL_RAM(Address, Size)                                              \
    (((((uint32)Os_MemProtKnAddrCfg.OsKernelAddr.pSRamStart) <= (Address))            \
      && (((uint32)Os_MemProtKnAddrCfg.OsKernelAddr.pSRamEnd) >= ((Address) + (Size)))) \
     || ((((uint32)Os_MemProtKnAddrCfg.OsKernelAddr.pDtcmStart) <= (Address))           \
         && (((uint32)Os_MemProtKnAddrCfg.OsKernelAddr.pDtcmEnd) >= ((Address) + (Size)))))
/* PRQA S 3472 --*/
/* PRQA S 3409 ++ */ /* VL_Os_3409 */
#define OS_HAL_ADDRESS_IS_NOT_IN_OTHER_APP(Address, Size, coreId, appsuborID)                             \
    (((uint32)Os_MemProtKnAddrCfg.OsKernelAddr.pSRamStart <= (Address))                    \
     && ((uint32)Os_Core_App_DAddr[coreId].AppAddrStart >= ((Address) + (Size))))               \
        || (((uint32)Os_Core_App_DAddr[coreId].AppAddrEnd <= (Address))                         \
            && ((uint32)Os_MemProtKnAddrCfg.OsKernelAddr.pPeripheralEnd >= ((Address) + (Size)))) \
        || (((uint32)Os_App_DAddr[appsuborID].AppAddrStart <= (Address))                        \
            && ((uint32)Os_App_DAddr[appsuborID].AppAddrEnd >= ((Address) + (Size))))

/*=======[T Y P E   D E F I N I T I O N S]====================================*/
/* Type of the core mode. */
typedef enum
{
    OS_CORE_MODE_HALT = 0,
    OS_CORE_MODE_RUN = 1,
    OS_CORE_MODE_IDLE = 2,
    OS_CORE_MODE_SLEEP = 3,
    OS_CORE_MODE_STANDBY = 4,
    OS_CORE_MODE_UNKNOWN = 5
} Os_CoreModeType;
/*=======[E X T E R N A L   D A T A]==========================================*/


/*=======[E X T E R N A L   F U N C T I O N   D E C L A R A T I O N S]========*/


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
extern void Os_Hal_InitCPU(void);



extern void  Os_Hal_StartCore(Os_CoreIdType coreId);
extern Os_CoreModeType Os_Hal_GetCoreMode(Os_CoreIdType coreId);
extern boolean Os_Hal_SetCoreMode(Os_CoreIdType coreId, Os_CoreModeType coreMode);
extern void Os_Hal_MultiCoreInit(Os_CoreIdType sysCore);
extern void Os_McuMemoryInit(void);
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
/* PRQA S 3449, 3451 ++ */ /* VL_Os_3449, VL_Os_3451 */
#if (CFG_TASK_MAX_CORE0 > 0U)
extern void Os_TaskEntry_IdleCore0(void);
#endif
#if (CFG_TASK_MAX_CORE1 > 0U)
extern void Os_TaskEntry_IdleCore1(void);
#endif

/* PRQA S 3449,3451 --*/

#if (CFG_TASK_MAX_CORE0 > 0U)
extern void IdleHook_Core0(void);
#endif
#if (CFG_TASK_MAX_CORE1 > 0U)
extern void IdleHook_Core1(void);
#endif



static inline OS_ALWAYS_INLINE Os_CoreIdType Os_Hal_GetCoreID(void)
{
    return (Os_CoreIdType)(0u);
}

#endif /* MCU_CORE_H */
/*=======[E N D   O F   F I L E]==============================================*/
