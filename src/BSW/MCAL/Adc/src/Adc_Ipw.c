/**
 *   @file    Adc_Ipw.c
 *   @version 1.4.1
 *
 *   @brief   AUTOSAR Adc - IP bridge layer.
 *   @details This is the IP bridge layer driver source file for ADC.
 *
 *   @addtogroup ADC
 *   @{
 */
/*==================================================================================================
*   PERIPHERAL           : ADC
*   PLATFORM             : Flagchip FC7XXX
*   AUTOSAR VERSION      : 4.6.0
*   AUTOSAR REVISION     : ASR_REL_R20-11
*   SOFTWARE VERSION     : 1.4.1
*   VENDOR               : Flagchip Semiconductors
*
*   Copyright 2020-2024 Flagchip Semiconductors Co., Ltd.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
*   Revision History:
*
*   Version     Date          Initials      CR#          Descriptions
*   ---------   ----------    ------------- ----------   ---------------
*   0.8.0       19/11/2024    QXW0030       N/A          Initial Commit
==================================================================================================*/

#ifdef __cplusplus
extern "C"
{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Adc_CfgDefines.h"
#include "Adc_Ipw.h"
#include "Adc_SarAdc.h"
#include "Adc_Hal.h"
#include "Adc_Types.h"
#include "Mcal.h"
#include "SchM_Adc.h"
#if (ADC_MULTICORE_SUPPORT == STD_ON)
#include "SpinLock.h"
#endif /* (ADC_MULTICORE_SUPPORT == STD_ON) */

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
#define ADC_START_SEC_CONST_UNSPECIFIED
#include "Adc_MemMap.h"

ADC_DATA_SECTION const Adc_InitUnitHardwareFuncType
    g_Adc_InitUnitHardwareFunc[ADC_NUM_USED_INSTANCE_TYPE] = { Adc_SarAdc_InitUnitHardware };

#if (ADC_DEINIT_API == STD_ON)
ADC_DATA_SECTION const Adc_DeInitUnitHardwareFuncType
    g_Adc_DeInitUnitHardwareFunc[ADC_NUM_USED_INSTANCE_TYPE] = { Adc_SarAdc_DeInitUnitHardware };
#endif /* ADC_DEINIT_API == STD_ON */

#if (ADC_HW_TRIGGER_API == STD_ON)
ADC_DATA_SECTION const Adc_EnableHardwareTriggerFuncType
    g_Adc_EnableHardwareTriggerFunc[ADC_NUM_USED_INSTANCE_TYPE] = { Adc_SarAdc_EnableHardwareTrigger };
#endif /* (ADC_HW_TRIGGER_API == STD_ON) */

#if ((ADC_ENABLE_START_STOP_GROUP_API == STD_ON) || (ADC_ENABLE_QUEUING == STD_ON))
ADC_DATA_SECTION const Adc_StartGroupConversionFuncType
    g_Adc_StartGroupConversionFunc[ADC_NUM_USED_INSTANCE_TYPE] = { Adc_SarAdc_StartGroupConversion };
#endif /* (ADC_ENABLE_START_STOP_GROUP_API == STD_ON) || (ADC_ENABLE_QUEUING == STD_ON) */

ADC_DATA_SECTION const Adc_DropConvResultsFuncType
    g_Adc_DropConvResultsFunc[ADC_NUM_USED_INSTANCE_TYPE] = { Adc_SarAdc_DropConvResults };

ADC_DATA_SECTION const Adc_ConfigurePartialConversionFuncType
    g_Adc_ConfigurePartialConversionFunc[ADC_NUM_USED_INSTANCE_TYPE] = {
        Adc_SarAdc_ConfigurePartialConversion
    };

#if (ADC_DMA_SUPPORT == STD_ON)
ADC_DATA_SECTION const Adc_ConfigureDmaChannelFuncType
    g_Adc_ConfigureDmaChannelFunc[ADC_NUM_USED_INSTANCE_TYPE] = { Adc_SarAdc_ConfigureDmaChannel };
#endif /* ADC_DMA_SUPPORT == STD_ON */

ADC_DATA_SECTION const Adc_StopGroupConversionFuncType
    g_Adc_StopGroupConversionFunc[ADC_NUM_USED_INSTANCE_TYPE] = { Adc_SarAdc_StopGroupConversion };

ADC_DATA_SECTION const Adc_WaitConversionStoppedFuncType
    g_Adc_WaitConversionStoppedFunc[ADC_NUM_USED_INSTANCE_TYPE] = { Adc_SarAdc_WaitConversionStopped };

ADC_DATA_SECTION const Adc_RestartContinuousConversionFuncType
    g_Adc_RestartContinuousConversionFunc[ADC_NUM_USED_INSTANCE_TYPE] = {
        Adc_SarAdc_RestartContinuousConversion
    };

ADC_DATA_SECTION const Adc_CheckSequenceStatusWoInterruptFuncType
    g_Adc_CheckSequenceStatusWoInterruptFunc[ADC_NUM_USED_INSTANCE_TYPE] = {
        Adc_SarAdc_CheckSequenceStatusWoInterrupt
    };

ADC_DATA_SECTION const Adc_GetSequenceResultsFuncType
    g_Adc_GetSequenceResultsFunc[ADC_NUM_USED_INSTANCE_TYPE] = { Adc_SarAdc_GetSequenceResults };

#define ADC_STOP_SEC_CONST_UNSPECIFIED
#include "Adc_MemMap.h"
/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

#if (ADC_MULTICORE_SUPPORT == STD_ON)
#define ADC_START_SEC_VAR_INIT_SHAREABLE_NO_CACHEABLE
#include "Adc_MemMap.h"
ADC_DATA_SECTION static uint32 s_u32AdcSpinLock = 0U;
#define ADC_STOP_SEC_VAR_INIT_SHAREABLE_NO_CACHEABLE
#include "Adc_MemMap.h"
#endif /* ADC_MULTICORE_SUPPORT == STD_ON */

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#define ADC_START_SEC_CODE
#include "Adc_MemMap.h"

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/
#if (ADC_MULTICORE_SUPPORT == STD_ON)
/**
 * @brief          Get the spin lock of the Adc
 *
 * @return         Std_ReturnType
 * @retval         E_OK          Get spin lock success.
 * @retval         E_NOT_OK      Get spin lock failed.
 *
 */
ADC_TEXT_SECTION Std_ReturnType Adc_GetSpinLock(void)
{
    Std_ReturnType eSucc = E_OK;
    /* PRQA S 2905 ++
                Constant: Positive integer value truncated by cast to a smaller unsigned type.
                REASON: The actual timeout period may vary depending on the MCU frequency.
        */
    uint32 u32Timeout = ADC_SPIN_LOCK_TIMEOUT;
    /* PRQA S 2905 -- */
    /* PRQA S 3415 ++
               Constant: Right hand operand of '&&' or '||' is an expression with persistent side
       effects.

       */
    while ((0U != u32Timeout) && (E_OK != SpinLock_Acquire(&s_u32AdcSpinLock)))
    {
        u32Timeout--;
    }
    /* PRQA S 3415 -- */
    if (0U == u32Timeout)
    {
        eSucc = E_NOT_OK;
    }
    return eSucc;
}

/**
 * @brief          Release the spin lock of the mailbox
 *
 * @return         void
 *
 */
ADC_TEXT_SECTION void Adc_ReleaseSpinLock(void)
{
    SpinLock_Release(&s_u32AdcSpinLock);
}
#endif /* (ADC_MULTICORE_SUPPORT == STD_ON) */

#define ADC_STOP_SEC_CODE
#include "Adc_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
