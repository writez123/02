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
 *  @file               : Rte_E2EXf_LCfg.c
 *  @author             : iSoft
 *  @date               : 2026-04-23 16:01:33
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Imported Compiler Switch Check                        **
*******************************************************************************/
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_E2EXf_LCfg.h"
#include "Rte_Xf_Cfg.h"
/*******************************************************************************
**                       Version  Check                                       **
*******************************************************************************/
/*******************************************************************************
**                      Private Macro Definitions                             **
*******************************************************************************/
/*******************************************************************************
**                      Private Type Definitions                              **
*******************************************************************************/
/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/
/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/
/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
/* PRQA S 0779 ++ */ /* MISRA Rule 1.3,Rule 5.2 */
#define RTE_E2EXF_START_SEC_PBCFG_DATA_UNSPECIFIED
#include "Rte_E2EXf_MemMap.h"
CONST(EndToEndTransformationDescriptionType_PROFILE_01, E2EXF_CONST) EndToEndTransformationDescription_0 =
{
    8,            /*counterOffset*/
    0,            /*crcOffset*/
    ALL16BIT,    /*dataIdMode*/
    12,            /*dataIdNibbleOffset*/
    3,            /*maxDeltaCounter*/
    0,            /*maxErrorStateInit*/
    0,            /*maxErrorStateInvalid*/
    0,            /*maxErrorStateValid*/
    14,            /*maxNoNewOrRepeatedData*/
    1,            /*minOkStateInit*/
    1,            /*minOkStateInvalid*/
    1,            /*minOkStateValid*/
    R4_2,            /*profileBehavior*/
    "PROFILE_01",    /*PROFILE_01*/
    1,            /*syncCounterInit*/
    0,            /*upperHeaderBitsToShift*/
    1,            /*windowSizeInit*/
    1,            /*windowSizeValid*/
    1,            /*windowSizeInvalid*/
    TRUE        /*clearFromValidToInvalid*/
};
#define RTE_E2EXF_STOP_SEC_PBCFG_DATA_UNSPECIFIED
#include "Rte_E2EXf_MemMap.h"

#define RTE_E2EXF_START_SEC_PBCFG_DATA_UNSPECIFIED
#include "Rte_E2EXf_MemMap.h"
static CONST(EndToEndTransformationISignalPropsType_PROFILE_01, E2EXF_CONST) EndToEndTransformationISignalProps_0x2C0_Rx =
{
    0x1234u,            /*dataId*/
    160,            /*dataLength*/
};
#define RTE_E2EXF_STOP_SEC_PBCFG_DATA_UNSPECIFIED
#include "Rte_E2EXf_MemMap.h"

#define RTE_E2EXF_START_SEC_PBCFG_DATA_UNSPECIFIED
#include "Rte_E2EXf_MemMap.h"
static CONST(EndToEndTransformationISignalPropsType_PROFILE_01, E2EXF_CONST) EndToEndTransformationISignalProps_0x3C0_Tx =
{
    0x1234u,            /*dataId*/
    160,            /*dataLength*/
};
#define RTE_E2EXF_STOP_SEC_PBCFG_DATA_UNSPECIFIED
#include "Rte_E2EXf_MemMap.h"

#define RTE_E2EXF_START_SEC_PBCFG_DATA_UNSPECIFIED
#include "Rte_E2EXf_MemMap.h"
static CONST(E2EXf_ConfigType_PROFILE_01, E2EXF_CONST) E2ETransformer_profile01[2] =
{
   {
       &TransformationTechnology_P01,
       &EndToEndTransformationISignalProps_0x2C0_Rx,
       NULL_PTR
   },
   {
       &TransformationTechnology_P01,
       &EndToEndTransformationISignalProps_0x3C0_Tx,
       NULL_PTR
   }
};
#define RTE_E2EXF_STOP_SEC_PBCFG_DATA_UNSPECIFIED
#include "Rte_E2EXf_MemMap.h"

#define RTE_E2EXF_START_SEC_PBCFG_DATA_UNSPECIFIED
#include "Rte_E2EXf_MemMap.h"
CONST(E2EXf_ConfigType, E2EXF_CONST) E2EXf_Config =
{
    E2ETransformer_profile01,
};

#define RTE_E2EXF_STOP_SEC_PBCFG_DATA_UNSPECIFIED
#include "Rte_E2EXf_MemMap.h"
/* PRQA S 0779 -- */ /* MISRA Rule 1.3,Rule 5.2 */

