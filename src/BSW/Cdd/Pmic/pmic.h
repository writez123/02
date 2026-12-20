/**
 * @file        pmic.h
 * @brief       SA47321 PMIC 驱动子函数库头文件
 * @author      DTF-SWE03
 * @version     V1.0.0
 * @date        2026-08-04
 * @note        包含模块类型定义、全局变量声明与所有子函数接口
 *              <br>依赖: pmic_cfg.h
 *              <br>平台类型依赖: Std_Types.h (uint8/uint16/uint32/sint8/sint16/sint32)
 */

#ifndef PMIC_H
#define PMIC_H

#include "pmic_cfg.h"
#include "Spi.h"
#include "Dio.h"

/* ================================================================
 *  类型定义
 * ================================================================ */
typedef struct
{
    uint8 resp3;
    uint8 resp2;
    uint8 resp1;
    uint8 resp0;
}FuncWdgRespType;

/* ================================================================
 *  诊断寄存器数据定义
 * ================================================================ */
typedef struct  
{
    uint8 address_0x1A_u8p0;
    uint8 address_0x1B_u8p0;
    uint8 address_0x1C_u8p0;
    uint8 address_0x1D_u8p0;
    uint8 address_0x1E_u8p0;
    uint8 address_0x1F_u8p0;
    uint8 address_0x20_u8p0;
    uint8 address_0x21_u8p0;
    uint8 address_0x22_u8p0;
    uint8 address_0x23_u8p0;
    uint8 address_0x24_u8p0;
    uint8 address_0x25_u8p0;
    uint8 address_0x2E_u8p0;
    uint8 address_0x2F_u8p0;
    uint8 address_0x30_u8p0;
}Data_Register;

/* ================================================================
 *  输出电压状态定义
 * ================================================================ */
typedef struct
{
    uint8 VT2_u8p0;
    uint8 VT1_u8p0;
    uint8 VR_u8p0;
    uint8 VCO_u8p0;
    uint8 VMON_u8p0;
    uint8 VSTBY_u8p0;
    uint8 VUC_u8p0;
    uint8 VPRE_u8p0;
    uint8 VBG12_u8p0;
    uint8 VLVBK_u8p0;
    uint8 VBAT_u8p0;
}Volt_State;

/* ================================================================
 *  温度检测状态定义
 * ================================================================ */
typedef struct
{
    uint8 OTMON_u8p0;
    uint8 OTCOM_u8p0;
    uint8 OTLVBK_u8p0;
    uint8 OTUC_u8p0;
    uint8 OTPREG_u8p0;
}OVER_TEMPERATURE_STATE;

/* ================================================================
 *  温度检测警告状态定义
 * ================================================================ */
typedef struct
{
    uint8 OTWR_u8p0;
    uint8 OTWCOM_u8p0;
    uint8 OTWLVBK_u8p0;
    uint8 OTWSTDBY_u8p0;
    uint8 OTWUC_u8p0;
    uint8 OTWPREG_u8p0;
}OVER_TEMPERATURE_WARNING_STATE;

/* ================================================================
 *  配置结构体
 * ================================================================ */
/* 功能看门狗应答查询表，ROM存储，下标 = question(0~0xF) */
// static const FuncWdgRespType gWdgRespTable[16U] =
// {
//     {0xFF,0x0F,0xF0,0x00}, /* Q=0 */
//     {0xB0,0x40,0xBF,0x4F}, /* Q=1 */
//     {0xE9,0x19,0xE6,0x16}, /* Q=2 */
//     {0xA6,0x56,0xA9,0x59}, /* Q=3 */
//     {0x75,0x85,0x7A,0x8A}, /* Q=4 */
//     {0x3A,0xCA,0x35,0xC5}, /* Q=5 */
//     {0x63,0x93,0x6C,0x9C}, /* Q=6 */
//     {0x2C,0xDC,0x23,0xD3}, /* Q=7 */
//     {0xD2,0x22,0xDD,0x2D}, /* Q=8 */
//     {0x9D,0x6D,0x92,0x62}, /* Q=9 */
//     {0xC4,0x34,0xCB,0x3B}, /* Q=A */
//     {0x8B,0x7B,0x84,0x74}, /* Q=B */
//     {0x58,0xA8,0x57,0xA7}, /* Q=C */
//     {0x17,0xE7,0x18,0xE8}, /* Q=D */
//     {0x4E,0xBE,0x41,0xB1}, /* Q=E */
//     {0x01,0xF1,0x0E,0xFE}  /* Q=F */
// };

/* ================================================================
 *  子函数声明
 * ================================================================ */
/**
 * @brief 根据已有参数拼接待发送数据
 * @param[in] rw 读取或发送 addr 寄存器地址 data 要发送的数据
 * @return uint16 spi要发送的数据
 */
uint16 Pmic_Spi_Tdata_Build_Frame(uint16 RW_u16p0, uint8 Addr_u8p0, uint8 Data_u8p0);

/**
 * @brief 帧发送,一次spi通信
 * @param[in] TxFrame_u16p0 要发送的数据
 */
void Pmic_SpiXfer(uint16 TxFrame_u16p0);

/**
 * @brief 写寄存器
 * @param[in] Addr_u08p0 寄存器地址 Data_u08p0 8位数据
 */
void Pmic_WriteRegister(uint8 Addr_u08p0, uint8 Data_u08p0);

/**
 * @brief 读寄存器
 * @param[in] Addr_u08p0 寄存器地址
 * @param[out] DataPtr_u08p1 8位数据接收的指针
 */
void Pmic_ReadRegister(uint8 Addr_u08p0, uint8 *DataPtr_u08p1);

/**
 * @brief 解锁被保护的寄存器
 */
void Unlock_Protect_Register(void);

/**
 * @brief 锁定被保护的寄存器
 */
void Lock_Protect_Register(void);

/**
 * @brief 窗口看门狗SPI喂狗
 */
void Refresh_Window_Watchdog_SPI(void);

/**
 * @brief 窗口看门狗硬件喂狗（1ms任务周期调用，按窗口周期输出WDI触发脉冲）
 */
void Refresh_Window_Watchdog_WWD(void);

// /**
//  * @brief 功能看门狗喂狗 1ms
//  */
// void Refresh_Functional_Watchdog(void);

/**
 * @brief 寄存器初始化
 */
void Register_Init(void);

/**
 * @brief 进入NORMAL状态
 */
void Go_to_NORMAL(void);

/**
 * @brief 进入STANDBY状态
 */
void Go_to_STANDBY(void);

// /**
//  * @brief 进入SLEEP状态
//  */
// void Go_to_SLEEP(void);

/**
 * @brief 系统初始化（旧接口，保留备查）
 */
#if 0
void Pmic_Init(void);
#endif

/**
 * @brief 上电早期初始化（EcuM_AL_DriverInitBswM调用）
 *        配置PMIC寄存器并关闭ERR引脚监控(ERREN=0)与窗口看门狗，防止600ms INIT定时器超时
 */
void Pmic_EarlyInit(void);

/**
 * @brief PMIC配置初始化服务（供状态机调用）
 * @return PMIC_OK / PMIC_PENDING / PMIC_NOT_OK
 */
uint8 Pmic_CfgInit(void);

/**
 * @brief PMIC自检服务（供状态机调用）
 * @return PMIC_OK / PMIC_PENDING / PMIC_NOT_OK
 */
uint8 Pmic_CheckSelfTest(void);

/**
 * @brief 清除PMIC故障/诊断标志服务（供状态机调用）
 * @return PMIC_OK / PMIC_NOT_OK
 */
uint8 Pmic_ClearFault(void);

/**
 * @brief PMIC软件全局变量与状态初始化服务（供状态机调用）
 */
void Pmic_InitVal(void);

/**
 * @brief INIT→NORMAL状态切换服务（供状态机调用）
 * @return PMIC_OK / PMIC_PENDING / PMIC_NOT_OK
 */
uint8 Pmic_SetNormalMode(void);

/**
 * @brief 系统自检
 */
uint8 Check_Byself(void);

/**
 * @brief 清除自检所造成的标志位变化
 */
uint8 Clear_ABIST(void);

/**
 * @brief 进入test模式，保留输出，关闭ERROR和看门狗
 */
void Go_to_test(void);

/**
 * @brief 诊断监测PMIC工作状态
 */
void Pmic_CheckDiag(void);

/**
 * @brief 自检结果诊断
 */
void ABIST_CheckDiag(void);

/**
 * @brief 输出结果诊断
 */
void VOUT_CheckDiag(void);

/**
 * @brief 过温结果诊断
 */
void OVER_TEMPERATURE_CheckDiag(void);

/**
 * @brief 过温警告结果诊断
 */
void OVER_TEMPERATURE_WARNING_CheckDiag(void);

/**
 * @brief 系统正常工作状态
 */
uint8 Pmic_Work(void);

/**
 * @brief 系统下电
 */
void Pmic_Off(void);

/**
 * @brief 系统全局变量初始化
 */
void Pmic_Initval(void);

/**
 * @brief 安全状态自检
 */
void Check_Byself_SS(void);

/**
 * @brief 获取安全状态自检数据
 */
 void Getdata_SS(void);

/**
 * @brief 中断自检
 */
void Check_Byself_INT(void);

/**
 * @brief 获取中断自检数据
 */
void Getdata_INT(void);

extern uint8 EN_Refresh_Window_Watchdog_u8p0;

#endif /* PMIC_H */
