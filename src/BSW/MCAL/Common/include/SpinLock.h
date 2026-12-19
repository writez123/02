/**
 *   @file    SpinLock.h
 *   @version 0.8.0
 *
 *   @brief   AUTOSAR SpinLock - common header file.
 *   @details Spin Lock module common header file.
 *
 *   @addtogroup Common
 *   @{
 */
/*==================================================================================================
*   PERIPHERAL           : SpinLock
*   PLATFORM             : Flagchip FC7300
*   AUTOSAR VERSION      : 4.6.0
*   AUTOSAR REVISION     : ASR_REL_4_6_0
*   SOFTWARE VERSION     : 0.8.0
*   VENDOR               : Flagchip Semiconductors
*
*   Copyright 2020-2023 Flagchip Semiconductors Co., Ltd.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
*   Revision History:
*
*   Version     Date          Initials      CR#          Descriptions
*   ---------   ----------    ------------- ----------   ---------------
*   0.3.0       07/09/2023    QXW0070       N/A          Spin lock Initial Version
==================================================================================================*/

#ifndef SPIN_LOCK_H
#define SPIN_LOCK_H
#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"

/*==================================================================================================
                                     FUNCTION PROTOTYPES
==================================================================================================*/
#define COMMON_START_SEC_CODE
#include "Common_MemMap.h"

COMMON_TEXT_SECTION Std_ReturnType SpinLock_Acquire(volatile uint32 *pSpinLock);

COMMON_TEXT_SECTION void           SpinLock_Release(volatile uint32 *pSpinLock);

#define COMMON_STOP_SEC_CODE
#include "Common_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* SPIN_LOCK_H */

/** @} */
