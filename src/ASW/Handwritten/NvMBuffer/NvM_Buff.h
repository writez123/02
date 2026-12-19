
#ifndef _NVM_BUFF_H_
#define _NVM_BUFF_H_


#include "Compiler.h"
#include "Dem_Internal.h"



/*------------------------------RAM区------------------------------*/
extern VAR(uint8, NVM_VAR_NOINIT) NvMBlock_ConfigID_Rambuff[2];
extern VAR(uint8, NVM_VAR_NOINIT) NvMBlock_Dcm_Rambuff[4];
//VAR(Dem_EventRelateInformationStorageType, AUTOMATIC) DemEventRelateInformationStorage;
//VAR(Dem_EventMemEntryType, AUTOMATIC) DemEventMemoryEntryStorage[ENTRY_STORAGE_NUM];
// VAR(uint8, NVM_VAR_NOINIT) NvMBlock_CtCddMotPos_Rambuff[32];
extern VAR(uint8, NVM_VAR_NOINIT) NvMBlock_SEndSdyAngle_Rambuff[6];
// VAR(uint8, NVM_VAR_NOINIT) NvMBlock_AngleOffset_Rambuff[2];
extern VAR(uint8, NVM_VAR_NOINIT) NvMBlock_DMS_St_Rambuff[1];
extern VAR(uint8, NVM_VAR_NOINIT) NvMBlock_Pdc_LongTermCalTorque_Rambuff[2];
extern VAR(uint8, NVM_VAR_NOINIT) NvMBlock_FricComp_LongTermCalTorque_Rambuff[2];
extern VAR(uint8, NVM_VAR_NOINIT) NvMBlock_DID_0xF190_VIN_Rambuff[17];
extern VAR(uint8, NVM_VAR_NOINIT) NvMBlock_DID_0xF010_Config_Rambuff[4];
extern VAR(uint8, NVM_VAR_NOINIT) NvMBlock_DID_0xF1A1_MaintenanceInfo_Rambuff[12];
/*------------------------------ROM区------------------------------*/
extern const  uint8 NvMBlock_Dcm_Rombuff[4];
extern const Dem_EventRelateInformationStorageType  DemEventRelateInformationStorage_Rombuff;
extern const Dem_EventMemEntryType DemEventMemoryEntryStorage_Rombuff[ENTRY_STORAGE_NUM];
extern const  uint8 NvMBlock_CtCddMotPos_Rombuff[32];
extern const  uint8 NvMBlock_SEndSdyAngle_Rombuff[6];
extern const  uint8 NvMBlock_AngleOffset_Rombuff[2];
extern const  uint8 NvMBlock_DMS_St_Rombuff[1];

extern const uint8 NvMBlock_Pdc_LongTermCalTorque_Rombuff[2];
extern const uint8 NvMBlock_FricComp_LongTermCalTorque_Rombuff[2];

extern const  uint8 NvMBlock_DID_0xF190_VIN_Rombuff[17];
extern const  uint8 NvMBlock_DID_0xF010_Config_Rombuff[4];
extern const  uint8 NvMBlock_DID_0xF1A1_MaintenanceInfo_Rombuff[12];

#define DemEventRelateInformationStorage_Rombuff_Define (&(DemEventRelateInformationStorage_Rombuff))

/*-----------------------------------------------------------------*/

extern ArrayType_NvMBlock_AngleOffset Rte_nvDataInterface_NvMBlock_AngleOffset_nvData_NvMBlock_AngleOffset_1_DEFAULT;
extern ArrayType_NvMBlock_CtCddMotPos Rte_nvDataInterface_NvMBlock_CtCddMotPos_nvData_NvMBlock_CtCddMotPos_1_DEFAULT;
extern ArrayType_NvMBlock_DID_0xF190_VIN Rte_nvDataInterface_NvMBlock_DID_0xF190_VIN_nvData_NvMBlock_DID_0xF190_VIN_1_DEFAULT;

/* NvM RamBlockDataAddress */
#define NvMBlock_AngleOffset_Rambuff Rte_nvDataInterface_NvMBlock_AngleOffset_nvData_NvMBlock_AngleOffset_1_DEFAULT
#define NvMBlock_CtCddMotPos_Rambuff Rte_nvDataInterface_NvMBlock_CtCddMotPos_nvData_NvMBlock_CtCddMotPos_1_DEFAULT
#define NvMBlock_DID_0xF190_VIN_Rambuff \
        Rte_nvDataInterface_NvMBlock_DID_0xF190_VIN_nvData_NvMBlock_DID_0xF190_VIN_1_DEFAULT


#endif

