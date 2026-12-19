/**
 *   @file    Adc_PBcfg.c
 *   @version 1.4.1
 *
 *   @brief   AUTOSAR Adc - Post Build configuration Adc source file.
 *   @details Post Build configuration file for Adc driver.
 *
 *   @addtogroup ADC
 *   @{
 */
/*==================================================================================================
*   PERIPHERAL           : ADC
*   PLATFORM             : Flagchip FC7300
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
*   0.1.0       10/07/2023    QXW0030       N/A          ADC Initial Version
*   0.2.0       07/10/2023    QXW0030       N/A          Add Adc Multicore Support
*   0.3.0       17/10/2023    QXW0030       N/A          Optimization of Multicore instance
*   0.4.0       20/11/2023    QXW0030       N/A          Remove unused parameters
*   0.5.0       11/01/2024    QXW0030       N/A          Add feature to config period in continuous mode
==================================================================================================*/

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Adc.h"
#include "Adc_SarAdc_Reg.h"
#include "Adc_Ptimer_Reg.h"
#include "Adc_Tmu_Reg.h"
#include "Adc_SarAdc_Types.h"
#include "Adc_Ptimer_Types.h"
#if (STD_ON == ADC_DMA_SUPPORT)
#include "CDD_Dma.h"
#endif /* STD_ON == ADC_DMA_SUPPORT */
#if (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT)
#include "CDD_TrgSel.h"
#endif /* STD_ON == ADC_ENABLE_HWGROUP_SUPPORT */


/*==================================================================================================
                                        DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/**
 * @brief          Total number of groups in Config.
 *
 */
#define ADC_GROUPS                       (4U)


/**
 * @brief          Total number of units in Config.
 *
 */
#define ADC_HW_UNITS                     (2U)

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define ADC_START_SEC_CODE
#include "Adc_MemMap.h"

/**
 * @brief         ADC Notification functions.
 * @details       ADC Notification functions defined inside the Plugin.
 *
 */
ADC_TEXT_SECTION extern void IoHwAb_Adc_Notification_Adc0HW(void); /**< @brief for Group - 0 */

/**
 * @brief         ADC Notification functions.
 * @details       ADC Notification functions defined inside the Plugin.
 *
 */
ADC_TEXT_SECTION extern void IoHwAb_Adc_Notification_Adc0SW(void); /**< @brief for Group - 1 */

/**
 * @brief         ADC Notification functions.
 * @details       ADC Notification functions defined inside the Plugin.
 *
 */
ADC_TEXT_SECTION extern void IoHwAb_Adc_Notification_Adc1HW(void); /**< @brief for Group - 2 */

/**
 * @brief         ADC Notification functions.
 * @details       ADC Notification functions defined inside the Plugin.
 *
 */
ADC_TEXT_SECTION extern void IoHwAb_Adc_Notification_Adc1SW(void); /**< @brief for Group - 3 */



#define ADC_STOP_SEC_CODE
#include "Adc_MemMap.h"

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/
#define ADC_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Adc_MemMap.h"

/**
 * @brief          Group 0 Assignments on ADC Hardware unit ADC0.
 *
 */
ADC_DATA_SECTION static const Adc_ChannelType Adc_Group0_Assignment_0[ADC_CFGSET_GROUP_0_CHANNELS] =
{
    0U,
    1U,
    2U
};
/**
 * @brief          Group 1 Assignments on ADC Hardware unit ADC0.
 *
 */
ADC_DATA_SECTION static const Adc_ChannelType Adc_Group1_Assignment_0[ADC_CFGSET_GROUP_1_CHANNELS] =
{
    4U,
    5U,
    3U
};
/**
 * @brief          Group 2 Assignments on ADC Hardware unit ADC1.
 *
 */
ADC_DATA_SECTION static const Adc_ChannelType Adc_Group2_Assignment_1[ADC_CFGSET_GROUP_2_CHANNELS] =
{
    0U,
    1U,
    2U,
    3U
};
/**
 * @brief          Group 3 Assignments on ADC Hardware unit ADC1.
 *
 */
ADC_DATA_SECTION static const Adc_ChannelType Adc_Group3_Assignment_1[ADC_CFGSET_GROUP_3_CHANNELS] =
{
    4U
};




/**
 * @brief          Definition of channels on ADC Hardware unit for configuration.
 * @details        Array of Adc channels defined on ADC0
 */
ADC_DATA_SECTION static const Adc_ChannelConfigurationType Adc_ChannelsCfg_ADC0[] =
{
    /**< @brief Hardware Unit ADC0  --  ADC_SE1 */
    {
        /**< @brief Adc physical channel */
        (Adc_ChannelType)(1U),
        /**< @brief Adc channel resolution */
        ADC_BITS_RESOLUTION_12,
        /**< @brief Adc channel sample time option */
        0U
#if (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT)
        ,
        /**< @brief Whether the channel is a differential channel */
        FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_LIMIT_CHECK)
        ,
        /**< @brief limit check enabled */
        FALSE,
        /**< @brief range for limit check */
        (Adc_ChannelRangeSelectType)ADC_RANGE_ALWAYS,
        /**< @brief high limit value */
        (Adc_ValueGroupType)0,
        /**< @brief low limit value */
        (Adc_ValueGroupType)0
#endif /* (STD_ON == ADC_ENABLE_LIMIT_CHECK) */
    },
    /**< @brief Hardware Unit ADC0  --  ADC_SE4 */
    {
        /**< @brief Adc physical channel */
        (Adc_ChannelType)(4U),
        /**< @brief Adc channel resolution */
        ADC_BITS_RESOLUTION_12,
        /**< @brief Adc channel sample time option */
        0U
#if (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT)
        ,
        /**< @brief Whether the channel is a differential channel */
        FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_LIMIT_CHECK)
        ,
        /**< @brief limit check enabled */
        FALSE,
        /**< @brief range for limit check */
        (Adc_ChannelRangeSelectType)ADC_RANGE_ALWAYS,
        /**< @brief high limit value */
        (Adc_ValueGroupType)0,
        /**< @brief low limit value */
        (Adc_ValueGroupType)0
#endif /* (STD_ON == ADC_ENABLE_LIMIT_CHECK) */
    },
    /**< @brief Hardware Unit ADC0  --  ADC_SE12 */
    {
        /**< @brief Adc physical channel */
        (Adc_ChannelType)(12U),
        /**< @brief Adc channel resolution */
        ADC_BITS_RESOLUTION_12,
        /**< @brief Adc channel sample time option */
        0U
#if (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT)
        ,
        /**< @brief Whether the channel is a differential channel */
        FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_LIMIT_CHECK)
        ,
        /**< @brief limit check enabled */
        FALSE,
        /**< @brief range for limit check */
        (Adc_ChannelRangeSelectType)ADC_RANGE_ALWAYS,
        /**< @brief high limit value */
        (Adc_ValueGroupType)0,
        /**< @brief low limit value */
        (Adc_ValueGroupType)0
#endif /* (STD_ON == ADC_ENABLE_LIMIT_CHECK) */
    },
    /**< @brief Hardware Unit ADC0  --  ADC_SE10 */
    {
        /**< @brief Adc physical channel */
        (Adc_ChannelType)(10U),
        /**< @brief Adc channel resolution */
        ADC_BITS_RESOLUTION_12,
        /**< @brief Adc channel sample time option */
        0U
#if (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT)
        ,
        /**< @brief Whether the channel is a differential channel */
        FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_LIMIT_CHECK)
        ,
        /**< @brief limit check enabled */
        FALSE,
        /**< @brief range for limit check */
        (Adc_ChannelRangeSelectType)ADC_RANGE_ALWAYS,
        /**< @brief high limit value */
        (Adc_ValueGroupType)0,
        /**< @brief low limit value */
        (Adc_ValueGroupType)0
#endif /* (STD_ON == ADC_ENABLE_LIMIT_CHECK) */
    },
    /**< @brief Hardware Unit ADC0  --  ADC_SE25 */
    {
        /**< @brief Adc physical channel */
        (Adc_ChannelType)(25U),
        /**< @brief Adc channel resolution */
        ADC_BITS_RESOLUTION_12,
        /**< @brief Adc channel sample time option */
        0U
#if (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT)
        ,
        /**< @brief Whether the channel is a differential channel */
        FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_LIMIT_CHECK)
        ,
        /**< @brief limit check enabled */
        FALSE,
        /**< @brief range for limit check */
        (Adc_ChannelRangeSelectType)ADC_RANGE_ALWAYS,
        /**< @brief high limit value */
        (Adc_ValueGroupType)0,
        /**< @brief low limit value */
        (Adc_ValueGroupType)0
#endif /* (STD_ON == ADC_ENABLE_LIMIT_CHECK) */
    },
    /**< @brief Hardware Unit ADC0  --  ADC_SE28 */
    {
        /**< @brief Adc physical channel */
        (Adc_ChannelType)(28U),
        /**< @brief Adc channel resolution */
        ADC_BITS_RESOLUTION_12,
        /**< @brief Adc channel sample time option */
        0U
#if (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT)
        ,
        /**< @brief Whether the channel is a differential channel */
        FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_LIMIT_CHECK)
        ,
        /**< @brief limit check enabled */
        FALSE,
        /**< @brief range for limit check */
        (Adc_ChannelRangeSelectType)ADC_RANGE_ALWAYS,
        /**< @brief high limit value */
        (Adc_ValueGroupType)0,
        /**< @brief low limit value */
        (Adc_ValueGroupType)0
#endif /* (STD_ON == ADC_ENABLE_LIMIT_CHECK) */
    }
};
/**
 * @brief          Definition of channels on ADC Hardware unit for configuration.
 * @details        Array of Adc channels defined on ADC1
 */
ADC_DATA_SECTION static const Adc_ChannelConfigurationType Adc_ChannelsCfg_ADC1[] =
{
    /**< @brief Hardware Unit ADC1  --  ADC_SE1 */
    {
        /**< @brief Adc physical channel */
        (Adc_ChannelType)(1U),
        /**< @brief Adc channel resolution */
        ADC_BITS_RESOLUTION_12,
        /**< @brief Adc channel sample time option */
        0U
#if (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT)
        ,
        /**< @brief Whether the channel is a differential channel */
        FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_LIMIT_CHECK)
        ,
        /**< @brief limit check enabled */
        FALSE,
        /**< @brief range for limit check */
        (Adc_ChannelRangeSelectType)ADC_RANGE_ALWAYS,
        /**< @brief high limit value */
        (Adc_ValueGroupType)0,
        /**< @brief low limit value */
        (Adc_ValueGroupType)0
#endif /* (STD_ON == ADC_ENABLE_LIMIT_CHECK) */
    },
    /**< @brief Hardware Unit ADC1  --  ADC_SE5 */
    {
        /**< @brief Adc physical channel */
        (Adc_ChannelType)(5U),
        /**< @brief Adc channel resolution */
        ADC_BITS_RESOLUTION_12,
        /**< @brief Adc channel sample time option */
        0U
#if (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT)
        ,
        /**< @brief Whether the channel is a differential channel */
        FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_LIMIT_CHECK)
        ,
        /**< @brief limit check enabled */
        FALSE,
        /**< @brief range for limit check */
        (Adc_ChannelRangeSelectType)ADC_RANGE_ALWAYS,
        /**< @brief high limit value */
        (Adc_ValueGroupType)0,
        /**< @brief low limit value */
        (Adc_ValueGroupType)0
#endif /* (STD_ON == ADC_ENABLE_LIMIT_CHECK) */
    },
    /**< @brief Hardware Unit ADC1  --  ADC_SE4 */
    {
        /**< @brief Adc physical channel */
        (Adc_ChannelType)(4U),
        /**< @brief Adc channel resolution */
        ADC_BITS_RESOLUTION_12,
        /**< @brief Adc channel sample time option */
        0U
#if (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT)
        ,
        /**< @brief Whether the channel is a differential channel */
        FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_LIMIT_CHECK)
        ,
        /**< @brief limit check enabled */
        FALSE,
        /**< @brief range for limit check */
        (Adc_ChannelRangeSelectType)ADC_RANGE_ALWAYS,
        /**< @brief high limit value */
        (Adc_ValueGroupType)0,
        /**< @brief low limit value */
        (Adc_ValueGroupType)0
#endif /* (STD_ON == ADC_ENABLE_LIMIT_CHECK) */
    },
    /**< @brief Hardware Unit ADC1  --  ADC_SE12 */
    {
        /**< @brief Adc physical channel */
        (Adc_ChannelType)(12U),
        /**< @brief Adc channel resolution */
        ADC_BITS_RESOLUTION_12,
        /**< @brief Adc channel sample time option */
        0U
#if (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT)
        ,
        /**< @brief Whether the channel is a differential channel */
        FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_LIMIT_CHECK)
        ,
        /**< @brief limit check enabled */
        FALSE,
        /**< @brief range for limit check */
        (Adc_ChannelRangeSelectType)ADC_RANGE_ALWAYS,
        /**< @brief high limit value */
        (Adc_ValueGroupType)0,
        /**< @brief low limit value */
        (Adc_ValueGroupType)0
#endif /* (STD_ON == ADC_ENABLE_LIMIT_CHECK) */
    },
    /**< @brief Hardware Unit ADC1  --  ADC_SE14 */
    {
        /**< @brief Adc physical channel */
        (Adc_ChannelType)(14U),
        /**< @brief Adc channel resolution */
        ADC_BITS_RESOLUTION_12,
        /**< @brief Adc channel sample time option */
        0U
#if (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT)
        ,
        /**< @brief Whether the channel is a differential channel */
        FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_LIMIT_CHECK)
        ,
        /**< @brief limit check enabled */
        FALSE,
        /**< @brief range for limit check */
        (Adc_ChannelRangeSelectType)ADC_RANGE_ALWAYS,
        /**< @brief high limit value */
        (Adc_ValueGroupType)0,
        /**< @brief low limit value */
        (Adc_ValueGroupType)0
#endif /* (STD_ON == ADC_ENABLE_LIMIT_CHECK) */
    }
};


/**
 * @brief          Definition of ADC groups in ADC0
 */
ADC_DATA_SECTION static const Adc_GroupType Adc_HwGroupsCfg_0[] =
{
    0,
    1
};

/**
 * @brief          Definition of ADC groups in ADC1
 */
ADC_DATA_SECTION static const Adc_GroupType Adc_HwGroupsCfg_1[] =
{
    2,
    3
};



/**
 * @brief          Definition of ADC Hw units for configuration.
 */
ADC_DATA_SECTION static const Adc_HwUnitConfigurationType Adc_HwUnitCfg[] =
{
    /**< @brief Hardware Unit ADC0 */
    {
        /**< @brief Hardware unit logical Id */
        (Adc_HwUnitType)0,
        /**< @brief Hardware uint type */
        ADC_INSTANCE_TYPE_SARADC,
        /**< @brief Hardware unit id */
        (Adc_HwUnitType)0,
        /**< @brief Use Ptimer with the hardware unit */
        (boolean)FALSE,
        /**< @brief Main configuration of CFG1 registers */
        ADC_CFG1_DMAEN(FALSE) |
#if (STD_ON == ADC_HWGROUP_DMA_SUPPORT)
        /* Sequence Group Mode DMA configurations */
        ADC_CFG1_SGDMAEN(FALSE) |
        ADC_CFG1_SGDMA_SEL(0U) |
#endif /* (STD_ON == ADC_HWGROUP_DMA_SUPPORT) */
        /* Conversion Mode Selection */
        ADC_CFG1_RES(ADC_BITS_RESOLUTION_12) |
        /* Data Align Selection */
        ADC_CFG1_ALIGN(0U) |
        ADC_CFG1_TRIGMODE(ADC_TRIGMODE_RISING_EDGE) |
        ADC_CFG1_TRIGSRC(ADC_TRIGSRC_LATCH_UNIT) |
        ADC_CFG1_WAIT(FALSE) |
        ADC_CFG1_SEQ_MOD(ADC_SEQMODE_SINGLE) |
        ADC_CFG1_SEQ_LEN(0U) |
#if (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT)
        ADC_CFG1_SEQGP_EN(TRUE) |
#endif
        /* Old data is preserved when overrun occurs */
        ADC_CFG1_OVRMOD(FALSE),
        /** Main configuration of CFG2 registers */
        /* ADC Startup Counter */
        ADC_CFG2_STCNT(160U) |
        /** Voltage Reference Selection */
        ADC_CFG2_REF_EXT(ADC_REF_INTERNAL) |
        /* Hardware average enable */
        ADC_CFG2_AVG_EN(FALSE) |
        /** Hardware average select */
        ADC_CFG2_AVG_LEN(ADC_AVERAGE_4) |
#if (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT)
#if (STD_ON == ADC_SEQUENCE_INJECTION_SUPPORT)
        /* Sequence group injection configuration */
        ADC_CFG2_SEQ_INJTEN(FALSE) |
#endif /* (STD_ON == ADC_SEQUENCE_INJECTION_SUPPORT) */
        /* Sequence group priority configuration */
        ADC_CFG2_TRG_PRI(ADC_SEQ_PRIORITY_ROUND_ROBIN) |
#endif /* (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT) */
        ADC_CFG2_FWMARK(0U),
        /* Sample time options */
        ADC_SMPR_SMP_OPT0(10U) |
        ADC_SMPR_SMP_OPT1(8U) |
        ADC_SMPR_SMP_OPT2(32U) |
        ADC_SMPR_SMP_OPT3(128U),
        /** Main configuration of INT_ENABLE registers */
        ADC_INT_ENABLE_ADRDYIE(FALSE) |
        ADC_INT_ENABLE_EOSMPIE(FALSE) |
        ADC_INT_ENABLE_EOCIE(FALSE) |
        ADC_INT_ENABLE_EOSEQIE(FALSE) |
        ADC_INT_ENABLE_OVRIE(FALSE) |
        ADC_INT_ENABLE_ACMP_IE(FALSE) |
        ADC_INT_ENABLE_FIFO_RDY_IE(FALSE),
#if (ADC_PRESCALER_CONF_FEATURE == STD_ON)
        0U,
#endif /* ADC_PRESCALER_CONF_FEATURE == STD_ON */
        /** Adc bit resolution */
        ADC_BITS_RESOLUTION_12,
        /** Adc channel pre-define array */
        Adc_ChannelsCfg_ADC0
#if (STD_ON == ADC_DMA_SUPPORT)
        ,
        /**< @brief Whether the Adc unit has a valid DMA channel */
        (boolean)FALSE,
        /**< @brief DMA instance associated with the ADC instance */
        0U,
        /**< @brief DMA channel associated with the ADC instance */
        0U
#if ((ADC_ENABLE_HWGROUP_SUPPORT == STD_ON) && (ADC_HWGROUP_DMA_SUPPORT == STD_ON))
        ,
        /**< @brief The group which enables Dma when use HwGroup */
        0U
#endif /* ADC_ENABLE_HWGROUP_SUPPORT == STD_ON && ADC_HWGROUP_DMA_SUPPORT == STD_ON */
#endif /* STD_ON == ADC_DMA_SUPPORT */
#if (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT)
        ,
        /**< @brief Whether the ADC unit uses hardware group */
        TRUE,
        /**< @brief Hardware groups defined in the ADC unit */
        2,
        /**< @brief Groups defined in the ADC unit */
        Adc_HwGroupsCfg_0
#endif
#if (ADC_ENABLE_PTIMER_SUPPORT == STD_ON)
        ,
        /** Ptimer Clock Settings */
        PTIMER_STATUS_CTRL_PRESCALER(PTIMER_PRE_DIVIDE_BY_1) |
        PTIMER_STATUS_CTRL_MULT(PTIMER_PRE_DIVIDER_MULT_BY_1) |
        PTIMER_STATUS_CTRL_SERR_INTEN(FALSE) |
        PTIMER_STATUS_CTRL_LDMODE(PTIMER_LOAD_VAL_IMMEDIATELY)
#endif
#if (defined(ADC_UNIT_0_PTIMER_ERR_ISR_USED) || defined(ADC_UNIT_1_PTIMER_ERR_ISR_USED) || \
     defined(ADC_UNIT_2_PTIMER_ERR_ISR_USED) || defined(ADC_UNIT_3_PTIMER_ERR_ISR_USED))
        ,
        /**< @brief Ptimer error notification function */
        NULL_PTR
#endif /* (defined(ADC_UNIT_0_PTIMER_ERR_ISR_USED) || defined(ADC_UNIT_1_PTIMER_ERR_ISR_USED) ... ) */
    },
    /**< @brief Hardware Unit ADC1 */
    {
        /**< @brief Hardware unit logical Id */
        (Adc_HwUnitType)1,
        /**< @brief Hardware uint type */
        ADC_INSTANCE_TYPE_SARADC,
        /**< @brief Hardware unit id */
        (Adc_HwUnitType)1,
        /**< @brief Use Ptimer with the hardware unit */
        (boolean)FALSE,
        /**< @brief Main configuration of CFG1 registers */
        ADC_CFG1_DMAEN(FALSE) |
#if (STD_ON == ADC_HWGROUP_DMA_SUPPORT)
        /* Sequence Group Mode DMA configurations */
        ADC_CFG1_SGDMAEN(FALSE) |
        ADC_CFG1_SGDMA_SEL(0U) |
#endif /* (STD_ON == ADC_HWGROUP_DMA_SUPPORT) */
        /* Conversion Mode Selection */
        ADC_CFG1_RES(ADC_BITS_RESOLUTION_12) |
        /* Data Align Selection */
        ADC_CFG1_ALIGN(0U) |
        ADC_CFG1_TRIGMODE(ADC_TRIGMODE_RISING_EDGE) |
        ADC_CFG1_TRIGSRC(ADC_TRIGSRC_LATCH_UNIT) |
        ADC_CFG1_WAIT(FALSE) |
        ADC_CFG1_SEQ_MOD(ADC_SEQMODE_SINGLE) |
        ADC_CFG1_SEQ_LEN(0U) |
#if (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT)
        ADC_CFG1_SEQGP_EN(TRUE) |
#endif
        /* Old data is preserved when overrun occurs */
        ADC_CFG1_OVRMOD(FALSE),
        /** Main configuration of CFG2 registers */
        /* ADC Startup Counter */
        ADC_CFG2_STCNT(160U) |
        /** Voltage Reference Selection */
        ADC_CFG2_REF_EXT(ADC_REF_INTERNAL) |
        /* Hardware average enable */
        ADC_CFG2_AVG_EN(FALSE) |
        /** Hardware average select */
        ADC_CFG2_AVG_LEN(ADC_AVERAGE_4) |
#if (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT)
#if (STD_ON == ADC_SEQUENCE_INJECTION_SUPPORT)
        /* Sequence group injection configuration */
        ADC_CFG2_SEQ_INJTEN(FALSE) |
#endif /* (STD_ON == ADC_SEQUENCE_INJECTION_SUPPORT) */
        /* Sequence group priority configuration */
        ADC_CFG2_TRG_PRI(ADC_SEQ_PRIORITY_ROUND_ROBIN) |
#endif /* (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT) */
        ADC_CFG2_FWMARK(0U),
        /* Sample time options */
        ADC_SMPR_SMP_OPT0(10U) |
        ADC_SMPR_SMP_OPT1(8U) |
        ADC_SMPR_SMP_OPT2(32U) |
        ADC_SMPR_SMP_OPT3(128U),
        /** Main configuration of INT_ENABLE registers */
        ADC_INT_ENABLE_ADRDYIE(FALSE) |
        ADC_INT_ENABLE_EOSMPIE(FALSE) |
        ADC_INT_ENABLE_EOCIE(FALSE) |
        ADC_INT_ENABLE_EOSEQIE(FALSE) |
        ADC_INT_ENABLE_OVRIE(FALSE) |
        ADC_INT_ENABLE_ACMP_IE(FALSE) |
        ADC_INT_ENABLE_FIFO_RDY_IE(FALSE),
#if (ADC_PRESCALER_CONF_FEATURE == STD_ON)
        0U,
#endif /* ADC_PRESCALER_CONF_FEATURE == STD_ON */
        /** Adc bit resolution */
        ADC_BITS_RESOLUTION_12,
        /** Adc channel pre-define array */
        Adc_ChannelsCfg_ADC1
#if (STD_ON == ADC_DMA_SUPPORT)
        ,
        /**< @brief Whether the Adc unit has a valid DMA channel */
        (boolean)FALSE,
        /**< @brief DMA instance associated with the ADC instance */
        0U,
        /**< @brief DMA channel associated with the ADC instance */
        0U
#if ((ADC_ENABLE_HWGROUP_SUPPORT == STD_ON) && (ADC_HWGROUP_DMA_SUPPORT == STD_ON))
        ,
        /**< @brief The group which enables Dma when use HwGroup */
        0U
#endif /* ADC_ENABLE_HWGROUP_SUPPORT == STD_ON && ADC_HWGROUP_DMA_SUPPORT == STD_ON */
#endif /* STD_ON == ADC_DMA_SUPPORT */
#if (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT)
        ,
        /**< @brief Whether the ADC unit uses hardware group */
        TRUE,
        /**< @brief Hardware groups defined in the ADC unit */
        2,
        /**< @brief Groups defined in the ADC unit */
        Adc_HwGroupsCfg_1
#endif
#if (ADC_ENABLE_PTIMER_SUPPORT == STD_ON)
        ,
        /** Ptimer Clock Settings */
        PTIMER_STATUS_CTRL_PRESCALER(PTIMER_PRE_DIVIDE_BY_1) |
        PTIMER_STATUS_CTRL_MULT(PTIMER_PRE_DIVIDER_MULT_BY_1) |
        PTIMER_STATUS_CTRL_SERR_INTEN(FALSE) |
        PTIMER_STATUS_CTRL_LDMODE(PTIMER_LOAD_VAL_IMMEDIATELY)
#endif
#if (defined(ADC_UNIT_0_PTIMER_ERR_ISR_USED) || defined(ADC_UNIT_1_PTIMER_ERR_ISR_USED) || \
     defined(ADC_UNIT_2_PTIMER_ERR_ISR_USED) || defined(ADC_UNIT_3_PTIMER_ERR_ISR_USED))
        ,
        /**< @brief Ptimer error notification function */
        NULL_PTR
#endif /* (defined(ADC_UNIT_0_PTIMER_ERR_ISR_USED) || defined(ADC_UNIT_1_PTIMER_ERR_ISR_USED) ... ) */
    }
};


/**
 * @brief          Definition of ADC Hw units for configuration.
 */
ADC_DATA_SECTION static const Adc_HwUnitConfigurationType *const Adc_HwUnitCfgPtr[] =
{
    /**< @brief Hardware Unit ADC0 */
    &Adc_HwUnitCfg[0],
    /**< @brief Hardware Unit ADC1 */
    &Adc_HwUnitCfg[1]
};



/**
 * @brief          Definition of all ADC groups for configuration.
 */
ADC_DATA_SECTION static const Adc_GroupConfigurationType Adc_GroupsCfg[] =
{
    /**< @brief Group0 -- Hardware Unit ADC0 */
    {
        /**< @brief Adc group id */
        (Adc_GroupType)0,
        /**< @brief Hardware unit logical Id */
        (Adc_HwUnitType)0,
        /**< @brief Core Id of the Adc group */
        (uint8)0U,
        /**< @brief Access mode */
        ADC_ACCESS_MODE_SINGLE,
        /**< @brief Conversion mode */
        ADC_CONV_MODE_ONESHOT,
#if (ADC_PRIORITY_IMPLEMENTATION != ADC_PRIORITY_NONE)
        /**< @brief Priority configured */
        (Adc_GroupPriorityType)(0U),
#endif
        /**< @brief Replacement mode */
        ADC_GROUP_REPL_ABORT_RESTART,
        /**< @brief Trigger source configured */
        ADC_TRIGG_SRC_HW,
#if (STD_ON == ADC_HW_TRIGGER_API)
        /**< @brief Hardware trigger signal */
        ADC_HW_TRIG_FALLING_EDGE,
#endif /* (STD_ON==ADC_HW_TRIGGER_API) */
        /**< @brief Adc result data transfer type */
        ADC_TRANSFER_TYPE_INTERRUPT,
#if (STD_ON == ADC_GRP_NOTIF_CAPABILITY)
        /**< @brief Notification function */
        &IoHwAb_Adc_Notification_Adc0HW,
#endif /* (STD_ON == ADC_GRP_NOTIF_CAPABILITY) */
        /**< @brief Group Streaming Buffer Mode */
        ADC_STREAM_BUFFER_LINEAR,
        /**< @brief Number of streaming samples */
        (Adc_StreamNumSampleType)(1),
        /**< @brief Channels assigned to the group*/
        Adc_Group0_Assignment_0,
        /**< @brief Channel Delays assigned to the group*/
        NULL_PTR,
        /**< @brief Number of channels in the group*/
        (Adc_ChannelIndexType)ADC_CFGSET_GROUP_0_CHANNELS,
        /**< @brief Enables or Disables the ADC Back to Back configuration for Group channels */
        (boolean)TRUE
#if ((STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) && (STD_OFF == ADC_MIXED_DIFF_CHANNEL_SUPPORT))
        ,
        /**< @brief Whether the group is a group for differential channels */
        (boolean)FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) && (STD_OFF == ADC_MIXED_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT)
        ,
        /**< @brief Whether the group is a hardware group */
        (boolean)TRUE,
        /**< @brief The hardware index of the group in the Adc Unit */
        (uint8)0U,
        /**< @brief the start channel index of the group */
        (Adc_ChannelIndexType)0U,
        /**< @brief the software trigger channel of the group if triggered by software */
        (uint8)0U
#endif /* STD_ON == ADC_ENABLE_HWGROUP_SUPPORT */
#if (STD_OFF == ADC_SET_ADC_HARDWARE_AVERAGE_ONCE)
        ,
        /**< @brief Group Hardware Average Settings */
        (boolean)FALSE,
        ADC_AVERAGE_4
#endif /* STD_OFF == ADC_SET_ADC_CONV_TIME_ONCE */
#if (STD_ON == ADC_ENABLE_PTIMER_SUPPORT)
        ,
        /**< @brief Use Ptimer with the Adc group */
        (boolean)FALSE,
#if (STD_ON == ADC_CFG3_SUPPORT)
        /**< @brief Select the CoCo signal to TrgSel */
        (Adc_ChannelIndexType)0U,
#endif /* STD_ON == ADC_CFG3_SUPPORT */
        /**< @brief Enables or Disables the ADC pre-trigger delay configuration for each Group Channel */
        (boolean)FALSE,
        (uint16)0,
        /**< @brief Do not use Ptimer period for continuous mode */
        (boolean)FALSE,
        /**< @brief The Ptimer period for continuous mode */
        (uint16)0U
#endif /* STD_ON == ADC_ENABLE_PTIMER_SUPPORT */
    },
    /**< @brief Group1 -- Hardware Unit ADC0 */
    {
        /**< @brief Adc group id */
        (Adc_GroupType)1,
        /**< @brief Hardware unit logical Id */
        (Adc_HwUnitType)0,
        /**< @brief Core Id of the Adc group */
        (uint8)0U,
        /**< @brief Access mode */
        ADC_ACCESS_MODE_SINGLE,
        /**< @brief Conversion mode */
        ADC_CONV_MODE_ONESHOT,
#if (ADC_PRIORITY_IMPLEMENTATION != ADC_PRIORITY_NONE)
        /**< @brief Priority configured */
        (Adc_GroupPriorityType)(0U),
#endif
        /**< @brief Replacement mode */
        ADC_GROUP_REPL_ABORT_RESTART,
        /**< @brief Trigger source configured */
        ADC_TRIGG_SRC_HW,
#if (STD_ON == ADC_HW_TRIGGER_API)
        /**< @brief Hardware trigger signal */
        ADC_HW_TRIG_RISING_EDGE,
#endif /* (STD_ON==ADC_HW_TRIGGER_API) */
        /**< @brief Adc result data transfer type */
        ADC_TRANSFER_TYPE_INTERRUPT,
#if (STD_ON == ADC_GRP_NOTIF_CAPABILITY)
        /**< @brief Notification function */
        &IoHwAb_Adc_Notification_Adc0SW,
#endif /* (STD_ON == ADC_GRP_NOTIF_CAPABILITY) */
        /**< @brief Group Streaming Buffer Mode */
        ADC_STREAM_BUFFER_LINEAR,
        /**< @brief Number of streaming samples */
        (Adc_StreamNumSampleType)(1),
        /**< @brief Channels assigned to the group*/
        Adc_Group1_Assignment_0,
        /**< @brief Channel Delays assigned to the group*/
        NULL_PTR,
        /**< @brief Number of channels in the group*/
        (Adc_ChannelIndexType)ADC_CFGSET_GROUP_1_CHANNELS,
        /**< @brief Enables or Disables the ADC Back to Back configuration for Group channels */
        (boolean)TRUE
#if ((STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) && (STD_OFF == ADC_MIXED_DIFF_CHANNEL_SUPPORT))
        ,
        /**< @brief Whether the group is a group for differential channels */
        (boolean)FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) && (STD_OFF == ADC_MIXED_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT)
        ,
        /**< @brief Whether the group is a hardware group */
        (boolean)TRUE,
        /**< @brief The hardware index of the group in the Adc Unit */
        (uint8)1U,
        /**< @brief the start channel index of the group */
        (Adc_ChannelIndexType)3U,
        /**< @brief the software trigger channel of the group if triggered by software */
        (uint8)0U
#endif /* STD_ON == ADC_ENABLE_HWGROUP_SUPPORT */
#if (STD_OFF == ADC_SET_ADC_HARDWARE_AVERAGE_ONCE)
        ,
        /**< @brief Group Hardware Average Settings */
        (boolean)FALSE,
        ADC_AVERAGE_4
#endif /* STD_OFF == ADC_SET_ADC_CONV_TIME_ONCE */
#if (STD_ON == ADC_ENABLE_PTIMER_SUPPORT)
        ,
        /**< @brief Use Ptimer with the Adc group */
        (boolean)FALSE,
#if (STD_ON == ADC_CFG3_SUPPORT)
        /**< @brief Select the CoCo signal to TrgSel */
        (Adc_ChannelIndexType)0U,
#endif /* STD_ON == ADC_CFG3_SUPPORT */
        /**< @brief Enables or Disables the ADC pre-trigger delay configuration for each Group Channel */
        (boolean)FALSE,
        (uint16)0,
        /**< @brief Do not use Ptimer period for continuous mode */
        (boolean)FALSE,
        /**< @brief The Ptimer period for continuous mode */
        (uint16)0U
#endif /* STD_ON == ADC_ENABLE_PTIMER_SUPPORT */
    },
    /**< @brief Group2 -- Hardware Unit ADC1 */
    {
        /**< @brief Adc group id */
        (Adc_GroupType)2,
        /**< @brief Hardware unit logical Id */
        (Adc_HwUnitType)1,
        /**< @brief Core Id of the Adc group */
        (uint8)0U,
        /**< @brief Access mode */
        ADC_ACCESS_MODE_SINGLE,
        /**< @brief Conversion mode */
        ADC_CONV_MODE_ONESHOT,
#if (ADC_PRIORITY_IMPLEMENTATION != ADC_PRIORITY_NONE)
        /**< @brief Priority configured */
        (Adc_GroupPriorityType)(0U),
#endif
        /**< @brief Replacement mode */
        ADC_GROUP_REPL_ABORT_RESTART,
        /**< @brief Trigger source configured */
        ADC_TRIGG_SRC_HW,
#if (STD_ON == ADC_HW_TRIGGER_API)
        /**< @brief Hardware trigger signal */
        ADC_HW_TRIG_FALLING_EDGE,
#endif /* (STD_ON==ADC_HW_TRIGGER_API) */
        /**< @brief Adc result data transfer type */
        ADC_TRANSFER_TYPE_INTERRUPT,
#if (STD_ON == ADC_GRP_NOTIF_CAPABILITY)
        /**< @brief Notification function */
        &IoHwAb_Adc_Notification_Adc1HW,
#endif /* (STD_ON == ADC_GRP_NOTIF_CAPABILITY) */
        /**< @brief Group Streaming Buffer Mode */
        ADC_STREAM_BUFFER_LINEAR,
        /**< @brief Number of streaming samples */
        (Adc_StreamNumSampleType)(1),
        /**< @brief Channels assigned to the group*/
        Adc_Group2_Assignment_1,
        /**< @brief Channel Delays assigned to the group*/
        NULL_PTR,
        /**< @brief Number of channels in the group*/
        (Adc_ChannelIndexType)ADC_CFGSET_GROUP_2_CHANNELS,
        /**< @brief Enables or Disables the ADC Back to Back configuration for Group channels */
        (boolean)TRUE
#if ((STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) && (STD_OFF == ADC_MIXED_DIFF_CHANNEL_SUPPORT))
        ,
        /**< @brief Whether the group is a group for differential channels */
        (boolean)FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) && (STD_OFF == ADC_MIXED_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT)
        ,
        /**< @brief Whether the group is a hardware group */
        (boolean)TRUE,
        /**< @brief The hardware index of the group in the Adc Unit */
        (uint8)0U,
        /**< @brief the start channel index of the group */
        (Adc_ChannelIndexType)0U,
        /**< @brief the software trigger channel of the group if triggered by software */
        (uint8)0U
#endif /* STD_ON == ADC_ENABLE_HWGROUP_SUPPORT */
#if (STD_OFF == ADC_SET_ADC_HARDWARE_AVERAGE_ONCE)
        ,
        /**< @brief Group Hardware Average Settings */
        (boolean)FALSE,
        ADC_AVERAGE_4
#endif /* STD_OFF == ADC_SET_ADC_CONV_TIME_ONCE */
#if (STD_ON == ADC_ENABLE_PTIMER_SUPPORT)
        ,
        /**< @brief Use Ptimer with the Adc group */
        (boolean)FALSE,
#if (STD_ON == ADC_CFG3_SUPPORT)
        /**< @brief Select the CoCo signal to TrgSel */
        (Adc_ChannelIndexType)0U,
#endif /* STD_ON == ADC_CFG3_SUPPORT */
        /**< @brief Enables or Disables the ADC pre-trigger delay configuration for each Group Channel */
        (boolean)FALSE,
        (uint16)0,
        /**< @brief Do not use Ptimer period for continuous mode */
        (boolean)FALSE,
        /**< @brief The Ptimer period for continuous mode */
        (uint16)0U
#endif /* STD_ON == ADC_ENABLE_PTIMER_SUPPORT */
    },
    /**< @brief Group3 -- Hardware Unit ADC1 */
    {
        /**< @brief Adc group id */
        (Adc_GroupType)3,
        /**< @brief Hardware unit logical Id */
        (Adc_HwUnitType)1,
        /**< @brief Core Id of the Adc group */
        (uint8)0U,
        /**< @brief Access mode */
        ADC_ACCESS_MODE_SINGLE,
        /**< @brief Conversion mode */
        ADC_CONV_MODE_ONESHOT,
#if (ADC_PRIORITY_IMPLEMENTATION != ADC_PRIORITY_NONE)
        /**< @brief Priority configured */
        (Adc_GroupPriorityType)(0U),
#endif
        /**< @brief Replacement mode */
        ADC_GROUP_REPL_ABORT_RESTART,
        /**< @brief Trigger source configured */
        ADC_TRIGG_SRC_HW,
#if (STD_ON == ADC_HW_TRIGGER_API)
        /**< @brief Hardware trigger signal */
        ADC_HW_TRIG_RISING_EDGE,
#endif /* (STD_ON==ADC_HW_TRIGGER_API) */
        /**< @brief Adc result data transfer type */
        ADC_TRANSFER_TYPE_INTERRUPT,
#if (STD_ON == ADC_GRP_NOTIF_CAPABILITY)
        /**< @brief Notification function */
        &IoHwAb_Adc_Notification_Adc1SW,
#endif /* (STD_ON == ADC_GRP_NOTIF_CAPABILITY) */
        /**< @brief Group Streaming Buffer Mode */
        ADC_STREAM_BUFFER_LINEAR,
        /**< @brief Number of streaming samples */
        (Adc_StreamNumSampleType)(1),
        /**< @brief Channels assigned to the group*/
        Adc_Group3_Assignment_1,
        /**< @brief Channel Delays assigned to the group*/
        NULL_PTR,
        /**< @brief Number of channels in the group*/
        (Adc_ChannelIndexType)ADC_CFGSET_GROUP_3_CHANNELS,
        /**< @brief Enables or Disables the ADC Back to Back configuration for Group channels */
        (boolean)TRUE
#if ((STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) && (STD_OFF == ADC_MIXED_DIFF_CHANNEL_SUPPORT))
        ,
        /**< @brief Whether the group is a group for differential channels */
        (boolean)FALSE
#endif /* (STD_ON == ADC_ENABLE_DIFF_CHANNEL_SUPPORT) && (STD_OFF == ADC_MIXED_DIFF_CHANNEL_SUPPORT) */
#if (STD_ON == ADC_ENABLE_HWGROUP_SUPPORT)
        ,
        /**< @brief Whether the group is a hardware group */
        (boolean)TRUE,
        /**< @brief The hardware index of the group in the Adc Unit */
        (uint8)1U,
        /**< @brief the start channel index of the group */
        (Adc_ChannelIndexType)4U,
        /**< @brief the software trigger channel of the group if triggered by software */
        (uint8)0U
#endif /* STD_ON == ADC_ENABLE_HWGROUP_SUPPORT */
#if (STD_OFF == ADC_SET_ADC_HARDWARE_AVERAGE_ONCE)
        ,
        /**< @brief Group Hardware Average Settings */
        (boolean)FALSE,
        ADC_AVERAGE_4
#endif /* STD_OFF == ADC_SET_ADC_CONV_TIME_ONCE */
#if (STD_ON == ADC_ENABLE_PTIMER_SUPPORT)
        ,
        /**< @brief Use Ptimer with the Adc group */
        (boolean)FALSE,
#if (STD_ON == ADC_CFG3_SUPPORT)
        /**< @brief Select the CoCo signal to TrgSel */
        (Adc_ChannelIndexType)0U,
#endif /* STD_ON == ADC_CFG3_SUPPORT */
        /**< @brief Enables or Disables the ADC pre-trigger delay configuration for each Group Channel */
        (boolean)FALSE,
        (uint16)0,
        /**< @brief Do not use Ptimer period for continuous mode */
        (boolean)FALSE,
        /**< @brief The Ptimer period for continuous mode */
        (uint16)0U
#endif /* STD_ON == ADC_ENABLE_PTIMER_SUPPORT */
    }
};


/**
 * @brief          Definition of all ADC groups for configuration.
 */
ADC_DATA_SECTION static const Adc_GroupConfigurationType *const Adc_GroupCfgPtr[] =
{
    /**< @brief Group0 -- Hardware Unit ADC0 */
    &Adc_GroupsCfg[0],
    /**< @brief Group1 -- Hardware Unit ADC0 */
    &Adc_GroupsCfg[1],
    /**< @brief Group2 -- Hardware Unit ADC1 */
    &Adc_GroupsCfg[2],
    /**< @brief Group3 -- Hardware Unit ADC1 */
    &Adc_GroupsCfg[3]
};




/**
 * @brief          Hardware Unit index to logical unit mapping configuration.
 */
ADC_DATA_SECTION static const Adc_HwUnitType Adc_SarAdcIndexCfg[] =
{
    /* ADC0 parameters are defined at Adc_HwUnitCfg[0] */
    0U,
    /* ADC1 parameters are defined at Adc_HwUnitCfg[1] */
    1U
};


#define ADC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Adc_MemMap.h"

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
#define ADC_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Adc_MemMap.h"

/**
 * @brief          ADC driver Configuration structure.
 */
ADC_DATA_SECTION const Adc_ConfigType Adc_Config =
{
    /**< @brief Hw unit configurations */
    Adc_HwUnitCfg,
    /**< @brief Pointer to Hw unit configurations */
    Adc_HwUnitCfgPtr,
    /**< @brief Adc group configurations */
    Adc_GroupsCfg,
    /**< @brief Pointer to group configurations */
    Adc_GroupCfgPtr,
    /**< @brief SAR ADC unit index to logical unit map */
    Adc_SarAdcIndexCfg,
    /**< @brief number of the maximum hardware units in the current configuration */
    (Adc_HwUnitType)ADC_HW_UNITS,
    /**< @brief total number of groups */
    (Adc_GroupType)ADC_GROUPS,
#if (STD_ON == ADC_ENABLE_TMU_SUPPORT)
    /**< @brief pointer to Tmu Hw unit configurations */
    NULL_PTR,
    /**< @brief Total number of used Tmu hardware units */
    (uint8)0U,
#endif /* STD_ON == ADC_ENABLE_TMU_SUPPORT */
    /**< @brief CoreId of the configuration */
    0U
};




#define ADC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Adc_MemMap.h"

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

