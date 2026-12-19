/**
*   @file    Dio_Cfg.c
*   @version 1.4.1
*
*   @brief   AUTOSAR Dio - Pre-Compile configurations for DIO driver.
*   @details Pre-Compile configuration file for DIO driver.
*
*   @addtogroup DIO
*   @{
*/
/*==================================================================================================
*   PERIPHERAL           : DIO
*   PLATFORM             : Flagchip FC7300
*   AUTOSAR VERSION      : 4.6.0
*   AUTOSAR REVISION     : ASR_REL_4_6_0
*   SOFTWARE VERSION     : 1.4.1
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
*   0.1.0       14/07/2021    QXW0071       N/A          DIO Initial Version
*   0.2.0       27/09/2023    QXW0105       N/A          DIO Support Multi-Core
*   0.3.0       20/10/2023    QXW0105       N/A          N/A
*   0.4.0       20/11/2023    QXW0105       N/A          optimize code
==================================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif

/*=================================================================================================
*                                        INCLUDE FILES
=================================================================================================*/

#include "Dio.h"

#if (defined(DIO_PRECOMPILE_SUPPORT) || defined(DIO_LINKTIME_SUPPORT))

/*=================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
=================================================================================================*/


/*=================================================================================================
*                                       LOCAL MACROS
=================================================================================================*/


/*=================================================================================================
*                                      LOCAL CONSTANTS
=================================================================================================*/


/*=================================================================================================
*                                      LOCAL VARIABLES
=================================================================================================*/


/*=================================================================================================
*                                      GLOBAL CONSTANTS
=================================================================================================*/

#define DIO_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "Dio_MemMap.h"

/**
* @brief
* @details
*
* @api
*/
/* PRQA S 3408, 1504,0684,0777,0779,1037 EOF
 *#Misra-C:2012 Rule-8.4 A compatible declaration shall be visible when an object or function with external linkage is defined.
 *#Misra-C:2012 Rule-8.7 Functions and objects should not be defined with external linkage if they are referenced in only one translation unit.
 *#Misra-C:2012 Rule-1.1 The program shall contain no violations of the standard C syntax and constraints, and shall not exceed the implementation's translation limits.
 *#Misra-C:2012 Rule-5.1 External identifiers shall be distinct.
 *#Misra-C:2012 Rule-5.2 Identifiers declared in the same scope and name space shall be distinct.
 *Reason: it has no effect
 */
DIO_DATA_SECTION const Dio_PortLevelType Dio_u32ValidPortPins[DIO_NUM_PORTS_U16] =
{
    (Dio_PortLevelType)0x0003FFDFUL,
    (Dio_PortLevelType)0x0003FDFBUL,
    (Dio_PortLevelType)0x0003FFFFUL,
    (Dio_PortLevelType)0x00019FFFUL,
    (Dio_PortLevelType)0x0001EFFFUL
};






/**
* @brief          CoreConfiguration of channel in configuration PMIC_DIAG.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_PMIC_DIAG_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration PMIC_SAFE_OUT.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_PMIC_SAFE_OUT_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration PWM_ADC_Trigger.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_PWM_ADC_Trigger_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration MCU_nERROR.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_MCU_nERROR_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration PMIC_DEBUG.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_PMIC_DEBUG_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration MCAN0RX.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_MCAN0RX_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration MCAN0TX.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_MCAN0TX_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration DRIVER_SLEEP.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_DRIVER_SLEEP_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration IGN_FB_MCU.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_IGN_FB_MCU_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration DRIVER_PWMH1.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_DRIVER_PWMH1_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration DRIVER_PWML1.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_DRIVER_PWML1_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration DRIVER_PWMH3.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_DRIVER_PWMH3_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration DRIVER_PWML3.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_DRIVER_PWML3_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration VCTRL_MCU.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_VCTRL_MCU_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration MCU_WDTIN.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_MCU_WDTIN_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration MCAN1RX.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_MCAN1RX_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration MCAN1TX.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_MCAN1TX_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration DRIVER_PWMH2.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_DRIVER_PWMH2_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration DRIVER_PWML2.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_DRIVER_PWML2_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration PMIC_CS.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_PMIC_CS_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration PMIC_CLK.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_PMIC_CLK_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration DRIVEROUT_MCU.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_DRIVEROUT_MCU_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration DRIVER_FAULTn.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_DRIVER_FAULTn_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          CoreConfiguration of channel in configuration DioChannel_3.
*/
DIO_DATA_SECTION const uint32 DioConf_DioChannel_DioChannel_3_CoreInfo[3] = {0x0,0x0,0x0};
/**
* @brief          Data structure for configuration DioConfig.
*/
DIO_DATA_SECTION const Dio_ConfigType Dio_Config =
{
        
    NULL_PTR
    
};


/**
* @brief          List of channel groups in configuration DioConfig.
*/

DIO_DATA_SECTION const Dio_CoreConfigInfoType Dio_CoreConfigInfo[DioConf_DioChannel_CoreConfigInfo_NUM] = {
    {DioConf_DioPort_PTA, DioConf_DioChannel_PMIC_DIAG, DioConf_DioChannel_PMIC_DIAG_CoreInfo},
    {DioConf_DioPort_PTA, DioConf_DioChannel_PMIC_SAFE_OUT, DioConf_DioChannel_PMIC_SAFE_OUT_CoreInfo},
    {DioConf_DioPort_PTB, DioConf_DioChannel_PWM_ADC_Trigger, DioConf_DioChannel_PWM_ADC_Trigger_CoreInfo},
    {DioConf_DioPort_PTB, DioConf_DioChannel_MCU_nERROR, DioConf_DioChannel_MCU_nERROR_CoreInfo},
    {DioConf_DioPort_PTB, DioConf_DioChannel_PMIC_DEBUG, DioConf_DioChannel_PMIC_DEBUG_CoreInfo},
    {DioConf_DioPort_PTB, DioConf_DioChannel_MCAN0RX, DioConf_DioChannel_MCAN0RX_CoreInfo},
    {DioConf_DioPort_PTB, DioConf_DioChannel_MCAN0TX, DioConf_DioChannel_MCAN0TX_CoreInfo},
    {DioConf_DioPort_PTB, DioConf_DioChannel_DRIVER_SLEEP, DioConf_DioChannel_DRIVER_SLEEP_CoreInfo},
    {DioConf_DioPort_PTC, DioConf_DioChannel_IGN_FB_MCU, DioConf_DioChannel_IGN_FB_MCU_CoreInfo},
    {DioConf_DioPort_PTC, DioConf_DioChannel_DRIVER_PWMH1, DioConf_DioChannel_DRIVER_PWMH1_CoreInfo},
    {DioConf_DioPort_PTC, DioConf_DioChannel_DRIVER_PWML1, DioConf_DioChannel_DRIVER_PWML1_CoreInfo},
    {DioConf_DioPort_PTC, DioConf_DioChannel_DRIVER_PWMH3, DioConf_DioChannel_DRIVER_PWMH3_CoreInfo},
    {DioConf_DioPort_PTC, DioConf_DioChannel_DRIVER_PWML3, DioConf_DioChannel_DRIVER_PWML3_CoreInfo},
    {DioConf_DioPort_PTC, DioConf_DioChannel_VCTRL_MCU, DioConf_DioChannel_VCTRL_MCU_CoreInfo},
    {DioConf_DioPort_PTC, DioConf_DioChannel_MCU_WDTIN, DioConf_DioChannel_MCU_WDTIN_CoreInfo},
    {DioConf_DioPort_PTC, DioConf_DioChannel_MCAN1RX, DioConf_DioChannel_MCAN1RX_CoreInfo},
    {DioConf_DioPort_PTC, DioConf_DioChannel_MCAN1TX, DioConf_DioChannel_MCAN1TX_CoreInfo},
    {DioConf_DioPort_PTD, DioConf_DioChannel_DRIVER_PWMH2, DioConf_DioChannel_DRIVER_PWMH2_CoreInfo},
    {DioConf_DioPort_PTD, DioConf_DioChannel_DRIVER_PWML2, DioConf_DioChannel_DRIVER_PWML2_CoreInfo},
    {DioConf_DioPort_PTD, DioConf_DioChannel_PMIC_CS, DioConf_DioChannel_PMIC_CS_CoreInfo},
    {DioConf_DioPort_PTD, DioConf_DioChannel_PMIC_CLK, DioConf_DioChannel_PMIC_CLK_CoreInfo},
    {DioConf_DioPort_PTE, DioConf_DioChannel_DRIVEROUT_MCU, DioConf_DioChannel_DRIVEROUT_MCU_CoreInfo},
    {DioConf_DioPort_PTE, DioConf_DioChannel_DRIVER_FAULTn, DioConf_DioChannel_DRIVER_FAULTn_CoreInfo},
    {DioConf_DioPort_PTE, DioConf_DioChannel_DioChannel_3, DioConf_DioChannel_DioChannel_3_CoreInfo},
};




#define DIO_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "Dio_MemMap.h"

/*=================================================================================================
*                                      GLOBAL VARIABLES
=================================================================================================*/


/*=================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
=================================================================================================*/


/*=================================================================================================
*                                       LOCAL FUNCTIONS
=================================================================================================*/


/*=================================================================================================
*                                       GLOBAL FUNCTIONS
=================================================================================================*/


#endif /* (defined(DIO_PRECOMPILE_SUPPORT) || defined(DIO_LINKTIME_SUPPORT)) */

#ifdef __cplusplus
}
#endif

/** @} */
