#ifndef _ADC_API_H_
#define _ADC_API_H_

#include "Adc.h"

/* ADC 组索引（与 Adc_Cfg.h 中 Adc0Group_HW/SW、Adc1Group_HW/SW 对应） */
typedef enum
{
    ADC_GRP_ADC0_HW = 0U,
    ADC_GRP_ADC0_SW,
    ADC_GRP_ADC1_HW,
    ADC_GRP_ADC1_SW,
    ADC_GRP_MAX
} Adc_GroupIndexType;

void Adc_SW_Conversion(void);

/* ADC 转换完成通知回调 */
void IoHwAb_Adc_Notification_Adc0HW(void);
void IoHwAb_Adc_Notification_Adc0SW(void);
void IoHwAb_Adc_Notification_Adc1HW(void);
void IoHwAb_Adc_Notification_Adc1SW(void);

/* 数据就绪状态查询：通知回调中置位，上层读取后置可清除 */
boolean IoHwAb_Adc_IsDataReady(Adc_GroupIndexType Group);
void    IoHwAb_Adc_ClearDataReady(Adc_GroupIndexType Group);

#endif