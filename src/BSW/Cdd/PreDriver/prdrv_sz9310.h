/**
 * @file    prdrv_sz9310.h
 * @brief   SZ9310 三半桥栅极预驱驱动对外接口
 * @note    依据《SZ9310 说明书 1.0》及项目 HSI 配置整理。
 *          - MCU 接口：SPI2（5 MHz，16 bit，MSB first，SPI Mode 0）
 *          - PTE4  : DRIVER_SLEEP -> SZ9310 RESETn（低有效，低电平进入睡眠）
 *          - PTE8  : DRIVEROUT_MCU -> SZ9310 ENABLE（高有效，直接输出使能）
 *          - PTE14 : DRIVER_FAULT <- SZ9310 DIAG（低有效，开漏，需上拉）
 */
#ifndef PRDRV_SZ9310_H
#define PRDRV_SZ9310_H

#include "Std_Types.h"

/* -------------------------------------------------------------------------- */
/* 返回值                                                                     */
/* -------------------------------------------------------------------------- */
#define PREDRV_OK               ((uint8)0u)
#define PREDRV_NOT_OK           ((uint8)1u)
#define PREDRV_ERR_PARAM        ((uint8)2u)  /* 参数非法 */
#define PREDRV_ERR_SPI          ((uint8)3u)  /* MCAL SPI 传输失败 */
#define PREDRV_ERR_PARITY       ((uint8)4u)  /* SDO 奇偶校验错误 */
#define PREDRV_ERR_VERIFY       ((uint8)5u)  /* 写后回读不一致 */
#define PREDRV_ERR_TIMEOUT      ((uint8)6u)  /* 等待自清零/超时 */
#define PREDRV_ERR_FAULT        ((uint8)7u)  /* 器件存在未清除故障 */
#define PREDRV_ERR_STATE        ((uint8)8u)  /* 状态不允许（未初始化等） */
#define PREDRV_ERR_POWER        ((uint8)9u)  /* 供电未就绪 */
#define PREDRV_ERR_SELFTEST     ((uint8)10u) /* 自检项失败 */
#define PREDRV_ERR_SPI_FRAME    ((uint8)11u) /* 帧长度/格式错误 */

/* -------------------------------------------------------------------------- */
/* SZ9310 寄存器地址（帧 D[15:11]）                                            */
/* -------------------------------------------------------------------------- */
#define PREDRV_ADDR_CFG0        ((uint8)0u)
#define PREDRV_ADDR_CFG1        ((uint8)1u)
#define PREDRV_ADDR_CFG2        ((uint8)2u)
#define PREDRV_ADDR_CFG3        ((uint8)3u)
#define PREDRV_ADDR_CFG4        ((uint8)4u)
#define PREDRV_ADDR_CFG5        ((uint8)5u)
#define PREDRV_ADDR_CFG6        ((uint8)6u)
#define PREDRV_ADDR_CFG7        ((uint8)7u)
#define PREDRV_ADDR_CFG8        ((uint8)8u)
#define PREDRV_ADDR_CFG9        ((uint8)9u)
#define PREDRV_ADDR_CFG10       ((uint8)10u)
#define PREDRV_ADDR_CFG11       ((uint8)11u)
#define PREDRV_ADDR_CFG12       ((uint8)12u)
#define PREDRV_ADDR_CFG13       ((uint8)13u)
#define PREDRV_ADDR_CMD0        ((uint8)20u) /* Verify Command 0 */
#define PREDRV_ADDR_CMD1        ((uint8)21u) /* Verify Command 1 */
#define PREDRV_ADDR_CMD2        ((uint8)22u) /* Verify Command 2 */
#define PREDRV_ADDR_VFY_RES0    ((uint8)23u) /* Verify Result 0，只读，读后清零 */
#define PREDRV_ADDR_VFY_RES1    ((uint8)24u) /* Verify Result 1，只读，读后清零 */
#define PREDRV_ADDR_MASK0       ((uint8)25u)
#define PREDRV_ADDR_MASK1       ((uint8)26u)
#define PREDRV_ADDR_MASK2       ((uint8)27u)
#define PREDRV_ADDR_DIAG0       ((uint8)28u) /* 只读，读后清零 */
#define PREDRV_ADDR_DIAG1       ((uint8)29u) /* 只读，读后清零 */
#define PREDRV_ADDR_DIAG2       ((uint8)30u) /* 只读，读后清零 */
#define PREDRV_ADDR_CONTROL     ((uint8)31u)

/* -------------------------------------------------------------------------- */
/* 状态寄存器（SDO 帧 D15..D1，位定义与手册 6.27 一致）                         */
/* -------------------------------------------------------------------------- */
#define PREDRV_ST_FF            ((uint16)0x8000u) /* 状态标志（有任一状态位置位） */
#define PREDRV_ST_POR           ((uint16)0x4000u) /* 上电复位 */
#define PREDRV_ST_SE            ((uint16)0x2000u) /* 串行通信错误 */
#define PREDRV_ST_CE            ((uint16)0x1000u) /* 内部标定校验错误 */
#define PREDRV_ST_OT            ((uint16)0x0800u) /* 过温 */
#define PREDRV_ST_TW            ((uint16)0x0400u) /* 高温警告 */
#define PREDRV_ST_VS            ((uint16)0x0200u) /* VBB 超出正常范围 */
#define PREDRV_ST_VLO           ((uint16)0x0100u) /* 逻辑管脚过压 */
#define PREDRV_ST_ETO           ((uint16)0x0080u) /* ENABLE 看门狗超时 */
#define PREDRV_ST_VR            ((uint16)0x0040u) /* VREG 超出正常范围 */
#define PREDRV_ST_RESERVED      ((uint16)0x0020u) /* 保留 */
#define PREDRV_ST_LDF           ((uint16)0x0010u) /* 负载检测（OC1/2/3 或 OL） */
#define PREDRV_ST_BSU           ((uint16)0x0008u) /* 自举欠压 */
#define PREDRV_ST_GSU           ((uint16)0x0004u) /* VGS 欠压 */
#define PREDRV_ST_DSO           ((uint16)0x0002u) /* VDS 过压 */
#define PREDRV_STATUS_DEFINED_MASK ((uint16)0xFFDEu) /* 去除保留位 D5 与奇偶位 */

/* -------------------------------------------------------------------------- */
/* 诊断寄存器位（payload 右对齐 9 bit，bit8 对应帧 D9，bit0 对应帧 D1）          */
/* -------------------------------------------------------------------------- */
/* Diag0 */
#define PREDRV_D0_CHU           ((uint16)0x0020u)
#define PREDRV_D0_CLU           ((uint16)0x0010u)
#define PREDRV_D0_BHU           ((uint16)0x0008u)
#define PREDRV_D0_BLU           ((uint16)0x0004u)
#define PREDRV_D0_AHU           ((uint16)0x0002u)
#define PREDRV_D0_ALU           ((uint16)0x0001u)
/* Diag1 */
#define PREDRV_D1_VRO           ((uint16)0x0100u)
#define PREDRV_D1_VRU           ((uint16)0x0080u)
#define PREDRV_D1_CHO           ((uint16)0x0020u)
#define PREDRV_D1_CLO           ((uint16)0x0010u)
#define PREDRV_D1_BHO           ((uint16)0x0008u)
#define PREDRV_D1_BLO           ((uint16)0x0004u)
#define PREDRV_D1_AHO           ((uint16)0x0002u)
#define PREDRV_D1_ALO           ((uint16)0x0001u)
/* Diag2 */
#define PREDRV_D2_VC            ((uint16)0x0100u)
#define PREDRV_D2_VB            ((uint16)0x0080u)
#define PREDRV_D2_VA            ((uint16)0x0040u)
#define PREDRV_D2_VSO           ((uint16)0x0020u)
#define PREDRV_D2_VSU           ((uint16)0x0010u)
#define PREDRV_D2_OC3           ((uint16)0x0008u)
#define PREDRV_D2_OC2           ((uint16)0x0004u)
#define PREDRV_D2_OC1           ((uint16)0x0002u)
#define PREDRV_D2_OL            ((uint16)0x0001u)
/* Verify Result 0 */
#define PREDRV_VR0_PCD          ((uint16)0x0040u)
#define PREDRV_VR0_PBD          ((uint16)0x0020u)
#define PREDRV_VR0_PAD          ((uint16)0x0010u)
#define PREDRV_VR0_VBR          ((uint16)0x0008u)
#define PREDRV_VR0_LCD          ((uint16)0x0004u)
#define PREDRV_VR0_LBD          ((uint16)0x0002u)
#define PREDRV_VR0_LAD          ((uint16)0x0001u)
/* Verify Result 1 */
#define PREDRV_VR1_GDO          ((uint16)0x0040u)
#define PREDRV_VR1_SCS          ((uint16)0x0020u)
#define PREDRV_VR1_SBS          ((uint16)0x0010u)
#define PREDRV_VR1_SAS          ((uint16)0x0008u)
#define PREDRV_VR1_S3D          ((uint16)0x0004u)
#define PREDRV_VR1_S2D          ((uint16)0x0002u)
#define PREDRV_VR1_S1D          ((uint16)0x0001u)

/* -------------------------------------------------------------------------- */
/* 诊断汇总 / 建议动作                                                        */
/* -------------------------------------------------------------------------- */
#define PREDRV_FLT_COMM         ((uint16)0x0001u) /* 通信错误 / 奇偶错误 / SE */
#define PREDRV_FLT_POR          ((uint16)0x0002u) /* 运行中出现上电复位 */
#define PREDRV_FLT_CAL          ((uint16)0x0004u) /* 内部标定校验错误 CE */
#define PREDRV_FLT_OT           ((uint16)0x0008u) /* 过温 */
#define PREDRV_FLT_TW           ((uint16)0x0010u) /* 过温预警 */
#define PREDRV_FLT_VBB          ((uint16)0x0020u) /* VBB 欠压/过压 */
#define PREDRV_FLT_VREG         ((uint16)0x0040u) /* VREG 欠压/过压 */
#define PREDRV_FLT_LOGIC_OV     ((uint16)0x0080u) /* 逻辑管脚过压 */
#define PREDRV_FLT_ETO          ((uint16)0x0100u) /* ENABLE 看门狗超时 */
#define PREDRV_FLT_VGS          ((uint16)0x0200u) /* VGS 欠压 */
#define PREDRV_FLT_VDS          ((uint16)0x0400u) /* VDS 过压 */
#define PREDRV_FLT_BOOT         ((uint16)0x0800u) /* 自举欠压 */
#define PREDRV_FLT_OC           ((uint16)0x1000u) /* 过流 OC1/2/3 */
#define PREDRV_FLT_OL           ((uint16)0x2000u) /* 负载开路 */
#define PREDRV_FLT_CONN         ((uint16)0x4000u) /* VBRG / LSS / CSA 连接验证失败 */
#define PREDRV_FLT_PIN          ((uint16)0x8000u) /* DIAG 引脚低但寄存器无故障 */

#define PREDRV_ACTION_NONE      ((uint8)0u) /* 无故障 */
#define PREDRV_ACTION_WARN      ((uint8)1u) /* 仅告警，需应用降额/处理 */
#define PREDRV_ACTION_SAFE_OFF  ((uint8)2u) /* 芯片已/应关断输出，需安全状态 */
#define PREDRV_ACTION_LATCHED   ((uint8)3u) /* 锁存故障，仅重新上电可清 */
#define PREDRV_ACTION_COMM      ((uint8)4u) /* 通信不可信，应进安全状态 */

/* -------------------------------------------------------------------------- */
/* 自检项掩码                                                                 */
/* -------------------------------------------------------------------------- */
#define PREDRV_SELFTEST_CONN        ((uint16)0x0001u) /* 在线连接验证 + GDO */
#define PREDRV_SELFTEST_VREG        ((uint16)0x0002u) /* VREG 欠压/过压检测器 */
#define PREDRV_SELFTEST_VBB         ((uint16)0x0004u) /* VBB 欠压/过压检测器 */
#define PREDRV_SELFTEST_TEMP        ((uint16)0x0008u) /* 过温/高温预警检测器 */
#define PREDRV_SELFTEST_LOGIC_OV    ((uint16)0x0010u) /* 逻辑管脚过压检测器 */
#define PREDRV_SELFTEST_OC          ((uint16)0x0020u) /* 过流检测通路 + CSA */
#define PREDRV_SELFTEST_VGS         ((uint16)0x0040u) /* 六路 VGS 欠压检测器（需开关栅极） */
#define PREDRV_SELFTEST_VDS         ((uint16)0x0080u) /* 六路 VDS 过压检测器（需开关栅极） */
#define PREDRV_SELFTEST_BOOT        ((uint16)0x0100u) /* 三路自举欠压检测器（需开关栅极） */
#define PREDRV_SELFTEST_PHASE_OPEN  ((uint16)0x0200u) /* 三相高/低边相连接（需开关栅极） */
#define PREDRV_SELFTEST_LOAD_OPEN   ((uint16)0x0400u) /* MOS 开/关状态负载开路（需开关栅极） */

#define PREDRV_SELFTEST_SAFE_MASK   ((uint16)0x003Fu) /* 不开关功率管的安全自检项 */
#define PREDRV_SELFTEST_POWER_MASK  ((uint16)0x07C0u) /* 需要功率级动作的自检项 */
#define PREDRV_SELFTEST_ALL_MASK    ((uint16)0x07FFu)

/* -------------------------------------------------------------------------- */
/* 报告结构                                                                   */
/* -------------------------------------------------------------------------- */
typedef struct
{
    uint16 Status;      /* 15 bit 状态寄存器，位定义 PREDRV_ST_* */
    uint16 Diag0;       /* 诊断0（读后芯片已清零） */
    uint16 Diag1;       /* 诊断1 */
    uint16 Diag2;       /* 诊断2 */
    uint16 Verify0;     /* 验证结果0（连接状态，读后芯片已清零） */
    uint16 Verify1;     /* 验证结果1（连接/相状态/GDO，读后芯片已清零） */
    uint16 FaultFlags;  /* 解码后的 PREDRV_FLT_* 汇总 */
    uint8  RecommendedAction; /* PREDRV_ACTION_* */
    uint8  SpiOk;       /* 1 = 全部 SPI 帧通信/校验正常 */
    uint8  DiagPinHigh; /* 1 = PTE14 为高（无故障），0 = 低电平 */
} PreDriver_DiagInfo_t;

typedef struct
{
    uint16 RequestedMask; /* 请求执行的自检项 */
    uint16 PassedMask;    /* 通过项 */
    uint16 FailedMask;    /* 失败项 */
    uint16 Status;        /* 自检结束时状态寄存器 */
    uint16 Diag0;
    uint16 Diag1;
    uint16 Diag2;
    uint16 Verify0;
    uint16 Verify1;
    uint8  Aborted;       /* 1 = 因前置条件或通信中止，未完整执行 */
    uint8  AbortCode;     /* 中止返回码 */
} PreDriver_SelfTestReport_t;

/* -------------------------------------------------------------------------- */
/* 对外接口                                                                   */
/* -------------------------------------------------------------------------- */

/**
 * @brief  预驱初始化：上电时序、配置写入与回读、CSA 失调校准、清除启动故障。
 * @return PREDRV_OK 成功；其余见错误码。失败时 RESETn/ENABLE 均拉低。
 * @note   调用前 VBAT 已上电且稳定；调用后 ENABLE 仍为低，输出未使能。
 */
uint8 PreDriver_Init(void);

/**
 * @brief  预驱自检（芯片离线诊断验证 + 在线连接验证）。
 * @param  TestMask         PREDRV_SELFTEST_* 组合；传 0 等同 PREDRV_SELFTEST_SAFE_MASK。
 * @param  AllowPowerStage  1 = 允许执行需要开关功率管的测试（电机静止、PWM 已封波、
 *                          母线条件受控），0 = 仅执行安全自检项。
 * @param  Report           可为 NULL_PTR；非空时返回逐项通过/失败结果。
 * @return PREDRV_OK 全部通过；PREDRV_ERR_SELFTEST 有项目失败；
 *         PREDRV_ERR_PARAM 请求了功率级测试但 AllowPowerStage=0；
 *         其余为通信/前置条件错误。无论成功失败，退出时输出均关闭。
 * @warning 功率级自检会短时导通 MOS（VDS 项会短暂直通半桥），必须由系统保证安全条件。
 */
uint8 PreDriver_SelfTest(uint16 TestMask, uint8 AllowPowerStage, PreDriver_SelfTestReport_t *Report);

/**
 * @brief  运行期诊断：读取完整状态、Diag0/1/2、VerifyResult0/1 并解码。
 * @param  Info 输出诊断信息，不可为 NULL_PTR。
 * @return PREDRV_OK 读取完成（是否有故障看 Info->FaultFlags / RecommendedAction）；
 *         PREDRV_ERR_SPI / PREDRV_ERR_PARITY 通信异常；PREDRV_ERR_STATE 未初始化。
 * @note   读取 Diag/VerifyResult 会清除芯片内对应的锁存位，调用方需保存快照。
 */
uint8 PreDriver_Diag(PreDriver_DiagInfo_t *Info);

/**
 * @brief  输出使能控制（仅状态机/应用安全层调用）。
 * @param  Enable 1 = PTE8 输出高，允许栅极驱动；0 = 拉低，立即关闭输出。
 * @return PREDRV_OK；未初始化时使能返回 PREDRV_ERR_STATE。
 */
uint8 PreDriver_EnableOutput(uint8 Enable);

/**
 * @brief  自举电容预充电：ENABLE 拉高，三路低边同时导通 tCharge 后关闭。
 * @return PREDRV_OK / 错误码。
 * @note   HSI 将 CONFIG0.DBM 配为 1（禁用自举管理器），首次开通高边前必须调用本函数；
 *         前置条件：电机静止、PWM 输入全低、母线处于安全范围。
 */
uint8 PreDriver_BootstrapPrecharge(void);

/**
 * @brief  用 2 us 的 RESETn 低脉冲清除故障锁存（不清配置寄存器、不进入睡眠）。
 * @return PREDRV_OK / 错误码。
 * @note   脉冲宽度必须保持在 1 ~ 4.5 us；超过 tRSD(30 us) 会进入睡眠并复位寄存器。
 */
uint8 PreDriver_ResetFaultLatch(void);

/**
 * @brief  下电时序：封波 → 关 ENABLE → 拉低 RESETn 进入睡眠 → 等待 tRSD。
 * @return PREDRV_OK。
 * @note   调用前应用必须先停止调制并等待相电流衰减到安全值，再调用本函数，
 *         之后才可切断 VBAT，最后断 3.3 V。
 */
uint8 PreDriver_PowerDown(void);

/* -------------------------------------------------------------------------- */
/* 平台适配钩子（由 MCU 抽象层实现）                                           */
/* -------------------------------------------------------------------------- */
void   PreDriver_PortDelayUs(uint32 DelayUs);
void   PreDriver_PortPwmSafeOff(void);
uint8  PreDriver_PortIsSupplyReady(void);
uint8  PreDriver_PortReadDiagPin(void);

#endif /* PRDRV_SZ9310_H */
