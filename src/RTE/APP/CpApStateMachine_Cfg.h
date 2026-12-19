#ifndef __CPAPSTATEMACHINE_CFG_H_
#define __CPAPSTATEMACHINE_CFG_H_

/* include ------------------------------------------------------------------*/

/* define -------------------------------------------------------------------*/
#define InitVal                         0 //初始值
#define Diagnostic_OK       (uint8)(0x00)    //诊断正常
#define Diagnostic_Error    (uint8)(0x01)    //诊断异常

#define CURRENTLEARN_OK 1U
#define CURRENTLEARN_NOT_OK 2U
#define CURRENTLEARN_PENDING 3U
#define CURRENTLEARN_UNKNOWM 4U

#define RUN_READY_DELAY_TIME            (uint16)(50)
#define PMIC_SET_NORMAL_MODE_DELAY_TIME (uint16)(30)
#define PREDRIVE_FAULTCLEAR_TIMEOUT     (uint16)(2)
#define PREDRIVE_CHECKSELF_TIMEOUT      (uint16)(2)

#define EMERGENCYSTOP_EN_CYCLE        (uint16)(5)
#define EMERGENCYSTOP_DIS_CYCLE       (uint16)(1)

/* 电机电流学习参数 */
#define StateMachin_SteeringAngleSpeed  (uint16)(10)         //转向角速度 °/s 放大8倍
#define StateMachin_SteeringAngleStopTime (uint16)(5)      //转向角静止时间 （2ms一个周期，5*2=10ms）

/* 电机参数电压*/
#define StateMachin_MotorRunVoltageMax  (uint16)(17408)    //电机最大运行电压 17*1024
#define StateMachin_MotorRunVoltageMin  (uint16)(8704)    //电机最小运行电压  8.5*1024

/* 扭矩等级参数 */
#define TqSumTorqueLevelMin             (uint8)(0x00)    //最小扭矩等级

/* 中点电流信号参数 */
#define CurrentMidMaxVal                (uint16)(2234)  //中点电流最大值
#define CurrentMidMinVal                (uint16)(1862)  //中点电流最小值
#define CURRENT_MID_TIMEOUT_TIME        (uint16)(30)    //中点电流超时时间

/* 点火信号参数 */
#define IgnitionLostTimeoutTime         (uint16)(10000)  //点火丢失超时时间
#define IgnitionLostRecoverTime         (uint16)(50)    //点火丢失恢复时间
#define IgnitionLostMinVehSpeed         (uint16)(192)   //点火丢失最小车速
#define IGN_FILTER_CYCLES               (uint16)(50)    //点火滤波周期

/* 车速信号参数 */
#define VehSpeedInvalidVal              (uint16)(0xFFFF)  //车速失效值
#define VehSpeedInitVal                 (uint16)(0) //车速初始值
/* 转速信号参数 */
#define EngSpeedInvalidVal              (uint16)(0xFFFF)  //转速失效值

/* 自动角度中点标定参数*/
#define AutoAngleCal_VehSpeed           (uint16)(2880)   //自动角度中点标定车速
#define AutoAngleCal_TorqueMax          (sint16)(512)   //自动角度中点标定扭矩最大值
#define AutoAngleCal_TorqueMin          (sint16)(-512)  //自动角度中点标定扭矩最小值
#define AutoAngleCal_CYCLES             (uint16)(1500)    //自动角度中点标定周期(2ms一周期，)

/* 电机位置学习步骤 */
#define MotorPosStudyStep1              (uint8)(0)    //电机位置学习第一步:初始化
#define MotorPosStudyStep2              (uint8)(1)    //电机位置学习第二步:电机位置校准
#define MotorPosStudyStep3              (uint8)(2)    //电机位置学习第三步：关闭电机
/*USING_ANGLE_CALIBRATE_PLACE*/
#define SHUTDOWN    0
#define RUN         1

/*USING_DEBUG_MODE_PLACE*/
#define RELEASE             0     //发布模式：正常模式
#define DEBUG               1     //调试模式：电机位置学习
/*USING_ASSISTSTOP_TYPE_PLACE*/
#define ENGSPEED_ACTOR 0    //转速信号参与检测，丢失转速保持助力
#define ENGSPEED_DROP 1     //转速信号不参与检测,丢失转速关闭助力

#define USING_DEBUG_MODE_PLACE RELEASE  //选择发布模式还是调试模式
#define USING_ANGLE_CALIBRATE_PLACE  RUN 
#define USING_ASSISTSTOP_TYPE   ENGSPEED_DROP  //停止助力模式转速是否加入检测

/*USING_CAR_TYPE*/
#define  PETROL_CAR      0
#define  ELECTRIC_CAR    1

#define USING_CAR_TYPE ELECTRIC_CAR /* 车辆类型，上电助力：电车；需要发动机、Ready信号:油车*/




/* Global Data Declaration  -------------------------------------------------*/

/* Global Function Declaration  ---------------------------------------------*/


#endif /* __CPAPSTATEMACHINE_CFG_H_ */
