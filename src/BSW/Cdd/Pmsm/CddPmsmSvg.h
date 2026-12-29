#ifndef CDDPMSMSVG_H_
#define CDDPMSMSVG_H_

#include "Std_Types.h"
#include "Platform_Types.h"
#include "CddPmsmSvg_Cfg.h"
#include "CddPmsmFoc.h"

typedef struct
{
    sint16  Pwm1Cmpa_u16p0;
    sint16  Pwm2Cmpa_u16p0;
    sint16  Pwm3Cmpa_u16p0;
    uint8   VectorSector_u8_p0;
} CddPmsmSvg_ExportedDataType;

extern boolean CddPmsmSvg_UpdateOutputStatus;

extern void CddPmsmSvg_InitVals(void);
extern void CddPmsmSvg_UpdateOutput(CddPmsmFoc_SvgenType *SvgenFocPtr);
extern void CddPmsmSvg_ResetOutput(void);
extern void CddPmsmSvg_EnableUpdateOutput(void);
extern void CddPmsmSvg_DisableUpdateOutput(void);
extern void CddPmsmSvg_GetExportedData(CddPmsmSvg_ExportedDataType *ExportedDataPtr);
extern void CddPmsm_Gtm_SetDutyCycle_GtmReg(CddPmsmSvg_ExportedDataType *SvgenOutPtr);
extern void CddPmsmSvg_TOM_CH7Duty(uint16 Dutyval_u16p0);

#endif
 
