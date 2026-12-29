/**
 * @file CddPmsmFoc.c
 * @author lly
 * @brief 
 * @version 1.0
 * @date 2024-12-18
 * 
 * @copyright Copyright (c) 2024
 * 
 */

#include "CddPmsmFoc.h"
#include "string.h"
#include "math.h"
#include "CddPmsmSvg.h"
#include "Adc.h"
#include "Adc_Cfg.h"
#include "Adc_Api.h"
#include "Adc_Api_Cfg.h"

typedef struct
{
	float32    Sin;             /* Output : sin(theta) */
    float32    Cos;             /* Output : cos(theta) */
} CddPmsmFoc_SinCosType;

typedef struct
{
    float32    As;
    float32    Bs;
    float32    Cs;
    float32    Alpha;
    float32    Beta;
} CddPmsmFoc_ClarkePackageType;

typedef struct
{
    float32    Alpha;           /* Input : alpha */
    float32    Beta;            /* Input : beta */
    sint32     Theta;           /* Input : theta */
    float32    Id;              /* Output : d */
    float32    Iq;              /* Output : q */
    CddPmsmFoc_SinCosType    			SinCos;          /* Output : sinCos(theta) */
} CddPmsmFoc_ParkPackageType;

typedef struct
{
    float32    Vd;               /* Input : d */
    float32    Vq;               /* Input : q */
    CddPmsmFoc_SinCosType    			SinCos;          /* Output : sinCos(theta) */
    float32    Alpha;           /* Output : alpha */
    float32    Beta;            /* Output : beta */
} CddPmsmFoc_IparkPackageType;

typedef struct
{
    float32 Id_pu_f32p0;
    float32 Iq_pu_f32p0;
    float32 OmegaE_pu_f32p0;
    float32 Vdff_pu_f32p0;
    float32 Vqff_pu_f32p0;
} CddPmsmFoc_VoltageFCPackageType;

typedef struct
{
    float32    Ualpha;          /* Input: reference alpha-axis phase voltage */
    float32    Ubeta;           /* Input: reference beta-axis phase voltage */
    float32    Ta;              /* Output: reference phase-a switching function */
    float32    Tb;              /* Output: reference phase-b switching function */
    float32    Tc;              /* Output: reference phase-c switching function */
    uint8      VectorSector;    /* Output: sector of the reference voltage vector */
} CddPmsmFoc_SvgenPackageType;

static CddPmsmFoc_ExportedDataType CddPmsmFoc_ExportedData;

static void CddPmsmFoc_ClarkeCalculation(CddPmsmFoc_ClarkePackageType *ClarkPackagePtr);
static void CddPmsmFoc_ParkCalculation(CddPmsmFoc_ParkPackageType *ParkPackagePtr);
static void CddPmsmFoc_PidCalculation_Positional(CddPmsmFoc_PidPackageType *PidPackagePtr);
static void CddPmsmFoc_VoltageFeedforwardCompensation(CddPmsmFoc_VoltageFCPackageType *VoltageFCPackagePtr);
static void CddPmsmFoc_VdqOutSaturation(CddPmsmFoc_IparkPackageType *IparkPackage);
static void CddPmsmFoc_IparkCalculation(CddPmsmFoc_IparkPackageType *IparkPackagePtr);
static void CddPmsmFoc_SvgenCalculation(CddPmsmFoc_SvgenPackageType *SvgenPackagePtr);
static void CddPmsmFoc_DeadZoneCompensation(CddPmsmFoc_SvgenPackageType *SvgenPackagePtr, CddPmsmFoc_FeedbackCurrentType  *FeedbackCurrentPtr);
static void CddPmsmFoc_GetMaxMinDuty(CddPmsmFoc_SvgenPackageType *SvgenPackagePtr, float32 *MaxDuty_f32p0, float32 *MinDuty_f32p0);
static void CddPmsmFoc_DutyLimit(CddPmsmFoc_SvgenPackageType *SvgenPackagePtr);

void CddPmsmFoc_ClarkeCalculation(CddPmsmFoc_ClarkePackageType *ClarkPackagePtr)
{
    ClarkPackagePtr->Alpha = ClarkPackagePtr->As;
    ClarkPackagePtr->Beta  = IFX_ONE_OVER_SQRT_THREE *(ClarkPackagePtr->As + ClarkPackagePtr->Bs*2);
}

void CddPmsmFoc_ParkCalculation(CddPmsmFoc_ParkPackageType *ParkPackagePtr)
{
    static	CddPmsmFoc_SinCosType CddPmsmFoc_Park_SinCos;
	CddPmsmFoc_Park_SinCos = ParkPackagePtr->SinCos;
    ParkPackagePtr->Id = (ParkPackagePtr->Alpha)*(CddPmsmFoc_Park_SinCos.Cos) +
                         (ParkPackagePtr->Beta)*(CddPmsmFoc_Park_SinCos.Sin);
    ParkPackagePtr->Iq = (ParkPackagePtr->Beta)*(CddPmsmFoc_Park_SinCos.Cos) -
                         (ParkPackagePtr->Alpha)*(CddPmsmFoc_Park_SinCos.Sin);
}


void CddPmsmFoc_PidCalculation_Positional(CddPmsmFoc_PidPackageType *PidPackagePtr)
{
    // 死区
    PidPackagePtr->Err = PidPackagePtr->Ref - PidPackagePtr->Fbk;
    if((fabsf(PidPackagePtr->Err) < PidPackagePtr->DeadZone))
    {
        PidPackagePtr->Err = 0;
    }
    // 计算比例项
    PidPackagePtr->up = PidPackagePtr->Kp * PidPackagePtr->Err;
    // 计算积分项
    PidPackagePtr->ui += PidPackagePtr->Ki * PidPackagePtr->Err;
    // 积分抗饱和
    if (PidPackagePtr->Kp != 0)
    {
        PidPackagePtr->ui += PidPackagePtr->ExtAw * (PidPackagePtr->Ki / PidPackagePtr->Kp);
    }
    // 计算输出
    PidPackagePtr->UnlimitedOut = PidPackagePtr->up + PidPackagePtr->ui;

    if (PidPackagePtr->UnlimitedOut < PidPackagePtr->Umin)
    {
        PidPackagePtr->UnlimitedOut = PidPackagePtr->Umin;
    }
    else if (PidPackagePtr->UnlimitedOut > PidPackagePtr->Umax)
    {
        PidPackagePtr->UnlimitedOut = PidPackagePtr->Umax;
    }
    else
    {
        ;
    }
}

void CddPmsmFoc_VoltageFeedforwardCompensation(CddPmsmFoc_VoltageFCPackageType *VoltageFCPackagePtr)
{
    VoltageFCPackagePtr->Vdff_pu_f32p0 = -VoltageFCPackagePtr->OmegaE_pu_f32p0 * VoltageFCPackagePtr->Iq_pu_f32p0 * LDQ_PU;
    VoltageFCPackagePtr->Vqff_pu_f32p0 =  VoltageFCPackagePtr->OmegaE_pu_f32p0 * (VoltageFCPackagePtr->Id_pu_f32p0 * LDQ_PU + PSI_PU);
}
void CddPmsmFoc_VdqOutSaturation(CddPmsmFoc_IparkPackageType *IparkPackage)
{
    float32 Vout = 0.0f;
    float32 VoutMax = CDDPMSMFOC_BAND_DUTYCYCLE;
    float32 Scale;
    Vout = sqrtf(IparkPackage->Vd * IparkPackage->Vd + IparkPackage->Vq * IparkPackage->Vq);
    
    if (Vout > VoutMax)
    {
        Scale = VoutMax / Vout;
        IparkPackage->Vd = IparkPackage->Vd * Scale;
        IparkPackage->Vq = IparkPackage->Vq * Scale;
    }
}

void CddPmsmFoc_IparkCalculation(CddPmsmFoc_IparkPackageType *IparkPackagePtr)
{
    static	CddPmsmFoc_SinCosType CddPmsmFoc_Ipark_SinCos;
	CddPmsmFoc_Ipark_SinCos = IparkPackagePtr->SinCos;
    IparkPackagePtr->Alpha = (IparkPackagePtr->Vd) * (CddPmsmFoc_Ipark_SinCos.Cos) -
                             (IparkPackagePtr->Vq) * (CddPmsmFoc_Ipark_SinCos.Sin);
    IparkPackagePtr->Beta  = (IparkPackagePtr->Vd) * (CddPmsmFoc_Ipark_SinCos.Sin) +
                             (IparkPackagePtr->Vq) * (CddPmsmFoc_Ipark_SinCos.Cos);
}

void CddPmsmFoc_SvgenCalculation(CddPmsmFoc_SvgenPackageType *SvgenPackagePtr)
{
    uint8 TempA, TempB, TempC, TempN;
    float32 Uref1, Uref2, Uref3;
    float32 Umax, Umin, UrefN;
    
    /** 扇区判断 */
    Uref1 = SvgenPackagePtr->Ubeta;// Uβ
    Uref2 = IFX_SQRT_THREE_OVER_TWO * SvgenPackagePtr->Ualpha - 0.5 * SvgenPackagePtr->Ubeta;// sqrt(3)/2*Uα - 0.5*Uβ
    Uref3 = -(Uref1 + Uref2);// -Uβ - sqrt(3)/2*Uα + 0.5*Uβ = -sqrt(3)/2*Uα - 0.5*Uβ

    TempA = (Uref1 >= 0) ? 1 : 0;
    TempB = (Uref2 >= 0) ? 1 : 0;
    TempC = (Uref3 >= 0) ? 1 : 0;
    TempN = (TempA << 2) + (TempB << 1) + TempC;

    switch (TempN)
    {
        case 6: SvgenPackagePtr->VectorSector = 1; break;
        case 4: SvgenPackagePtr->VectorSector = 2; break;
        case 3: SvgenPackagePtr->VectorSector = 3; break;
        case 5: SvgenPackagePtr->VectorSector = 4; break;
        case 2: SvgenPackagePtr->VectorSector = 5; break;
        case 1: SvgenPackagePtr->VectorSector = 6; break;
        default: SvgenPackagePtr->VectorSector = 1; break;
    }

    SvgenPackagePtr->Ta = SvgenPackagePtr->Ualpha;// Uα
    SvgenPackagePtr->Tb = -0.5 * SvgenPackagePtr->Ualpha + IFX_SQRT_THREE_OVER_TWO * SvgenPackagePtr->Ubeta;// -0.5*Uα + sqrt(3)/2*Uβ
    SvgenPackagePtr->Tc = -(SvgenPackagePtr->Ta + SvgenPackagePtr->Tb);// -Uα + 0.5*Uα - sqrt(3)/2*Uβ = -0.5*Uα - sqrt(3)/2*Uβ

    Umax = SvgenPackagePtr->Ta;
    Umin = SvgenPackagePtr->Ta;
    if (SvgenPackagePtr->Tb > Umax)
    {
        Umax = SvgenPackagePtr->Tb;
    }
    if (SvgenPackagePtr->Tc > Umax)
    {
        Umax = SvgenPackagePtr->Tc;
    }
    if (SvgenPackagePtr->Tb < Umin)
    {
        Umin = SvgenPackagePtr->Tb;
    }
    if (SvgenPackagePtr->Tc < Umin)
    {
        Umin = SvgenPackagePtr->Tc;
    }

    UrefN = -0.5 * (Umax + Umin) + 0.5;
    SvgenPackagePtr->Ta += UrefN;
    SvgenPackagePtr->Tb += UrefN;
    SvgenPackagePtr->Tc += UrefN;

}



void CddPmsmFoc_DeadZoneCompensation(CddPmsmFoc_SvgenPackageType *SvgenPackagePtr, CddPmsmFoc_FeedbackCurrentType  *FeedbackCurrentPtr)
{
    if (FeedbackCurrentPtr->As > CDDPMSMFOC_DEAD_ZONE_CURRENT_THRESHOLD_MAX)
    {
        SvgenPackagePtr->Ta += CDDPMSMFOC_PWN_DEAD_ZONE_TIME;
    }
    else if (FeedbackCurrentPtr->As < CDDPMSMFOC_DEAD_ZONE_CURRENT_THRESHOLD_MIN)
    {
        SvgenPackagePtr->Ta -= CDDPMSMFOC_PWN_DEAD_ZONE_TIME;
    }
    if (FeedbackCurrentPtr->Bs > CDDPMSMFOC_DEAD_ZONE_CURRENT_THRESHOLD_MAX)
    {
        SvgenPackagePtr->Tb += CDDPMSMFOC_PWN_DEAD_ZONE_TIME;
    }
    else if (FeedbackCurrentPtr->Bs < CDDPMSMFOC_DEAD_ZONE_CURRENT_THRESHOLD_MIN)
    {
        SvgenPackagePtr->Tb -= CDDPMSMFOC_PWN_DEAD_ZONE_TIME;
    }
    if (FeedbackCurrentPtr->Cs > CDDPMSMFOC_DEAD_ZONE_CURRENT_THRESHOLD_MAX)
    {
        SvgenPackagePtr->Tc += CDDPMSMFOC_PWN_DEAD_ZONE_TIME;
    }
    else if (FeedbackCurrentPtr->Cs < CDDPMSMFOC_DEAD_ZONE_CURRENT_THRESHOLD_MIN)
    {
        SvgenPackagePtr->Tc -= CDDPMSMFOC_PWN_DEAD_ZONE_TIME;
    }
}

void CddPmsmFoc_GetMaxMinDuty(CddPmsmFoc_SvgenPackageType *SvgenPackagePtr, float32 *MaxDuty_f32p0, float32 *MinDuty_f32p0)
{
    *MaxDuty_f32p0 = SvgenPackagePtr->Ta;
    *MinDuty_f32p0 = SvgenPackagePtr->Ta;

    if (SvgenPackagePtr->Tb > *MaxDuty_f32p0)
    {
        *MaxDuty_f32p0 = SvgenPackagePtr->Tb;
    }
    if (SvgenPackagePtr->Tb < *MinDuty_f32p0)
    {
        *MinDuty_f32p0 = SvgenPackagePtr->Tb;
    }

    if (SvgenPackagePtr->Tc > *MaxDuty_f32p0)
    {
        *MaxDuty_f32p0 = SvgenPackagePtr->Tc;
    }
    if (SvgenPackagePtr->Tc < *MinDuty_f32p0)
    {
        *MinDuty_f32p0 = SvgenPackagePtr->Tc;
    }   
}

void CddPmsmFoc_InitVals(void)
{
    memset(&CddPmsmFoc_ExportedData, 0U, sizeof(CddPmsmFoc_ExportedData));
}
 
void CddPmsmFoc_GetExportedData(CddPmsmFoc_ExportedDataType *ExportedDataPtr)
{
    *ExportedDataPtr = CddPmsmFoc_ExportedData;
}

void CddPmsmFoc_FocCalculation
(
    CddPmsmFoc_ReferenceCurrentType *ReferenceCurrentPtr,
    CddPmsmFoc_ReferenceVoltageType *ReferenceVoltagePtr,
    CddPmsmFoc_FeedbackCurrentType  *FeedbackCurrentPtr,
    float32                          ElectricAngle_pu_f32p0,
    CddPmsmFoc_PidPackageType       *PidPackageIqPtr,
    CddPmsmFoc_PidPackageType       *PidPackageIdPtr,
    CddPmsmFoc_SvgenType            *SvgenPtr,
    CddPmsmFoc_ModeType              Mode
)
{
    CddPmsmFoc_ClarkePackageType ClarkePackage;
    CddPmsmFoc_ParkPackageType ParkPackage;
    CddPmsmFoc_IparkPackageType IparkPackage;
    CddPmsmFoc_SvgenPackageType SvgenPackage;
    float32 ElectricAngleRad_f32p0 = 0.0f;
    float32 PI_UminOut = 0.0f;
    float32 PI_UmaxOut = 0.0f;
    float32 Voltage_Actual_f32p0 = 0.0f;
    /** Adc 采样电压 */
    // Adc_StartGroupConversion(AdcConf_AdcGroup_Adc0SwGrp0);
    
    /** 初始化Clark参数 */
    ClarkePackage.As = FeedbackCurrentPtr->As;
    ClarkePackage.Bs = FeedbackCurrentPtr->Bs;
    ClarkePackage.Cs = FeedbackCurrentPtr->Cs;
    
    /** 初始化Park参数, 获取角度（归一化角度转弧度后直接计算 sin/cos） */
    ParkPackage.Id = 0;
    ParkPackage.Iq = 0;
    ParkPackage.Theta = 0;
    ElectricAngleRad_f32p0 = ElectricAngle_pu_f32p0 * (2.0f * IFX_PI);
    ParkPackage.SinCos.Sin = sinf(ElectricAngleRad_f32p0);
    ParkPackage.SinCos.Cos = cosf(ElectricAngleRad_f32p0);
    
    switch (Mode)
    {
        /** 开环状态下 */
        case CddPmsmFoc_OpenLoopMode:
        PidPackageIdPtr->UnlimitedOut = ReferenceVoltagePtr->Vd;
        PidPackageIqPtr->UnlimitedOut = ReferenceVoltagePtr->Vq;
        break;
        /** 闭环状态下 */
        case CddPmsmFoc_ClosedLoopMode:
        /** Clark变换Ia,Ib,Ic -> Iα,Iβ */
        CddPmsmFoc_ClarkeCalculation(&ClarkePackage);

            /** Park变换Iα,Iβ -> Id_fbk,Iq_fbk */
            ParkPackage.Alpha = ClarkePackage.Alpha;
            ParkPackage.Beta = ClarkePackage.Beta;
            CddPmsmFoc_ParkCalculation(&ParkPackage);

            /** 电压前馈计算 待完成 */
            // VoltageFCPackage.Id_pu_f32p0 = ReferenceCurrentPtr->Id;
            // VoltageFCPackage.Iq_pu_f32p0 = ReferenceCurrentPtr->Iq;
            // CddPmsmFoc_VoltageFeedforwardCompensation(&VoltageFCPackage);

            /** q轴PID计算 */
            PidPackageIqPtr->Ref = ReferenceCurrentPtr->Iq;
            PidPackageIqPtr->Fbk = ParkPackage.Iq;
            PI_UminOut = PidPackageIqPtr->Umin;
            PI_UmaxOut = PidPackageIqPtr->Umax;
            CddPmsmFoc_PidCalculation_Positional(PidPackageIqPtr);

            /** d轴PID计算 */
            PidPackageIdPtr->Ref = (ReferenceCurrentPtr->Id <= (float32)0) ? ReferenceCurrentPtr->Id : (float32)0;
            PidPackageIdPtr->Fbk = ParkPackage.Id;
            PI_UminOut = PidPackageIdPtr->Umin;
            PI_UmaxOut = PidPackageIdPtr->Umax;
            CddPmsmFoc_PidCalculation_Positional(PidPackageIdPtr);
            
            break;
    }

    /** 反Park计算 */
    IparkPackage.Vd  = PidPackageIdPtr->UnlimitedOut;
    IparkPackage.Vq  = PidPackageIqPtr->UnlimitedOut;
    IparkPackage.SinCos = ParkPackage.SinCos;
    CddPmsmFoc_VdqOutSaturation(&IparkPackage);
    CddPmsmFoc_IparkCalculation(&IparkPackage);

    /** 抗饱和参数计算 */
    PidPackageIdPtr->LimitedOut = IparkPackage.Vd;
    PidPackageIqPtr->LimitedOut = IparkPackage.Vq;
    PidPackageIdPtr->ExtAw = PidPackageIdPtr->LimitedOut - PidPackageIdPtr->UnlimitedOut;
    PidPackageIqPtr->ExtAw = PidPackageIqPtr->LimitedOut - PidPackageIqPtr->UnlimitedOut;

    /** SVPWM计算 */

    SvgenPackage.Ualpha = IparkPackage.Alpha;
    SvgenPackage.Ubeta  = IparkPackage.Beta;

    CddPmsmFoc_SvgenCalculation(&SvgenPackage);

    /** 死区补偿 待完成 */
    //CddPmsmFoc_DeadZoneCompensation(&SvgenPackage, FeedbackCurrentPtr);

    /** 用于PWM输出 */
    SvgenPtr->Ta = SvgenPackage.Ta;
    SvgenPtr->Tb = SvgenPackage.Tb;
    SvgenPtr->Tc = SvgenPackage.Tc;
    SvgenPtr->VectorSector = SvgenPackage.VectorSector;

    /** 导出数据显示 */
    CddPmsmFoc_ExportedData.IqRef = PidPackageIqPtr->Ref;
    CddPmsmFoc_ExportedData.IqFbk = PidPackageIqPtr->Fbk;
    CddPmsmFoc_ExportedData.VqOut = PidPackageIqPtr->LimitedOut;
    CddPmsmFoc_ExportedData.IdRef = PidPackageIdPtr->Ref;
    CddPmsmFoc_ExportedData.IdFbk = PidPackageIdPtr->Fbk;
    CddPmsmFoc_ExportedData.VdOut = PidPackageIdPtr->LimitedOut;
    
}
