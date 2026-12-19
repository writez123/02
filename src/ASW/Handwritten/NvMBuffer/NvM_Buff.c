/*
 * NvM_Api.c
 *
 *  Created on: 2024-12-9
 *      Author: xjh
 */

#include "NvM_Buff.h"

/*------------------------------RAM------------------------------*/

VAR(uint8, NVM_VAR_NOINIT) NvMBlock_ConfigID_Rambuff[2];
VAR(uint8, NVM_VAR_NOINIT) NvMBlock_Dcm_Rambuff[4];
//VAR(Dem_EventRelateInformationStorageType, AUTOMATIC) DemEventRelateInformationStorage;//Dem.c内核代码定义
//VAR(Dem_EventMemEntryType, AUTOMATIC) DemEventMemoryEntryStorage[ENTRY_STORAGE_NUM];
// VAR(uint8, NVM_VAR_NOINIT) NvMBlock_CtCddMotPos_Rambuff[32];//Rte_NvM.h中进行了宏定义
VAR(uint8, NVM_VAR_NOINIT) NvMBlock_SEndSdyAngle_Rambuff[6];
// VAR(uint8, NVM_VAR_NOINIT) NvMBlock_AngleOffset_Rambuff[2];
VAR(uint8, NVM_VAR_NOINIT) NvMBlock_DMS_St_Rambuff[1];
VAR(uint8, NVM_VAR_NOINIT) NvMBlock_Pdc_LongTermCalTorque_Rambuff[2];
VAR(uint8, NVM_VAR_NOINIT) NvMBlock_FricComp_LongTermCalTorque_Rambuff[2];

/*------------------------------ROM------------------------------*/

const uint8 NvMBlock_Dcm_Rombuff[4] = {0x00, 0x00, 0x00, 0x00};
const Dem_EventRelateInformationStorageType DemEventRelateInformationStorage_Rombuff = 
{
    {0x00,}, /* UdsStatus[DEM_EVENT_PARAMETER_NUM] */
    {0x0000,}, /* DebounceCounter[DEM_EVENT_PARAMETER_NUM] */
    0x0000,   /* FirstFailed */
    0x0000,   /* MostRecentFailed */
    0x0000,   /* FirstDtcConfirmed */
    0x0000    /* MostRecDtcConfirmed */
};
const Dem_EventMemEntryType DemEventMemoryEntryStorage_Rombuff[ENTRY_STORAGE_NUM] = 
{
    {
        0x00,       /* AbsTime */
        0x0000,     /* EventId */
        0x00,       /* UdsStatus */
        0x00,       /* AgingCounter */
        0x00,       /* HealingCounter */
        0x00,       /* FailureCounter */
        0x00,       /* OccurrenceCounter */
        0x00,       /* EventStatusFlag */
    }
};
// const uint8 NvMBlock_CtCddMotPos_Rombuff[32] = {0xfd, 0x7,  0xff, 0x7, 
//                                                 0xfb, 0x7,  0xfe, 0x7,                     
//                                                 0x8a, 0x16, 0xce, 0x3a,                     
//                                                 0x0d, 0x40, 0xce, 0x3a,                     
//                                                 0x19, 0xed, 0xcd, 0x3a,                    
//                                                 0x19, 0xed, 0xcd, 0x3a,
//                                                 0x28, 0x86, 0xb1, 0x3e,
//                                                 0x1,  0x0,  0x0,  0x0,};
const uint8 NvMBlock_CtCddMotPos_Rombuff[32] = {0x00};
const uint8 NvMBlock_SEndSdyAngle_Rombuff[6] = {0x7f, 0xff, 0xff, 0x7f, 0xff, 0xff};
const uint8 NvMBlock_AngleOffset_Rombuff[2] = {0x7f, 0xff};
const uint8 NvMBlock_DMS_St_Rombuff[1] = {1};
const uint8 NvMBlock_Pdc_LongTermCalTorque_Rombuff[2] = {0x00, 0x00};
const uint8 NvMBlock_FricComp_LongTermCalTorque_Rombuff[2] = {0x00, 0x00};

const uint8 NvMBlock_DID_0xF190_VIN_Rombuff[17] = {0x20, 0x20, 0x20, 0x20, 0x20,
                                                    0x20, 0x20, 0x20, 0x20, 0x20, 
                                                    0x20, 0x20, 0x20, 0x20, 0x20,
                                                    0x20, 0x20};

const uint8 NvMBlock_DID_0xF1A1_MaintenanceInfo_Rombuff[12]= {0x20, 0x20, 0x20, 0x20, 0x20,
                                                            0x20, 0x20, 0x20, 0x20, 0x20, 
                                                            0x20, 0x20};


const uint8 NvMBlock_DID_0xF010_Config_Rombuff[4]= {0x20, 0x20, 0x20, 0x20};
/*-----------------------------------------------------------------*/


