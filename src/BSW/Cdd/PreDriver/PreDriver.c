/**
 * @file        PreDriver.c
 * @brief       SZ9310 三相栅极预驱动 CDD 实现骨架
 * @version     V1.0.0
 * @date        2026-12-12
 * @note        骨架文件：接口与状态机已搭好，寄存器读写帧格式/校验/时序需按 SZ9310 datasheet 补齐。
 *              SPI 使用 MCAL Spi（SPI2），DIO 使用 DRIVER_FAULTn / DRIVEROUT_MCU / DRIVER_SLEEP。
 */

#include "PreDriver.h"
#include "Spi.h"
#include "Dio.h"

/* ================================================================
 *  内部状态
 * ================================================================ */
static PreDriver_StateType PreDriver_State = PREDRV_STATE_UNINIT;
static PreDriver_FaultStatusType PreDriver_Fault;
static uint8 PreDriver_SpiTxBuffer[4] = {0U};
static uint8 PreDriver_SpiRxBuffer[4] = {0U};

/* ================================================================
 *  内部辅助：一次 SPI2 帧传输（需按 SZ9310 帧格式完善）
 * ================================================================ */
static uint8 PreDriver_SpiXfer(const uint8 *TxPtr, uint8 Length, uint8 *RxPtr)
{
    uint8 ret = PREDRV_NOT_OK;

    if ((TxPtr != NULL_PTR) && (RxPtr != NULL_PTR) && (Length > 0U))
    {
        Spi_SetupEB(PREDRV_SPI_CHANNEL, (const Spi_DataBufferType *)TxPtr,
                    (Spi_DataBufferType *)RxPtr, (Spi_NumberOfDataType)Length);
        if (E_OK == Spi_SyncTransmit(PREDRV_SPI_SEQUENCE))
        {
            ret = PREDRV_OK;
        }
    }
    return ret;
}

/* ================================================================
 *  生命周期
 * ================================================================ */
void PreDriver_Init(void)
{
    PreDriver_State = PREDRV_STATE_INIT;
    PreDriver_Fault.OverCurrent     = 0U;
    PreDriver_Fault.OverTemperature = 0U;
    PreDriver_Fault.UnderVoltage    = 0U;
    PreDriver_Fault.SpiFault        = 0U;
    PreDriver_Fault.SelfTestFault   = 0U;
    PreDriver_Fault.DesatFault      = 0U;

    /* TODO: 按 HSI 配置 SPI2 通道/序列后初始化；
       初始化后置 DRIVEROUT_MCU 为低、DRIVER_SLEEP 为高（休眠） */
}

uint8 PreDriver_CfgInit(void)
{
    uint8 ret = PREDRV_NOT_OK;

    if (PREDRV_STATE_INIT == PreDriver_State)
    {
        /* TODO: 按 SZ9310 寄存器表下发配置帧（含死区 500ns、20kHz 相关配置） */
        PreDriver_State = PREDRV_STATE_READY;
        ret = PREDRV_OK;
    }
    return ret;
}

uint8 PreDriver_DeInit(void)
{
    PreDriver_State = PREDRV_STATE_UNINIT;
    /* TODO: 关闭 PWM 输出并进入休眠 */
    return PREDRV_OK;
}

/* ================================================================
 *  控制接口
 * ================================================================ */
uint8 PreDriver_SetPwmDuty(const PreDriver_PwmDutyType *DutyPtr)
{
    uint8 ret = PREDRV_NOT_OK;
    uint8 i;

    if ((PREDRV_STATE_READY == PreDriver_State) && (DutyPtr != NULL_PTR))
    {
        for (i = 0U; i < 3U; i++)
        {
            if ((DutyPtr->HighSide[i] > 10000U) || (DutyPtr->LowSide[i] > 10000U))
            {
                return PREDRV_NOT_OK;
            }
        }
        /* TODO: 将三相占空比转换为 SZ9310 寄存器值并经 SPI2 下发 */
        ret = PREDRV_OK;
    }
    return ret;
}

uint8 PreDriver_SetOutputEnable(boolean Enable)
{
    /* TODO: 按硬件有效电平（高有效）写 DRIVEROUT_MCU 通道 */
    return PREDRV_OK;
}

uint8 PreDriver_SetSleep(boolean Sleep)
{
    /* TODO: 按硬件有效电平（低有效休眠）写 DRIVER_SLEEP 通道 */
    return PREDRV_OK;
}

/* ================================================================
 *  诊断接口
 * ================================================================ */
uint8 PreDriver_CheckSelfTest(void)
{
    uint8 ret = PREDRV_PENDING;

    /* TODO: 触发 SZ9310 启动自检，读取状态寄存器判定结果 */
    if (PREDRV_STATE_READY == PreDriver_State)
    {
        ret = PREDRV_OK;
    }
    return ret;
}

uint8 PreDriver_ClearFault(void)
{
    /* TODO: 写 SZ9310 故障清除寄存器 */
    PreDriver_Fault.OverCurrent     = 0U;
    PreDriver_Fault.OverTemperature = 0U;
    PreDriver_Fault.UnderVoltage    = 0U;
    PreDriver_Fault.SpiFault        = 0U;
    PreDriver_Fault.SelfTestFault   = 0U;
    PreDriver_Fault.DesatFault      = 0U;
    PreDriver_State = PREDRV_STATE_READY;
    return PREDRV_OK;
}

uint8 PreDriver_ReadFault(PreDriver_FaultStatusType *FaultPtr)
{
    uint8 ret = PREDRV_NOT_OK;

    if (FaultPtr != NULL_PTR)
    {
        /* TODO: 通过 SPI2 读取预驱动故障寄存器并解析到位域 */
        *FaultPtr = PreDriver_Fault;
        ret = PREDRV_OK;
    }
    return ret;
}

PreDriver_StateType PreDriver_GetState(void)
{
    return PreDriver_State;
}

void PreDriver_MainFunction(void)
{
    /* TODO: 周期读取 DRIVER_FAULTn(PTE14) 与故障寄存器，更新 PreDriver_State */
}
