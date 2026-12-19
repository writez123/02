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
**  FILENAME    : Arch_Context.h                                               **
**                                                                            **
**  Created on  :                                                             **
**  Author      : i-soft-os                                                   **
**  Vendor      :                                                             **
**  DESCRIPTION :                                                             **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform r19                         **
**  Version :   AUTOSAR classic Platform R19--Function Safety                 **
**                                                                            **
*******************************************************************************/

#include "Os_Compiler.h"

#include "Os_Cfg_S.h"

    OS_SYNTAX_UNIFIED
    .text
    OS_ALIGN 2
    OS_THUMB

/*=======[E X T E R N A L   D A T A]==========================================*/
    OS_EXTERN Os_LocalVector
    OS_EXTERN Os_Isr2_Ipl_Limit
    OS_EXTERN Os_ArchGetPreMasterSP
/*=======[M A C R O S]========================================================*/



/*=======[F U N C T I O N   I M P L E M E N T A T I O N S]====================*/
/*****************************************************************************/
/*
 * Brief                <Switch tasks>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Non Reentrant>
 * Param-Name[in]       <None>
 * Param-Name[out]      <None>
 * Param-Name[in/out]   <None>
 * Return               <None>
 * PreCondition         <None>
 * CallByAPI            <System services>
 * REQ ID               <None>
 */
/*****************************************************************************/
THUMB_FUNC
.global PendSV_Handler
PendSV_Handler:
	cpsid i
OS_IS_FIRST_DISPATCH:
    push {lr}
    bl Os_ArchIsFirstDispatch
    pop {lr}
    cmp r0, #0
    bne     lable
    mrs r0, psp
    isb

    /* Is the task using the FPU context?  If so, push high vfp registers. */
    tst r14, #0x10
    it eq
    vstmdbeq r0!, {s16-s31}
    
    /* Save the CONTROL and other core registers. */
    mrs r3,control
    stmdb r0!, {r3-r11, r14}

    push {lr}
    bl Os_ArchSetRunningTaskStack
    pop {lr}

lable:                               
    dsb                               
    isb                                

    push {lr}
    bl Os_SwitchTask
    pop {lr}

    push {lr}
    bl Os_ArchGetRunningTaskStack
    pop {lr}

    ldmia r0!, {r3-r11, r14}
    msr control,r3    /*CONTROL register*/
    
    /* Is the task using the FPU context?  If so, pop the high vfp registers
    too.*/
    tst r14, #0x10
    it eq
    vldmiaeq r0!, {s16-s31}
           
    msr psp, r0                      
    dsb                 
    isb                 
    cpsie i
    bx lr

    .endf PendSV_Handler

.global FORCE_INTERRUPT_EXIT
FORCE_INTERRUPT_EXIT:
    push    {r0-r9, r14}
    bl      Os_ArchGetPreMasterSP
    /* Load the EXC-RETURN value saved by the current interrupt */           
    ldr     r14, [r0, #36]    
    /* Load constants */
    ldr     r8, =0xFFFFFE00
    ldr     r9, =0xABCDEE00
    tst     r14, #0x10
    beq     float_context_1
    ldr     r14, [r0, #0x3C]
    add     r6,  r0,#0x28  
    add     r0,  r0,#0x48
    b       check_loop
float_context_1:
    ldr     r14, [r0,#0x7C]
    add     r6,  r0,#0x68  
    add     r0,  r0,#0xD0
check_loop:
    /* whether any other interrupt stack frames on the current stack */
    ldr     r7, [r6]
    and     r4, r7, r8         
    cmp     r4, r9
    bne     TEMP_EXIT
    /* Simulate interrupt exit */  
    ldr     r4, =Os_IsrTempIPSR     
    mov     r6, #0x1FFu
    and     r6, r6, r7         
    str     r6, [r4]         
    push    {r14}
    bl      TERMINATEISR_ISR
    pop     {r14}
    tst     r14, #0x10
    beq     float_context_2
    ldr     r14, [r0,#0x14]
    mov     r6,  r0
    add     r0,  r0,#0x20
    b check_loop
float_context_2:
    ldr     r14, [r0,#0x14]
    mov     r6,  r0
    add     r0,  r0,#0x68
    b check_loop
TEMP_EXIT:
    pop    {r0-r9, r14}
    bx lr

    .endf FORCE_INTERRUPT_EXIT

/*****************************************************************************/
/*
 * Brief                <terminate isr>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Non Reentrant>
 * Param-Name[in]       <None>
 * Param-Name[out]      <None>
 * Param-Name[in/out]   <None>
 * Return               <None>
 * PreCondition         <None>
 * CallByAPI            <System services>
 * REQ ID               <None>
 */
/*****************************************************************************/

.global TERMINATEISR_ISR
TERMINATEISR_ISR:
    push {r0}
    ldr r0, =Os_IsrTempIPSR
    ldr r0, [r0]
    ORR  R0, R0, #0x01000000U
    push {r0}  /*xpsr*/   
	ldr r0, =TERMINATEISR_ISR_1
	push {r0}
	push {R14}
	push {R12}
	push {R3}
	push {R2}
	push {R1}
	push {R0}
	ldr lr, =0xfffffff1
	bx lr

TERMINATEISR_ISR_1:
    pop {r0}
    bx lr
    .endf TERMINATEISR_ISR
/*****************************************************************************/
/*
 * Brief                <Unified entrance for interruption>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Non Reentrant>
 * Param-Name[in]       <None>
 * Param-Name[out]      <None>
 * Param-Name[in/out]   <None>
 * Return               <None>
 * PreCondition         <None>
 * CallByAPI            <System services>
 * REQ ID               <None>
 */
/*****************************************************************************/

.global armv7_default_isr
armv7_default_isr:
Os_DisableInt:
    cpsid i
    mrs     r12, ipsr
    lsl     r12, r12, #2
/* save context */
OS_SAVE_CONTEXT:
    mrs     r0, msp
    isb
    tst     r14, #0x10                  
    it eq                  
    vstmdbeq r0!, {s16-s31} 
    mrs     r3,control
    stmdb   r0!, {r3-r11, r14}
    msr     msp, r0
    dsb
    isb
/* Save msp in "Os_ArchMasterSp_ARRAY" */
OS_SAVE_MSP:
    mrs     r0, msp
    push    {lr}
    bl      Os_ArchSaveMasterSP
    pop     {lr}
/* Jump to the Handler for interruption */
OS_JUMP_TO_HANDLER:
    ldr     r1, =Os_LocalVector
    add     r1, r1, r12
    ldr     r12, [r1]
    bx      r12
OS_ALIGN 4
.ltorg

    .endf armv7_default_isr
/*****************************************************************************/
/*
 * Brief                <Call by Spin-lock API>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Non Reentrant>
 * Param-Name[in]       <None>
 * Param-Name[out]      <None>
 * Param-Name[in/out]   <None>
 * Return               <None>
 * PreCondition         <None>
 * CallByAPI            <System services>
 * REQ ID               <None>
 */
/*****************************************************************************/
THUMB_FUNC
.global Os_Hal_CmpSwapW
Os_Hal_CmpSwapW:
    push    {r4,lr}
    ldrex   r4, [r0]
    cmp     r4,r1
    bne     ClearExclusive
    STREX   r4, r2, [r0]
    mov     r0, r4
    b       CmpExit
ClearExclusive:
    clrex
CmpExit:
    pop {r4,pc}

OS_ALIGN 4
.ltorg
    .endf Os_Hal_CmpSwapW
/*=======[E N D   O F   F I L E]==============================================*/
