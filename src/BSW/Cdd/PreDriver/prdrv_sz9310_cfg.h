/**
 * @file    prdrv_sz9310_cfg.h
 * @brief   SZ9310 项目配置常量（唯一数值出口）
 *
 * 配置来源：
 *  - 寄存器值：HSI：ECU内部芯片配置(V0.2)已完成.xlsx 预驱段（CONFIG0..13 / Control / Mask / Command）
 *  - 时序/电气：SZ9310 说明书 1.0
 *  - MCU 外设：HSI：MCU外设配置（V0.2）已完成.xlsx（SPI2 5 MHz、PTE4/PTE8/PTE14、FTU1 6 路 PWM）
 *
 * 寄存器 payload 统一为右对齐 9 bit：payload bit8 = 帧 D9，bit0 = 帧 D1。
 * 组帧时 payload << 1 放入 D[9:1]。
 */
#ifndef PRDRV_SZ9310_CFG_H
#define PRDRV_SZ9310_CFG_H

/* -------------------------------------------------------------------------- */
/* MCU 资源分配（已按本项目 Spi_Cfg.h / Dio_Cfg.h 的实际符号替换）              */
/* -------------------------------------------------------------------------- */
/* SPI2：DRIVER 通信，5 MHz，16 bit，MSB first，CPOL=0/CPHA=0，CS(STRn) 低有效 */
#define PREDRV_SPI_CHANNEL_INDEX   SpiConf_SpiChannel_SpiChannel_SZ9310    /* SpiChannelType = 1 */
#define PREDRV_SPI_SEQUENCE_INDEX  SpiConf_SpiSequence_SpiSequence_SZ9310  /* SpiSequenceType = 1 */

/* PTB4  -> DRIVER_SLEEP  -> SZ9310 RESETn（高=正常工作，低=睡眠） */
#define PREDRV_DIO_CH_RESETN_INDEX DioConf_DioChannel_DRIVER_SLEEP         /* Dio 通道 0x0024 = PTB4 */
/* PTE8  -> DRIVEROUT_MCU -> SZ9310 ENABLE（高=输出使能，低=关闭输出） */
#define PREDRV_DIO_CH_ENABLE_INDEX DioConf_DioChannel_DRIVEROUT_MCU        /* Dio 通道 0x0088 = PTE8 */

/* 可选：由编译选项直接覆盖最终使用的 MCAL 符号（默认值已按上面配置） */

/* -------------------------------------------------------------------------- */
/* SPI 帧格式                                                                 */
/* -------------------------------------------------------------------------- */
#define PREDRV_SPI_FRAME_BYTES     2u    /* 一帧 16 bit = 2 字节 */
#define PREDRV_SPI_FRAME_UNITS     2u    /* Spi_SetupEB 的 Length 单位是字节：16 bit 帧 = 2 字节 */
#define PREDRV_SPI_GAP_US          1u    /* 帧间 STRn 高电平保持，>= tSTRH(300 ns) */

/* -------------------------------------------------------------------------- */
/* CONFIG0：死区 / 自举管理器                                                 */
/* -------------------------------------------------------------------------- */
#define PREDRV_DBM                 1u    /* HSI: 1 = 禁用自举管理器；需低边预充电 */
#define PREDRV_DT                  1u    /* HSI: 00001 -> 有效死区 100 ns（不叠加） */

/* CONFIG1：过流检测 */
#define PREDRV_OCQ                 0u    /* 0 = 防抖 */
#define PREDRV_OCT                 1u    /* (1+1)*300 mV = 600 mV */
#define PREDRV_TOC                 7u    /* 7*500 ns = 3.5 us */

/* CONFIG2：VDS/VGS 确认 */
#define PREDRV_VDQ                 0u    /* 0 = 防抖 */
#define PREDRV_TVD                 30u   /* 30*100 ns = 3.0 us */

/* CONFIG3：低边 VDS 阈值 / CSA 校准 */
#define PREDRV_VTL                 9u    /* 9*50 mV = 450 mV */

/* CONFIG4：VBRG 开路 / 高边 VDS 阈值 */
#define PREDRV_VTB                 1u    /* (1+1)*2 V = 4 V */
#define PREDRV_VTH                 9u    /* 9*50 mV = 450 mV */

/* CONFIG5：负载开路检测 */
#define PREDRV_AOL                 1u    /* 1 = 激活 MOS 开启状态负载开路检测 */
#define PREDRV_OLI                 1u    /* 1 = -400 uA 测试电流 */
#define PREDRV_DOO                 0u    /* 0 = 激活 MOS 关断状态负载开路检测 */
#define PREDRV_OLT                 11u   /* (11+1)*25 mV = 300 mV */

/* CONFIG6：ENABLE 看门狗 / 栅压 / 相状态阈值 */
#define PREDRV_EWD                 0u    /* 0 = 禁用 ENABLE 看门狗（HSI） */
#define PREDRV_VRG                 1u    /* 1 = VREG 11 V */
#define PREDRV_VPT                 32u   /* HSI 未指定，保持手册复位默认 100000b（约 50% VBRG） */

/* CONFIG7：电流采样放大器 */
#define PREDRV_SAO                 15u   /* 2.5 V 输出失调 */
#define PREDRV_SAG                 2u    /* 20 V/V */

/* CONFIG8..10：高边栅极驱动 */
#define PREDRV_THR                 3u    /* (3+1)*50 ns = 200 ns */
#define PREDRV_THF                 3u
#define PREDRV_IHR1                10u   /* 50 mA */
#define PREDRV_IHF1                10u
#define PREDRV_IHR2                12u   /* 60 mA */
#define PREDRV_IHF2                12u

/* CONFIG11..13：低边栅极驱动 */
#define PREDRV_TLR                 3u    /* 200 ns */
#define PREDRV_TLF                 3u
#define PREDRV_ILR1                10u   /* 50 mA */
#define PREDRV_ILF1                10u
#define PREDRV_ILR2                12u   /* 60 mA */
#define PREDRV_ILF2                12u

/* CONTROL：DIAG 输出 / 故障动作 / 相控制位 */
#define PREDRV_DG                  0u    /* 00 = 低有效一般故障标志 */
#define PREDRV_ESF                 1u    /* 1 = 故障时禁用全部栅极输出并报告 */
/* HSI: CH/CL/BH/BL/AH/AL 均为 0，桥臂由 FTU1 六路 PWM 直接逻辑输入控制 */

/* -------------------------------------------------------------------------- */
/* 寄存器 payload 组装（右对齐 9 bit）                                         */
/* -------------------------------------------------------------------------- */
#define PREDRV_CFG0_VALUE   ((uint16)(((uint16)PREDRV_DBM << 8) | (uint16)(PREDRV_DT & 0x3Fu)))
#define PREDRV_CFG1_VALUE   ((uint16)(((uint16)PREDRV_OCQ << 8) | ((uint16)(PREDRV_OCT & 0x0Fu) << 4) | (uint16)(PREDRV_TOC & 0x0Fu)))
#define PREDRV_CFG2_VALUE   ((uint16)(((uint16)PREDRV_VDQ << 8) | (uint16)(PREDRV_TVD & 0x3Fu)))
#define PREDRV_CFG3_BASE    ((uint16)((uint16)(PREDRV_VTL & 0x3Fu)))
#define PREDRV_CFG3_CAL     ((uint16)(PREDRV_CFG3_BASE | 0x01C0u)) /* S3C|S2C|S1C = D9,D8,D7 */
#define PREDRV_CFG4_VALUE   ((uint16)(((uint16)(PREDRV_VTB & 0x03u) << 7) | (uint16)(PREDRV_VTH & 0x3Fu)))
#define PREDRV_CFG5_VALUE   ((uint16)(((uint16)PREDRV_AOL << 8) | ((uint16)PREDRV_OLI << 7) | ((uint16)PREDRV_DOO << 6) | (uint16)(PREDRV_OLT & 0x0Fu)))
#define PREDRV_CFG6_VALUE   ((uint16)(((uint16)PREDRV_EWD << 8) | ((uint16)PREDRV_VRG << 7) | (uint16)(PREDRV_VPT & 0x3Fu)))
#define PREDRV_CFG7_VALUE   ((uint16)(((uint16)(PREDRV_SAO & 0x0Fu) << 4) | (uint16)(PREDRV_SAG & 0x07u)))
#define PREDRV_CFG8_VALUE   ((uint16)(((uint16)(PREDRV_THR & 0x0Fu) << 4) | (uint16)(PREDRV_THF & 0x0Fu)))
#define PREDRV_CFG9_VALUE   ((uint16)(((uint16)(PREDRV_IHR1 & 0x0Fu) << 4) | (uint16)(PREDRV_IHF1 & 0x0Fu)))
#define PREDRV_CFG10_VALUE  ((uint16)(((uint16)(PREDRV_IHR2 & 0x0Fu) << 4) | (uint16)(PREDRV_IHF2 & 0x0Fu)))
#define PREDRV_CFG11_VALUE  ((uint16)(((uint16)(PREDRV_TLR & 0x0Fu) << 4) | (uint16)(PREDRV_TLF & 0x0Fu)))
#define PREDRV_CFG12_VALUE  ((uint16)(((uint16)(PREDRV_ILR1 & 0x0Fu) << 4) | (uint16)(PREDRV_ILF1 & 0x0Fu)))
#define PREDRV_CFG13_VALUE  ((uint16)(((uint16)(PREDRV_ILR2 & 0x0Fu) << 4) | (uint16)(PREDRV_ILF2 & 0x0Fu)))

#define PREDRV_CTRL_BASE_VALUE  ((uint16)(((uint16)(PREDRV_DG & 0x03u) << 7) | ((uint16)PREDRV_ESF << 6)))
#define PREDRV_CTRL_ESF_MASK    ((uint16)0x0040u)
#define PREDRV_CTRL_DG_MASK     ((uint16)0x0180u)

/* Control 相控制位（仅自检/预充电临时使用） */
#define PREDRV_CTRL_AL          ((uint16)0x0001u)
#define PREDRV_CTRL_AH          ((uint16)0x0002u)
#define PREDRV_CTRL_BL          ((uint16)0x0004u)
#define PREDRV_CTRL_BH          ((uint16)0x0008u)
#define PREDRV_CTRL_CL          ((uint16)0x0010u)
#define PREDRV_CTRL_CH          ((uint16)0x0020u)
#define PREDRV_CTRL_LOW_ALL     ((uint16)(PREDRV_CTRL_AL | PREDRV_CTRL_BL | PREDRV_CTRL_CL))
#define PREDRV_CTRL_HIGH_ALL    ((uint16)(PREDRV_CTRL_AH | PREDRV_CTRL_BH | PREDRV_CTRL_CH))

/* Verify Command 0 (addr 20) */
#define PREDRV_CMD0_YDO         ((uint16)0x0080u)
#define PREDRV_CMD0_YRO         ((uint16)0x0040u)
#define PREDRV_CMD0_YRU         ((uint16)0x0020u)
#define PREDRV_CMD0_YBU         ((uint16)0x0010u)
#define PREDRV_CMD0_YLO         ((uint16)0x0008u)
#define PREDRV_CMD0_YSO         ((uint16)0x0004u)
#define PREDRV_CMD0_YSU         ((uint16)0x0002u)
#define PREDRV_CMD0_YGU         ((uint16)0x0001u)

/* Verify Command 1 (addr 21)；默认 YOP=11b（无相位） */
#define PREDRV_CMD1_YPH         ((uint16)0x0100u)
#define PREDRV_CMD1_YPL         ((uint16)0x0080u)
#define PREDRV_CMD1_YOC         ((uint16)0x0040u)
#define PREDRV_CMD1_YOL         ((uint16)0x0010u)
#define PREDRV_CMD1_YOP_SHIFT   2u
#define PREDRV_CMD1_YO1         ((uint16)0x0002u)
#define PREDRV_CMD1_YO2         ((uint16)0x0001u)
#define PREDRV_CMD1_DEFAULT     ((uint16)(3u << PREDRV_CMD1_YOP_SHIFT)) /* 0x000C */

/* Verify Command 2 (addr 22) */
#define PREDRV_CMD2_YTW         ((uint16)0x0100u)
#define PREDRV_CMD2_YOT         ((uint16)0x0080u)

/* Mask0/1/2：默认全 0 = 所有可屏蔽诊断均允许检测 */
#define PREDRV_MASK0_VALUE      ((uint16)0x0000u)
#define PREDRV_MASK1_VALUE      ((uint16)0x0000u)
#define PREDRV_MASK2_VALUE      ((uint16)0x0000u)

/* -------------------------------------------------------------------------- */
/* 时序参数（单位：us / ms），均按手册最大值再加软件余量                         */
/* -------------------------------------------------------------------------- */
#define PREDRV_T_POWER_OFF_US   100u    /* 上电前 RESETn 低电平保持，> tRSD(30 us) */
#define PREDRV_T_SUPPLY_STABLE_US 1000u /* VBAT 稳定等待（应用可按实际电源调整） */
#define PREDRV_T_EN_US          6000u   /* 睡眠唤醒 tEN max 5000 us + 1000 us 余量 */
#define PREDRV_T_CAL_US         150u    /* CSA 校准 tCal max 100 us + 50 us 余量 */
#define PREDRV_T_CMD_SETTLE_US  50u     /* 验证命令置位后等待（> tVDQ 3 us / tOCQ 3.5 us） */
#define PREDRV_T_CMD_CLEAR_US   20u     /* 验证命令复位后等待 */
#define PREDRV_T_GATE_ON_US     100u    /* 栅极开通稳定等待 */
#define PREDRV_T_GATE_OFF_US    10u     /* ENABLE 拉低后栅极关断等待 */
#define PREDRV_T_BST_TIMEOUT_US 300u    /* YBU 自举验证等待（> 200 us 自举超时） */
#define PREDRV_T_RST_PULSE_US   2u      /* RESETn 故障清除脉冲，必须在 1~4.5 us 内 */
#define PREDRV_T_RST_RECOVER_US 100u    /* RESETn 脉冲后等待 */
#define PREDRV_T_RSD_WAIT_US    100u    /* 下电时 RESETn 拉低后等待，> tRSD(30 us) */
#define PREDRV_T_BST_CHARGE_US  500u    /* 自举预充电；按 tCharge=CBOOT(nF)*11/100 us 可调 */
#define PREDRV_T_OLTO_POLL_MS   130u    /* 负载开路超时 tOLTO max 110 ms + 20 ms 余量 */
#define PREDRV_T_OLTO_STEP_US   1000u   /* 轮询步长 1 ms */
#define PREDRV_T_SAFE_OFF_DELAY_US 5u   /* 关断后短延时 */

/* -------------------------------------------------------------------------- */
/* 平台钩子参数（实现见 prdrv_sz9310_port.c）                                  */
/* -------------------------------------------------------------------------- */
/* 微秒延时基于 OS 的 SysTick 计数器：Os_Cfg.h 中 CFG_REG_OSTIMER_VALUE_CORE0 = 23800
 * 对应 1 个 OS 计数周期 100 us（Os_Counter_Cfg.h：1 tick = 100 us），
 * 即 23800 计数 = 100 us -> 238 计数 = 1 us。计数器向下计数，0 后重装。 */
#define PREDRV_PORT_SYSTICK_BASE            (0xE000E010u)
#define PREDRV_PORT_SYSTICK_CVR_OFFSET      (0x08u)
#define PREDRV_PORT_SYSTICK_MODULO          (23800u)
#define PREDRV_PORT_SYSTICK_TICKS_PER_US    (238u)

/* VBAT 就绪窗口：Adc_Api_GetBusVolt_u16p10() 实际输出单位为 mV，SZ9310 工作范围 5.5 ~ 50 V */
#define PREDRV_PORT_VBAT_MIN_MV             (5500u)
#define PREDRV_PORT_VBAT_MAX_MV             (50000u)

/* 平台钩子封装 */
#define PREDRV_DELAY_US(x)      PreDriver_PortDelayUs((uint32)(x))

/* 供外部按项目替换的 MCAL 符号（在 prdrv_sz9310.c 中使用默认值） */
#ifndef PREDRV_SPI_CHANNEL
#define PREDRV_SPI_CHANNEL      ((Spi_ChannelType)PREDRV_SPI_CHANNEL_INDEX)
#endif
#ifndef PREDRV_SPI_SEQUENCE
#define PREDRV_SPI_SEQUENCE     ((Spi_SequenceType)PREDRV_SPI_SEQUENCE_INDEX)
#endif
#ifndef PREDRV_DIO_CH_RESETN
#define PREDRV_DIO_CH_RESETN    ((Dio_ChannelType)PREDRV_DIO_CH_RESETN_INDEX)
#endif
#ifndef PREDRV_DIO_CH_ENABLE
#define PREDRV_DIO_CH_ENABLE    ((Dio_ChannelType)PREDRV_DIO_CH_ENABLE_INDEX)
#endif

#endif /* PRDRV_SZ9310_CFG_H */
