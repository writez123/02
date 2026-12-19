/*******************************************************************************
**                                                                            **
**  FILENAME    : Adc_Api.c                                                   **
**                                                                            **
**  Created on  :                                                             **
**  Author      :                                                             **
**  Vendor      :                                                             **
**  DESCRIPTION :                                                             **
**                                                                            **
**  SPECIFICATION(S) :                                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "Adc_Api.h"
#include "Adc_Api_Cfg.h"
/*******************************************************************************
**                      Global Variable Definitions                           **
*******************************************************************************/
/* ADC结果寄存器 */
uint16 ADC0_HW_GRP_RES[16] = {0};
uint16 ADC0_SW_GRP_RES[16] = {0};
uint16 ADC1_HW_GRP_RES[16] = {0};
uint16 ADC1_SW_GRP_RES[16] = {0};

/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                       Function Definitions                                **
*******************************************************************************/
/* ADC初始化函数 */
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

/* 软件触发转换函数 */
static void Adc_SW_StartConversion(void)
{
    uint32 reg_val = SCM_SOCMISC_REG;
    reg_val &= ~0x0Fu;   // 清除 bit0~3
    reg_val |=  0x01u;   // 设置 bit0=1, bit1~3=0
    SCM_SOCMISC_REG = reg_val;
}

static void Adc_SW_ResetConversion(void)
{
    uint32 reg_val = SCM_SOCMISC_REG;
    reg_val &= ~0x0Fu;   // 清除 bit0~3
    SCM_SOCMISC_REG = reg_val;
}

void Adc_SW_Conversion(void)
{
    Adc_SW_ResetConversion();
    Adc_SW_StartConversion();
}

/* VBus */
static uint16 Adc_Api_BusVoltCal(uint16 adcRaw)
{
    uint64 tmp;
    /* u16p10 = raw * VREF(mV) * 1024 * DIV_DEN
     *          / (4095 * DIV_NUM)
     */
    tmp = (uint64)adcRaw * ADC_VREF_MV * ADC_SCALE_P10 * VBUS_DIV_DEN;
    tmp = tmp / ((uint64)ADC_FULL_SCALE * VBUS_DIV_NUM);
    if (tmp > 0xFFFFU)
    {
        tmp = 0xFFFFU;
    }
    return (uint16)tmp;
}

uint16 Adc_Api_GetBusVolt_u16p10(void)
{
    return Adc_Api_BusVoltCal(ADC_VBUS_MCU);
}

/* VSensor */
static uint16 Adc_Api_SensorVoltCal(uint16 adcRaw)
{
    uint64 tmp;
    /* u16p10 = raw * VREF(mV) * 1024 * DIV_DEN
     *          / (4095 * DIV_NUM)
     */
    tmp = (uint64)adcRaw * ADC_VREF_MV * ADC_SCALE_P10 * VSENSOR_DIV_DEN;
    tmp = tmp / ((uint64)ADC_FULL_SCALE * VSENSOR_DIV_NUM);
    if (tmp > 0xFFFFU)
    {
        tmp = 0xFFFFU;
    }
    return (uint16)tmp;
}

uint16 Adc_Api_GetSensorVolt_u16p10(void)
{
    return Adc_Api_SensorVoltCal(ADC_VSENSOR_MCU);
}

/* 只操作寄存器读ADC转换结果 */
#if 0
void ADC_IRQConversionHandler(void)
{
    volatile uint32 *pRes;
    uint16 *pData;
    uint8 i;

    // ---------- 读取adc0结果寄存器 ----------
    if (ADC0_SGCSR & (1 << 24))
    {
        pRes = (&ADC0_RESULT);
        pData = (uint16 *)ADC0_HW_GRP_RES;

        for (i = 0; i < ADC0_CH_NUM; i++) 
        {
            *pData++ = (uint16)(*pRes++);
        }
        
        // 清除 SGCSR（写1清除）
        ADC0_SGCSR |= (1 << 24);
    }

    // ---------- 读取adc1结果寄存器 ----------
    if (ADC1_SGCSR & (1 << 24))
    {
        pRes = (&ADC1_RESULT);
        pData = (uint16 *)ADC1_HW_GRP_RES;

        for (i = 0; i < ADC1_CH_NUM; i++) 
        {
            *pData++ = (uint16)(*pRes++);
        }
        
        // 清除 SGCSR（写1清除）
        ADC1_SGCSR |= (1 << 24);
    }
}
#endif
