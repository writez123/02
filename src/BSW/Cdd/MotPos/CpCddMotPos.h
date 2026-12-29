#ifndef CPCDDMOTPOS_H_
#define CPCDDMOTPOS_H_

#include "Platform_Types.h"
#include "CpCddMotPos_Cfg.h"
#include "Std_Types.h"
#include "Rte_Type.h"

typedef struct CpCddMotPos_ChannelParameterStruct
{
    uint16 AdcValue_u16p0;
    uint16 Offset_u16p0;
    float32 AmpInverse_f32p0;
    float32 NormalizedValue_f32p0;
} CpCddMotPos_ChannelParameterPackageType;

typedef struct CpCddMotPos_ChannelCalibrationStruct
{
    CpCddMotPos_ChannelParameterPackageType *ChannelParaPtr;
    uint8 SimpleLowPeekDoneFlag;
    uint8 SimpleHighPeekDoneFlag;
    uint8 SingalState_u8p0;
    uint8 CalibrationCnt_u8p0;
    uint8 HighPeekCnt_u8p0;
    uint8 LowPeekCnt_u8p0;
    uint16 HighPeeksList[CPCDDMOTPOS_CALIBRATION_TIMES];
    uint16 LowPeeksList[CPCDDMOTPOS_CALIBRATION_TIMES];
    uint16 MaxPeekTemp_u16p0;
    uint16 MinPeekTemp_u16p0;
} CpCddMotPos_ChannelCalibrationPackageType;

typedef struct CpCddMotPos_ValueStruct
{
    float32 MachineAngleErrOld_f32p0;
    float32 MachineAngleOld_f32p0;
    float32 MachineAngle_f32p0;
    sint16  FilterSpeedRpm_s16p0;
    float32 ElectricAngleOffset_f32p0;
    float32 EletricAngle_f32p0;
    boolean AngleFaultFlag;
} CpCddMotPos_ValuePackageType;

typedef struct CpCddMotPos_CalibrationDataInFlashStruct
{
    uint16 CHannelCosAOffset_u16p0;
    uint16 CHannelSinAOffset_u16p0;
    uint16 CHannelCosBOffset_u16p0;
    uint16 CHannelSinBOffset_u16p0;
    float32 ChannelCosAAmpInverse_f32p0;
    float32 ChannelSinAAmpInverse_f32p0;
    float32 ChannelCosBAmpInverse_f32p0;
    float32 ChannelSinBAmpInverse_f32p0;
    float32 ElectricAngleOffset_f32p0;
    uint8 CalibrationDoneFlag;
} CpCddMotPos_CalDataInFlashPackageType;

typedef struct CpCddMotPos_ErrStruct
{
    boolean ChannelA_TimeOutFailure;
    boolean ChannelB_TimeOutFailure;
    boolean ChannelAll_TimeOutFailure;
    uint8 ChannelAll_TimeOutFailureCnt;
    boolean ChannelA_Failure;
    boolean ChannelB_Failure;
    boolean ChannelAll_Failure;
    uint8 ChannelAll_FailureCnt;
    boolean TimeOutSyncFailure;
    uint8 TimeOutSyncFailureCnt;
    uint8 CalibrationSensorTime;
} CpCddMotPos_ErrPackageType;

extern CpCddMotPos_ValuePackageType CpCddMotPos_Value;

/* 对外接口：由 RTE SWC(CpCddMotPos) 的 runnable 直接调用 */
void CpCddMotPos_Init(void);
void CpCddMotPos_CheckDiag(void);
void CpCddMotPos_CalibrationDataReadFromE2Prom(const IdtMotorPosCalData *MotorPosCalData);
Std_ReturnType CpCddMotPos_CalibrationPositionOffset(void);
Std_ReturnType CpCddMotPos_CalibrationPositionSensor(void);
void CpCddMotPos_GetFilteredSpeedRpm(sint16 *SpeedRpm);
void CpCddMotPos_GetPosition(float32 *ElectricAngle);
void CpCddMotPos_SamplePosition(float32 *ElectricAngleFocPtr);

#endif /* _CPCDDMOTPOS_H_ */