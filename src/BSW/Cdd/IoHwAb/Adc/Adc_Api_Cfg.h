#ifndef _ADC_API_CFG_H_
#define _ADC_API_CFG_H_

#include "Std_Types.h"

/* ADC 软件触发相关寄存器 */
#define SCM_BASE_ADDR          (0x40072000UL)
#define SCM_SOCMISC_OFFSET     (0x74UL)
#define SCM_SOCMISC_REG        (*(volatile uint32 *)(SCM_BASE_ADDR + SCM_SOCMISC_OFFSET))

/* ADC 结果缓冲区（定义于 Adc_Api.c） */
extern uint16 ADC0_HW_GRP_RES[16];
extern uint16 ADC0_SW_GRP_RES[16];
extern uint16 ADC1_HW_GRP_RES[16];
extern uint16 ADC1_SW_GRP_RES[16];

/* ADC 结果寄存器定义 */
#define ADC_IPHA            ADC0_HW_GRP_RES[0]      //ADC0_SE1  (PTE5)
#define ADC_IPHB            ADC1_HW_GRP_RES[0]      //ADC1_SE1  (PTD0)
#define ADC_IPHC            ADC1_HW_GRP_RES[1]      //ADC1_SE5  (PTD1)
#define ADC_MR_SIN1         ADC0_HW_GRP_RES[1]      //ADC0_SE4  (PTE4)
#define ADC_MR_SIN2         ADC0_HW_GRP_RES[2]      //ADC0_SE12 (PTE9)
#define ADC_MR_COS1         ADC1_HW_GRP_RES[2]      //ADC1_SE4  (PTE11)
#define ADC_MR_COS2         ADC1_HW_GRP_RES[3]      //ADC1_SE12 (PTC10)
#define ADC_MOSFET_TEMP     ADC0_SW_GRP_RES[1]      //ADC0_SE28 (PTA16)
#define ADC_VREF_OP         ADC0_SW_GRP_RES[0]      //ADC0_SE25 (PTE6)
#define ADC_VSENSOR_MCU     ADC0_SW_GRP_RES[2]      //ADC0_SE10 (PTD16)
#define ADC_VBUS_MCU        ADC1_SW_GRP_RES[0]      //ADC1_SE14 (PTC12)

/* 电压换算参数 */
#define ADC_FULL_SCALE          (4095U)        //ADC满量程
#define ADC_VREF_MV             (5U)           //ADC参考电压
#define VBUS_DIV_NUM            (91U)          //VBUS电阻分压系数
#define VBUS_DIV_DEN            (1000U)        //VBUS电阻分压系数
#define ADC_SCALE_P10           (1024U)        //输出结果放大倍数

#define VSENSOR_DIV_NUM         (25U)         //VSENSOR电阻分压系数
#define VSENSOR_DIV_DEN         (100U)        //VSENSOR电阻分压系数


#endif
