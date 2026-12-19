/*******************************************************************************
**                                                                            **
**  FILENAME    : Init_Package.c                                                 **
**                                                                            **
**  Created on  :                                                             **
**  Author      :                                                             **
**  Vendor      :                                                             **
**  DESCRIPTION :                                                             **
**                                                                            **
**  SPECIFICATION(S) : AUTOSAR Classic Platform 4.2.2 and R19-11              **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "Init_Package.h"
/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/
uint16 ADC0_HW_GRP_RES[16] = {0};
uint16 ADC0_SW_GRP_RES[16] = {0};
uint16 ADC1_HW_GRP_RES[16] = {0};
uint16 ADC1_SW_GRP_RES[16] = {0};
/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
void ADC_Init_Package(void)
{
    /* 绑定结果寄存器 */
    Adc_SetupResultBuffer(Adc0Group_HW, ADC0_HW_GRP_RES);
    Adc_SetupResultBuffer(Adc0Group_SW, ADC0_SW_GRP_RES);
    Adc_SetupResultBuffer(Adc1Group_HW, ADC1_HW_GRP_RES);
    Adc_SetupResultBuffer(Adc1Group_SW, ADC1_SW_GRP_RES);

    /* 使能回调函数 */
    Adc_EnableGroupNotification(Adc0Group_HW);
    Adc_EnableGroupNotification(Adc0Group_SW);
    Adc_EnableGroupNotification(Adc1Group_HW);
    Adc_EnableGroupNotification(Adc1Group_SW);

    /* 使能硬件触发 */
    Adc_EnableHardwareTrigger(Adc0Group_HW);
    Adc_EnableHardwareTrigger(Adc1Group_HW);
}

void Icu_Init_Package(void)
{
    /* 开启输入捕获 */
    Icu_StartSignalMeasurement(IcuConf_IcuChannel_PWM_T1);
    Icu_StartSignalMeasurement(IcuConf_IcuChannel_PWM_T2);
    Icu_StartSignalMeasurement(IcuConf_IcuChannel_PWM_S);
    Icu_StartSignalMeasurement(IcuConf_IcuChannel_PWM_P);
}

