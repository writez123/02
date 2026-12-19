/**
 * @file        PreDriver_Types.h
 * @brief       SZ9310 三相栅极预驱动 CDD 类型定义
 * @version     V1.0.0
 * @date        2026-12-12
 * @note        依据 doc/HSI：SPI2 与预驱动通讯（5MHz），6 相 PWM（20kHz/500ns 死区），
 *              故障信号 DRIVER_FAULTn(PTE14, 低有效)，使能 DRIVEROUT_MCU(PTE8)、休眠 DRIVER_SLEEP(PTE4)
 */

#ifndef PREDRIVER_TYPES_H
#define PREDRIVER_TYPES_H

#include "Std_Types.h"

/* 预驱动返回状态 */
#define PREDRV_OK           (0U)
#define PREDRV_NOT_OK       (1U)
#define PREDRV_PENDING      (2U)
#define PREDRV_BUSY         (3U)

/* 预驱动工作状态 */
typedef enum
{
    PREDRV_STATE_UNINIT = 0U,
    PREDRV_STATE_INIT,
    PREDRV_STATE_READY,
    PREDRV_STATE_FAULT,
    PREDRV_STATE_SLEEP
} PreDriver_StateType;

/* 故障状态位（按位，1=故障） */
typedef struct
{
    uint8 OverCurrent;      /* 过流 */
    uint8 OverTemperature;  /* 过温 */
    uint8 UnderVoltage;     /* 欠压 */
    uint8 SpiFault;         /* SPI 通讯故障 */
    uint8 SelfTestFault;    /* 自检故障 */
    uint8 DesatFault;       /* 退饱和故障 */
} PreDriver_FaultStatusType;

/* 三相 PWM 占空比，0~10000 表示 0.00%~100.00% */
typedef struct
{
    uint16 HighSide[3];     /* U/V/W 高边 */
    uint16 LowSide[3];      /* U/V/W 低边 */
} PreDriver_PwmDutyType;

#endif /* PREDRIVER_TYPES_H */
