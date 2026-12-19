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
 *  @file               : NvM_Cfg.h
 *  @author             : iSoft
 *  @date               : 2026-11-02 11:30:57
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#ifndef NVM_CFG_H
#define NVM_CFG_H
/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/

#define NVM_CFG_SW_MAJOR_VERSION 2U
#define NVM_CFG_SW_MINOR_VERSION 0U
#define NVM_CFG_SW_PATCH_VERSION 0U

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Std_Types.h"
/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
#define NVM_API_CONFIG_CLASS                            NVM_API_CONFIG_CLASS_3
#define NVM_BSWM_MULTIBLOCK_JOBSTATUS_INFORMATION        STD_ON
#define NVM_BSWM_SINGLEBLOCK_JOBSTATUS_INFORMATION      STD_OFF
#define NVM_COMPILED_CONFIG_ID                          (0xaabbu)
#define NVM_CRC_NUM_OF_BYTES                              (0x80u)
#define NVM_DATASET_SELECTION_BITS                      (0x8u)
#define NVM_DEV_ERROR_DETECT                            STD_OFF
#define NVM_DRV_MODE_SWITCH                                 STD_OFF
#define NVM_DYNAMIC_CONFIGURATION                         STD_OFF
#define NVM_JOB_PRIORITIZATION                            STD_OFF
#define NVM_POLLING_MODE                                STD_ON
#define NVM_REPEAT_MIRROR_OPERATIONS                      (0x5u)
#define NVM_SET_RAM_BLOCK_STATUS_API                    STD_OFF
#define NVM_SIZE_IMMEDIATE_JOB_QUEUE                    (0x0u)
#define NVM_SIZE_STANDARD_JOB_QUEUE                        (0x1eu)
#define NVM_VERSION_INFO_API                            STD_OFF
#define NVM_INCLUDE_CRC                                 STD_ON
#define NVM_CRC_TYPE_8                                  STD_OFF
#define NVM_CRC_TYPE_16                                 STD_ON
#define NVM_CRC_TYPE_32                                 STD_OFF
#define NVM_DEM_PRODUCTION_ERROR_DETECT                 STD_OFF

#define NVM_DEM_E_HARDWARE                                STD_OFF
#define NVM_DEM_E_INTEGRITY_FAILED                        STD_OFF
#define NVM_DEM_E_LOSS_OF_REDUNDANCY                      STD_OFF
#define NVM_DEM_E_REQ_FAILED                              STD_OFF
#define NVM_DEM_E_VERIFY_FAILED                           STD_OFF
#define NVM_DEM_E_WRITE_PROTECTED                         STD_OFF
#define NVM_DEM_E_WRONG_BLOCK_ID                          STD_OFF

/*The following definitions used to index NVM block for SW */
#define NvMBlock_Dcm               2U
#define NvMBlock_UDS_InternalData               3U
#define NvMBlock_All_EventEntry               4U
#define NvMBlock_CtCddMotPos               5U
#define NvMBlock_AngleOffset               6U
#define NvMBlock_SEndSdyAngle               7U
#define NvMBlock_DMS_St               8U
#define NvMBlock_Pdc_LongTermCalTorque               9U
#define NvMBlock_FricComp_LongTermCalTorque               10U
#define NvMBlock_DID_0xF190_VIN               11U

/*The total number of user configured*/
#define NVM_BLOCK_NUM_ALL                                 11U
#define NVM_REDUNDANT_ALL                                  9U

#define NVM_MAX_LENGTH_CONFIGED_RAM_MIRROR                0U

#define NVM_MAX_LENGTH_NV_BLOCK                            408U
#define NVM_MAX_LENGTH_REDUNDANT_BLOCK                    32U

#if (STD_ON==NVM_JOB_PRIORITIZATION)
/* The priority table size*/
#define NVM_TABLE_SIZE_PRIORITY                          2U
/*The total number of different priority*/
#define NVM_TOTAL_NUM_DIFF_PRI                             NVM_TABLE_SIZE_PRIORITY
#endif

extern VAR(uint8, NVM_VAR_NOINIT) NvMBlockRamBuffer1[2];

extern VAR(uint32, NVM_VAR_NOINIT) NvMCrcBuf_NvMBlock_ConfigID[1];
extern VAR(uint32, NVM_VAR_NOINIT) NvMCrcBuf_NvMBlock_Dcm[1];
extern VAR(uint32, NVM_VAR_NOINIT) NvMCrcBuf_NvMBlock_UDS_InternalData[1];
extern VAR(uint32, NVM_VAR_NOINIT) NvMCrcBuf_NvMBlock_All_EventEntry[1];
extern VAR(uint32, NVM_VAR_NOINIT) NvMCrcBuf_NvMBlock_CtCddMotPos[1];
extern VAR(uint32, NVM_VAR_NOINIT) NvMCrcBuf_NvMBlock_AngleOffset[1];
extern VAR(uint32, NVM_VAR_NOINIT) NvMCrcBuf_NvMBlock_SEndSdyAngle[1];
extern VAR(uint32, NVM_VAR_NOINIT) NvMCrcBuf_NvMBlock_DMS_St[1];
extern VAR(uint32, NVM_VAR_NOINIT) NvMCrcBuf_NvMBlock_Pdc_LongTermCalTorque[1];
extern VAR(uint32, NVM_VAR_NOINIT) NvMCrcBuf_NvMBlock_FricComp_LongTermCalTorque[1];
extern VAR(uint32, NVM_VAR_NOINIT) NvMCrcBuf_NvMBlock_DID_0xF190_VIN[1];

#endif /* End of NVM_CFG_H*/
/*******************************************************************************
**                           End Of File                                      **
*******************************************************************************/

