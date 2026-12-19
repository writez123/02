/**
 * COPYRIGHT
 * ---------------------------------------------------------------------------------------------------------------------
 * Copyright (c) iSOFT INFRASTRUCTURE SOFTWARE CO., LTD. This software is proprietary to
 * iSOFT INFRASTRUCTURE SOFTWARE CO., LTD., and all rights are reserved by iSOFT INFRASTRUCTURE SOFTWARE CO., LTD.
 * Without the express written permission of the company, no organization or individual may copy, install, trial,
 * distribute, or reverse engineer this software. For terms of use and further details, please refer to the End User
 * License Agreement (EULA) or contact us business@i-soft.com.cn for more assistance.
 *
 * This file contains code from iSoft, which is licensed under the LGPL-2.1. However, due to a special exception,
 * you are not required to comply with the provisions of section 6a of LGPL-2.1. Specifically, you may distribute
 * your software, including this file, under terms of your choice, including proprietary licenses, without needing to
 * provide the source code or object code as specified in section 6a. For more details, please refer to the project's
 * LICENSE and EXCEPTION files and the specific exception statement.
 * ---------------------------------------------------------------------------------------------------------------------
 * FILE DESCRIPTION
 * ---------------------------------------------------------------------------------------------------------------------
 * @MCU               : FC7240F2MDS
 * @file              : Rte_CpApComOutput_Type.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:10
 * @customer          : iSoft
 * @description       : Application Types Header File for 
SWC-CpApComOutput
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/
#ifndef RTE_CPAPCOMOUTPUT_TYPE_H
#define RTE_CPAPCOMOUTPUT_TYPE_H
/* PRQA S 1710 EOF */ /* VL_Rte_SimilarIdentifier */
#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_Type.h"
/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/
/* ActivationReason */



/* Enumeration Data Types */
#ifndef FALSE
#define FALSE 0
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef DEM_UDS_STATUS_TF
#define DEM_UDS_STATUS_TF 0x01U
#endif
#ifndef DEM_UDS_STATUS_TFTOC
#define DEM_UDS_STATUS_TFTOC 0x02U
#endif
#ifndef DEM_UDS_STATUS_PDTC
#define DEM_UDS_STATUS_PDTC 0x04U
#endif
#ifndef DEM_UDS_STATUS_CDTC
#define DEM_UDS_STATUS_CDTC 0x08U
#endif
#ifndef DEM_UDS_STATUS_TNCSLC
#define DEM_UDS_STATUS_TNCSLC 0x10U
#endif
#ifndef DEM_UDS_STATUS_TFSLC
#define DEM_UDS_STATUS_TFSLC 0x20U
#endif
#ifndef DEM_UDS_STATUS_TNCTOC
#define DEM_UDS_STATUS_TNCTOC 0x40U
#endif
#ifndef DEM_UDS_STATUS_WIR
#define DEM_UDS_STATUS_WIR 0x80U
#endif
#define uint16_LowerLimit 0U
#define uint16_UpperLimit 65535U
#define sint16_LowerLimit -32768
#define sint16_UpperLimit 32767
#define uint8_LowerLimit 0U
#define uint8_UpperLimit 255U
#define sint32_LowerLimit -2147483648L
#define sint32_UpperLimit 2147483647L
#define boolean_LowerLimit 0
#define boolean_UpperLimit 1

/* Implementation Data Type symbols */
      
/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Declaration                               **
*******************************************************************************/

/*******************************************************************************
**                      Global Functions                                      **
*******************************************************************************/
#ifdef __cplusplus
} /* extern "C" */
#endif 
#endif /* RTE_CPAPCOMOUTPUT_TYPE_H */
