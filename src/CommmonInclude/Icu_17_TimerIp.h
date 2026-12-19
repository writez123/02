/*******************************************************************************
**  FILENAME    : Icu_17_TimerIp.h                                            **
**                                                                            **
**  DESCRIPTION : TC333(Infineon MCAL) -> FC7240(复旦微 MCAL) ICU 兼容层       **
**                仅做类型与 API 名映射，通道宏 IcuConf_IcuChannel_PWM_P/S/    **
**                T1/T2 已在 Icu_Cfg.h 中定义，无需映射                        **
**                                                                            **
**  NOTE        : Icu_DutyCycleType{ActiveTime,PeriodTime} 与                 **
**                Icu_17_TimerIp_DutyCycleType 字段一致，直接别名即可          **
*******************************************************************************/
#ifndef ICU_17_TIMERIP_H
#define ICU_17_TIMERIP_H

#include "Icu.h"

/*===========================[ T Y P E   D E F I N I T I O N S ]===============*/
typedef Icu_DutyCycleType    Icu_17_TimerIp_DutyCycleType;
typedef Icu_InputStateType   Icu_17_TimerIp_InputStateType;

/*===========================[ M A C R O S ]===================================*/
#define ICU_17_TIMERIP_IDLE      ICU_IDLE
#define ICU_17_TIMERIP_ACTIVE    ICU_ACTIVE

/*===========================[ A P I   M A P P I N G ]=========================*/
#define Icu_17_TimerIp_GetDutyCycleValues(Channel, DutyCycleValues) \
        Icu_GetDutyCycleValues((Channel), (DutyCycleValues))
#define Icu_17_TimerIp_GetInputState(Channel) \
        Icu_GetInputState((Channel))

#endif /* ICU_17_TIMERIP_H */
