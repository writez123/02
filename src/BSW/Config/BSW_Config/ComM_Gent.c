/*==============================================================================*/
/**
 *
 * Copyright (C) iSOFT   (2023)
 *
 * All rights reserved.
 *
 * This document contains proprietary information belonging to iSOFT.
 * Passing on and copying of this document, and communication
 * of its contents is not permitted without prior written authorization.
 * 
 ********************************************************************************
 * 
 *  @MCU                : FC7240F2MDS
 *  @file               : ComM_Gent.c
 *  @author             : iSoft
 *  @date               : 2026-04-08 10:54:30
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*=================================================[inclusions]=======================================================*/
#include "ComM_Internal.h"
#include "SchM_ComM.h"
#include "ComM_Ch.h"
#include "ComM_Pnc.h"
/*============================================[external date declarations]============================================*/

BEGIN_C_DECLS
/*==========================================[external function definitions]===========================================*/

END_C_DECLS
/*==========================================[external function definitions]===========================================*/
#define COMM_START_SEC_CODE
#include "ComM_MemMap.h"
FUNC(void, COMM_CODE) ComM_MainFunction_ComMChannel_0(void)
{
    if (ComM_InitStatus == COMM_INIT)
    {
        if (ComM_ConfigPtr->ComMPncEnabled)
        {
            ComM_PncMainFunction();
            ComM_PncProcessTimer();
        }
        ComM_ChProcessTimer(0);
    }
}
#define COMM_STOP_SEC_CODE
#include "ComM_MemMap.h"

