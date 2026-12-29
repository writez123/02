/**
 * @file    prdrv_sz9310.c
 * @brief   SZ9310 三半桥预驱驱动:SPI 帧通信、初始化、自检、诊断、上下电辅助
 *
 * 手册依据(SZ9310 说明书 1.0):
 *  - 串行接口:第40~46页(16 bit 帧:D15..D11 地址,D10 WR,D9..D1 数据,D0 奇校验)
 *  - 时序参数:第8页(tEN 5 ms max、tRST 1~4.5 us、tRSD 30 us min、tCal 100 us max)
 *  - 睡眠/唤醒:第21~22页
 *  - 诊断与验证:第23~39页、第57~63页
 */
#include "Std_Types.h"
#include "prdrv_sz9310.h"

#ifndef PREDRV_HOST_TEST
#include "Spi.h"
#include "Dio.h"
#else
#include "mock_mcal.h"
#endif

/* 本文件配置宏中引用了 Spi_Cfg/Dio_Cfg 的符号，故放在 MCAL 头文件之后 */
#include "prdrv_sz9310_cfg.h"

/* -------------------------------------------------------------------------- */
/* 静态状态(单一写者:仅本模块修改)                                           */
/* -------------------------------------------------------------------------- */
static uint8  s_initialized = 0u;
static uint8  s_outputEnabled = 0u;
static uint16 s_controlShadow = PREDRV_CTRL_BASE_VALUE;

typedef struct
{
    uint8  Addr;
    uint16 Value;
} PreDriver_RegValue_t;

/* 初始化写序列(CONFIG0..13、CONTROL、MASK0..2、CMD0..2).
 * CONFIG3 先写基础值(SxC=0),随后单独执行校准序列. */
static const PreDriver_RegValue_t kPreDriverInitSeq[] =
{
    { PREDRV_ADDR_CFG0,    PREDRV_CFG0_VALUE },
    { PREDRV_ADDR_CFG1,    PREDRV_CFG1_VALUE },
    { PREDRV_ADDR_CFG2,    PREDRV_CFG2_VALUE },
    { PREDRV_ADDR_CFG3,    PREDRV_CFG3_BASE },
    { PREDRV_ADDR_CFG4,    PREDRV_CFG4_VALUE },
    { PREDRV_ADDR_CFG5,    PREDRV_CFG5_VALUE },
    { PREDRV_ADDR_CFG6,    PREDRV_CFG6_VALUE },
    { PREDRV_ADDR_CFG7,    PREDRV_CFG7_VALUE },
    { PREDRV_ADDR_CFG8,    PREDRV_CFG8_VALUE },
    { PREDRV_ADDR_CFG9,    PREDRV_CFG9_VALUE },
    { PREDRV_ADDR_CFG10,   PREDRV_CFG10_VALUE },
    { PREDRV_ADDR_CFG11,   PREDRV_CFG11_VALUE },
    { PREDRV_ADDR_CFG12,   PREDRV_CFG12_VALUE },
    { PREDRV_ADDR_CFG13,   PREDRV_CFG13_VALUE },
    { PREDRV_ADDR_MASK0,   PREDRV_MASK0_VALUE },
    { PREDRV_ADDR_MASK1,   PREDRV_MASK1_VALUE },
    { PREDRV_ADDR_MASK2,   PREDRV_MASK2_VALUE },
    { PREDRV_ADDR_CMD0,    (uint16)0u },
    { PREDRV_ADDR_CMD1,    PREDRV_CMD1_DEFAULT },
    { PREDRV_ADDR_CMD2,    (uint16)0u },
    { PREDRV_ADDR_CONTROL, PREDRV_CTRL_BASE_VALUE }
};

#define PREDRV_INIT_SEQ_CNT ((uint8)(sizeof(kPreDriverInitSeq) / sizeof(kPreDriverInitSeq[0])))

/* -------------------------------------------------------------------------- */
/* 底层:GPIO 与延时                                                          */
/* -------------------------------------------------------------------------- */
static void PreDriver_SetResetN(uint8 High)
{
    Dio_WriteChannel(PREDRV_DIO_CH_RESETN, (High != 0u) ? STD_HIGH : STD_LOW);
}

static void PreDriver_SetEnable(uint8 High)
{
    Dio_WriteChannel(PREDRV_DIO_CH_ENABLE, (High != 0u) ? STD_HIGH : STD_LOW);
    s_outputEnabled = (High != 0u) ? 1u : 0u;
}

/* -------------------------------------------------------------------------- */
/* 底层:SPI 单帧传输与 16 bit 帧编解码                                        */
/* -------------------------------------------------------------------------- */

/**
 * @brief  内部辅助:一次 SPI2 帧传输(MCAL 外部缓冲 + 同步传输)
 * @param  TxPtr  发送缓冲(2 字节,高字节在前)
 * @param  Length 长度,单位是"字节"(传 2 表示一帧 16 bit),不是数据单元数
 * @param  RxPtr  接收缓冲(2 字节)
 * @return PREDRV_OK / PREDRV_NOT_OK
 * @note   SPI2 配置:EB 通道 16 bit/数据单元、MSB first、CPOL=1/CPHA=1(模式 3)、5 MHz,
 *         且序列在一次 SyncTransmit 内保持 STRn 低电平完成 16 个 SCK 上升沿.
 */
static uint8 PreDriver_SpiXfer(const uint8 *TxPtr, uint8 Length, uint8 *RxPtr)
{
    uint8 ret = PREDRV_NOT_OK;

    if ((TxPtr != NULL_PTR) && (RxPtr != NULL_PTR) && (Length > 0u))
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

/** @return 1 = Value 中含奇数个 1 */
static uint8 PreDriver_IsOddParity(uint16 Value)
{
    uint16 v = Value;

    v ^= (uint16)(v >> 8);
    v ^= (uint16)(v >> 4);
    v ^= (uint16)(v >> 2);
    v ^= (uint16)(v >> 1);
    return (uint8)(v & 1u);
}

/** @return 在 bit0 补奇校验位后的 16 bit 帧(D15..D1 不变) */
static uint16 PreDriver_AddOddParity(uint16 Frame)
{
    uint16 f = (uint16)(Frame & 0xFFFEu);

    if (PreDriver_IsOddParity(f) == 0u)
    {
        f |= (uint16)0x0001u;
    }
    return f;
}

/** @brief 组帧:addr[15:11] | WR[10] | payload[9:1] | P[0] */
static uint16 PreDriver_BuildFrame(uint8 Addr, uint8 Write, uint16 Payload)
{
    uint16 frame;

    frame = (uint16)(((uint16)(Addr & 0x1Fu) << 11) |
                     ((Write != 0u) ? (uint16)0x0400u : (uint16)0x0000u) |
                     ((uint16)(Payload & 0x01FFu) << 1));
    return PreDriver_AddOddParity(frame);
}

/** @brief 发送/接收完整 16 bit 帧,并校验 SDO 奇偶性 */
static uint8 PreDriver_TransferFrame(uint16 TxFrame, uint16 *RxFrame)
{
    uint8 tx[PREDRV_SPI_FRAME_BYTES];
    uint8 rx[PREDRV_SPI_FRAME_BYTES];
    uint8 ret;
    uint16 rxF;

    /* MCAL 以字节为单位组字，字节序为小端：buf[0] = 帧低字节 */
    tx[0] = (uint8)(TxFrame & 0x00FFu);
    tx[1] = (uint8)((TxFrame >> 8) & 0x00FFu);
    rx[0] = 0u;
    rx[1] = 0u;

    ret = PreDriver_SpiXfer(&tx[0], (uint8)PREDRV_SPI_FRAME_UNITS, &rx[0]);

    if (ret == PREDRV_OK)
    {
        rxF = (uint16)(((uint16)rx[1] << 8) | (uint16)rx[0]);
        if (RxFrame != NULL_PTR)
        {
            *RxFrame = rxF;
        }
        if (PreDriver_IsOddParity(rxF) == 0u)
        {
            ret = PREDRV_ERR_PARITY;
        }
    }
    PREDRV_DELAY_US(PREDRV_SPI_GAP_US);
    return ret;
}

/** @brief 写寄存器;SDO 返回完整状态(D15..D1),可选输出 */
static uint8 PreDriver_WriteReg(uint8 Addr, uint16 Payload, uint16 *StatusOut)
{
    uint16 tx;
    uint16 rx = 0u;
    uint8 ret;

    tx = PreDriver_BuildFrame(Addr, 1u, Payload);
    ret = PreDriver_TransferFrame(tx, &rx);
    if ((ret == PREDRV_OK) && (StatusOut != NULL_PTR))
    {
        *StatusOut = (uint16)(rx & 0xFFFEu);
    }
    return ret;
}

/** @brief 读寄存器;输出右对齐 9 bit payload(D9..D1) */
static uint8 PreDriver_ReadReg(uint8 Addr, uint16 *Payload)
{
    uint16 tx;
    uint16 rx = 0u;
    uint8 ret;

    if (Payload == NULL_PTR)
    {
        return PREDRV_ERR_PARAM;
    }
    tx = PreDriver_BuildFrame(Addr, 0u, (uint16)0u);
    ret = PreDriver_TransferFrame(tx, &rx);
    if (ret == PREDRV_OK)
    {
        *Payload = (uint16)((rx >> 1) & 0x01FFu);
    }
    return ret;
}

/**
 * @brief 最多 2 次尝试(1 次写+回读比对,不一致时再重试 1 次).
 * @note  写入后 SDO 返回状态;回读帧只返回状态高 6 位 + 寄存器内容,用于确认写入生效.
 */
static uint8 PreDriver_WriteVerify(uint8 Addr, uint16 Payload)
{
    uint8 attempt;
    uint8 ret;
    uint16 rd;

    for (attempt = 0u; attempt < 2u; attempt++)
    {
        ret = PreDriver_WriteReg(Addr, Payload, NULL_PTR);
        if (ret != PREDRV_OK)
        {
            return ret;
        }
        ret = PreDriver_ReadReg(Addr, &rd);
        if (ret != PREDRV_OK)
        {
            return ret;
        }
        if ((rd & 0x01FFu) == (Payload & 0x01FFu))
        {
            return PREDRV_OK;
        }
    }
    return PREDRV_ERR_VERIFY;
}

/** @brief 通过写 CONTROL(回写影子值)取得完整 15 bit 状态(D15..D1) */
static uint8 PreDriver_ReadStatusFull(uint16 *Status)
{
    if (Status == NULL_PTR)
    {
        return PREDRV_ERR_PARAM;
    }
    return PreDriver_WriteReg(PREDRV_ADDR_CONTROL, s_controlShadow, Status);
}

/**
 * @brief 读取 Diag0/1/2 与 VerifyResult0/1(读后芯片对应位清零),再读两次状态.
 * @note  第一次状态读清状态锁存位并返回旧值,第二次返回清后值.
 */
static uint8 PreDriver_ClearDiagAndVerify(uint16 *StatusAfter)
{
    uint16 tmp = 0u;
    uint16 ret;

    ret = PreDriver_ReadReg(PREDRV_ADDR_DIAG0, &tmp);
    if (ret != PREDRV_OK) { return ret; }
    ret = PreDriver_ReadReg(PREDRV_ADDR_DIAG1, &tmp);
    if (ret != PREDRV_OK) { return ret; }
    ret = PreDriver_ReadReg(PREDRV_ADDR_DIAG2, &tmp);
    if (ret != PREDRV_OK) { return ret; }
    ret = PreDriver_ReadReg(PREDRV_ADDR_VFY_RES0, &tmp);
    if (ret != PREDRV_OK) { return ret; }
    ret = PreDriver_ReadReg(PREDRV_ADDR_VFY_RES1, &tmp);
    if (ret != PREDRV_OK) { return ret; }

    ret = PreDriver_ReadStatusFull(&tmp);
    if (ret != PREDRV_OK) { return ret; }
    ret = PreDriver_ReadStatusFull(StatusAfter);
    return ret;
}

/** @brief 读取全部原始诊断寄存器(顺序:状态先读,随后读清 Diag/Verify) */
static uint8 PreDriver_ReadAllRaw(uint16 *Status, uint16 *Diag0, uint16 *Diag1,
                                  uint16 *Diag2, uint16 *Verify0, uint16 *Verify1)
{
    uint8 ret;

    ret = PreDriver_ReadStatusFull(Status);
    if (ret != PREDRV_OK) { return ret; }
    ret = PreDriver_ReadReg(PREDRV_ADDR_DIAG0, Diag0);
    if (ret != PREDRV_OK) { return ret; }
    ret = PreDriver_ReadReg(PREDRV_ADDR_DIAG1, Diag1);
    if (ret != PREDRV_OK) { return ret; }
    ret = PreDriver_ReadReg(PREDRV_ADDR_DIAG2, Diag2);
    if (ret != PREDRV_OK) { return ret; }
    ret = PreDriver_ReadReg(PREDRV_ADDR_VFY_RES0, Verify0);
    if (ret != PREDRV_OK) { return ret; }
    ret = PreDriver_ReadReg(PREDRV_ADDR_VFY_RES1, Verify1);
    return ret;
}

/* -------------------------------------------------------------------------- */
/* 预驱初始化                                                                 */
/* -------------------------------------------------------------------------- */
static uint8 PreDriver_AbortInit(uint8 Code)
{
    PreDriver_SetEnable(0u);
    PreDriver_SetResetN(0u);
    s_initialized = 0u;
    return Code;
}

uint8 PreDriver_Init(void)
{
    uint8 ret;
    uint8 i;
    uint16 status = 0u;
    uint16 rd = 0u;

    s_initialized = 0u;
    s_outputEnabled = 0u;
    s_controlShadow = PREDRV_CTRL_BASE_VALUE;

    /* P1: 先封锁 MCU PWM,再将 RESETn、ENABLE 置为安全低电平 */
    PreDriver_PortPwmSafeOff();
    PreDriver_SetEnable(0u);
    PreDriver_SetResetN(0u);
    PREDRV_DELAY_US(PREDRV_T_POWER_OFF_US);

    /* P2: 确认 VBAT 已进入 5.5~50 V 工作范围 */
    if (PreDriver_PortIsSupplyReady() == 0u)
    {
        return PREDRV_ERR_POWER;
    }
    PREDRV_DELAY_US(PREDRV_T_SUPPLY_STABLE_US);

    /* P3: 释放 RESETn,等待唤醒;tEN max 5 ms(CREG=22 uF) */
    PreDriver_SetResetN(1u);
    PREDRV_DELAY_US(PREDRV_T_EN_US);

    /* P4: 逐个写入并回读全部配置寄存器 */
    for (i = 0u; i < PREDRV_INIT_SEQ_CNT; i++)
    {
        ret = PreDriver_WriteVerify(kPreDriverInitSeq[i].Addr, kPreDriverInitSeq[i].Value);
        if (ret != PREDRV_OK)
        {
            return PreDriver_AbortInit(ret);
        }
    }

    /* P5: CSA 失调校准:先确保 SxC=0,再写 1 启动;tCal max 100 us 后写回 0 重新武装 */
    ret = PreDriver_WriteVerify(PREDRV_ADDR_CFG3, PREDRV_CFG3_BASE);
    if (ret != PREDRV_OK)
    {
        return PreDriver_AbortInit(ret);
    }
    ret = PreDriver_WriteReg(PREDRV_ADDR_CFG3, PREDRV_CFG3_CAL, NULL_PTR);
    if (ret != PREDRV_OK)
    {
        return PreDriver_AbortInit(ret);
    }
    PREDRV_DELAY_US(PREDRV_T_CAL_US);
    ret = PreDriver_WriteReg(PREDRV_ADDR_CFG3, PREDRV_CFG3_BASE, NULL_PTR);
    if (ret != PREDRV_OK)
    {
        return PreDriver_AbortInit(ret);
    }
    ret = PreDriver_ReadReg(PREDRV_ADDR_CFG3, &rd);
    if ((ret != PREDRV_OK) || ((rd & 0x01FFu) != PREDRV_CFG3_BASE))
    {
        return PreDriver_AbortInit((ret != PREDRV_OK) ? ret : PREDRV_ERR_VERIFY);
    }

    /* P6: 清除上电/启动瞬态状态;确认无残留故障(此时 ENABLE=0,输出仍关闭) */
    ret = PreDriver_ClearDiagAndVerify(&status);
    if (ret != PREDRV_OK)
    {
        return PreDriver_AbortInit(ret);
    }
    if ((status & PREDRV_STATUS_DEFINED_MASK) != 0u)
    {
        return PreDriver_AbortInit(PREDRV_ERR_FAULT);
    }

    s_controlShadow = PREDRV_CTRL_BASE_VALUE;
    s_initialized = 1u;
    return PREDRV_OK;
}

/* -------------------------------------------------------------------------- */
/* 输出使能、自举预充电、故障锁存清除、下电                                   */
/* -------------------------------------------------------------------------- */
uint8 PreDriver_EnableOutput(uint8 Enable)
{
    if ((Enable != 0u) && (s_initialized == 0u))
    {
        return PREDRV_ERR_STATE;
    }
    PreDriver_SetEnable((Enable != 0u) ? 1u : 0u);
    return PREDRV_OK;
}

uint8 PreDriver_BootstrapPrecharge(void)
{
    uint8 ret;
    uint16 ctrl;

    if (s_initialized == 0u)
    {
        return PREDRV_ERR_STATE;
    }

    PreDriver_SetEnable(0u);
    PREDRV_DELAY_US(PREDRV_T_GATE_OFF_US);
    ctrl = (uint16)(PREDRV_CTRL_BASE_VALUE | PREDRV_CTRL_LOW_ALL);
    ret = PreDriver_WriteVerify(PREDRV_ADDR_CONTROL, ctrl);
    if (ret == PREDRV_OK)
    {
        s_controlShadow = ctrl;
        /* PWM 输入全低时,仅 CONTROL 中 AL/BL/CL=1 -> 三路低边导通,给自举电容充电 */
        PreDriver_SetEnable(1u);
        PREDRV_DELAY_US(PREDRV_T_BST_CHARGE_US);
        PreDriver_SetEnable(0u);
        PREDRV_DELAY_US(PREDRV_T_GATE_OFF_US);
    }

    /* 无论成功失败都恢复 CONTROL 基础值,保持输出关断 */
    (void)PreDriver_WriteReg(PREDRV_ADDR_CONTROL, PREDRV_CTRL_BASE_VALUE, NULL_PTR);
    s_controlShadow = PREDRV_CTRL_BASE_VALUE;
    return ret;
}

uint8 PreDriver_ResetFaultLatch(void)
{
    if (s_initialized == 0u)
    {
        return PREDRV_ERR_STATE;
    }

    PreDriver_SetEnable(0u);
    PREDRV_DELAY_US(PREDRV_T_GATE_OFF_US);
    PreDriver_SetResetN(0u);
    PREDRV_DELAY_US(PREDRV_T_RST_PULSE_US); /* 2 us,处于 1 ~ 4.5 us 规定范围 */
    PreDriver_SetResetN(1u);
    PREDRV_DELAY_US(PREDRV_T_RST_RECOVER_US);
    return PREDRV_OK;
}

uint8 PreDriver_PowerDown(void)
{
    /* D1/D2: 应用层应先停止调制并等待相电流衰减,本函数只执行硬件关断序列 */
    PreDriver_PortPwmSafeOff();
    PreDriver_SetEnable(0u);
    PREDRV_DELAY_US(PREDRV_T_GATE_OFF_US);
    /* D3/D4: RESETn 低 -> 睡眠,栅极在 tRSD(30 us) 内关断,静态电流降至 IBBS */
    PreDriver_SetResetN(0u);
    PREDRV_DELAY_US(PREDRV_T_RSD_WAIT_US);
    s_initialized = 0u;
    s_controlShadow = PREDRV_CTRL_BASE_VALUE;
    return PREDRV_OK;
}

/* -------------------------------------------------------------------------- */
/* 运行期诊断                                                                 */
/* -------------------------------------------------------------------------- */
static uint16 PreDriver_DecodeFaults(const PreDriver_DiagInfo_t *Info)
{
    uint16 f = 0u;
    uint16 status = Info->Status;
    uint16 d0 = Info->Diag0;
    uint16 d1 = Info->Diag1;
    uint16 d2 = Info->Diag2;
    uint16 v0 = Info->Verify0;
    uint16 v1 = Info->Verify1;

    if ((status & PREDRV_ST_SE) != 0u)
    {
        f |= PREDRV_FLT_COMM;
    }
    if ((status & PREDRV_ST_POR) != 0u)
    {
        f |= PREDRV_FLT_POR;
    }
    if ((status & PREDRV_ST_CE) != 0u)
    {
        f |= PREDRV_FLT_CAL;
    }
    if ((status & PREDRV_ST_OT) != 0u)
    {
        f |= PREDRV_FLT_OT;
    }
    if ((status & PREDRV_ST_TW) != 0u)
    {
        f |= PREDRV_FLT_TW;
    }
    if (((status & PREDRV_ST_VS) != 0u) ||
        ((d2 & (PREDRV_D2_VSO | PREDRV_D2_VSU)) != 0u))
    {
        f |= PREDRV_FLT_VBB;
    }
    if (((status & PREDRV_ST_VR) != 0u) ||
        ((d1 & (PREDRV_D1_VRO | PREDRV_D1_VRU)) != 0u))
    {
        f |= PREDRV_FLT_VREG;
    }
    if ((status & PREDRV_ST_VLO) != 0u)
    {
        f |= PREDRV_FLT_LOGIC_OV;
    }
    if ((status & PREDRV_ST_ETO) != 0u)
    {
        f |= PREDRV_FLT_ETO;
    }
    if (((status & PREDRV_ST_GSU) != 0u) || (d0 != 0u))
    {
        f |= PREDRV_FLT_VGS;
    }
    if (((status & PREDRV_ST_DSO) != 0u) ||
        ((d1 & 0x003Fu) != 0u))
    {
        f |= PREDRV_FLT_VDS;
    }
    if (((status & PREDRV_ST_BSU) != 0u) ||
        ((d2 & (PREDRV_D2_VA | PREDRV_D2_VB | PREDRV_D2_VC)) != 0u))
    {
        f |= PREDRV_FLT_BOOT;
    }
    if ((d2 & (PREDRV_D2_OC1 | PREDRV_D2_OC2 | PREDRV_D2_OC3)) != 0u)
    {
        f |= PREDRV_FLT_OC;
    }
    if (((d2 & PREDRV_D2_OL) != 0u) || ((status & PREDRV_ST_LDF) != 0u))
    {
        /* LDF 只置位而 Diag2 无 OC/OL 时也按负载检测告警处理 */
        if (((d2 & PREDRV_D2_OL) != 0u) ||
            ((d2 & (PREDRV_D2_OC1 | PREDRV_D2_OC2 | PREDRV_D2_OC3)) == 0u))
        {
            f |= PREDRV_FLT_OL;
        }
    }
    if (((v0 & (PREDRV_VR0_VBR | PREDRV_VR0_LAD | PREDRV_VR0_LBD | PREDRV_VR0_LCD)) != 0u) ||
        ((v1 & (PREDRV_VR1_S1D | PREDRV_VR1_S2D | PREDRV_VR1_S3D)) != 0u))
    {
        f |= PREDRV_FLT_CONN;
    }
    if ((f == 0u) && (Info->DiagPinHigh == 0u))
    {
        f |= PREDRV_FLT_PIN;
    }
    return f;
}

static uint8 PreDriver_MapAction(uint16 FaultFlags)
{
    if ((FaultFlags & PREDRV_FLT_COMM) != 0u)
    {
        return PREDRV_ACTION_COMM;
    }
    if ((FaultFlags & PREDRV_FLT_CAL) != 0u)
    {
        return PREDRV_ACTION_LATCHED;
    }
    if ((FaultFlags & (PREDRV_FLT_POR | PREDRV_FLT_VBB | PREDRV_FLT_VREG |
                       PREDRV_FLT_ETO | PREDRV_FLT_VDS | PREDRV_FLT_BOOT |
                       PREDRV_FLT_CONN)) != 0u)
    {
        return PREDRV_ACTION_SAFE_OFF;
    }
    if (((s_controlShadow & PREDRV_CTRL_ESF_MASK) != 0u) &&
        ((FaultFlags & (PREDRV_FLT_OT | PREDRV_FLT_LOGIC_OV)) != 0u))
    {
        return PREDRV_ACTION_SAFE_OFF;
    }
    if (FaultFlags != 0u)
    {
        return PREDRV_ACTION_WARN;
    }
    return PREDRV_ACTION_NONE;
}

uint8 PreDriver_Diag(PreDriver_DiagInfo_t *Info)
{
    uint8 ret;

    if (Info == NULL_PTR)
    {
        return PREDRV_ERR_PARAM;
    }
    if (s_initialized == 0u)
    {
        return PREDRV_ERR_STATE;
    }

    Info->Status = 0u;
    Info->Diag0 = 0u;
    Info->Diag1 = 0u;
    Info->Diag2 = 0u;
    Info->Verify0 = 0u;
    Info->Verify1 = 0u;
    Info->FaultFlags = 0u;
    Info->RecommendedAction = PREDRV_ACTION_NONE;
    Info->SpiOk = 0u;

    /* 先锁存 DIAG 引脚电平(配置 DG=00:低=故障),随后读寄存器会清锁存位 */
    Info->DiagPinHigh = PreDriver_PortReadDiagPin();

    ret = PreDriver_ReadAllRaw(&Info->Status, &Info->Diag0, &Info->Diag1,
                               &Info->Diag2, &Info->Verify0, &Info->Verify1);
    if (ret != PREDRV_OK)
    {
        Info->FaultFlags = PREDRV_FLT_COMM;
        Info->RecommendedAction = PREDRV_ACTION_COMM;
        return ret;
    }

    Info->SpiOk = 1u;
    Info->FaultFlags = PreDriver_DecodeFaults(Info);
    Info->RecommendedAction = PreDriver_MapAction(Info->FaultFlags);
    return PREDRV_OK;
}

/* -------------------------------------------------------------------------- */
/* 自检                                                                       */
/* -------------------------------------------------------------------------- */
#define PREDRV_NO_DIAG_REG ((uint8)0xFFu)

static void PreDriver_TestRecord(PreDriver_SelfTestReport_t *Rep, uint16 Bit, uint8 Pass)
{
    if (Pass != 0u)
    {
        Rep->PassedMask |= Bit;
    }
    else
    {
        Rep->FailedMask |= Bit;
    }
}

static void PreDriver_TestGatesOff(void)
{
    PreDriver_SetEnable(0u);
    PREDRV_DELAY_US(PREDRV_T_GATE_OFF_US);
    if (s_controlShadow != PREDRV_CTRL_BASE_VALUE)
    {
        (void)PreDriver_WriteReg(PREDRV_ADDR_CONTROL, PREDRV_CTRL_BASE_VALUE, NULL_PTR);
        s_controlShadow = PREDRV_CTRL_BASE_VALUE;
    }
    PREDRV_DELAY_US(PREDRV_T_SAFE_OFF_DELAY_US);
}

static uint8 PreDriver_TestGatesOn(uint16 ExtraCtrlBits)
{
    uint16 ctrl = (uint16)(PREDRV_CTRL_BASE_VALUE | ExtraCtrlBits);
    uint8 ret;

    ret = PreDriver_WriteVerify(PREDRV_ADDR_CONTROL, ctrl);
    if (ret == PREDRV_OK)
    {
        s_controlShadow = ctrl;
        PreDriver_SetEnable(1u);
        PREDRV_DELAY_US(PREDRV_T_GATE_ON_US);
    }
    return ret;
}

static uint8 PreDriver_IsCommError(uint8 Ret)
{
    return ((Ret != PREDRV_OK) && (Ret != PREDRV_ERR_SELFTEST)) ? 1u : 0u;
}

/**
 * @brief 执行一条无需开关栅极的检测器验证命令.
 * @return PREDRV_OK 通过;PREDRV_ERR_SELFTEST 结果位未出现;其余为通信错误.
 */
static uint8 PreDriver_RunDetector(uint8 CmdAddr, uint16 Trigger, uint16 ExpStatusMask,
                                   uint8 DiagAddr, uint16 ExpDiagMask)
{
    uint8 ret;
    uint16 status = 0u;
    uint16 diag = 0u;
    uint16 tmp = 0u;
    uint8 pass = 1u;

    ret = PreDriver_WriteReg(CmdAddr, (uint16)0u, NULL_PTR);
    if (ret != PREDRV_OK) { return ret; }
    ret = PreDriver_WriteReg(CmdAddr, Trigger, NULL_PTR);
    if (ret != PREDRV_OK) { return ret; }

    PREDRV_DELAY_US(PREDRV_T_CMD_SETTLE_US);
    ret = PreDriver_ReadStatusFull(&status);
    if (ret != PREDRV_OK) { return ret; }
    if ((status & ExpStatusMask) != ExpStatusMask)
    {
        pass = 0u;
    }
    if (DiagAddr != PREDRV_NO_DIAG_REG)
    {
        ret = PreDriver_ReadReg(DiagAddr, &diag);
        if (ret != PREDRV_OK) { return ret; }
        if ((diag & ExpDiagMask) != ExpDiagMask)
        {
            pass = 0u;
        }
    }

    /* 清触发并清掉验证期间锁存的故障位 */
    ret = PreDriver_WriteReg(CmdAddr, (uint16)0u, NULL_PTR);
    if (ret != PREDRV_OK) { return ret; }
    PREDRV_DELAY_US(PREDRV_T_CMD_CLEAR_US);
    ret = PreDriver_ClearDiagAndVerify(&tmp);
    if (ret != PREDRV_OK) { return ret; }

    return (pass != 0u) ? PREDRV_OK : PREDRV_ERR_SELFTEST;
}

/** @brief 轮询只读/读写命令寄存器中的自清零位,超时返回 PREDRV_ERR_TIMEOUT */
static uint8 PreDriver_WaitCmdSelfClear(uint8 Addr, uint16 BitMask)
{
    uint16 val = 0u;
    uint16 elapsedMs;
    uint8 ret;

    for (elapsedMs = 0u; elapsedMs < PREDRV_T_OLTO_POLL_MS; elapsedMs++)
    {
        ret = PreDriver_ReadReg(Addr, &val);
        if (ret != PREDRV_OK)
        {
            return ret;
        }
        if ((val & BitMask) == 0u)
        {
            return PREDRV_OK;
        }
        PREDRV_DELAY_US(PREDRV_T_OLTO_STEP_US);
    }
    return PREDRV_ERR_TIMEOUT;
}

/* 六个 MOS 的控制位与对应诊断位(顺序:AL, AH, BL, BH, CL, CH) */
static const uint16 kPreDriverMosCtrl[6] =
{
    PREDRV_CTRL_AL, PREDRV_CTRL_AH, PREDRV_CTRL_BL,
    PREDRV_CTRL_BH, PREDRV_CTRL_CL, PREDRV_CTRL_CH
};
/* VDS 验证时需导通的互补 MOS(手册 14.10:导通同相位互补 MOS 以拉高被验证 MOS 的 VDS:/n * 测 xLO 时导通同相高边把 Sx 拉向 VBRG;测 xHO 时导通同相低边把 Sx 拉向 LSSx).
 * 顺序与 kPreDriverVdsFault 一致:ALO, AHO, BLO, BHO, CLO, CHO */
static const uint16 kPreDriverVdsDrive[6] =
{
    PREDRV_CTRL_AH, PREDRV_CTRL_AL, PREDRV_CTRL_BH,
    PREDRV_CTRL_BL, PREDRV_CTRL_CH, PREDRV_CTRL_CL
};
static const uint16 kPreDriverVgsFault[6] =
{
    PREDRV_D0_ALU, PREDRV_D0_AHU, PREDRV_D0_BLU,
    PREDRV_D0_BHU, PREDRV_D0_CLU, PREDRV_D0_CHU
};
static const uint16 kPreDriverVdsFault[6] =
{
    PREDRV_D1_ALO, PREDRV_D1_AHO, PREDRV_D1_BLO,
    PREDRV_D1_BHO, PREDRV_D1_CLO, PREDRV_D1_CHO
};
/* 三个高边:AH, BH, CH 与对应自举欠压位 VA, VB, VC */
static const uint16 kPreDriverHighCtrl[3] = { PREDRV_CTRL_AH, PREDRV_CTRL_BH, PREDRV_CTRL_CH };
static const uint16 kPreDriverBootFault[3] = { PREDRV_D2_VA, PREDRV_D2_VB, PREDRV_D2_VC };

static uint8 PreDriver_SelfTestAbort(PreDriver_SelfTestReport_t *Rep, uint8 Code)
{
    PreDriver_TestGatesOff();
    Rep->Aborted = 1u;
    Rep->AbortCode = Code;
    return Code;
}

/** @brief 开关类自检的公共收尾:关栅极、恢复 CONTROL、清锁存 */
static uint8 PreDriver_TestGateCleanup(void)
{
    uint16 tmp = 0u;

    PreDriver_TestGatesOff();
    return PreDriver_ClearDiagAndVerify(&tmp);
}


uint8 PreDriver_SelfTest(uint16 TestMask, uint8 AllowPowerStage, PreDriver_SelfTestReport_t *Report)
{
    PreDriver_SelfTestReport_t local;
    PreDriver_SelfTestReport_t *rep;
    uint8 ret;
    uint8 pass;
    uint8 i;
    uint8 sub;
    uint16 status = 0u;
    uint16 val = 0u;
    uint16 exp = 0u;

    if (Report == NULL_PTR)
    {
        rep = &local;
    }
    else
    {
        rep = Report;
    }

    rep->RequestedMask = TestMask;
    rep->PassedMask = 0u;
    rep->FailedMask = 0u;
    rep->Status = 0u;
    rep->Diag0 = 0u;
    rep->Diag1 = 0u;
    rep->Diag2 = 0u;
    rep->Verify0 = 0u;
    rep->Verify1 = 0u;
    rep->Aborted = 0u;
    rep->AbortCode = PREDRV_OK;

    if (TestMask == 0u)
    {
        TestMask = PREDRV_SELFTEST_SAFE_MASK;
        rep->RequestedMask = TestMask;
    }
    if ((TestMask & (uint16)(~PREDRV_SELFTEST_ALL_MASK)) != 0u)
    {
        return PREDRV_ERR_PARAM;
    }
    if (((TestMask & PREDRV_SELFTEST_POWER_MASK) != 0u) && (AllowPowerStage == 0u))
    {
        return PREDRV_ERR_PARAM;
    }
    if (s_initialized == 0u)
    {
        rep->Aborted = 1u;
        rep->AbortCode = PREDRV_ERR_STATE;
        return PREDRV_ERR_STATE;
    }

    /* 前置条件:输出关闭、CONTROL 基础值、清理历史锁存 */
    PreDriver_TestGatesOff();
    ret = PreDriver_WriteVerify(PREDRV_ADDR_CONTROL, PREDRV_CTRL_BASE_VALUE);
    if (ret != PREDRV_OK)
    {
        return PreDriver_SelfTestAbort(rep, ret);
    }
    s_controlShadow = PREDRV_CTRL_BASE_VALUE;

    ret = PreDriver_ClearDiagAndVerify(&status);
    if (ret != PREDRV_OK)
    {
        return PreDriver_SelfTestAbort(rep, ret);
    }
    if ((status & PREDRV_STATUS_DEFINED_MASK) != 0u)
    {
        rep->Status = status;
        return PreDriver_SelfTestAbort(rep, PREDRV_ERR_FAULT);
    }

    /* ---------------- 1. 在线连接验证 ---------------- */
    if ((TestMask & PREDRV_SELFTEST_CONN) != 0u)
    {
        PREDRV_DELAY_US(100u);
        ret = PreDriver_ReadReg(PREDRV_ADDR_VFY_RES0, &rep->Verify0);
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        ret = PreDriver_ReadReg(PREDRV_ADDR_VFY_RES1, &rep->Verify1);
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }

        /* VBRG/LSS 开路为 0;CSA 输入开路 S1D..S3D 为 0;GDO=1 表示全部栅极已关断 */
        pass = 1u;
        if ((rep->Verify0 & (PREDRV_VR0_VBR | PREDRV_VR0_LAD | PREDRV_VR0_LBD | PREDRV_VR0_LCD)) != 0u)
        {
            pass = 0u;
        }
        if ((rep->Verify1 & (PREDRV_VR1_S1D | PREDRV_VR1_S2D | PREDRV_VR1_S3D)) != 0u)
        {
            pass = 0u;
        }
        if ((rep->Verify1 & PREDRV_VR1_GDO) == 0u)
        {
            pass = 0u;
        }
        PreDriver_TestRecord(rep, PREDRV_SELFTEST_CONN, pass);
    }

    /* ---------------- 2. VREG 欠压 / 过压检测器 ---------------- */
    if ((TestMask & PREDRV_SELFTEST_VREG) != 0u)
    {
        pass = 1u;
        ret = PreDriver_RunDetector(PREDRV_ADDR_CMD0, PREDRV_CMD0_YRU, PREDRV_ST_VR,
                                    PREDRV_ADDR_DIAG1, PREDRV_D1_VRU);
        if (PreDriver_IsCommError(ret) != 0u) { return PreDriver_SelfTestAbort(rep, ret); }
        if (ret != PREDRV_OK) { pass = 0u; }

        ret = PreDriver_RunDetector(PREDRV_ADDR_CMD0, PREDRV_CMD0_YRO, PREDRV_ST_VR,
                                    PREDRV_ADDR_DIAG1, PREDRV_D1_VRO);
        if (PreDriver_IsCommError(ret) != 0u) { return PreDriver_SelfTestAbort(rep, ret); }
        if (ret != PREDRV_OK) { pass = 0u; }
        PreDriver_TestRecord(rep, PREDRV_SELFTEST_VREG, pass);
    }

    /* ---------------- 3. VBB 欠压 / 过压检测器 ---------------- */
    if ((TestMask & PREDRV_SELFTEST_VBB) != 0u)
    {
        pass = 1u;
        ret = PreDriver_RunDetector(PREDRV_ADDR_CMD0, PREDRV_CMD0_YSU, PREDRV_ST_VS,
                                    PREDRV_ADDR_DIAG2, PREDRV_D2_VSU);
        if (PreDriver_IsCommError(ret) != 0u) { return PreDriver_SelfTestAbort(rep, ret); }
        if (ret != PREDRV_OK) { pass = 0u; }

        ret = PreDriver_RunDetector(PREDRV_ADDR_CMD0, PREDRV_CMD0_YSO, PREDRV_ST_VS,
                                    PREDRV_ADDR_DIAG2, PREDRV_D2_VSO);
        if (PreDriver_IsCommError(ret) != 0u) { return PreDriver_SelfTestAbort(rep, ret); }
        if (ret != PREDRV_OK) { pass = 0u; }
        PreDriver_TestRecord(rep, PREDRV_SELFTEST_VBB, pass);
    }

    /* ---------------- 4. 过温 / 高温预警检测器 ---------------- */
    if ((TestMask & PREDRV_SELFTEST_TEMP) != 0u)
    {
        pass = 1u;
        ret = PreDriver_RunDetector(PREDRV_ADDR_CMD2, PREDRV_CMD2_YTW, PREDRV_ST_TW,
                                    PREDRV_NO_DIAG_REG, (uint16)0u);
        if (PreDriver_IsCommError(ret) != 0u) { return PreDriver_SelfTestAbort(rep, ret); }
        if (ret != PREDRV_OK) { pass = 0u; }

        ret = PreDriver_RunDetector(PREDRV_ADDR_CMD2, PREDRV_CMD2_YOT, PREDRV_ST_OT,
                                    PREDRV_NO_DIAG_REG, (uint16)0u);
        if (PreDriver_IsCommError(ret) != 0u) { return PreDriver_SelfTestAbort(rep, ret); }
        if (ret != PREDRV_OK) { pass = 0u; }
        PreDriver_TestRecord(rep, PREDRV_SELFTEST_TEMP, pass);
    }

    /* ---------------- 5. 逻辑管脚过压检测器 ---------------- */
    if ((TestMask & PREDRV_SELFTEST_LOGIC_OV) != 0u)
    {
        ret = PreDriver_RunDetector(PREDRV_ADDR_CMD0, PREDRV_CMD0_YLO, PREDRV_ST_VLO,
                                    PREDRV_NO_DIAG_REG, (uint16)0u);
        if (PreDriver_IsCommError(ret) != 0u) { return PreDriver_SelfTestAbort(rep, ret); }
        PreDriver_TestRecord(rep, PREDRV_SELFTEST_LOGIC_OV, (ret == PREDRV_OK) ? 1u : 0u);
    }

    /* ---------------- 6. 过流检测 / CSA 通路 ---------------- */
    if ((TestMask & PREDRV_SELFTEST_OC) != 0u)
    {
        ret = PreDriver_RunDetector(PREDRV_ADDR_CMD1, PREDRV_CMD1_YOC, (uint16)0u,
                                    PREDRV_ADDR_DIAG2,
                                    (uint16)(PREDRV_D2_OC1 | PREDRV_D2_OC2 | PREDRV_D2_OC3));
        if (PreDriver_IsCommError(ret) != 0u) { return PreDriver_SelfTestAbort(rep, ret); }
        (void)PreDriver_WriteReg(PREDRV_ADDR_CMD1, PREDRV_CMD1_DEFAULT, NULL_PTR);
        PreDriver_TestRecord(rep, PREDRV_SELFTEST_OC, (ret == PREDRV_OK) ? 1u : 0u);
    }

    /* ================= 以下测试会开关功率管,必须 AllowPowerStage=1 ================= */

    /* ---------------- 7. 六路 VGS 欠压检测器 ---------------- */
    if ((TestMask & PREDRV_SELFTEST_VGS) != 0u)
    {
        pass = 1u;
        for (i = 0u; i < 6u; i++)
        {
            ret = PreDriver_BootstrapPrecharge();
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            ret = PreDriver_TestGatesOn(kPreDriverMosCtrl[i]);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }

            ret = PreDriver_WriteReg(PREDRV_ADDR_CMD0, PREDRV_CMD0_YGU, NULL_PTR);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            PREDRV_DELAY_US(PREDRV_T_CMD_SETTLE_US);
            ret = PreDriver_ReadReg(PREDRV_ADDR_DIAG0, &val);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }

            (void)PreDriver_WriteReg(PREDRV_ADDR_CMD0, (uint16)0u, NULL_PTR);
            ret = PreDriver_TestGateCleanup();
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            if ((val & kPreDriverVgsFault[i]) == 0u)
            {
                pass = 0u;
            }
        }
        PreDriver_TestRecord(rep, PREDRV_SELFTEST_VGS, pass);
    }

    /* ---------------- 8. 六路 VDS 过压检测器 ---------------- */
    if ((TestMask & PREDRV_SELFTEST_VDS) != 0u)
    {
        pass = 1u;
        for (i = 0u; i < 6u; i++)
        {
            ret = PreDriver_BootstrapPrecharge();
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            /* 导通同相位互补 MOS,被验证 MOS 的 VDS 由互补管拉高(手册 14.10) */
            ret = PreDriver_TestGatesOn(kPreDriverVdsDrive[i]);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }

            ret = PreDriver_WriteReg(PREDRV_ADDR_CMD0, PREDRV_CMD0_YDO, NULL_PTR);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            PREDRV_DELAY_US(PREDRV_T_CMD_SETTLE_US);
            ret = PreDriver_ReadReg(PREDRV_ADDR_DIAG1, &val);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }

            (void)PreDriver_WriteReg(PREDRV_ADDR_CMD0, (uint16)0u, NULL_PTR);
            ret = PreDriver_TestGateCleanup();
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            if ((val & kPreDriverVdsFault[i]) == 0u)
            {
                pass = 0u;
            }
        }
        PreDriver_TestRecord(rep, PREDRV_SELFTEST_VDS, pass);
    }

    /* ---------------- 9. 三路自举欠压检测器 ---------------- */
    if ((TestMask & PREDRV_SELFTEST_BOOT) != 0u)
    {
        pass = 1u;
        for (i = 0u; i < 3u; i++)
        {
            ret = PreDriver_BootstrapPrecharge();
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            ret = PreDriver_TestGatesOn(kPreDriverHighCtrl[i]);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }

            ret = PreDriver_WriteReg(PREDRV_ADDR_CMD0, PREDRV_CMD0_YBU, NULL_PTR);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            PREDRV_DELAY_US(PREDRV_T_BST_TIMEOUT_US);
            ret = PreDriver_ReadReg(PREDRV_ADDR_DIAG2, &val);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }

            (void)PreDriver_WriteReg(PREDRV_ADDR_CMD0, (uint16)0u, NULL_PTR);
            ret = PreDriver_TestGateCleanup();
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            if ((val & kPreDriverBootFault[i]) == 0u)
            {
                pass = 0u;
            }
        }
        PreDriver_TestRecord(rep, PREDRV_SELFTEST_BOOT, pass);
    }

    /* ---------------- 10. 三相高/低边相连接 ---------------- */
    if ((TestMask & PREDRV_SELFTEST_PHASE_OPEN) != 0u)
    {
        pass = 1u;

        /* 高边测试:三路高边导通 -> YPH=1 -> 清 0 -> PAD/PBD/PCD */
        ret = PreDriver_BootstrapPrecharge();
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        ret = PreDriver_TestGatesOn(PREDRV_CTRL_HIGH_ALL);
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        ret = PreDriver_WriteReg(PREDRV_ADDR_CMD1, PREDRV_CMD1_YPH, NULL_PTR);
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        PREDRV_DELAY_US(200u);
        ret = PreDriver_WriteReg(PREDRV_ADDR_CMD1, (uint16)0u, NULL_PTR);
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        PREDRV_DELAY_US(50u);
        ret = PreDriver_ReadReg(PREDRV_ADDR_VFY_RES0, &val);
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        if ((val & (PREDRV_VR0_PAD | PREDRV_VR0_PBD | PREDRV_VR0_PCD)) !=
            (PREDRV_VR0_PAD | PREDRV_VR0_PBD | PREDRV_VR0_PCD))
        {
            pass = 0u;
        }
        PreDriver_TestGatesOff();

        /* 低边测试:三路低边导通 -> YPL=1 -> 清 0 -> PAD/PBD/PCD */
        ret = PreDriver_TestGatesOn(PREDRV_CTRL_LOW_ALL);
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        ret = PreDriver_WriteReg(PREDRV_ADDR_CMD1, PREDRV_CMD1_YPL, NULL_PTR);
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        PREDRV_DELAY_US(200u);
        ret = PreDriver_WriteReg(PREDRV_ADDR_CMD1, (uint16)0u, NULL_PTR);
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        PREDRV_DELAY_US(50u);
        ret = PreDriver_ReadReg(PREDRV_ADDR_VFY_RES0, &val);
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        if ((val & (PREDRV_VR0_PAD | PREDRV_VR0_PBD | PREDRV_VR0_PCD)) !=
            (PREDRV_VR0_PAD | PREDRV_VR0_PBD | PREDRV_VR0_PCD))
        {
            pass = 0u;
        }

        (void)PreDriver_WriteReg(PREDRV_ADDR_CMD1, PREDRV_CMD1_DEFAULT, NULL_PTR);
        ret = PreDriver_TestGateCleanup();
        if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        PreDriver_TestRecord(rep, PREDRV_SELFTEST_PHASE_OPEN, pass);
    }

    /* ---------------- 11. 负载开路(MOS 关断 YO1/YO2 + MOS 开启 YOL) ---------------- */
    if ((TestMask & PREDRV_SELFTEST_LOAD_OPEN) != 0u)
    {
        pass = 1u;

        /* 11.1 MOS 关断状态:每相 YO1、YO2 各触发一次,等待自清零并检查 OL */
        for (i = 0u; i < 3u; i++)
        {
            for (sub = 0u; sub < 2u; sub++)
            {
                exp = (sub == 0u) ? PREDRV_CMD1_YO1 : PREDRV_CMD1_YO2;
                val = (uint16)(((uint16)i << PREDRV_CMD1_YOP_SHIFT) | exp);
                ret = PreDriver_WriteReg(PREDRV_ADDR_CMD1, val, NULL_PTR);
                if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
                ret = PreDriver_WaitCmdSelfClear(PREDRV_ADDR_CMD1, exp);
                if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
                ret = PreDriver_ReadReg(PREDRV_ADDR_DIAG2, &val);
                if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
                if ((val & PREDRV_D2_OL) == 0u)
                {
                    pass = 0u;
                }
            }
        }
        (void)PreDriver_WriteReg(PREDRV_ADDR_CMD1, PREDRV_CMD1_DEFAULT, NULL_PTR);

        /* 11.2 MOS 开启状态 YOL:每相导通本相低边 + 另一相高边,等待 YOL 自清零并检查 OL */
        for (i = 0u; i < 3u; i++)
        {
            uint16 ctrlBits;
            uint16 lowBit;
            uint16 highBit;

            if (i == 0u) { lowBit = PREDRV_CTRL_AL; }
            else if (i == 1u) { lowBit = PREDRV_CTRL_BL; }
            else { lowBit = PREDRV_CTRL_CL; }
            highBit = kPreDriverHighCtrl[(uint8)((i + 1u) % 3u)];
            ctrlBits = (uint16)(lowBit | highBit);

            ret = PreDriver_BootstrapPrecharge();
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            ret = PreDriver_TestGatesOn(ctrlBits);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }

            ret = PreDriver_WriteReg(PREDRV_ADDR_CMD1, PREDRV_CMD1_YOL, NULL_PTR);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            ret = PreDriver_WaitCmdSelfClear(PREDRV_ADDR_CMD1, PREDRV_CMD1_YOL);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            ret = PreDriver_ReadReg(PREDRV_ADDR_DIAG2, &val);
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
            if ((val & PREDRV_D2_OL) == 0u)
            {
                pass = 0u;
            }

            (void)PreDriver_WriteReg(PREDRV_ADDR_CMD1, PREDRV_CMD1_DEFAULT, NULL_PTR);
            ret = PreDriver_TestGateCleanup();
            if (ret != PREDRV_OK) { return PreDriver_SelfTestAbort(rep, ret); }
        }
        PreDriver_TestRecord(rep, PREDRV_SELFTEST_LOAD_OPEN, pass);
    }

    /* 收尾:关闭输出并读取最终快照 */
    PreDriver_TestGatesOff();
    ret = PreDriver_ReadAllRaw(&rep->Status, &rep->Diag0, &rep->Diag1,
                               &rep->Diag2, &rep->Verify0, &rep->Verify1);
    if (ret != PREDRV_OK)
    {
        return PreDriver_SelfTestAbort(rep, ret);
    }

    if (rep->FailedMask != 0u)
    {
        return PREDRV_ERR_SELFTEST;
    }
    return PREDRV_OK;
}
