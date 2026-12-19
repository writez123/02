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
 *  @file               : J1939Nm_PBcfg.c
 *  @author             : iSoft
 *  @date               : 2026-05-11 13:36:28
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "J1939Nm.h"

/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/

#define J1939NM_START_SEC_CONST_PBCFG_UNSPECIFIED
#include "J1939Nm_MemMap.h"
/* PRQA S 3408,1504++ */ /* VL_J1939Nm_3408, VL_J1939Nm_1504 */
CONST(J1939Nm_NodeNAMEAdressPBcfgType, J1939NM_VAR_UNSPECIFIED)
nodesNAMEAdress[J1939NM_NODE_NUMBER_MAX] =
/* PRQA S 3408,1504-- */
{
    {
        (uint64)0x580e021900c00004u, /* Node Name */
        0x32 /* preferredAddress */
    }
};

/*******************************************************************************
**                      Global Variable Definitions                           **
*******************************************************************************/

/*This is the base type for the configuration of the J1939 Network Management
 * module. A pointer to an instance of this structure will be used in the
 * initialization of the J1939 Network Management module.*/
CONST(J1939Nm_ConfigType, J1939NM_CONST_UNSPECIFIED)
J1939Nm_Config =
{
    /*really used node-channel configured when POST-BUILD, which is also
     * restricted by link time node-channel relationship*/
    {
        {
            TRUE
        },
    },
    /*use an initial address claim or not*/
    {
        TRUE
    },
    {
        &nodesNAMEAdress[0]
    } /*Node PB configuration*/
};

#define J1939NM_STOP_SEC_CONST_PBCFG_UNSPECIFIED
#include "J1939Nm_MemMap.h"

