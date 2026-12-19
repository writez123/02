#ifndef _INIT_PACKAGE_H_
#define _INIT_PACKAGE_H_

#include "Adc.h"
#include "Icu.h"
#include "Dio.h"

extern  uint16 ADC0_HW_GRP_RES[16];
extern  uint16 ADC0_SW_GRP_RES[16];
extern  uint16 ADC1_HW_GRP_RES[16];
extern  uint16 ADC1_SW_GRP_RES[16];

void ADC_Init_Package(void);
void Icu_Init_Package(void);

#endif