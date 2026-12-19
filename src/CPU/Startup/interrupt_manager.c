#include "Interrupt_manager.h"

/** FC7300_NVIC - Size of Registers Arrays */
#define FC7300_NVIC_ISER_COUNT                      8u
#define FC7300_NVIC_ICER_COUNT                      8u
#define FC7300_NVIC_ISPR_COUNT                      8u
#define FC7300_NVIC_ICPR_COUNT                      8u
#define FC7300_NVIC_IABR_COUNT                      8u
#define FC7300_NVIC_IP_COUNT                        240u

/** FC7300_NVIC - Register Layout Typedef */
typedef struct {
  __IO uint32 ISER[FC7300_NVIC_ISER_COUNT];         /**< Interrupt Set Enable Register n, array offset: 0x0, array step: 0x4 */
       uint8 RESERVED_0[96];
  __IO uint32 ICER[FC7300_NVIC_ICER_COUNT];         /**< Interrupt Clear Enable Register n, array offset: 0x80, array step: 0x4 */
       uint8 RESERVED_1[96];
  __IO uint32 ISPR[FC7300_NVIC_ISPR_COUNT];         /**< Interrupt Set Pending Register n, array offset: 0x100, array step: 0x4 */
       uint8 RESERVED_2[96];
  __IO uint32 ICPR[FC7300_NVIC_ICPR_COUNT];         /**< Interrupt Clear Pending Register n, array offset: 0x180, array step: 0x4 */
       uint8 RESERVED_3[96];
  __IO uint32 IABR[FC7300_NVIC_IABR_COUNT];         /**< Interrupt Active bit Register n, array offset: 0x200, array step: 0x4 */
       uint8 RESERVED_4[224];
  __IO uint8 IP[FC7300_NVIC_IP_COUNT];              /**< Interrupt Priority Register n, array offset: 0x300, array step: 0x1 */
       uint8 RESERVED_5[2576];
  __O  uint32 STIR;                              /**< Software Trigger Interrupt Register, offset: 0xE00 */
} FC7300_NVIC_Type, *FC7300_NVIC_MemMapPtr;

 /** Number of instances of the FC7300_NVIC module. */
#define FC7300_NVIC_INSTANCE_COUNT                  (1u)


/* FC7300_NVIC - Peripheral instance base addresses */
/** Peripheral FC7300_NVIC base address */
#define FC7300_NVIC_BASE                            (0xE000E100u)
/** Peripheral FC7300_NVIC base pointer */
#define FC7300_NVIC                                 ((FC7300_NVIC_Type *)FC7300_NVIC_BASE)
/** Array initializer of FC7300_NVIC peripheral base addresses */
#define FC7300_NVIC_BASE_ADDRS                      { FC7300_NVIC_BASE }
/** Array initializer of FC7300_NVIC peripheral base pointers */
#define FC7300_NVIC_BASE_PTRS                       { FC7300_NVIC }
 /** Number of interrupt vector arrays for the FC7300_NVIC module. */
#define FC7300_NVIC_IRQS_ARR_COUNT                  (1u)
 /** Number of interrupt channels for the FC7300_NVIC module. */
#define FC7300_NVIC_IRQS_CH_COUNT                   (1u)
/** Interrupt vectors for the FC7300_NVIC peripheral type */
#define FC7300_NVIC_IRQS                            { SWI_IRQn }

/*******************************************************************************
 * Code
 ******************************************************************************/
void IntMgr_EnableInterrupt(IRQn_Type eIrqNumber)
{


    /* Enable interrupt */
    FC7300_NVIC->ISER[(uint32)(eIrqNumber) >> 5U] = (uint32)(1UL << ((uint32)(eIrqNumber) & (uint32)0x1FU));


}

void IntMgr_DisableInterrupt(IRQn_Type eIrqNumber)
{


    /* Disable interrupt */
    FC7300_NVIC->ICER[((uint32)(eIrqNumber) >> 5U)] = (uint32)(1UL << ((uint32)(eIrqNumber) & (uint32)0x1FU));

}
/**
 * \brief set the interrupt service Priority
 *
 * \param eIrqNumber is interrupt number
 * \param u8Priority is u8Priority number
 */
void IntMgr_SetPriority(IRQn_Type eIrqNumber, uint8 u8Priority)
{



    uint8 u8Shift = (uint8) (8U - FC7300_NVIC_PRIO_BITS);

    if ((sint32)eIrqNumber < 0)
    {
        //uint32 intVectorId = ((uint32)(eIrqNumber) & 0xFU);
        //uint32 regId = intVectorId / 4U;

        /* Compute pointer to SHPR register  */

        // volatile uint8 * shpr_reg_ptr = ((regId == 1U) ? (volatile uint8 *)&FC7300_SCB->SHPR1 : ((regId == 2U) ? (volatile uint8 *)&FC7300_SCB->SHPR2 : (volatile uint8 *)&FC7300_SCB->SHPR3));

        /* Set Priority for Cortex-M4 System Interrupts */
        // shpr_reg_ptr[intVectorId % 4U] = (uint8)(((((uint32)u8Priority) << u8Shift)) & 0xffUL);

    }
    else
    {
        /* Set Priority for device specific Interrupts */

        FC7300_NVIC->IP[(uint32)(eIrqNumber)] = (uint8)(((((uint32)u8Priority) << u8Shift)) & 0xFFUL);

    }
}
/*FUNCTION**********************************************************************
 *
 * Function Name : init_data_bss
 * Description   : Make necessary initializations for RAM.
 * - Copy the vector table from ROM to RAM.
 * - Copy initialized data from ROM to RAM.
 * - Copy code that should reside in RAM from ROM
 * - Clear the zero-initialized data section.
 *
 * Tool Chains:
 *   __GNUC__           : GNU Compiler Collection
 *   __ghs__            : Green Hills ARM Compiler
 *   __ICCARM__         : IAR ARM Compiler
 *   __DCC__            : Wind River Diab Compiler
 *   __ARMCC_VERSION    : ARMC Compiler
 *
 * Implements    : init_data_bss_Activity
 *END**************************************************************************/
void init_data_bss(void)
{
/* For ARMC we are using the library method of initializing DATA, Custom Section and
 * Code RAM sections so the below variables are not needed */
#if (defined(__ICCARM__))
    uint8 * pDataRam;
    uint8 * pCodeRam;
    uint8 * pBssStart;
    const uint8 * pDataRom, * pDataRomEnd;
    const uint8 * pCodeRom, * pCodeRomEnd;
    const uint8 * pBssEnd;
    uint8 * pDataNcacheRam;
    const uint8 * pDataNcacheRom, *pDataNcacheRomEnd;
    uint8 * pDataNcacheBss, * pDataShareable;
    const uint8 * pDataNcacheBssEnd, * pDataShareableEnd;
#endif
    /* Addresses for VECTOR_TABLE and VECTOR_RAM come from the linker file */

    extern uint32 __rom_intvec_start[];


#if (defined(__ICCARM__))
    #pragma section = "__CORE0_DATA_BLOCK"
    #pragma section = "__CORE0_DATA_ROM"
    #pragma section = "__CORE0_BSS_BLOCK"

    /* Data */
    pDataRam        = __section_begin("__CORE0_DATA_BLOCK");
    pDataRom        = __section_begin("__CORE0_DATA_ROM");
    pDataRomEnd     = __section_end("__CORE0_DATA_ROM");

    /* CODE ITCM */
    #pragma section = "ITCM_CODE_ROM"
    #pragma section = "ITCM_CODE"
    pCodeRam        = __section_begin("ITCM_CODE");
    pCodeRom        = __section_begin("ITCM_CODE_ROM");
    pCodeRomEnd     = __section_end("ITCM_CODE_ROM");

    /* BSS */
    pBssStart       = __section_begin("__CORE0_BSS_BLOCK");
    pBssEnd         = __section_end("__CORE0_BSS_BLOCK");

    /* Data nocacheable */
    #pragma section = "NCACHE_DATA_ROM"
    #pragma section = "NCACHE_DATA"
    #pragma section = "NCACHE_BSS"
    pDataNcacheRom = __section_begin("NCACHE_DATA_ROM");
    pDataNcacheRomEnd = __section_end("NCACHE_DATA_ROM");
    pDataNcacheRam = __section_begin("NCACHE_DATA");
    pDataNcacheBss = __section_begin("NCACHE_BSS");
    pDataNcacheBssEnd = __section_end("NCACHE_BSS");
    
        /* Data Shareable */
    #pragma section = "SRAM_SHARE_BLOCK"
    pDataShareable = __section_begin("SRAM_SHARE_BLOCK");
    pDataShareableEnd = __section_end("SRAM_SHARE_BLOCK");
    

    /* Copy initialized data from ROM to RAM */
    while (pDataRomEnd != pDataRom)
    {
        *pDataRam = *pDataRom;
        pDataRam++;
        pDataRom++;
    }

    /* Copy functions from ROM to RAM */
    while (pCodeRomEnd != pCodeRom)
    {
        *pCodeRam = *pCodeRom;
        pCodeRam++;
        pCodeRom++;
    }

    /* Clear the zero-initialized data section */
    while(pBssEnd != pBssStart)
    {
        *pBssStart = 0U;
        pBssStart++;
    }
    
    /* Copy initialized no cacheable data from ROM to RAM */
    while (pDataNcacheRom != pDataNcacheRomEnd)
    {
        *pDataNcacheRam = *pDataNcacheRom;
        pDataNcacheRam++;
        pDataNcacheRom++;
    }
    
    /* Clear the zero-initialized no cacheable data section */
    while(pDataNcacheBssEnd != pDataNcacheBss)
    {
        *pDataNcacheBss = 0U;
        pDataNcacheBss++;
    }
    
    /* Clear the Shareable data section */
    while(pDataShareableEnd != pDataShareable)
    {
        *pDataShareable = 0U;
        pDataShareable++;
    }
#endif

  /* Point the VTOR to the position of vector table */
    FC7XXX_SCB->VTOR = (uint32)__rom_intvec_start;


}
