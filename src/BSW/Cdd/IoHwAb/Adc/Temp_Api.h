#ifndef _TEMP_API_H_
#define _TEMP_API_H_

#include "Std_Types.h"

/* 外部调用
 * 计算 MOSFET 温度: adcRaw 为 ADC 原始值(12bit/5V)，
 * 返回温度×8（s16p3），范围 -320~1200 即 -40.0~150.0度 */
sint16 Temp_Api_GetMosTemp_s16p3(uint16 adcRaw);

#endif
