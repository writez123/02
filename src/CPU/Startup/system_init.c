/**
 * @file system_init.c
 * @author Flagchip
 * @brief system_init source file
 * @version 0.1.0
 * @date 2024-01-12
 *
 * @copyright Copyright (c) 2024 Flagchip Semiconductors Co., Ltd.
 *
 */

/* ********************************************************************************
  *   Revision History:
  *
  *   Version     Date          Author           Descriptions
  *   ---------   ----------    ------------     ---------------
  *   0.1.0       2024-02-29    Flagchip055      First version
  ******************************************************************************** */

#include "Platform_Types.h"
#include "Mcu_CM7_Regs.h"
#include "Mcu_CM7_RegOps.h"

#define SCB_CPACR     0xE000ED88

#if defined(__GNUC__) || defined(__ghs__)
    extern uint32 __ram_intvec_start[];
    extern uint32 __ram_intvec_end[];
    extern uint32 __rom_intvec_start[];
    extern uint32 __ram_itcm_func_start[];
    extern uint32 __ram_itcm_func_end[];
    extern uint32 __rom_itcm_func_start[];
    extern uint32 __ram_data_start[];
    extern uint32 __ram_data_end[];
    extern uint32 __rom_data_start[];
    extern uint32 __ram_seperated_data_start[];
    extern uint32 __ram_seperated_data_end[];
    extern uint32 __rom_seperated_data_start[];
    extern uint32 __ram_nocachable_data_start[];
    extern uint32 __ram_nocachable_data_end[];
    extern uint32 __rom_nocachable_data_start[];
    extern uint32 __bss_start[];
    extern uint32 __bss_end[];
    extern uint32 __os_var_clone_global_start[];
    extern uint32 __os_cleared_global_end[];
    extern uint32 __seperated_bss_start[];
    extern uint32 __seperated_bss_end[];
    extern uint32 __nocachable_bss_start[];
    extern uint32 __nocachable_bss_end[];

    extern uint32 __ram_calData_start[];
    extern uint32 __ram_calData_end[];
    extern uint32 __rom_calData_start[];
    
#elif defined(__ICCARM__)
    #pragma section = "RAM_VECTOR"
    #pragma section = "ISR_VECTOR"
    #pragma section = "ITCM_FUNC"
    #pragma section = "ITCM_FUNC_INIT"
    #pragma section = "DATA"
    #pragma section = "DATA_INIT"
    #pragma section = "DATA_SEPERATED"
    #pragma section = "DATA_SEPERATED_INIT"
    #pragma section = "DATA_NOCACHEABLE"
    #pragma section = "DATA_NOCACHEABLE_INIT"
    #pragma section = "DATA_SHAREABLE"
    #pragma section = "DATA_SHAREABLE_INIT"
    #pragma section = "BSS"
    #pragma section = "BSS_SEPERATED"
    #pragma section = "BSS_NOCACHEABLE"
    #pragma section = "BSS_SHAREABLE"

    uint32 *const __ram_intvec_start           = (uint32 *)(__section_begin("RAM_VECTOR"));
    uint32 *const __ram_intvec_end             = (uint32 *)(__section_end("RAM_VECTOR"));
    uint32 *const __rom_intvec_start           = (uint32 *)(__section_begin("ISR_VECTOR"));
    uint32 *const __ram_itcm_func_start        = (uint32 *)(__section_begin("ITCM_FUNC"));
    uint32 *const __ram_itcm_func_end          = (uint32 *)(__section_end("ITCM_FUNC"));
    uint32 *const __rom_itcm_func_start        = (uint32 *)(__section_begin("ITCM_FUNC_INIT"));
    uint32 *const __ram_data_start             = (uint32 *)(__section_begin("DATA"));
    uint32 *const __ram_data_end               = (uint32 *)(__section_end("DATA"));
    uint32 *const __rom_data_start             = (uint32 *)(__section_begin("DATA_INIT"));
    uint32 *const __ram_seperated_data_start   = (uint32 *)(__section_begin("DATA_SEPERATED"));
    uint32 *const __ram_seperated_data_end     = (uint32 *)(__section_end("DATA_SEPERATED"));
    uint32 *const __rom_seperated_data_start   = (uint32 *)(__section_begin("DATA_SEPERATED_INIT"));
    uint32 *const __ram_nocachable_data_start  = (uint32 *)(__section_begin("DATA_NOCACHEABLE"));
    uint32 *const __ram_nocachable_data_end    = (uint32 *)(__section_end("DATA_NOCACHEABLE"));
    uint32 *const __rom_nocachable_data_start  = (uint32 *)(__section_begin("DATA_NOCACHEABLE_INIT"));
    uint32 *const __bss_start                  = (uint32 *)(__section_begin("BSS"));
    uint32 *const __bss_end                    = (uint32 *)(__section_end("BSS"));
    uint32 *const __seperated_bss_start        = (uint32 *)(__section_begin("BSS_SEPERATED"));
    uint32 *const __seperated_bss_end          = (uint32 *)(__section_end("BSS_SEPERATED"));
    uint32 *const __nocachable_bss_start       = (uint32 *)(__section_begin("BSS_NOCACHEABLE"));
    uint32 *const __nocachable_bss_end         = (uint32 *)(__section_end("BSS_NOCACHEABLE"));
#endif

static void data_clear(uint32 u32StartAddr, uint32 u32EndAddr);
static void data_copy(uint32 u32SourceAddr, uint32 u32DestAddr, uint32 u32DestEndAddr);

/**
 * \brief System Initialization
 *
 */
void System_Init(void)
{
    /* disable wdog 0 */
    *(volatile uint32 *)0x40022004 = 0x08181982;
    while (0U == (0x800u & *(volatile uint32 *)0x40022000));
    *(volatile uint32 *)0x40022000 = 0x2920;
    *(volatile uint32 *)0x40022008 = 0xF000;
    while (0U == (0x400u & *(volatile uint32 *)0x40022000));

    /* disable wdog 1 */
    *(volatile uint32 *)0x40433004 = 0x08181982;
    while (0U == (0x800u & *(volatile uint32 *)0x40433000));
    *(volatile uint32 *)0x40433000 = 0x2920;
    *(volatile uint32 *)0x40433008 = 0xF000;
    while (0U == (0x400u & *(volatile uint32 *)0x40433000));

#if defined(__TARGET_USE_FPU)
    *(volatile uint32 *)SCB_CPACR |= ((0x3UL << 20) | (0x3UL << 22)); /* Enable FPU */
#endif

#ifdef  ENABLE_I_D_CACHE
    /* Enable I cache and D cache */
    SCB_HWA_EnableDCache(FC7XXX_SCB);
    SCB_HWA_EnableICache(FC7XXX_SCB);
#endif
    SCB_HWA_EnableICache(FC7XXX_SCB);

}

void Data_Init(void)
{
    /* os bss */
    data_clear((uint32)__os_var_clone_global_start, (uint32)__os_cleared_global_end);

    /* bss */
    data_clear((uint32)__bss_start, (uint32)__bss_end);
    /* non-cached bss */
    data_clear((uint32)__nocachable_bss_start, (uint32)__nocachable_bss_end);
    /* data */
    data_copy((uint32)__ram_data_start, (uint32)__ram_data_end, (uint32)__rom_data_start);

    /**for XCP */
    data_copy((uint32)__ram_calData_start,
              (uint32)__ram_calData_end,
              (uint32)__rom_calData_start);
    /* non-cached data */
    data_copy((uint32)__ram_nocachable_data_start,
    		  (uint32)__ram_nocachable_data_end,
			  (uint32)__rom_nocachable_data_start);

    data_clear((uint32)__seperated_bss_start, (uint32)__seperated_bss_end);

    data_copy((uint32)__ram_seperated_data_start,
    		  (uint32)__ram_seperated_data_end,
			  (uint32)__rom_seperated_data_start);

    /* RAM function */
    data_copy((uint32)__ram_itcm_func_start,
    		  (uint32)__ram_itcm_func_end,
			  (uint32)__rom_itcm_func_start);

    /* RAM vector table */
    data_copy((uint32)__ram_intvec_start,
    		  (uint32)__ram_intvec_end,
			  (uint32)__rom_intvec_start);


        /* Set VTOR */
    FC7XXX_SCB->VTOR = (uint32)__ram_intvec_start;
}

/* to avoid ecc issue, FC7240 clear ram with 64bits once after power on reset */
static void data_clear(uint32 u32StartAddr, uint32 u32EndAddr)
{
    /* 64 bits align */
    uint32 u32AlignStart = u32StartAddr & 0xFFFFFFF8;
    uint32 u32AlignEnd = (u32EndAddr - u32AlignStart);
    volatile uint64 *pData = (uint64 *)u32AlignStart;

    /* 32 word Align */
    uint32 u32LeftCount = u32AlignEnd & 0x1Fu;
    u32AlignEnd = u32EndAddr - u32LeftCount;

    while ((uint32)pData < u32AlignEnd)
    {
        *pData++ = 0u;
        *pData++ = 0u;
        *pData++ = 0u;
        *pData++ = 0u;
    }

    while ((uint32)pData < u32EndAddr)
    {
        *pData++ = 0u;
    }
}

static void data_copy(uint32 u32DestAddr, uint32 u32DestEndAddr,uint32 u32SourceAddr)
{
    uint32 *pSource = (uint32 *)u32SourceAddr;
    uint32 *pDest = (uint32 *)u32DestAddr;

    while ((uint32)pDest < u32DestEndAddr)
    {
        *pDest = *pSource;
        pDest++;
        pSource++;
    }
}

