/*******************************************************************************
**                                                                            **
**  FILENAME    : MCAL_Test.c                                                 **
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
#include "Adc_Api.h"

/*******************************************************************************
**                      Global Variable Definitions                           **
*******************************************************************************/
/* TC333 遗留兼容缓冲区（CpCddMotPos_Cfg.h / CddPmsmCrnt_Cfg.h 引用）。
   FC7240 上实际使用的缓冲区为 Init_Package.c 中定义并绑定的
   ADC0_HW_GRP_RES / ADC0_SW_GRP_RES / ADC1_HW_GRP_RES / ADC1_SW_GRP_RES，
   硬件触发转换结果由 Adc 驱动自动填充，无需在通知回调中手工搬运。 */
uint16 ADC0_HW_GRP0_RES[16] = {0U};

/* 各 ADC 组数据就绪标志（通知回调中置位，上层读取后清除） */
static boolean Adc_DataReady[ADC_GRP_MAX] = {FALSE, FALSE, FALSE, FALSE};

/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/
#define SCM_BASE_ADDR          (0x40072000UL)
#define SCM_SOCMISC_OFFSET     (0x74UL)
#define SCM_SOCMISC_REG        (*(volatile uint32 *)(SCM_BASE_ADDR + SCM_SOCMISC_OFFSET))

/*******************************************************************************
**                       Function Definitions                                **
*******************************************************************************/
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


/* 回调函数：ADC 驱动已自动将结果写入绑定的缓冲区，这里仅置位数据就绪标志 */
void IoHwAb_Adc_Notification_Adc0HW(void)
{
    Adc_DataReady[ADC_GRP_ADC0_HW] = TRUE;
}

void IoHwAb_Adc_Notification_Adc0SW(void)
{
    Adc_DataReady[ADC_GRP_ADC0_SW] = TRUE;
}

void IoHwAb_Adc_Notification_Adc1HW(void)
{
    Adc_DataReady[ADC_GRP_ADC1_HW] = TRUE;
}

void IoHwAb_Adc_Notification_Adc1SW(void)
{
    Adc_DataReady[ADC_GRP_ADC1_SW] = TRUE;
}

boolean IoHwAb_Adc_IsDataReady(Adc_GroupIndexType Group)
{
    boolean ret = FALSE;

    if ((uint8)Group < (uint8)ADC_GRP_MAX)
    {
        ret = Adc_DataReady[(uint8)Group];
    }
    return ret;
}

void IoHwAb_Adc_ClearDataReady(Adc_GroupIndexType Group)
{
    if ((uint8)Group < (uint8)ADC_GRP_MAX)
    {
        Adc_DataReady[(uint8)Group] = FALSE;
    }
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
