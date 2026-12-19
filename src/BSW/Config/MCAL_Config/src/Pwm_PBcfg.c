/**
*   @file    Pwm_PBcfg.c
*   @version 1.4.1
*   
*   @brief   AUTOSAR PWM - hardware specific type definition
*   @details This file contains the PWM AUTOSAR hardware specific type definition
*
*   @addtogroup PWM
*   @{
*/
/*==================================================================================================
*   PERIPHERAL           : Pwm
*   PLATFORM             : Flagchip FC7300
*   AUTOSAR VERSION      : 4.6.0
*   AUTOSAR REVISION     : ASR_REL_4_6_0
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
*   0.1.0       24/5/2023     QXW0076       N/A          PWM Initial Version
*   0.2.0       27/9/2023     QXW0074       N/A          Add multicore support
*   0.3.0       20/10/2023    QXW0074       N/A          Optimization code
*   0.4.0       20/10/2023    QXW0074       N/A          Optimization code and EB plugins
*   0.5.0       12/01/2024    QXW0074       N/A          add Phase Shift and global time base feature
*   0.6.0       22/03/2024    QXW0074       N/A          Add support for existing features on FC7240
*                                                        (update global time base, the timer width of FTU1/2 change to 24bit)
*   0.7.0       24/04/2024    QXW0074       N/A          Clear misra-c warning and change version
*   0.8.0       31/07/2024    QXW0074       N/A          optimization the implement of PwmDutycycleUpdatedEndperiod/PwmClass/PwmChannelEcucPartitionRef in xdm
*                                                        and fix some QAC analysis warning
*   0.9.0       05/12/2024    QXW0119       N/A          Add EFTU support
==================================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/
#include "Pwm.h"
#include "Pwm_PBcfg.h"
#include "Ftu_RegOps.h"

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

#define PWM_START_SEC_CODE
#include "Pwm_MemMap.h"


#define PWM_STOP_SEC_CODE
#include "Pwm_MemMap.h"

/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/
#define PWM_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Pwm_MemMap.h"
/**
 * @brief        Configurations for Ftu modules
 *
 */
PWM_DATA_SECTION static const Pwm_Ftu_ModuleConfigType Pwm_FtuConfigModules[PWM_NUM_CONF_FTU_MODULES] =
{
    /* Ftu Module 0 */
    {
        /** @brief Ftu Instance */
        PWM_INSTANCE_FTU_1,

        /** @brief FTU_1_CONF */
        (FTU_CONF_DBG(FTU_DBG_COUNTER_STOP_CHN_WORKS) | ((uint32) 0U)),

        /** @brief FTU_1_SC register */
        (FTU_SC_CPWMS_MASK | FTU_SC_CLKS(1) | FTU_SC_PS(0) | FTU_SC_CHNOUTEN( ((uint32)1U << (uint32)7U )| ((uint32)1U << (uint32)6U )| ((uint32)1U << (uint32)5U )| ((uint32)1U << (uint32)4U )| ((uint32)1U << (uint32)3U )| ((uint32)1U << (uint32)2U )| ((uint32)1U << (uint32)1U )| ((uint32)0)) | ((uint32)0)),

        /** @brief External clock value */
        3U,

        /** @brief FTU_1_SYNC register */
        (FTU_SYNC_CNTMIN_MASK | ((uint32) 0)),

        /** @brief Configure fault operation mode and channel initialization status */
        ((uint32)0),

        /** @brief FTU_1_DEADTIME register */
        (FTU_DEADTIME_DTPS(1U) | ((uint32) 60U)),

        /** @brief  Edge alignment for the current channel  */
        ( PWM_CENTER_ALIGNED ),

        /** @brief FTU_1_COMBINE register */
        (FTU_CHCTRL_SYNCEN3_MASK | FTU_CHCTRL_DTEN3_MASK | FTU_CHCTRL_COMP3_MASK | FTU_CHCTRL_SYNCEN2_MASK | FTU_CHCTRL_DTEN2_MASK | FTU_CHCTRL_COMP2_MASK | FTU_CHCTRL_SYNCEN1_MASK | FTU_CHCTRL_DTEN1_MASK | FTU_CHCTRL_COMP1_MASK | FTU_CHCTRL_SYNCEN0_MASK | ((uint32) 0)),

        /** @brief Default period value: 20000HZ*/
        ((Pwm_PeriodType) 6000),

        /** @brief FTU_1_FLTCTRL register */
        ((uint32) 0),

        /** @brief FTU_1_FLTPOL register */
        ((uint32) 0),

        /** @brief FTU_1_PWMLOAD register */
        (uint32) (FTU_PWMLOAD_LDOK_MASK),

        /** @brief Fault notification callbacks */
        { NULL_PTR, NULL_PTR},

        /** @brief FTU_1_EXTTRIG register */
        ((uint32) 0U|((uint32)FTU_TRIGCONF_RELOADTRIGEN_MASK))

    }
};
/**
 * @brief        Configurations for PWM channels
 *
 */
PWM_DATA_SECTION static const Pwm_ChannelConfigType Pwm_ConfigChannels[PWM_NUM_CONF_CHANNELS] =
{
    /* ADC_trigger - PwmChannelId_0 */
    {
        /** @brief  Hardware Module ID */
        PWM_INSTANCE_FTU_1,
        /** @brief  Hardware Channel ID */
        FTU_CH_1,
        /** @brief  Channel Period Class */
        PWM_FIXED_PERIOD,
        /** @brief  PWM channel polarity */
        PWM_HIGH,
        /** @brief  PWM channel idle state */
        PWM_LOW,
        /** @brief  Default duty cycle value */
        (uint16)16384U,
        /** @brief  Phase shift count value */
        (uint32)0U,
        /** @brief Pwm notification function */
        NULL_PTR,
        /** @brief Ftu channel combine or not */
        PWM_FTU_COMBINE_DISABLE,
        /** @brief Pwm channel phase shift or not */
        PWM_PHASESHIFT_DISABLE,
        /** @brief  Core ID */
        (uint8)0xffU
    },
    /* PwmChannel_2 - PwmChannelId_1 */
    {
        /** @brief  Hardware Module ID */
        PWM_INSTANCE_FTU_1,
        /** @brief  Hardware Channel ID */
        FTU_CH_2,
        /** @brief  Channel Period Class */
        PWM_FIXED_PERIOD,
        /** @brief  PWM channel polarity */
        PWM_HIGH,
        /** @brief  PWM channel idle state */
        PWM_LOW,
        /** @brief  Default duty cycle value */
        (uint16)16384U,
        /** @brief  Phase shift count value */
        (uint32)0U,
        /** @brief Pwm notification function */
        NULL_PTR,
        /** @brief Ftu channel combine or not */
        PWM_FTU_COMBINE_COMPL,
        /** @brief Pwm channel phase shift or not */
        PWM_PHASESHIFT_DISABLE,
        /** @brief  Core ID */
        (uint8)0xffU
    },
    /* PwmChannel_4 - PwmChannelId_2 */
    {
        /** @brief  Hardware Module ID */
        PWM_INSTANCE_FTU_1,
        /** @brief  Hardware Channel ID */
        FTU_CH_4,
        /** @brief  Channel Period Class */
        PWM_FIXED_PERIOD,
        /** @brief  PWM channel polarity */
        PWM_LOW,
        /** @brief  PWM channel idle state */
        PWM_HIGH,
        /** @brief  Default duty cycle value */
        (uint16)16384U,
        /** @brief  Phase shift count value */
        (uint32)0U,
        /** @brief Pwm notification function */
        NULL_PTR,
        /** @brief Ftu channel combine or not */
        PWM_FTU_COMBINE_COMPL,
        /** @brief Pwm channel phase shift or not */
        PWM_PHASESHIFT_DISABLE,
        /** @brief  Core ID */
        (uint8)0xffU
    },
    /* PwmChannel_6 - PwmChannelId_3 */
    {
        /** @brief  Hardware Module ID */
        PWM_INSTANCE_FTU_1,
        /** @brief  Hardware Channel ID */
        FTU_CH_6,
        /** @brief  Channel Period Class */
        PWM_FIXED_PERIOD,
        /** @brief  PWM channel polarity */
        PWM_HIGH,
        /** @brief  PWM channel idle state */
        PWM_LOW,
        /** @brief  Default duty cycle value */
        (uint16)9831U,
        /** @brief  Phase shift count value */
        (uint32)0U,
        /** @brief Pwm notification function */
        NULL_PTR,
        /** @brief Ftu channel combine or not */
        PWM_FTU_COMBINE_COMPL,
        /** @brief Pwm channel phase shift or not */
        PWM_PHASESHIFT_DISABLE,
        /** @brief  Core ID */
        (uint8)0xffU
    }
};
/**
 * @brief  Logic channel number to actual channel map
 *
 */
PWM_DATA_SECTION static const Pwm_ChannelType Pwm_FtuHw2LogicChannelMap[PWM_FTU_CHANNELS_NO] =
{
    /* Channels 0-7 -> FTU_0 in the array of logic Pwm channels */
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* Channels 0-7 -> FTU_1 in the array of logic Pwm channels */
    0xFF, 0U, 1U, 0xFF, 2U, 0xFF, 3U, 0xFF,
    /* Channels 0-7 -> FTU_2 in the array of logic Pwm channels */
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* Channels 0-7 -> FTU_3 in the array of logic Pwm channels */
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* Channels 0-7 -> FTU_4 in the array of logic Pwm channels */
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* Channels 0-7 -> FTU_5 in the array of logic Pwm channels */
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* Channels 0-7 -> FTU_6 in the array of logic Pwm channels */
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* Channels 0-7 -> FTU_7 in the array of logic Pwm channels */
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};
/**
 * @brief  Logic instance number to actual intance map
 *
 */
PWM_DATA_SECTION static const Pwm_ModuleType Pwm_Hw2LogicInstanceMap[PWM_HW_MODULES_NO_U8] =
{
    0xFF, 0U, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};
/**
 * @brief   Pwm high level configuration structure
 *
 */
PWM_DATA_SECTION const Pwm_ConfigType Pwm_Config =
{
   /** @brief pwm channel configuration */
    Pwm_ConfigChannels,
   /** @brief pwm channel count */
    4U,
    /** @brief pwm module configuration */
    {
        /** @brief pwm FTU module count */
        1U,
        /** @brief Ftu module configuration */
        Pwm_FtuConfigModules,
        /** @brief pwm TOM channel count */
        0U,
        /** @brief TOM channel specific configuration */
        NULL_PTR,
        /** @brief TOM Global configuration */
        NULL_PTR
    },
   /** @brief Pwm channel to Ftu channel map */
    Pwm_FtuHw2LogicChannelMap,
   /** @brief pwm module to HW instance map */
    Pwm_Hw2LogicInstanceMap,
    /** @brief pwm logic channel to Eftu Tom logic channel map */
    NULL_PTR,
    /** @brief Configurations for Pwm Ftu Gtb Groups */
    NULL_PTR
};

#define PWM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Pwm_MemMap.h"
/*==================================================================================================
*                                    LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                        LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/


#ifdef __cplusplus
}
#endif

/** @} */

