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
 *  @file               : ComM_Com.c
 *  @author             : iSoft
 *  @date               : 2026-04-08 10:54:30
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*=================================================[inclusions]=======================================================*/
#include "Std_Types.h"
#include "ComM_Types.h"
#include "ComM_Cfg.h"
#include "ComM_Com.h"
#include "ComM_Pnc.h"

/*==========================================[external function definitions]===========================================*/
void ComM_COMCbk_ComSignal_CanNmEira_Rx(void)
{
    ComM_ComEiraRxIndication(0u);
}

