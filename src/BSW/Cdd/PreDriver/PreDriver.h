/**
 * @file        PreDriver.h
 * @brief       SZ9310 三相栅极预驱动 CDD 接口
 * @version     V1.0.0
 * @date        2026-12-12
 * @note        通过 SPI2 配置/读取 SZ9310 寄存器，向上层 CpCddPreDrive SWC 提供驱动接口。
 *              SPI2 的 Channel/Sequence 需在 MCAL 配置中补充（当前仅有旧芯片 SA52632GIF 配置）。
 */

#ifndef PREDRIVER_H
#define PREDRIVER_H

#include "PreDriver_Types.h"

/* SPI2 通道/序列占位符：MCAL Spi 配置补齐 SZ9310 后替换为实际符号 */
#ifndef PREDRV_SPI_CHANNEL
#define PREDRV_SPI_CHANNEL   ((Spi_ChannelType)0U)
#endif
#ifndef PREDRV_SPI_SEQUENCE
#define PREDRV_SPI_SEQUENCE  ((Spi_SequenceType)0U)
#endif

/* 生命周期 */
void              PreDriver_Init(void);
uint8             PreDriver_CfgInit(void);
uint8             PreDriver_DeInit(void);

/* 配置与控制 */
uint8             PreDriver_SetPwmDuty(const PreDriver_PwmDutyType *DutyPtr);
uint8             PreDriver_SetOutputEnable(boolean Enable);   /* DRIVEROUT_MCU */
uint8             PreDriver_SetSleep(boolean Sleep);          /* DRIVER_SLEEP */

/* 诊断 */
uint8             PreDriver_CheckSelfTest(void);
uint8             PreDriver_ClearFault(void);
uint8             PreDriver_ReadFault(PreDriver_FaultStatusType *FaultPtr);
PreDriver_StateType PreDriver_GetState(void);

/* 周期任务 */
void              PreDriver_MainFunction(void);

#endif /* PREDRIVER_H */
