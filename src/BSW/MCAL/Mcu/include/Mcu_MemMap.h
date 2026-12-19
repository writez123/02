/**
*   @file    Mcu_MemMap.h
*   @version 0.8.0
*
*   @brief   AUTOSAR Mcu - memory map header file.
*   @details MCU memory map definition.
*
*   @addtogroup MCU
*   @{
*/
/*==================================================================================================
*   PERIPHERAL           : MCU
*   PLATFORM             : Flagchip FC7xxx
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
*   0.1.0       15/07/2023    QXW0055       N/A          MCU_Memmap Initial Version
*   0.2.0       30/09/2023    QXW0055       N/A          Add multicore support
*   0.3.0       20/10/2023    QXW0055       N/A          Change version
*   0.4.0       20/11/2023    QXW0055       N/A          Fix amdc problems
*   0.5.0       20/12/2023    QXW0055       N/A          Add CMU disable delay
*   0.6.0       20/02/2024    QXW0055       N/A          Add FC7240 platform support
*   0.7.0       20/04/2024    QXW0055       N/A          Change version
*   0.8.0       08/08/2025    QXW0055       N/A          Add SOSC no wait and PMC&RGM disable API
==================================================================================================*/
/* PRQA S 0883 EOF #Misra-C:2012 Dir-4.10 Precautions shall be taken in order to prevent the contents of a header file being included more then once
   0883:Include file code is not protected against repeated inclusion.
   REASON:Memap.h file cannot be included with macros.
*/
#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "CompilerDefinition.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @brief Parameters that shall be published within the memory map header file and also in the
*       module's description file
*/

/*==================================================================================================
                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       DEFINES AND MACROS
==================================================================================================*/


/**
* @brief Symbol used for checking correctness of the includes
*/
#define MEMMAP_ERROR



#ifdef MCU_START_SEC_CONFIG_DATA_8
    #undef MCU_START_SEC_CONFIG_DATA_8
    #define INSIDE_MCU_START_SEC_CONFIG_DATA_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_CONFIG_DATA_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_const_cfg")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_const_cfg"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section rodata=".mcal_const_cfg"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_CONFIG_DATA_8
    #ifdef INSIDE_MCU_START_SEC_CONFIG_DATA_8
        #undef INSIDE_MCU_START_SEC_CONFIG_DATA_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_CONFIG_DATA_8
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_CONFIG_DATA_16
    #undef MCU_START_SEC_CONFIG_DATA_16
    #define INSIDE_MCU_START_SEC_CONFIG_DATA_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_CONFIG_DATA_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_const_cfg")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_const_cfg"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  rodata=".mcal_const_cfg"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_CONFIG_DATA_16
    #ifdef INSIDE_MCU_START_SEC_CONFIG_DATA_16
        #undef INSIDE_MCU_START_SEC_CONFIG_DATA_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_CONFIG_DATA_16
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_CONFIG_DATA_32
    #undef MCU_START_SEC_CONFIG_DATA_32
    #define INSIDE_MCU_START_SEC_CONFIG_DATA_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_CONFIG_DATA_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_const_cfg")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_const_cfg"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  rodata=".mcal_const_cfg"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_CONFIG_DATA_32
    #ifdef INSIDE_MCU_START_SEC_CONFIG_DATA_32
        #undef INSIDE_MCU_START_SEC_CONFIG_DATA_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_CONFIG_DATA_32
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
    #undef MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
    #define INSIDE_MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_const_cfg")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_const_cfg"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  rodata=".mcal_const_cfg"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef INSIDE_MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef INSIDE_MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_CONST_BOOLEAN
    #undef MCU_START_SEC_CONST_BOOLEAN
    #define INSIDE_MCU_START_SEC_CONST_BOOLEAN
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_CONST_BOOLEAN
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_rodata")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_rodata"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  rodata=".mcal_rodata"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_CONST_BOOLEAN
    #ifdef INSIDE_MCU_START_SEC_CONST_BOOLEAN
        #undef INSIDE_MCU_START_SEC_CONST_BOOLEAN
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_CONST_BOOLEAN
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_CONST_8
    #undef MCU_START_SEC_CONST_8
    #define INSIDE_MCU_START_SEC_CONST_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_CONST_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_rodata")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_rodata"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  rodata=".mcal_rodata"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_CONST_8
    #ifdef INSIDE_MCU_START_SEC_CONST_8
        #undef INSIDE_MCU_START_SEC_CONST_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_CONST_8
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_CONST_16
    #undef MCU_START_SEC_CONST_16
    #define INSIDE_MCU_START_SEC_CONST_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_CONST_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_rodata")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_rodata"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  rodata=".mcal_rodata"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_CONST_16
    #ifdef INSIDE_MCU_START_SEC_CONST_16
        #undef INSIDE_MCU_START_SEC_CONST_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_CONST_16
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_CONST_32
    #undef MCU_START_SEC_CONST_32
    #define INSIDE_MCU_START_SEC_CONST_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_CONST_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_rodata")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_rodata"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  rodata=".mcal_rodata"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_CONST_32
    #ifdef INSIDE_MCU_START_SEC_CONST_32
        #undef INSIDE_MCU_START_SEC_CONST_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_CONST_32
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_CONST_UNSPECIFIED
    #undef MCU_START_SEC_CONST_UNSPECIFIED
    #define INSIDE_MCU_START_SEC_CONST_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_CONST_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_rodata")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_rodata"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  rodata=".mcal_rodata"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_CONST_UNSPECIFIED
    #ifdef INSIDE_MCU_START_SEC_CONST_UNSPECIFIED
        #undef INSIDE_MCU_START_SEC_CONST_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_CODE
    #undef MCU_START_SEC_CODE
    #define INSIDE_MCU_START_SEC_CODE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_CODE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_TEXT_SECTION
            #undef MCU_TEXT_SECTION
        #endif
        #ifdef MCU_TEXT_SECTION
            #undef MCU_TEXT_SECTION
        #endif
        #define MCU_TEXT_SECTION __attribute__((section(".mcal_text")))
    #elif defined(__ICCARM__)
        #pragma default_function_attributes = @ ".mcal_text"
        #ifdef MCU_TEXT_SECTION
            #undef MCU_TEXT_SECTION
        #endif
        #define MCU_TEXT_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  text=".mcal_text"
        #ifdef MCU_TEXT_SECTION
            #undef MCU_TEXT_SECTION
        #endif
        #define MCU_TEXT_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_CODE
    #ifdef INSIDE_MCU_START_SEC_CODE
        #undef INSIDE_MCU_START_SEC_CODE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_CODE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_TEXT_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_TEXT_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_TEXT_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_RAMCODE
    #undef MCU_START_SEC_RAMCODE
    #define INSIDE_MCU_START_SEC_RAMCODE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_RAMCODE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_TEXT_SECTION
            #undef MCU_TEXT_SECTION
        #endif
        #define MCU_TEXT_SECTION __attribute__((section(".mcal_ramcode")))
    #elif defined(__ICCARM__)
        #pragma default_function_attributes = @ ".mcal_ramcode"
        #ifdef MCU_TEXT_SECTION
            #undef MCU_TEXT_SECTION
        #endif
        #define MCU_TEXT_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  text=".mcal_ramcode"
        #ifdef MCU_TEXT_SECTION
            #undef MCU_TEXT_SECTION
        #endif
        #define MCU_TEXT_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_RAMCODE
    #ifdef INSIDE_MCU_START_SEC_RAMCODE
        #undef INSIDE_MCU_START_SEC_RAMCODE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_RAMCODE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_TEXT_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_TEXT_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_TEXT_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_CODE_AC
    #undef MCU_START_SEC_CODE_AC
    #define INSIDE_MCU_START_SEC_CODE_AC
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_CODE_AC
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_TEXT_SECTION
            #undef MCU_TEXT_SECTION
        #endif
        #define MCU_TEXT_SECTION __attribute__((section(".mcal_text")))
    #elif defined(__ICCARM__)
        #pragma default_function_attributes = @ ".mcal_text"
        #ifdef MCU_TEXT_SECTION
            #undef MCU_TEXT_SECTION
        #endif
        #define MCU_TEXT_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  text=".mcal_text"
        #ifdef MCU_TEXT_SECTION
            #undef MCU_TEXT_SECTION
        #endif
        #define MCU_TEXT_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_CODE_AC
    #ifdef INSIDE_MCU_START_SEC_CODE_AC
        #undef INSIDE_MCU_START_SEC_CODE_AC
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_CODE_AC
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_TEXT_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_TEXT_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_TEXT_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_NO_INIT_BOOLEAN
    #undef MCU_START_SEC_VAR_NO_INIT_BOOLEAN
    #define INSIDE_MCU_START_SEC_VAR_NO_INIT_BOOLEAN
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_NO_INIT_BOOLEAN
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_bss")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  bss=".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_NO_INIT_BOOLEAN
    #ifdef INSIDE_MCU_START_SEC_VAR_NO_INIT_BOOLEAN
        #undef INSIDE_MCU_START_SEC_VAR_NO_INIT_BOOLEAN
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_NO_INIT_BOOLEAN
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_NO_INIT_8
    #undef MCU_START_SEC_VAR_NO_INIT_8
    #define INSIDE_MCU_START_SEC_VAR_NO_INIT_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_NO_INIT_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_bss")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  bss=".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_NO_INIT_8
    #ifdef INSIDE_MCU_START_SEC_VAR_NO_INIT_8
        #undef INSIDE_MCU_START_SEC_VAR_NO_INIT_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_NO_INIT_8
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif


#ifdef MCU_START_SEC_VAR_NO_INIT_16
    #undef MCU_START_SEC_VAR_NO_INIT_16
    #define INSIDE_MCU_START_SEC_VAR_NO_INIT_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_NO_INIT_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_bss")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  bss=".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_NO_INIT_16
    #ifdef INSIDE_MCU_START_SEC_VAR_NO_INIT_16
        #undef INSIDE_MCU_START_SEC_VAR_NO_INIT_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_NO_INIT_16
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_NO_INIT_32
    #undef MCU_START_SEC_VAR_NO_INIT_32
    #define INSIDE_MCU_START_SEC_VAR_NO_INIT_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_NO_INIT_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_bss")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  bss=".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_NO_INIT_32
    #ifdef INSIDE_MCU_START_SEC_VAR_NO_INIT_32
        #undef INSIDE_MCU_START_SEC_VAR_NO_INIT_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_NO_INIT_32
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_NO_INIT_UNSPECIFIED
    #undef MCU_START_SEC_VAR_NO_INIT_UNSPECIFIED
    #define INSIDE_MCU_START_SEC_VAR_NO_INIT_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_bss")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  bss=".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
    #ifdef INSIDE_MCU_START_SEC_VAR_NO_INIT_UNSPECIFIED
        #undef INSIDE_MCU_START_SEC_VAR_NO_INIT_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_INIT_BOOLEAN
    #undef MCU_START_SEC_VAR_INIT_BOOLEAN
    #define INSIDE_MCU_START_SEC_VAR_INIT_BOOLEAN
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_INIT_BOOLEAN
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_data")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_data"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  data=".mcal_data" bss=".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_INIT_BOOLEAN
    #ifdef INSIDE_MCU_START_SEC_VAR_INIT_BOOLEAN
        #undef INSIDE_MCU_START_SEC_VAR_INIT_BOOLEAN
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_INIT_BOOLEAN
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_INIT_8
    #undef MCU_START_SEC_VAR_INIT_8
    #define INSIDE_MCU_START_SEC_VAR_INIT_8
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_INIT_8
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_data")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_data"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  data=".mcal_data" bss=".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_INIT_8
    #ifdef INSIDE_MCU_START_SEC_VAR_INIT_8
        #undef INSIDE_MCU_START_SEC_VAR_INIT_8
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_INIT_8
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_INIT_16
    #undef MCU_START_SEC_VAR_INIT_16
    #define INSIDE_MCU_START_SEC_VAR_INIT_16
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_INIT_16
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_data")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_data"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  data=".mcal_data" bss=".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_INIT_16
    #ifdef INSIDE_MCU_START_SEC_VAR_INIT_16
        #undef INSIDE_MCU_START_SEC_VAR_INIT_16
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_INIT_16
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_INIT_32
    #undef MCU_START_SEC_VAR_INIT_32
    #define INSIDE_MCU_START_SEC_VAR_INIT_32
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_INIT_32
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_data")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_data"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  data=".mcal_data" bss=".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_INIT_32
    #ifdef INSIDE_MCU_START_SEC_VAR_INIT_32
        #undef INSIDE_MCU_START_SEC_VAR_INIT_32
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_INIT_32
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_INIT_UNSPECIFIED
    #undef MCU_START_SEC_VAR_INIT_UNSPECIFIED
    #define INSIDE_MCU_START_SEC_VAR_INIT_UNSPECIFIED
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_INIT_UNSPECIFIED
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_data")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_data"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  data=".mcal_data" bss=".mcal_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_INIT_UNSPECIFIED
    #ifdef INSIDE_MCU_START_SEC_VAR_INIT_UNSPECIFIED
        #undef INSIDE_MCU_START_SEC_VAR_INIT_UNSPECIFIED
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_nocacheable_bss")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  bss=".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_NO_INIT_BOOLEAN_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_NO_INIT_8_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_nocacheable_bss")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  bss=".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_NO_INIT_8_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_NO_INIT_8_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_NO_INIT_16_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_nocacheable_bss")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  bss=".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_NO_INIT_16_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_NO_INIT_16_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_NO_INIT_32_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_nocacheable_bss")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  bss=".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_NO_INIT_32_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_NO_INIT_32_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_nocacheable_bss")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  bss=".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_NO_INIT_UNSPECIFIED_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_nocacheable_data")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_nocacheable_data"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  data=".mcal_nocacheable_data" bss=".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_INIT_BOOLEAN_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_INIT_8_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_INIT_8_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_INIT_8_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_INIT_8_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_nocacheable_data")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_nocacheable_data"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  data=".mcal_nocacheable_data" bss=".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_INIT_8_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_INIT_8_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_INIT_8_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_INIT_8_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif


#ifdef MCU_START_SEC_VAR_INIT_16_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_INIT_16_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_INIT_16_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_INIT_16_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_nocacheable_data")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_nocacheable_data"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  data=".mcal_nocacheable_data" bss=".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_INIT_16_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_INIT_16_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_INIT_16_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_INIT_16_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_INIT_32_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_INIT_32_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_INIT_32_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_INIT_32_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_nocacheable_data")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_nocacheable_data"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  data=".mcal_nocacheable_data" bss=".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_INIT_32_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_INIT_32_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_INIT_32_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_INIT_32_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_nocacheable_data")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_nocacheable_data"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  data=".mcal_nocacheable_data" bss=".mcal_nocacheable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_NO_INIT_SHAREABLE_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_NO_INIT_SHAREABLE_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_NO_INIT_SHAREABLE_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_NO_INIT_SHAREABLE_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_shareable_bss")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_shareable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  bss=".mcal_shareable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_NO_INIT_SHAREABLE_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_NO_INIT_SHAREABLE_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_NO_INIT_SHAREABLE_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_NO_INIT_SHAREABLE_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_START_SEC_VAR_INIT_SHAREABLE_NO_CACHEABLE
    #undef MCU_START_SEC_VAR_INIT_SHAREABLE_NO_CACHEABLE
    #define INSIDE_MCU_START_SEC_VAR_INIT_SHAREABLE_NO_CACHEABLE
    #ifndef MEMMAP_MATCH_ERROR
        #define MEMMAP_MATCH_ERROR
    #else
        #ifndef MCU_STOP_SEC_VAR_INIT_SHAREABLE_NO_CACHEABLE
        #error "MemMap.h, no valid matching start-stop section defined."
        #endif
    #endif
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION __attribute__((section(".mcal_shareable_data")))
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes = @ ".mcal_shareable_data"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section  data=".mcal_shareable_data" bss=".mcal_shareable_bss"
        #ifdef MCU_DATA_SECTION
            #undef MCU_DATA_SECTION
        #endif
        #define MCU_DATA_SECTION
    #endif
#endif

#ifdef MCU_STOP_SEC_VAR_INIT_SHAREABLE_NO_CACHEABLE
    #ifdef INSIDE_MCU_START_SEC_VAR_INIT_SHAREABLE_NO_CACHEABLE
        #undef INSIDE_MCU_START_SEC_VAR_INIT_SHAREABLE_NO_CACHEABLE
    #else
        #error "MemMap.h, no valid matching start-stop section defined."
    #endif
    #ifdef MEMMAP_MATCH_ERROR
        #undef MEMMAP_MATCH_ERROR
    #endif
    #undef MCU_STOP_SEC_VAR_INIT_SHAREABLE_NO_CACHEABLE
    #undef MEMMAP_ERROR
    #if defined(__GNUC__)
        #undef MCU_DATA_SECTION
    #elif defined(__ICCARM__)
        #pragma default_variable_attributes =
        #undef MCU_DATA_SECTION
    #elif defined(__ghs__)
        #pragma ghs section
        #undef MCU_DATA_SECTION
    #endif
#endif

/*==================================================================================================
                                            Report error
==================================================================================================*/
#ifdef MEMMAP_ERROR
    #error "MemMap.h, no valid memory mapping symbol defined."
#endif

/*==================================================================================================
*                                            ENUMS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */
