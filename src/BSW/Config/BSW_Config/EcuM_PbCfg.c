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
 *  @file               : EcuM_PbCfg.c
 *  @author             : iSoft
 *  @date               : 2026-10-26 17:51:59
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "EcuM.h"
#include "Det.h"
#include "Dem.h"
#include "Port.h"
#include "Can.h"
#include "Gpt.h"
#include "Fls.h"
#include "Fee.h"
#include "Adc.h"
#include "Pwm.h"
#include "Spi.h"
#include "Icu.h"
#include "CanIf.h"
#include "CanSM.h"
#include "PduR.h"
#include "Com.h"
#include "ComM.h"
#include "CanTp.h"
#include "Dcm.h"
#include "Nm.h"
#include "CanNm.h"
#include "NvM.h"
#include "WdgM.h"
#include "StbM.h"
#include "CanTSyn.h"
#include "Xcp.h"
#include "Crypto_ISoft.h"
#include "CryIf.h"
#include "Csm.h"
#include "SecOC.h"
#include "J1939Nm.h"
#include "J1939Dcm.h"
#include "J1939Tp.h"

/*******************************************************************************
**                      Global Constant Definitions                           **
*******************************************************************************/
#define ECUM_START_SEC_PBCFG_GLOBALROOT
#include "EcuM_MemMap.h"
static CONST(EcuM_GenBSWPbCfgType, ECUM_VAR_NO_INIT) EcuM_GenMcalConfig =
{
    NULL_PTR, /*bswmPbCfg*/
    (const void *)&Port_Config,
    (const void *)&Can_Config,
    (const void *)&Gpt_Config,
    (const void *)&Fls_Config,
    NULL_PTR,
    (const void *)&Adc_Config,
    (const void *)&Pwm_Config,
    (const void *)&Spi_Config,
    (const void *)&Icu_Config,
    (const void *)&CanIf_InitCfgSet,
    (const void *)&CanSM_Config,
    (const void *)&PduR_PBConfigData,
    (const void *)&Com_PBConfigData,
    (const void *)&ComM_Config,
    (const void *)&CanTp_Config,
    (const void *)&Dcm_Cfg,
    (const void *)&Nm_Config,
    (const void *)&CanNm_Config,
    NULL_PTR,
    (const void *)&WdgMConfigRoot[0],
    (const void *)&StbM_Config,
    (const void *)&CanTSyn_config,
    (const void *)&Xcp_PBConfig,
    (const void *)&SecOC_ConfigData,
    (const void *)&J1939Nm_Config,
    (const void *)&J1939Dcm_Config,
    (const void *)&J1939Tp_Config,
    (const void *)&DemPbCfg,
};
CONST(EcuM_ConfigType, ECUM_VAR_NO_INIT) EcuM_Config = /* PRQA S 3408,1533 */ /* VL_EcuM_3408,VL_QAC_OneRefSymbol */
{
    666,    /*EcuMConfigConsistencyHash*/
    OSDEFAULTAPPMODE,    /*EcuMDefaultAppMode*/
    ECUM_SHUTDOWN_TARGET_OFF,
    0,
    &EcuM_GenMcalConfig
};
#define ECUM_STOP_SEC_PBCFG_GLOBALROOT
#include "EcuM_MemMap.h"

/*******************************************************************************
**                            General Notes                                   **
*******************************************************************************/
/* PRQA S 6610,6530 EOF */ /* VL_MTR_EcuM_STCDN, VL_MTR_EcuM_STECT */

