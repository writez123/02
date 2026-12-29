#ifndef CDDPMSMFOC_H_
#define CDDPMSMFOC_H_

#include "Std_Types.h"
#include "CddPmsmCrnt.h"
#include "CddPmsmFoc_Cfg.h"

typedef struct
{
    float32    Vq;
    float32    Vd;
} CddPmsmFoc_ReferenceVoltageType;


typedef struct
{
    float32    Iq;
    float32    Id;
} CddPmsmFoc_ReferenceCurrentType;

typedef struct
{
    float32    As;
    float32    Bs;
    float32    Cs;
} CddPmsmFoc_FeedbackCurrentType;

typedef struct
{
    float32    Ta;
    float32    Tb;
    float32    Tc;
    uint8      VectorSector;
} CddPmsmFoc_SvgenType;

typedef struct
{
    float32    Ref;             /* Input: reference set-point */
    float32    Fbk;             /* Input: feedback */
    float32    Err;             /* Data: Err */
    float32    Err1;            /* Data: Err */
    float32    Err2;            /* Data: Err */
    float32    UnlimitedOut;    /* Output: controller output */
    float32    LimitedOut;
    float32    Kp;              /* Parameter: proportional loop gain */
    float32    Ki;              /* Parameter: integral gain */
    float32    ExtAw;
    float32    Umax;            /* Parameter: upper saturation limit */
    float32    Umin;            /* Parameter: lower saturation limit */
    float32    up;              /* Data: proportional term */
    float32    ui;              /* Data: integral term */
    float32    DeadZone;
} CddPmsmFoc_PidPackageType;

typedef struct
{
    float32    IqRef;
    float32    IqFbk;
    float32    VqOut;
    float32    IdRef;
    float32    IdFbk;
    float32    VdOut;
} CddPmsmFoc_ExportedDataType;

typedef enum CddPmsmFoc_ModeEnum
{
    CddPmsmFoc_ClosedLoopMode,
    CddPmsmFoc_OpenLoopMode,
} CddPmsmFoc_ModeType;

extern void CddPmsmFoc_InitVals(void);
extern void CddPmsmFoc_GetExportedData(CddPmsmFoc_ExportedDataType *ExportedDataPtr);
extern void CddPmsmFoc_FocCalculation
(
    CddPmsmFoc_ReferenceCurrentType *ReferenceCurrentPtr,
    CddPmsmFoc_ReferenceVoltageType *ReferenceVoltagePtr,
    CddPmsmFoc_FeedbackCurrentType  *FeedbackCurrentPtr,
    float32                          ElectricAngle_pu_f32p0,
    CddPmsmFoc_PidPackageType       *PidPackageIqPtr,
    CddPmsmFoc_PidPackageType       *PidPackageIdPtr,
    CddPmsmFoc_SvgenType            *SvgenPtr,
    CddPmsmFoc_ModeType              Mode
);

#endif
