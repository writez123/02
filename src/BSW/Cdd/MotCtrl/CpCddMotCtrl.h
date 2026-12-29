#ifndef CPCDDMOTCTRL_H
#define CPCDDMOTCTRL_H

#include "Std_Types.h"
#include "Platform_Types.h"
#include "CpCddMotPos.h"
#include "CddPmsmCrnt.h"
#include "CddPmsmFoc.h"
#include "CddPmsmSvg.h"
#include "CpCddMotCtrl_Cfg.h"

/*******************************************************************************
**                      标定数据类型                                           **
*******************************************************************************/
typedef struct
{
    float32 Pid_iq_kp1;
    float32 Pid_iq_ki1;
    float32 Pid_id_kp1;
    float32 Pid_id_ki1;
    float32 Pid_iq_kp2;
    float32 Pid_iq_ki2;
    float32 Pid_id_kp2;
    float32 Pid_id_ki2;
    float32 Pid_iq_kp3;
    float32 Pid_iq_ki3;
    float32 Pid_id_kp3;
    float32 Pid_id_ki3;
    float32 Pid_iq_kp4;
    float32 Pid_iq_ki4;
    float32 Pid_id_kp4;
    float32 Pid_id_ki4;
    float32 Pid_iq_max;
    float32 Pid_id_max;
    float32 Iq_DeadZone;
    float32 Id_DeadZone;
} CpCddMotCtrl_CalibrationPidType;

typedef struct
{
    uint16  TorqueDiff_Threshold;
    float32 TorqueDiff_Max;
    float32 TorqueDiff_Kb;
} CpCddMotCtrl_TorqueDiffType;

typedef struct
{
    uint16 MotorSpeed[4];
} CpCddMotCtrl_CalibrationMotorSpeedType;

typedef struct
{
    CpCddMotCtrl_CalibrationPidType PidParameters[4];
    CpCddMotCtrl_TorqueDiffType     TorqueDiffParameters;
    uint16                          VehicleSpeedParameters[4];
    uint16                          MotorSpeedParameters[4];
} CpCddMotCtrl_CalibrationDataType;

/*******************************************************************************
**                      运行数据类型                                           **
*******************************************************************************/
typedef struct
{
    float32                     CurrentABC[CDDPMSMCRNT_NUMBER_OF_CURRENT_CHANNEL];
    CddPmsmFoc_ExportedDataType FocPackage;
    CddPmsmSvg_ExportedDataType SvgenPackage;
} CpCddMotCtrl_SynchronousDatasType;

typedef struct
{
    uint8   OverCurrentErrCnt;         /** 过流计数 */
    boolean OverCurrentErrFlag;        /** 过流故障 */
    uint8   MidCurrentOffsetErrCnt;    /** 中点电流偏移计数 */
    boolean MidCurrentOffsetErrFlag;   /** 中点电流偏移故障 */
    uint8   UnintededOutputErrCnt;     /** 非预期输出计数 */
    boolean UnintededOutputErrFlag;    /** 非预期输出故障 */
    uint8   InverseOutputErrCnt;       /** 反向输出计数 */
    boolean InverseOutputErrFlag;      /** 反向输出故障 */
    uint8   LostFollowErrCnt;          /** 跟随丢失计数 */
    boolean LostFollowErrFlag;         /** 跟随丢失故障 */
} CpCddMotCtrl_ErrPackageType;

typedef enum
{
    AXIS_Q_MODE,
    AXIS_D_MODE
} CpCddMotCtrl_CaliPosSensorModeEnum;

typedef struct
{
    /** 系统矩阵 */
    float32 A[3][3];
    float32 B[3];
    float32 C[3];
    float32 L[3];

    /** 状态估计 */
    float64 Theta_Hat;
    float32 Omega_Hat;
    float32 TorqueLoad_Hat;

    /** 角度解缠绕 */
    float32 theta_prev;
    float64 theta_offset;
} LuenbergerObserverType;

/*******************************************************************************
**                      全局变量声明                                           **
*******************************************************************************/
extern CpCddMotCtrl_TorqueDiffType            CpCddMotCtrl_TorqueDiffPid;
extern CpCddMotCtrl_CalibrationMotorSpeedType CpCddMotCtrl_MotorSpeed;
extern CpCddMotCtrl_CalibrationPidType        CpCddMotCtrl_CalibrationPid;
extern CpCddMotCtrl_ErrPackageType            CpCddMotCtrl_ErrPackage;
extern CpCddMotCtrl_CaliPosSensorModeEnum     CpCddMotCtrl_CaliPosSensorMode;

/*******************************************************************************
**                      对外接口（由 RTE SWC 的 runnable 直接调用）             **
*******************************************************************************/
void CpCddMotCtrl_CurrentMidpointDetection(uint8 CurrentChannel, uint16 *CalibrationStatus, uint16 *CurMid);
void CpCddMotCtrl_DisableSvgenUpdateOutput(void);
void CpCddMotCtrl_EnableSvgenUpdateOutput(void);
void CpCddMotCtrl_MainFunction(void);
void CpCddMotCtrl_MotorOff(void);
void CpCddMotCtrl_MotorOn(void);
void CpCddMotCtrl_ResetSvgenOutput(void);
void CpCddMotCtrl_CheckDiag(void);
void CpCddMotCtrl_InputUpData(void);
void CpCddMotCtrl_OutputUpData(void);

/*******************************************************************************
**                      对外接口（供其它模块调用）                              **
*******************************************************************************/
float32 CpCddMotCtrl_CalculateIbusCurrent(CpCddMotCtrl_SynchronousDatasType *SynchronousDatasPtr);
void CpCddMotCtrl_CaliPosSensorStart(void);
void CpCddMotCtrl_CaliPosSensorEnd(void);
void CpCddMotCtrl_CaliPosOffsetStart(void);
void CpCddMotCtrl_CaliPosOffsetEnd(void);
void CpCddMotCtrl_MotorRunReady(void);

#endif /* CPCDDMOTCTRL_H */
