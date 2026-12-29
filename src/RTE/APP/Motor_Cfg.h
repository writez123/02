#ifndef MOTOR_CFG_H_
#define MOTOR_CFG_H_

#define SAME_POLARITY 0U
#define OPPOSITE_POLARITY 1U

/* MOTOR */
#define BASE_VOLTAGE (24.0f)                   // 电源电压、电压基准 V
#define BASE_CURRENT (100.0f)                  // 电机额定电流、电流基准 A
#define BASE_SPEED (3000.0f)                   // 机械转速基准 rpm
#define ASSIST_MOTOR_TORQUE_CONST (float32)(0.0818f) // 扭矩常数
#define POLE_PAIRS (4U) // 电机极对数
#define RS (0.023f) // 电机相电阻 ohm
#define LDQ (0.000725f) // 电机dq轴电感 H
#define BACK_EMF_CONST (14.81f) // 线反电动势常数 Vpks@1000rpm
#define PSI_M (0.0148f) // 磁通常数 Wb
#define JM (1.44e-4f) // 转动惯量 kg·m^2
#define TORQUE_MAX (9.0f) // 额定扭矩 N·m
#define TORQUE_MAX_P10 (sint16)(TORQUE_MAX * 1024.0f)

#define CPCDDMOTCTRL_PHASE_SEQUENCE_UVW (0U)
#define CPCDDMOTCTRL_PHASE_SEQUENCE_UWV (1U)
#define CPCDDMOTCTRL_PHASE_SEQUENCE_VUW (2U)
#define CPCDDMOTCTRL_PHASE_SEQUENCE_VWU (3U)
#define CPCDDMOTCTRL_PHASE_SEQUENCE_WUV (4U)
#define CPCDDMOTCTRL_PHASE_SEQUENCE_WVU (5U)
#define CPCDDMOTCTRL_PHASE_SEQUENCE (CPCDDMOTCTRL_PHASE_SEQUENCE_UWV)

/* Current Sampling Config */
#define CDDPMSMCRNT_FACTOR_VS_GAIN (float32)(19.56f)
#define CDDPMSMCRNT_FACTOR_SAMLING_R (float32)(0.0005f)
#define CURRENT_SAMPLEING_POLARITY (OPPOSITE_POLARITY)

/** SVPWM Config */
#define CDDPMSMSVG_PWM_DEAD_BAND_DELAY ((uint16)(200))
#define CDDPMSMFOC_PWN_DEAD_ZONE_TIME (CDDPMSMSVG_PWM_DEAD_BAND_DELAY / 10000.0f)
#define CDDPMSMFOC_MAX_DUTYCYCLE (0.92f)
#define CDDPMSMFOC_MIN_DUTYCYCLE (0.08f)
#define CDDPMSMFOC_HALF_OF_PWM_DUTY (0.5f)
#define CDDPMSMFOC_BAND_DUTYCYCLE (float32)((CDDPMSMFOC_MAX_DUTYCYCLE - CDDPMSMFOC_MIN_DUTYCYCLE)*0.5773f)
#define CDDPMSMFOC_DEAD_ZONE_CURRENT_THRESHOLD_MAX (float32)(1.0f / BASE_CURRENT)
#define CDDPMSMFOC_DEAD_ZONE_CURRENT_THRESHOLD_MIN (float32)(-1.0f / BASE_CURRENT)

/* SOFTWARE */
#define PI (3.141592653589793f)
#define PI_1024 (PI * 1024.0f)
#define BASE_VOLTAGE_INV (float32)(1.0f / BASE_VOLTAGE) // 电压基准的倒数
#define BASE_CURRENT_INV (float32)(1.0f / BASE_CURRENT) // 电流基准的倒数
#define BASE_SPEED_INV (float32)(1.0f / BASE_SPEED)     // 机械转速基准的倒数
#define BASE_OMEGAM (float32)(BASE_SPEED * PI / 30.0f)  // 机械转速基准 rad/s
#define BASE_OMEGAM_INV (float32)(1.0f / BASE_OMEGAM)   // 机械转速基准的倒数
#define BASE_OMEGAE (float32)(BASE_OMEGAM * POLE_PAIRS) // 电气转速基准 rad/s
#define BASE_OMEGAE_INV (float32)(1.0f / BASE_OMEGAE)   // 电气转速基准的倒数
#define BASE_Z (float32)(BASE_VOLTAGE / BASE_CURRENT)   // 阻抗基准 ohm
#define BASE_L (float32)(BASE_Z / BASE_OMEGAE)          // 电感基准 H
#define BASE_PSI (float32)(BASE_VOLTAGE / BASE_OMEGAE)  // 磁通基准 Wb
#define PSI_PU (float32)(PSI_M / BASE_PSI)              // 磁通标幺值
#define RS_PU (float32)(RS / BASE_Z)                    // 相电阻标幺值
#define LDQ_PU (float32)(LDQ / BASE_L)                  // dq轴电感标幺值

#define VOLTAGE_ADC_TO_ACTUAL_FACTOR (float32)(1.0 / 4095.0 * 5.0 / 0.091)

#define MOTOR_ISMAX_CURRENT_ABS (float32)(TORQUE_MAX / ASSIST_MOTOR_TORQUE_CONST / BASE_CURRENT)
#define MOTOR_IDMAX_CURRENT_ABS (float32)(MOTOR_ISMAX_CURRENT_ABS)
#define MOTOR_IQMAX_CURRENT_ABS (float32)(MOTOR_ISMAX_CURRENT_ABS)

/** LUENBERGER OBSERVER PARAMETER */
#define LUENBERGER_A00 (1.0f)
#define LUENBERGER_A01 (5e-5f)
#define LUENBERGER_A02 (-8.6806e-6f)
#define LUENBERGER_A10 (0.0f)
#define LUENBERGER_A11 (1.0f)
#define LUENBERGER_A12 (-0.3472f)
#define LUENBERGER_A20 (0.0f)
#define LUENBERGER_A21 (0.0f)
#define LUENBERGER_A22 (1.0f)

#define LUENBERGER_B0 (0.0f)
#define LUENBERGER_B1 (0.3472f)
#define LUENBERGER_B2 (0.0f)

#define LUENBERGER_C0 (1.0f)
#define LUENBERGER_C1 (0.0f)
#define LUENBERGER_C2 (0.0f)

#define LUENBERGER_L0 (0.0965f)
#define LUENBERGER_L1 (89.8729f)
#define LUENBERGER_L2 (-6.0276f)

/** DEBUG MODE*/
#define MODE_RELEASE 0
#define MODE_CURRENT_DEBUG 1
#define MODE_SPEED_DEBUG 2
#define MOTOR_MODE (MODE_RELEASE)

#define SPEED_CONTROL_KP (0.0272f)
#define SPEED_CONTROL_KI (0.0013f)
#define SPEED_CONTROL_MAXOUT (0.3f)
#define RPM_TO_OMEGA (float32)(PI / 30.0f)
#define OMEGA_TO_RPM (float32)(30.0f / PI)

/** MOTOR ERROR */
#define CPCDDMOTCTRL_OVER_CURRENT_THRESHOLD (150.0f) /** 相电流过流门限(A) */
#define CPCDDMOTCTRL_OVER_CURRENT_TIME (50.0f)       /** 相电流过流时间(ms) */

#define CPCDDMOTCTRL_CURRENTMID_OFFSET_THRESHOLD (30.0f) /** 相电流中值偏移门限(A) */
#define CPCDDMOTCTRL_CURRENTMID_OFFSET_TIME (50.0f)      /** 相电流中值偏移时间(ms) */

#define CPCDDMOTCTRL_FOLLOW_DETECT_TORQUE_THRESHOLD ((sint16)(55 * ASSIST_MOTOR_TORQUE_CONST * 1024.0f))
#define CPCDDMOTCTRL_FOLLOW_DETECT_SPEED_THRESHOLD ((sint16)1100)
#define CPCDDMOTCTRL_FOLLOW_DETECT_TIME (150.0f)

#endif /* MOTOR_CFG_H_ */ 