/*
 * NvM_Api.c
 *
 *  Created on: 2024-12-9
 *      Author: xjh
 */

#ifndef _NVM_DISTRIBUTE_H_
#define _NVM_DISTRIBUTE_H_

#include "Std_Types.h"
#include "Rte_Type.h"


#define Dms_Used 1
#define NvMInit_Time ((uint32)99999)

extern sint16 Distribute_AngleOffset_s16p04;
extern sint16 Distribute_HandTorqueOffset_s16p10;
extern IdtMotorPosCalData Distribute_IdtMotorPosCalData;
extern uint8 Distribute_Dms;
extern sint16 Distribute_NegativeLearnAngle_s16p4;
extern uint8  Distribute_NegativeLearnState_u8p0;
extern sint16 Distribute_PositiveLearnAngle_s16p4;
extern uint8  Distribute_PositiveLearnState_u8p0;
extern sint16 Distribute_Pdc_LongTermCalTorque_s16p10;
extern sint16 Distribute_FricComp_LongTermCalTorque_s16p10;
extern boolean NvM_ReadAll_Distribute_Flag;
extern boolean Tas_CleanAngle_Status;
extern boolean Tas_ReStudyAngle_Status;

extern void NvmInterface_Distribute_All(void);

#endif


