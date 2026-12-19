/**
 * @file        Fvm.h
 * @brief       Freshness Value Manager (FVM) 接口
 * @version     V1.0.0
 * @date        2026-12-12
 * @note        供 SecOC 安全报文使用。接口定义依据本目录 readme.txt：
 *              Fvm_GetFreshnessValue / Fvm_VerifyFreshnessValue / Fvm_UpdateSynCounters。
 *              使用前需配置 g_fvmConfig。
 */

#ifndef FVM_H
#define FVM_H

#include "Std_Types.h"

/* 新鲜度值长度（字节），需与 SecOC 配置一致 */
#define FVM_FRESHNESS_VALUE_LENGTH   (8U)

typedef struct
{
    uint32 TripCounter;     /* 行程计数器 */
    uint32 ResetCounter;    /* 复位计数器 */
    uint16 MessageCounter;  /* 消息计数器 */
} Fvm_ConfigType;

extern Fvm_ConfigType g_fvmConfig;

void    Fvm_Init(const Fvm_ConfigType *ConfigPtr);
void    Fvm_GetFreshnessValue(uint8 *FreshnessValuePtr, uint16 *LengthPtr);
uint8   Fvm_VerifyFreshnessValue(const uint8 *FreshnessValuePtr, uint16 Length,
                                 uint8 *CompleteValuePtr, uint16 *CompleteLengthPtr);
void    Fvm_UpdateSynCounters(uint32 TripCounter, uint32 ResetCounter);

#endif /* FVM_H */
