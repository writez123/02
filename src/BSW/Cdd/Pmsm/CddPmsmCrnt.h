#ifndef CDDPMSMCRNT_H
#define CDDPMSMCRNT_H

#include "Std_Types.h"
#include "Platform_Types.h"
#include "CddPmsmCrnt_Cfg.h"

extern uint16 CddPmsmCrnt_CurMidIaAD_u16p0, CddPmsmCrnt_CurMidIbAD_u16p0, CddPmsmCrnt_CurMidIcAD_u16p0;
extern sint16 CddPmsmCrnt_CurrentAdOffset;
extern void CddPmsmCrnt_InitVals(void);
extern void CddPmsmCrnt_GetSampleCurrentResult(float32 *Current_f32p0_Ptr, uint8 VectorSector_u8p0);
extern uint16 CddPmsmCrnt_CalibrateCurrentSensor(uint8 CurrentChannelId_u8p0, uint16 *CalibrationStatus_u16p0_Ptr);
extern void CddPmsmCrnt_GetPhaseCurrent(float32 *PhaseCurrent_f32p0_Ptr);

#endif
