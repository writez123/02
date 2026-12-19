/* PRQA S 3108++ */
/**
 * Copyright (C) 2024 Isoft Infrastructure Software Co., Ltd.
 * SPDX-License-Identifier: LGPL-2.1-only-with-exception OR  LicenseRef-Commercial-License
 *
 * This library is free software; you can redistribute it and/or modify it under the terms of the
 * GNU Lesser General Public License as published by the Free Software Foundation; version 2.1.
 * This library is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Lesser General Public License for more details.
 * You should have received a copy of the GNU Lesser General Public License along with this library;
 * if not, write to the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 * or see <https://www.gnu.org/licenses/>.
 *
 * Alternatively, this file may be used under the terms of the Isoft Infrastructure Software Co., Ltd.
 * Commercial License, in which case the provisions of the Isoft Infrastructure Software Co., Ltd.
 * Commercial License shall apply instead of those of the GNU Lesser General Public License.
 *
 * You should have received a copy of the Isoft Infrastructure Software Co., Ltd.  Commercial License
 * along with this program. If not, please find it at <https://EasyXMen.com/xy/reference/permissions.html>
 */
/* PRQA S 3108-- */
/*
********************************************************************************
**                                                                            **
**  FILENAME    : Os_Mcu_Irq.h                                                   **
**                                                                            **
**  Created on  :                                                             **
**  Author      : i-soft-os                                                   **
**  Vendor      :                                                             **
**  DESCRIPTION : Deal with operations related to processor interrupts        **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform r19                         **
**  Version :   AUTOSAR classic Platform R19--Function Safety                 **
**                                                                            **
*******************************************************************************/
#ifndef MCU_IRQ_H
#define MCU_IRQ_H

/*=======[M I S R A C  R U L E  V I O L A T I O N]============================*/
/*  <MESSAGE ID>    <CODE LINE>    <REASON>
 */
/*============================================================================*/

/*=======[I N C L U D E S]====================================================*/
#include "Os.h"
#include "Std_Types.h"
/*============================================================================*/

#define OS_INTC_SWICLR_SWICLR0_WIDTH (8U)

#define OS_NVIC_PRIO_BITS   3

/* Nested Vectored Interrupt Controller(NVIC) */
#define OS_IRQ_ID_OFFSET    (16u)

#define OS_NVIC_NUM         (108)

/* INTC */
#define OS_ISR_DMA0_IRQn                          (OS_IRQ_ID_OFFSET + 0u)     /**< DMA channel 0 transfer complete */
#define OS_ISR_DMA1_IRQn                          (OS_IRQ_ID_OFFSET + 1u)     /**< DMA channel 1 transfer complete */
#define OS_ISR_DMA2_IRQn                          (OS_IRQ_ID_OFFSET + 2u)     /**< DMA channel 2 transfer complete */
#define OS_ISR_DMA3_IRQn                          (OS_IRQ_ID_OFFSET + 3u)     /**< DMA channel 3 transfer complete */
#define OS_ISR_DMA4_IRQn                          (OS_IRQ_ID_OFFSET + 4u)     /**< DMA channel 4 transfer complete */
#define OS_ISR_DMA5_IRQn                          (OS_IRQ_ID_OFFSET + 5u)     /**< DMA channel 5 transfer complete */
#define OS_ISR_DMA6_IRQn                          (OS_IRQ_ID_OFFSET + 6u)     /**< DMA channel 6 transfer complete */
#define OS_ISR_DMA7_IRQn                          (OS_IRQ_ID_OFFSET + 7u)     /**< DMA channel 7 transfer complete */
#define OS_ISR_DMA8_IRQn                          (OS_IRQ_ID_OFFSET + 8u)     /**< DMA channel 8 transfer complete */
#define OS_ISR_DMA9_IRQn                          (OS_IRQ_ID_OFFSET + 9u)     /**< DMA channel 9 transfer complete */
#define OS_ISR_DMA10_IRQn                         (OS_IRQ_ID_OFFSET +  10u)    /**< DMA channel 10 transfer complete */
#define OS_ISR_DMA11_IRQn                         (OS_IRQ_ID_OFFSET +  11u)    /**< DMA channel 11 transfer complete */
#define OS_ISR_DMA12_IRQn                         (OS_IRQ_ID_OFFSET +  12u)    /**< DMA channel 12 transfer complete */
#define OS_ISR_DMA13_IRQn                         (OS_IRQ_ID_OFFSET +  13u)    /**< DMA channel 13 transfer complete */
#define OS_ISR_DMA14_IRQn                         (OS_IRQ_ID_OFFSET +  14u)    /**< DMA channel 14 transfer complete */
#define OS_ISR_DMA15_IRQn                         (OS_IRQ_ID_OFFSET +  15u)    /**< DMA channel 15 transfer complete */
#define OS_ISR_DMA_Error_IRQn                     (OS_IRQ_ID_OFFSET +  16u)    /**< DMA error interrupt channels 0-63 */
#define OS_ISR_CPM_IRQn                           (OS_IRQ_ID_OFFSET +  17u)    /**< FPU etc. interrupt */
#define OS_ISR_FC_IRQn                            (OS_IRQ_ID_OFFSET +  18u)    /**< Flash Controller Command complete, time out etc. interrupt  */
#define OS_ISR_LVD_LVW_IRQn                       (OS_IRQ_ID_OFFSET +  19u)    /**< HVD/LVD etc. interrupt */
#define OS_ISR_TMU_IRQn                           (OS_IRQ_ID_OFFSET +  20u)    /**< Temperature Monitor Unit interrupt */
#define OS_ISR_WDOG0_IRQn                         (OS_IRQ_ID_OFFSET +  21u)    /**< Interrupt request out before wdg0 reset out */
#define OS_ISR_WDOG1_IRQn                         (OS_IRQ_ID_OFFSET +  22u)    /**< Interrupt request out before wdg1 reset out */
#define OS_ISR_FCSMU0_IRQn                        (OS_IRQ_ID_OFFSET +  23u)    /**< Fault Control and Safety Manage Unit */
#define OS_ISR_STCU0_IRQn                         (OS_IRQ_ID_OFFSET +  24u)    /**< Safety Control Unit interrupt */
#define OS_ISR_ERM_fault_IRQn                     (OS_IRQ_ID_OFFSET +  25u)    /**< ERM single- or double-bit error interrupt */
#define OS_ISR_MAM0_IRQn                          (OS_IRQ_ID_OFFSET +  26u)    /**< Matrix Access Monitor interrupt */
#define OS_ISR_RGM_Pre_IRQn                       (OS_IRQ_ID_OFFSET +  27u)    /**< RGM pre-reset Interrupt */
#define OS_ISR_INTM0_IRQn                         (OS_IRQ_ID_OFFSET +  28u)    /**< INTM0 timeout interrupt */
#define OS_ISR_ISM0_IRQn                          (OS_IRQ_ID_OFFSET +  29u)    /**< ISM0 interrupt */
#define OS_ISR_MB_IRQn                            (OS_IRQ_ID_OFFSET +  30u)    /**< Mail Box interrupt */
#define OS_ISR_SCG_IRQn                           (OS_IRQ_ID_OFFSET +  31u)    /**< SCG bus interrupt request  */
#define OS_ISR_CMU0_IRQn                          (OS_IRQ_ID_OFFSET +  32u)    /**< CMU0 interrupt */
#define OS_ISR_CMU1_IRQn                          (OS_IRQ_ID_OFFSET +  33u)    /**< CMU1 interrupt */
#define OS_ISR_CMU2_IRQn                          (OS_IRQ_ID_OFFSET +  34u)    /**< CMU2 interrupt */
#define OS_ISR_CMU3_IRQn                          (OS_IRQ_ID_OFFSET +  35u)    /**< CMU3 interrupt */
#define OS_ISR_CMU4_IRQn                          (OS_IRQ_ID_OFFSET +  36u)    /**< CMU4 interrupt */
#define OS_ISR_TSTMP0_IRQn                        (OS_IRQ_ID_OFFSET +  37u)    /**< TimerStamp0 interrupt */
#define OS_ISR_TSTMP1_IRQn                        (OS_IRQ_ID_OFFSET +  38u)    /**< TimerStamp1 interrupt */
#define OS_ISR_CORDIC_IRQn                        (OS_IRQ_ID_OFFSET +  39u)    /**< CORDIC Accelerator interrupt */
#define OS_ISR_HSM0_ERR_IRQn                      (OS_IRQ_ID_OFFSET +  40u)    /**< HSM error interrupt */
#define OS_ISR_FCPIT0_IRQn                        (OS_IRQ_ID_OFFSET +  41u)    /**< FCPIT interrupt */
#define OS_ISR_RTC_IRQn                           (OS_IRQ_ID_OFFSET +  42u)    /**< RTC alarm or seconds interrupt */
#define OS_ISR_AONTIMER_IRQn                      (OS_IRQ_ID_OFFSET +  43u)    /**< AONTIMER interrupt request */
#define OS_ISR_SWI_IRQn                           (OS_IRQ_ID_OFFSET +  44u)    /**< Software interrupt  */
#define OS_ISR_FREQM_IRQn                         (OS_IRQ_ID_OFFSET +  45u)    /**< FREQM interrupt */
#define OS_ISR_ADC0_IRQn                          (OS_IRQ_ID_OFFSET +  46u)    /**< ADC0 interrupt request */
#define OS_ISR_ADC1_IRQn                          (OS_IRQ_ID_OFFSET +  47u)    /**< ADC1 interrupt request */
#define OS_ISR_PTIMER0_IRQn                       (OS_IRQ_ID_OFFSET +  48u)    /**< PTIMER0 interrupt */
#define OS_ISR_PTIMER1_IRQn                       (OS_IRQ_ID_OFFSET +  49u)    /**< PTIMER1 interrupt */
#define OS_ISR_FlexCAN0_IRQn                      (OS_IRQ_ID_OFFSET +  50u)    /**< FLEXCAN0 interrupt */
#define OS_ISR_FlexCAN1_IRQn                      (OS_IRQ_ID_OFFSET +  51u)    /**< FLEXCAN1 interrupt */
#define OS_ISR_FlexCAN2_IRQn                      (OS_IRQ_ID_OFFSET +  52u)    /**< FLEXCAN2 interrupt */
#define OS_ISR_FlexCAN3_IRQn                      (OS_IRQ_ID_OFFSET +  53u)    /**< FLEXCAN3 interrupt */
#define OS_ISR_FCIIC0_IRQn                        (OS_IRQ_ID_OFFSET +  54u)    /**< FCIIC0 Interrupt */
#define OS_ISR_FCIIC1_IRQn                        (OS_IRQ_ID_OFFSET +  55u)    /**< FCIIC1 Interrupt */
#define OS_ISR_FCSPI0_IRQn                        (OS_IRQ_ID_OFFSET +  56u)    /**< FCSPI0 Interrupt */
#define OS_ISR_FCSPI1_IRQn                        (OS_IRQ_ID_OFFSET +  57u)    /**< FCSPI1 Interrupt */
#define OS_ISR_FCSPI2_IRQn                        (OS_IRQ_ID_OFFSET +  58u)    /**< FCSPI2 Interrupt */
#define OS_ISR_FCSPI3_IRQn                        (OS_IRQ_ID_OFFSET +  59u)    /**< FCSPI3 Interrupt */
#define OS_ISR_FCSPI4_IRQn                        (OS_IRQ_ID_OFFSET +  60u)    /**< FCSPI4 Interrupt */
#define OS_ISR_FCSPI5_IRQn                        (OS_IRQ_ID_OFFSET +  61u)    /**< FCSPI5 Interrupt */
#define OS_ISR_FCUART0_IRQn                       (OS_IRQ_ID_OFFSET +  62u)    /**< FCUART0 Interrupt */
#define OS_ISR_FCUART1_IRQn                       (OS_IRQ_ID_OFFSET +  63u)    /**< FCUART1 Interrupt */
#define OS_ISR_FCUART2_IRQn                       (OS_IRQ_ID_OFFSET +  64u)    /**< FCUART2 Interrupt */
#define OS_ISR_FCUART3_IRQn                       (OS_IRQ_ID_OFFSET +  65u)    /**< FCUART3 Interrupt */
#define OS_ISR_FCUART4_IRQn                       (OS_IRQ_ID_OFFSET +  66u)    /**< FCUART4 Interrupt */
#define OS_ISR_FCUART5_IRQn                       (OS_IRQ_ID_OFFSET +  67u)    /**< FCUART5 Interrupt */
#define OS_ISR_FCUART6_IRQn                       (OS_IRQ_ID_OFFSET +  68u)    /**< FCUART6 Interrupt */
#define OS_ISR_FCUART7_IRQn                       (OS_IRQ_ID_OFFSET +  69u)    /**< FCUART7 Interrupt */
#define OS_ISR_FTU0_IRQn                          (OS_IRQ_ID_OFFSET +  70u)    /**< FTU0 all source interrupt */
#define OS_ISR_FTU1_IRQn                          (OS_IRQ_ID_OFFSET +  71u)    /**< FTU1 all source interrupt */
#define OS_ISR_FTU2_IRQn                          (OS_IRQ_ID_OFFSET +  72u)    /**< FTU2 all source interrupt */
#define OS_ISR_FTU3_IRQn                          (OS_IRQ_ID_OFFSET +  73u)    /**< FTU3 all source interrupt */
#define OS_ISR_FTU4_IRQn                          (OS_IRQ_ID_OFFSET +  74u)    /**< FTU4 all source interrupt */
#define OS_ISR_FTU5_IRQn                          (OS_IRQ_ID_OFFSET +  75u)    /**< FTU5 all source interrupt */
#define OS_ISR_FTU6_IRQn                          (OS_IRQ_ID_OFFSET +  76u)    /**< FTU6 all source interrupt */
#define OS_ISR_FTU7_IRQn                          (OS_IRQ_ID_OFFSET +  77u)    /**< FTU7 all source interrupt */
#define OS_ISR_CMP0_IRQn                          (OS_IRQ_ID_OFFSET +  78u)    /**< CMP0 all source interrupt */
#define OS_ISR_CMP1_IRQn                          (OS_IRQ_ID_OFFSET +  79u)    /**< CMP1 all source interrupt */
#define OS_ISR_PORTA_IRQn                         (OS_IRQ_ID_OFFSET +  80u)    /**< Port A pin detect interrupt */
#define OS_ISR_PORTB_IRQn                         (OS_IRQ_ID_OFFSET +  81u)    /**< Port B pin detect interrupt */
#define OS_ISR_PORTC_IRQn                         (OS_IRQ_ID_OFFSET +  82u)    /**< Port C pin detect interrupt */
#define OS_ISR_PORTD_IRQn                         (OS_IRQ_ID_OFFSET +  83u)    /**< Port D pin detect interrupt */
#define OS_ISR_PORTE_IRQn                         (OS_IRQ_ID_OFFSET +  84u)    /**< Port E pin detect interrupt */
#define OS_ISR_MSC0_IRQn                          (OS_IRQ_ID_OFFSET +  85u)    /**< MSC Interrupt */
#define OS_ISR_SENT0_IRQn                         (OS_IRQ_ID_OFFSET +  86u)    /**< SENT all interrupt (fast or slow) */
#define OS_ISR_TPU0_CH0_7_IRQn                    (OS_IRQ_ID_OFFSET +  87u)    /**< TPU0 CH0-7 interrupt */
#define OS_ISR_TPU0_CH8_15_IRQn                   (OS_IRQ_ID_OFFSET +  88u)    /**< TPU0 CH8-15 interrupt */
#define OS_ISR_TPU0_CH16_23_IRQn                  (OS_IRQ_ID_OFFSET +  89u)    /**< TPU0 CH16-23 interrupt */
#define OS_ISR_TPU0_CH24_31_IRQn                  (OS_IRQ_ID_OFFSET +  90u)    /**< TPU0 CH24-31 interrupt */
#define OS_ISR_HSM0_IRQn                          (OS_IRQ_ID_OFFSET +  91u)    /**< HSM crypto interrupt */
/* Interrupt Service Provider */
#define OS_ARCH_INT_CPU0 (0x00000000u)

typedef void (*Os_isrhnd)(void);

typedef struct
{
    uint32 IntPrio;
    Os_isrhnd Isr;
} Os_IntInstallType;

/* Timing protection. */
#if (TRUE == CFG_TIMING_PROTECTION_ENABLE)
/******************************************************************************/
/*
 * Brief                <Disable all interrupts except for those related to time protection.>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Non Reentrant>
 * Param-Name[in]       <None>
 * Param-Name[out]      <None>
 * Param-Name[in/out]   <None>
 * Return               <None>
 * PreCondition         <None>
 * CallByAPI            <Os_DisableAllInterrupts,Os_SuspendAllInterrupts>
 * REQ ID               <None>
 */
/******************************************************************************/
extern void Os_Hal_DisableAllInt_ButTimingProtInt(Os_CoreIdType coreID);
/******************************************************************************/
/*
 * Brief                <Enable all interrupts except for the time protection interrupt.>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Non Reentrant>
 * Param-Name[in]       <None>
 * Param-Name[out]      <None>
 * Param-Name[in/out]   <None>
 * Return               <None>
 * PreCondition         <None>
 * CallByAPI            <Os_EnableAllInterrupts,Os_ResumeAllInterrupts>
 * REQ ID               <None>
 */
/******************************************************************************/
extern void Os_Hal_EnableAllInt_ButTimingProtInt(Os_CoreIdType coreID);
#endif /* TRUE == CFG_TIMING_PROTECTION_ENABLE */
#endif /* #ifndef ARCH_IRQ_H */
