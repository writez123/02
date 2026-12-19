/**
*   @file    FC7240_2M.ld
*   @version 0.5.0
*
*   @brief   GHS linker directive file
*   @details This file is the GHS linker directive file demo
*
*/
/*==================================================================================================
*   PERIPHERAL           : ARM
*   PLATFORM             : Flagchip FC7240
*   AUTOSAR VERSION      : N/A
*   AUTOSAR REVISION     : N/A
*   SOFTWARE VERSION     : 0.5.0
*   VENDOR               : Flagchip Semiconductors
*
*   Copyright 2020-2023 Flagchip Semiconductors Co., Ltd.
*   All Rights Reserved.
==================================================================================================*/

DEFAULTS
{
    __HEAP_SIZE             = 0x00000600 ;   /* required amount of heap  */
    __STACK_SIZE            = 0x00001000 ;   /* required amount of stack */
    __INTVEC_SIZE_RESERVE   = 0x00000400 ;   /* interrupt vector size */
}

/* Specify the memory areas */
MEMORY
{
    ITCM                  (RWX) : ORIGIN = 0x00000000, LENGTH = 0x00008000  /* 32KB */

    /* DTCM */
    DTCM                  (RW)  : ORIGIN = 0x20000000, LENGTH = 0x00020000 - __STACK_SIZE                 /* 128KB - __STACK_SIZE  */
    DTCM_STACK            (RW)  : ORIGIN = 0x20000000 + 0x00020000 - __STACK_SIZE, LENGTH = __STACK_SIZE  /* __STACK_SIZE  */

    /* SRAM */
    SRAM0                 (RW)  : ORIGIN = 0x21000000, LENGTH = 0x00010000  /* 64KB */
    SRAM1                 (RW)  : ORIGIN = 0x21010000, LENGTH = 0x00006000  /* 30KB */
    WP_MEA0               (RW)  : ORIGIN = 0x21016000, LENGTH = 0x00001000  /* 1KB */
    WP_CAL0               (RW)  : ORIGIN = 0x21017000, LENGTH = 0x00001000  /* 1KB */

    PFLASH_INTVEC         (RX)  : ORIGIN = 0x01000000, LENGTH = __INTVEC_SIZE_RESERVE  /* 1KB for Intvec */
    PFLASH                (RW)  : ORIGIN = 0x01000000 + __INTVEC_SIZE_RESERVE, LENGTH = 0x00200000 - __INTVEC_SIZE_RESERVE /* ~2MB */

    DFLASH                (RW)  : ORIGIN = 0x04000000, LENGTH = 0x0001F000  /* 127KB */
    RP_CAL0		  (RW)  : ORIGIN = 0x0401F000, LENGTH = 0x00001000  /* 1KB */

    NVR0                  (RW)  : ORIGIN = 0x04400000, LENGTH = 0x00004000  /* 16KB */
    NVR1                  (RW)  : ORIGIN = 0x04408000, LENGTH = 0x00004000  /* 16KB */
    NVR2                  (RW)  : ORIGIN = 0x04410000, LENGTH = 0x00002000  /* 8KB */

    AFCB                        : ORIGIN = 0x40000000, LENGTH = 0x600000     /* 6MB */
}

/* Define output sections */
SECTIONS
{

     /* ========== 新增：标定数据在Flash中的ROM副本 ========== */
    .ROM.calData : 
    {
        /*__rom_calData_start = .;*/
        "*(.romcalData*)"
        /*__rom_calData_end = .;*/
    } > RP_CAL0                           /* 存储在Flash的RP_CAL0区域 */
    
    /* ========== 修改：标定数据在RAM中的执行副本 ========== */
    .calData : 
    {
        /*__ram_calData_start = .;*/
        "*(.calData*)"
        /*__ram_calData_end = .;*/
    } > WP_CAL0                           /* 运行时在WP_CAL0中访问 */

     .MeaData :
     {
	    PROVIDE(__calData_start = .);
	    "*(.MeaData*)"
	    PROVIDE(__calData_end = .);
     }> WP_MEA0 /* DMI DSPR: LOCaI Data RAM (DSPR)*/ /* PMU PFLASH0: Program Flash Memory (PFLASHO)*/
     
    /* Interrupt vector */
    .isr_vector                                    ALIGN(1024)    : > PFLASH_INTVEC

    /* The program code and other data goes into internal flash */
    .text                                          ALIGN(4)       :
    {
        "*(.text)"
        "*(.text*)"
        "*(.mcal_text*)"
        __rodata_start = .;
        "*(.rodata*)"
        __rodata_end = .;
        "*(.mcal_rodata*)"
        "*(.mcal_const_cfg*)"
    }                                                               > PFLASH

    .ROM.itcm_func         ROM(.itcm_func)         ALIGN(4)       : > .
    
    .ROM.data_seperated    ROM(.data_seperated)    ALIGN(4)       : > .
    .ROM.data              ROM(.data)              ALIGN(4)       : > .
    .ROM.data_nocacheable  ROM(.data_nocacheable)  ALIGN(4)       : > .

    .secinfo                                       ALIGN(4)       : > .

    .ram_vector         PAD(__INTVEC_SIZE_RESERVE) ALIGN(1024)    : > ITCM
    

    .itcm_func                               (ABS) ALIGN(8)       :
    {
        "*(.mcal_ramcode)"
        "*(.bsp_ramcode)"
    }                                                               > .

    .data_seperated                                ALIGN(4)       :
    {
        "*(.syscall*)"
        "*(.seperated_data*)"
    }                                                               > DTCM
    
    .os_global_vector                              ALIGN(1024)               : > .

    .bss_seperated                                 ALIGN(4)       :
    {
        "*(.seperated_bss*)"
    }                                                               > .

    .heap               (NOLOAD) PAD(__HEAP_SIZE)  ALIGN(8)       : > .
    .stack              (NOLOAD) PAD(__STACK_SIZE) ALIGN(8)       : > DTCM_STACK

    .data                                          ALIGN(4)       :
    {
        "*(.data*)"
        "*(.mcal_data*)"            /* .mcal_data* sections */
    }                                                               > SRAM0

    .bss                                  (NOLOAD) ALIGN(4)       :
    {
        "*(.bss*)"
        "*(.mcal_bss*)"
        "*(.os_bss_clone*)"
    }                                                               > .

    .data_nocacheable                              ALIGN(32)       :
    {
        "*(.mcal_nocacheable_data*)"
        "*(.mcal_shareable_data*)"
    }                                                               > SRAM1

    .bss_nocacheable                      (NOLOAD) ALIGN(32)       :
    {
        "*(.mcal_nocacheable_bss*)"
        "*(.mcal_shareable_bss*)"
        "*(.rtt_section*)"
        "*(.rtt_buffer_section*)"
    }                                                               > .


    __rom_intvec_start           = ADDR(.isr_vector);
    __rom_intvec_end             = ADDR(.isr_vector) + SIZEOF(.isr_vector);
    __ram_intvec_start           = ADDR(.ram_vector);
    __ram_intvec_end             = ADDR(.ram_vector) + SIZEOF(.ram_vector);



    __stack_limit                = ADDR(.stack);
    __stack_top                  = ADDR(.stack) + SIZEOF(.stack);

    __ram_itcm_func_start        = ADDR(.itcm_func);
    __ram_itcm_func_end          = ADDR(.itcm_func) + SIZEOF(.itcm_func);
    __rom_itcm_func_start        = ADDR(.ROM.itcm_func);

    __ram_data_start             = ADDR(.data);
    __ram_data_end               = ADDR(.data) + SIZEOF(.data);
    __rom_data_start             = ADDR(.ROM.data);
    __ram_seperated_data_start   = ADDR(.data_seperated);
    __ram_seperated_data_end     = ADDR(.data_seperated) + SIZEOF(.data_seperated);
    __rom_seperated_data_start   = ADDR(.ROM.data_seperated);
    __ram_nocachable_data_start  = ADDR(.data_nocacheable);
    __ram_nocachable_data_end    = ADDR(.data_nocacheable) + SIZEOF(.data_nocacheable);
    __rom_nocachable_data_start  = ADDR(.ROM.data_nocacheable);
    __bss_start                  = ADDR(.bss);
    __bss_end                    = ADDR(.bss) + SIZEOF(.bss);
    __seperated_bss_start        = ADDR(.bss_seperated);
    __seperated_bss_end          = ADDR(.bss_seperated) + SIZEOF(.bss_seperated);
    __nocachable_bss_start       = ADDR(.bss_nocacheable);
    __nocachable_bss_end         = ADDR(.bss_nocacheable) + SIZEOF(.bss_nocacheable);

    /* 在文件末尾添加标定相关的地址符号 */
    __rom_calData_start = ADDR(.ROM.calData);
    __rom_calData_end = ADDR(.ROM.calData) + SIZEOF(.ROM.calData);
    __ram_calData_start = ADDR(.calData);
    __ram_calData_end = ADDR(.calData) + SIZEOF(.calData);


    __CODE_START                = ADDR(PFLASH);
    __CODE_END                  = ADDR(PFLASH) + SIZEOF(PFLASH);
    __SHARED_START              = 0;
    __SHARED_END                = 0;
    __SRAM_START                = ADDR(SRAM0);
    __SRAM_END                  = ADDR(SRAM1) + SIZEOF(SRAM1);
    __PERIPHERAL_START          = ADDR(AFCB);
    __PERIPHERAL_END            = ADDR(AFCB) + SIZEOF(AFCB);
    RODATA_START                = __rodata_start;
    RODATA_END                  = __rodata_end;
    PFLASH_START                = ADDR(PFLASH);
    PFLASH_END                  = ADDR(PFLASH) + SIZEOF(PFLASH);
    __INT_DTCM_START            = ADDR(DTCM);
    __INT_DTCM_END              = ADDR(DTCM) + SIZEOF(DTCM) + __STACK_SIZE;

}
