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
#include "MCAL_Test.h"
#include "PreDriver.h"
#include "Sent.h"
/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/

/*---------------------------------------- SPI ----------------------------------------*/
uint16 Spi_test_buffer_Src_16[2] = {0x7E00};
uint16 Spi_test_buffer_Des_16[2] = {0};
#if 1
uint32 Spi_test_buffer_Src_24[1] = {0x123456};
uint32 Spi_test_buffer_Des_24[1] = {0};
#else
uint8 Spi_test_buffer_Src_24[3] = {0x12, 0x34, 0x56};
uint8 Spi_test_buffer_Des_24[3] = {0};
#endif

uint8  Spi_SetupEB_ret_SA47321;
uint8  Spi_SyncTransmit_ret_SA47321;
uint8  Spi_SetupEB_ret_SA52632GIF;
uint8  Spi_SyncTransmit_ret_SA52632GIF;

uint8  Err_flag = 0;

/*---------------------------------------- ICU ----------------------------------------*/
Icu_DutyCycleType Test_Read_ICU_PWM_T1;

/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/

void SMU_Init(void)
{
    /* ========== 1. 进入 CONFIG 状态 ==========*/
    FCSMU_TEMP_UNLOK = 0xFC;            // 正常模式到配置模式解锁
    FCSMU_OPRK = 0xFC2020CF;            // 解锁 OPC1
    FCSMU_CTRL = 0x01;                  // OPC=1 (进入配置)
    while ((FCSMU_STATUS & 0x07) != 1); // 等待状态变为 CONFIG (1)

    /* ========== 2. 配置 SOUT（PIN0输出方波） ==========*/
    // SOUT_PEN=1 (使能引脚)
    // SOUT_CTRL=0 (由FSM控制，正常时输出方波)
    // SOUT_PTC=0 (Dual-Rail模式，正常时PIN0输出方波)
    // DIVEX=0 (256倍分频), SOUT_DIV=X (分频系数)
    // 频率 = 12MHz / ((X+1)*2*256) ≈ 23.5KHz
    FCSMU_SOCTRL = (1UL << 25) | 0;

    /* ========== 3. 使能通道0的SOUT功能 ========== */
    FCSMU_SOUT_EN0 = 0x01;              // bit0=1，使能channel 0的SOUT输出
    FCSMU_FEO      = 0x01;              // bit0=1，使能channel 0（让FSM正常运转）

    /* ========== 4. 退出到 NORMAL 状态 ========== */
    FCSMU_OPRK = 0x20FCCF20;            // 解锁 OPC2
    FCSMU_CTRL = 0x02;                  // OPC=2 (进入正常)
    while ((FCSMU_STATUS & 0x07) != 0); // 等待状态变为 NORMAL (0)
}

void MCAL_Test(void)
{
#if PWM_TEST
    Pwm_SetDutyCycle(PWM_H1_AND_L1, 0x4000);//
    Pwm_SetDutyCycle(PWM_H2_AND_L2, 0x4000);
    Pwm_SetDutyCycle(PWM_H3_AND_L3, 0x4000);
#endif

#if ADC_TEST
    Adc_SW_Conversion();
#endif

#if SPI_TEST
    /* SPI_SA47321  FCSPI3 */
    Spi_SetupEB_ret_SA47321 = Spi_SetupEB(
        SpiConf_SpiChannel_SpiChannel_SA47321,
        &Spi_test_buffer_Src_16[0],
        &Spi_test_buffer_Des_16[0],
        2
    );
    Spi_SyncTransmit_ret_SA47321 = Spi_SyncTransmit( SpiConf_SpiSequence_SpiSequence_SA47321 );
    Spi_test_buffer_Des_16[0] = Spi_test_buffer_Des_16[0] ;

    /* SPI2 预驱动 SZ9310：经 CDD 接口验证（旧芯片 SA52632GIF 测试已废弃） */
    PreDriver_Init();
    (void)PreDriver_CfgInit();
#endif

#if SENT_TEST
    {
        Sent_FrameType SentFrame;
        Sent_Init();
        Sent_MainFunction();
        (void)Sent_ReadChannel(SENT_CHANNEL_0, &SentFrame);
    }
#endif

#if ICU_TEST
    Icu_GetDutyCycleValues(IcuConf_IcuChannel_PWM_T1, &Test_Read_ICU_PWM_T1);
#endif

}

