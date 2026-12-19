#ifndef _ADC_API_H_
#define _ADC_API_H_

#include "Adc.h"

/* ADC初始化函数 */
void ADC_Init_Package(void);

/* 软件触发一次ADC转换(外部调用) */
void Adc_SW_Conversion(void);

uint16 Adc_Api_GetBusVolt_u16p10(void);

#endif
