#ifndef CDDPMSMSVG_CFG_H_
#define CDDPMSMSVG_CFG_H_

#include "Motor_Cfg.h"
#include "Platform_Types.h"
#include "Pwm_Cfg.h"

/* 三相 PWM 通道映射：H/L 互补对由 PWM 模块硬件生成，死区由 PWM 模块配置 */
#define PWM_H1_AND_L1   PwmChannel_2
#define PWM_H2_AND_L2   PwmChannel_4
#define PWM_H3_AND_L3   PwmChannel_6

#define CDDPMSMSVG_MCU_SYSCLK (200000000UL)                                                       /* 200MHz */
#define CDDPMSMSVG_PWM_FREQUENCE_HZ (20000U)                                                      /* 20KHz */
#define CDDPMSMSVG_PWM_PERIOD_VALUE (sint16)(CDDPMSMSVG_MCU_SYSCLK / CDDPMSMSVG_PWM_FREQUENCE_HZ) /* To be refined */
#define CDDPMSMSVG_HALF_OF_PWM_PERIOD_VALUE (sint16)(CDDPMSMSVG_PWM_PERIOD_VALUE / 2U)
#define CDDPMSMSVG_DMA_TRIGGLE_VALUE (uint16)(CDDPMSMSVG_PWM_PERIOD_VALUE / 2U)

#define CDDPMSMSVG_NUMBER_CHANNEL_ALL 6U

#define GTM_TOM0_PWM_CHANNEL1 (1U)
#define GTM_TOM0_PWM_CHANNEL2 (2U)
#define GTM_TOM0_PWM_CHANNEL3 (3U)
#define GTM_TOM0_PWM_CHANNEL4 (4U)
#define GTM_TOM0_PWM_CHANNEL5 (5U)
#define GTM_TOM0_PWM_CHANNEL6 (6U)
#define GTM_TOM0_DMA_TRIGGLE_CHANNEL (7U)

#define CDDPMSMSVG_PWM_REGIST_ETSEL_SOCAEN (1U << 11U) /* Enable the ADC Start of Conversion A (EPWMxSOCA) Pulse: Enable */
#define CDDPMSMSVG_PWM_REGIST_ETSEL_SOCASEL (2U << 8U) /* EPWMxSOCA Selection Options: Enable event time-base counter equal to period (TBCTR = TBPRD) */
#define CDDPMSMSVG_PWM_REGIST_ETSEL_INTSEL (2U)        /* ePWM Interrupt (EPWMx_INT) Selection Options: Enable event time-base counter equal to period (TBCTR = TBPRD) */
#define CDDPMSMSVG_PWM_REGIST_ETSEL (CDDPMSMSVG_PWM_REGIST_ETSEL_SOCAEN |  \
                                     CDDPMSMSVG_PWM_REGIST_ETSEL_SOCASEL | \
                                     CDDPMSMSVG_PWM_REGIST_ETSEL_INTSEL)
/* To be refined */

#define CDDPMSMSVG_PWM_REGIST_ETPS_SOCACNT (1U << 10U) /* ePWM ADC Start-of-Conversion A Event (EPWMxSOCA) Counter Register: 1 event has occurred */
#define CDDPMSMSVG_PWM_REGIST_ETPS_SOCAPRD (1U << 8U)  /* ePWM ADC Start-of-Conversion A Event (EPWMxSOCA) Period Select: Generate the EPWMxSOCA pulse on the first event: ETPS[SOCACNT] = 0,1 */
#define CDDPMSMSVG_PWM_REGIST_ETPS_INTPRD (0U)         /* ePWM Interrupt (EPWMx_INT) Period Select: Disable the interrupt event counter. No interrupt will be generated and ETFRC[INT] is ignored */
#define CDDPMSMSVG_PWM_REGIST_ETPS (CDDPMSMSVG_PWM_REGIST_ETPS_SOCACNT | \
                                    CDDPMSMSVG_PWM_REGIST_ETPS_SOCAPRD | \
                                    CDDPMSMSVG_PWM_REGIST_ETPS_INTPRD)
/* To be refined */

#define CDDPMSMSVG_PWM_REGIST_TBCTL_FREESOFT (0U << 14U) /* Emulation Mode Bits: Stop after the next time-base counter increment or decrement*/
#define CDDPMSMSVG_PWM_REGIST_TBCTL_PHSDIR (1U << 13U)   /* Phase Direction Bit: Count up after the synchronization event */
#define CDDPMSMSVG_PWM_REGIST_TBCTL_CLKDIV (0U << 10U)   /* Time-base Clock Prescale Bits: /1 */
#define CDDPMSMSVG_PWM_REGIST_TBCTL_HSPCLKDIV (0U << 7U) /* High Speed Time-base Clock Prescale Bits: /1 */
#define CDDPMSMSVG_PWM_REGIST_TBCTL_SYNCOSEL (0U << 4U)  /* Synchronization Output Select. These bits select the source of the EPWMxSYNCO signal: EPWMxSYNC */
#define CDDPMSMSVG_PWM_REGIST_TBCTL_PRDLD (1U << 3U)     /* Active Period Register Load From Shadow Register Select: Load the TBPRD register immediately without using a shadow register. A write or read to the TBPRD register directly accesses the active register */
#define CDDPMSMSVG_PWM_REGIST_TBCTL_PHSEN (0U << 2U)     /* Counter Register Load From Phase Register Enable: Disable */
#define CDDPMSMSVG_PWM_REGIST_TBCTL_CTRMODE (2U)         /* Counter Mode: Up-down-count mode */
#define CDDPMSMSVG_PWM_REGIST_TBCTL (CDDPMSMSVG_PWM_REGIST_TBCTL_FREESOFT |  \
                                     CDDPMSMSVG_PWM_REGIST_TBCTL_PHSDIR |    \
                                     CDDPMSMSVG_PWM_REGIST_TBCTL_CLKDIV |    \
                                     CDDPMSMSVG_PWM_REGIST_TBCTL_HSPCLKDIV | \
                                     CDDPMSMSVG_PWM_REGIST_TBCTL_SYNCOSEL |  \
                                     CDDPMSMSVG_PWM_REGIST_TBCTL_PRDLD |     \
                                     CDDPMSMSVG_PWM_REGIST_TBCTL_PHSEN |     \
                                     CDDPMSMSVG_PWM_REGIST_TBCTL_CTRMODE)
/* To be refined */

#define CDDPMSMSVG_PWM_REGIST_CMPCTL_SHDWBMODE (0U << 6U) /* Counter-compare B (CMPB) Register Operating Mode: Shadow mode */
#define CDDPMSMSVG_PWM_REGIST_CMPCTL_SHDWAMODE (0U << 4U) /* Counter-compare A (CMPA) Register Operating Mode: Shadow mode */
#define CDDPMSMSVG_PWM_REGIST_CMPCTL_LOADBMODE (0U << 2U) /* Active Counter-Compare B (CMPB) Load From Shadow Select Mode: Load on CTR = Zero */
#define CDDPMSMSVG_PWM_REGIST_CMPCTL_LOADAMODE (0U)       /* Active Counter-Compare A (CMPA) Load From Shadow Select Mode: Load on CTR = Zero */
#define CDDPMSMSVG_PWM_REGIST_CMPCTL (CDDPMSMSVG_PWM_REGIST_CMPCTL_SHDWBMODE | \
                                      CDDPMSMSVG_PWM_REGIST_CMPCTL_SHDWAMODE | \
                                      CDDPMSMSVG_PWM_REGIST_CMPCTL_LOADBMODE | \
                                      CDDPMSMSVG_PWM_REGIST_CMPCTL_LOADAMODE)
/* To be refined */

#define CDDPMSMSVG_PWM_REGIST_AQCTLA_CAD (2U << 6U) /* Action when the counter equals the active CMPA register and the counter is decrementing: force EPWMxA output high. */
#define CDDPMSMSVG_PWM_REGIST_AQCTLA_CAU (1U << 4U) /* Action when the counter equals the active CMPA register and the counter is incrementing: force EPWMxA output low */
#define CDDPMSMSVG_PWM_REGIST_AQCTLA (CDDPMSMSVG_PWM_REGIST_AQCTLA_CAD | \
                                      CDDPMSMSVG_PWM_REGIST_AQCTLA_CAU)
/* To be refined */

#define CDDPMSMSVG_PWM_REGIST_DBCTL_POLSEL (2U << 2U) /* Polarity Select Control: Active high complementary (AHC). EPWMxB is inverted */
#define CDDPMSMSVG_PWM_REGIST_DBCTL_OUTMODE (3U)      /* Dead-band Output Mode Control: Dead-band is fully enabled for both rising-edge delay on output EPWMxA and falling-edge delay on output EPWMxB */
#define CDDPMSMSVG_PWM_REGIST_DBCTL (CDDPMSMSVG_PWM_REGIST_DBCTL_POLSEL | \
                                     CDDPMSMSVG_PWM_REGIST_DBCTL_OUTMODE)
/* To be refined */

#define CDDPMSMSVG_PWM_REGIST_PCCTL_CHPEN (0U) /* PWM-chopping Enable: Disable */
#define CDDPMSMSVG_PWM_REGIST_PCCTL CDDPMSMSVG_PWM_REGIST_PCCTL_CHPEN
/* To be refined */

#define CDDPMSMSVG_PWM_REGIST_TZSEL (0U) /* Disable all */
/* To be refined */

#endif /* CPX_PMSM_POS_SVG_H */
