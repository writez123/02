/**
 *   @file    SpinLock.c
 *   @version 0.8.0
 *
 *   @brief   AUTOSAR SpinLock - common source file.
 *   @details Spin Lock module common source file.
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
#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
//#include "SpinLock.h"
#include "Mb_RegOps.h"
#include "Mcal.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define COMMON_START_SEC_CODE
#include "Common_MemMap.h"

/* PRQA S 3006,1006 ++
   3006: This function contains a mixture of in-line assembler statements and C statements.
   1006: [E] This in-line assembler construct is a language extension. The code has been ignored.
   REASON: This operation must use the DMB instruction to ensure timing synchronization.
*/

/**
 * @brief          Acquire the spin lock
 *
 * @param[in]      pSpinLock				Point to the spin lock
 *
 * @return         Std_ReturnType 		The state of the channel.
 * @retval		  E_NOT_OK				Acquire spin lock failed.
 * @retval		  E_OK					Acquire spin lock success.
 *
 */
COMMON_TEXT_SECTION Std_ReturnType SpinLock_Acquire(volatile uint32 *pSpinLock)
{
    Std_ReturnType eStatus = E_NOT_OK;
    if (0u == *pSpinLock)
    {
        /* get sema lock */
        if (0u != MB_HWA_LockChannel(SPIN_LOCK_MB_CHANNEL))
        {
            if (0u == *pSpinLock)
            {
                *pSpinLock = 1u;
                MCAL_DATA_MEMORY_BARRIER();
                eStatus = E_OK;
            }
            /* release channel */
            MB_HWA_ReleaseChannel(SPIN_LOCK_MB_CHANNEL);
        }
    }

    return eStatus;
}

/**
 * @brief          Release the spin lock
 *
 * @param[in]      pSpinLock				Point to the spin lock
 *
 * @return         void
 *
 */

COMMON_TEXT_SECTION void SpinLock_Release(volatile uint32 *pSpinLock)
{
    /* wait sema lock */
    while (0u == MB_HWA_LockChannel(SPIN_LOCK_MB_CHANNEL))
    {
        /* Do nothing */
    }
    *pSpinLock = 0u;
    MCAL_DATA_MEMORY_BARRIER();
    /* release channel */
    MB_HWA_ReleaseChannel(SPIN_LOCK_MB_CHANNEL);
}

/* PRQA S 3006,1006 -- */

#define COMMON_STOP_SEC_CODE
#include "Common_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
