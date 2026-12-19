/**
 * @file        Fvm.c
 * @brief       Freshness Value Manager (FVM) 实现骨架
 * @version     V1.0.0
 * @date        2026-12-12
 * @note        骨架文件：计数器存储（NvM 持久化）/同步报文解析/消息计数规则需按 SecOC 安全方案补齐。
 */

#include "Fvm.h"

Fvm_ConfigType g_fvmConfig = {0U, 0U, 0U};

void Fvm_Init(const Fvm_ConfigType *ConfigPtr)
{
    if (ConfigPtr != NULL_PTR)
    {
        g_fvmConfig = *ConfigPtr;
    }
    /* TODO: 从 NvM 读取 TripCounter/ResetCounter 持久化值 */
}

void Fvm_GetFreshnessValue(uint8 *FreshnessValuePtr, uint16 *LengthPtr)
{
    if ((FreshnessValuePtr != NULL_PTR) && (LengthPtr != NULL_PTR))
    {
        /* TODO: 按配置的位宽拼接 Trip/Reset/Message Counter 到 FreshnessValuePtr */
        FreshnessValuePtr[0] = (uint8)(g_fvmConfig.MessageCounter & 0xFFU);
        *LengthPtr = FVM_FRESHNESS_VALUE_LENGTH;
    }
}

uint8 Fvm_VerifyFreshnessValue(const uint8 *FreshnessValuePtr, uint16 Length,
                               uint8 *CompleteValuePtr, uint16 *CompleteLengthPtr)
{
    uint8 ret = 1U;

    if ((FreshnessValuePtr != NULL_PTR) && (CompleteValuePtr != NULL_PTR) && (CompleteLengthPtr != NULL_PTR))
    {
        /* TODO: 校验接收的新鲜度值，构建完整新鲜度值返回，返回 0=成功 */
        *CompleteLengthPtr = 0U;
        ret = 0U;
    }
    return ret;
}

void Fvm_UpdateSynCounters(uint32 TripCounter, uint32 ResetCounter)
{
    g_fvmConfig.TripCounter = TripCounter;
    g_fvmConfig.ResetCounter = ResetCounter;
    g_fvmConfig.MessageCounter = 0U;
    /* TODO: 将更新后的计数器写入 NvM 持久化块 */
}
