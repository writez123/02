/**
 * @file        pmic_cfg.h
 * @brief       SA47321 PMIC 宏配置定义
 * @author      DTF-SWE03
 * @version     V1.0.0
 * @date        2026-08-04
 * @note        本文件定义 PMIC 模块使用的所有宏常量、配置参数与寄存器映射
 */

#ifndef PMIC_CFG_H
#define PMIC_CFG_H

#include "Std_Types.h"
#include "stdio.h"

/* ================================================================
 *  SPI诊断状态
 * ================================================================ */

#define SPI_STATE_TIMEOUT                               (0x01U)  /* SPI片选信号低电平超过2ms */
#define SPI_STATE_DATAFAIL                              (0x02U)  /* SPI数据帧长度不为16 */
#define SPI_STATE_PARITYFAIL                            (0x04U)  /* SPI奇偶校验错误 */
#define SPI_STATE_OK                                    (0x00U)  /* SPI正常 */

/* ================================================================
 *  ABIST诊断状态
 * ================================================================ */

#define PMIC_PENDING                                    (0x03U)  /* 等待执行中 */
#define PMIC_OK                                         (0x01U)  /* 执行成功 */
#define PMIC_NOT_OK                                     (0x02U)  /* 执行失败 */

#define PMIC_ABIST_SAFE_FAIL                            (0x02U)  /* 安全状态自检故障 */
#define PMIC_ABIST_INT_FAIL                             (0x10U)  /* 中断状态自检故障 */
#define PMIC_ABIST_SAFE_INT_FAIL                        (0x12U)  /* 安全状态自检故障+中断状态自检故障 */

#define ABIST_STATE_START                               (0x00U)  /* 自检开始 */
#define ABIST_STATE_SAFE                                (0x01U)  /* 安全状态自检完成 */
#define ABIST_STATE_INT                                 (0x02U)  /* 中断状态自检完成 */
#define ABIST_STATE_END                                 (0x03U)  /* 自检结束 */

/* ================================================================
 *  INIT诊断状态
 * ================================================================ */

#define INIT_STATE_THIRD_FAIL                           (0x07U)  /* 第三次初始化失败 */
#define INIT_STATE_SECOND_FAIL                          (0x06U)  /* 第二次初始化失败 */
#define INIT_STATE_FIRST_FAIL                           (0x04U)  /* 第一次初始化失败 */ 
#define INIT_STATE_OK                                   (0x00U)  /* 初始化成功 */

/* ================================================================
 *  电压诊断状态(寄存器0x20,0x21,0x22)
 * ================================================================ */

#define VT2_STATE_SG                                    (0x01U)  /* VT2短路 */
#define VT2_STATE_OV                                    (0x02U)  /* VT2过压 */
#define VT2_STATE_UV                                    (0x04U)  /* VT2欠压 */
#define VT2_STATE_OK                                    (0x00U)  /* VT2正常 */

#define VT1_STATE_SG                                    (0x01U)  /* VT1短路 */
#define VT1_STATE_OV                                    (0x02U)  /* VT1过压 */
#define VT1_STATE_UV                                    (0x04U)  /* VT1欠压 */
#define VT1_STATE_OK                                    (0x00U)  /* VT1正常 */

#define VR_STATE_SG                                     (0x01U)  /* VR短路 */
#define VR_STATE_OV                                     (0x02U)  /* VR过压 */
#define VR_STATE_UV                                     (0x04U)  /* VR欠压 */
#define VR_STATE_OK                                     (0x00U)  /* VR正常 */

#define VCO_STATE_SG                                    (0x01U)  /* VCO短路 */
#define VCO_STATE_OV                                    (0x02U)  /* VCO过压 */
#define VCO_STATE_UV                                    (0x04U)  /* VCO欠压 */
#define VCO_STATE_OK                                    (0x00U)  /* VCO正常 */

#define VMON_STATE_SG                                   (0x01U)  /* VMON短路 */
#define VMON_STATE_OV                                   (0x02U)  /* VMON过压 */
#define VMON_STATE_UV                                   (0x04U)  /* VMON欠压 */
#define VMON_STATE_OK                                   (0x00U)  /* VMON正常 */

#define VSTBY_STATE_SG                                  (0x01U)  /* VSTBY短路 */
#define VSTBY_STATE_OV                                  (0x02U)  /* VSTBY过压 */
#define VSTBY_STATE_UV                                  (0x04U)  /* VSTBY欠压 */
#define VSTBY_STATE_OK                                  (0x00U)  /* VSTBY正常 */

#define VUC_STATE_SG                                    (0x01U)  /* VUC短路 */
#define VUC_STATE_OV                                    (0x02U)  /* VUC过压 */
#define VUC_STATE_UV                                    (0x04U)  /* VUC欠压 */
#define VUC_STATE_OK                                    (0x00U)  /* VUC正常 */

#define VPRE_STATE_SG                                   (0x01U)  /* VPRE短路 */
#define VPRE_STATE_OV                                   (0x02U)  /* VPRE过压 */
#define VPRE_STATE_UV                                   (0x04U)  /* VPRE欠压 */
#define VPRE_STATE_OK                                   (0x00U)  /* VPRE正常 */

/* ================================================================
 *  过温诊断状态(寄存器0x24)
 * ================================================================ */
#define OTMON_STATE_FAIL                                (0x01U)  /* MON过温 */
#define OTMON_STATE_OK                                  (0x00U)  /* MON正常 */

#define OTCOM_STATE_FAIL                                (0x01U)  /* COM过温 */
#define OTCOM_STATE_OK                                  (0x00U)  /* COM正常 */

#define OTLVBK_STATE_FAIL                               (0x01U)  /* LVBK过温 */
#define OTLVBK_STATE_OK                                 (0x00U)  /* LVBK正常 */

#define OTUC_STATE_FAIL                                 (0x01U)  /* UC过温 */
#define OTUC_STATE_OK                                   (0x00U)  /* UC正常 */

#define OTPREG_STATE_FAIL                               (0x01U)  /* PREG过温 */
#define OTPREG_STATE_OK                                 (0x00U)  /* PREG正常 */

/* ================================================================
 *  内部电压选择状态
 * ================================================================ */
#define INVSE_STATE_FAIL                                (0x01U)  /* 内部电压选择错误 */
#define INVSE_STATE_OK                                  (0x00U)  /* 内部电压选择正确 */

/* ================================================================
 *  ERR工作状态
 * ================================================================ */
#define ERR_STATE_FAIL                                  (0x01U)  /* ERR故障 */
#define ERR_STATE_OK                                    (0x00U)  /* ERR正常 */

/* ================================================================
 *  WWD工作状态
 * ================================================================ */
#define WWD_STATE_FAIL                                  (0x01U)  /* WWD故障 */
#define WWD_STATE_OK                                    (0x00U)  /* WWD正常 */

/* 运行态窗口看门狗喂狗周期(ms)：运行配置 TMIN=50ms、TMARGIN=200ms，取100ms输出一次WDI触发脉冲 */
#define CPDDPMIC_WWD_FEED_PERIOD_MS                     (100U)

/* ================================================================
 *  VMON工作状态
 * ================================================================ */
#define VMON_STATE_FAIL                                 (0x01U)  /* VMON故障 */
#define VMON_STATE_OK                                   (0x00U)  /* VMON正常 */

/* ================================================================
 *  中断是否及时被服务状态
 * ================================================================ */
#define INTMISS_STATE_FAIL                              (0x01U)  /* INTMISS故障 */
#define INTMISS_STATE_OK                                (0x00U)  /* INTMISS正常 */

/* ================================================================
 *  过温警告诊断状态(寄存器0x25)
 * ================================================================ */
#define OTWR_STATE_FAIL                                 (0x01U)  /* VR过温警告 */
#define OTWR_STATE_OK                                   (0x00U)  /* VR正常 */

#define OTWCOM_STATE_FAIL                               (0x01U)  /* COM过温警告 */
#define OTWCOM_STATE_OK                                 (0x00U)  /* COM正常 */

#define OTWLVBK_STATE_FAIL                              (0x01U)  /* LVBK过温警告 */
#define OTWLVBK_STATE_OK                                (0x00U)  /* LVBK正常 */

#define OTWSTDBY_STATE_FAIL                             (0x01U)  /* STDBY过温警告 */
#define OTWSTDBY_STATE_OK                               (0x00U)  /* STDBY正常 */

#define OTWUC_STATE_FAIL                                (0x01U)  /* UC过温警告 */
#define OTWUC_STATE_OK                                  (0x00U)  /* UC正常 */

#define OTWPREG_STATE_FAIL                              (0x01U)  /* PREG过温警告 */
#define OTWPREG_STATE_OK                                (0x00U)  /* PREG正常 */

/* ================================================================
 *  电压电流检测状态(寄存器0x23)
 * ================================================================ */
#define IBIAS_STATE_HI                                  (0x01U)  /* 偏置电流过高 */
#define IBIAS_STATE_LOW                                 (0x02U)  /* 偏置电流过低 */
#define IBIAS_STATE_OK                                  (0x00U)  /* 偏置电流正常 */

#define VBG12_STATE_OV                                  (0x02U)  /* 带隙比较器过压 */
#define VBG12_STATE_UV                                  (0x04U)  /* 带隙比较器欠压 */
#define VBG12_STATE_OK                                  (0x00U)  /* 带隙比较器正常 */

#define VLVBK_STATE_SG                                  (0x01U)  /* LVBK短路 */
#define VLVBK_STATE_OV                                  (0x02U)  /* LVBK过压 */
#define VLVBK_STATE_UV                                  (0x04U)  /* LVBK欠压 */
#define VLVBK_STATE_OK                                  (0x00U)  /* LVBK正常 */

#define VBAT_STATE_OV                                   (0x01U)  /* 供电电压过压 */
#define VBAT_STATE_OK                                   (0x00U)  /* 供电电压正常 */

/* ================================================================
 *  受保护寄存器执行解锁锁定命令状态
 * ================================================================ */
#define LOCK_STATE_FAIL                                 (0x01U)  /* 执行锁定或解锁命令失败 */
#define LOCK_STATE_OK                                   (0x00U)  /* 执行锁定或解锁命令成功 */

/* ================================================================
 *  自检内部电源状态
 * ================================================================ */
#define VINT_STATE_OV                                   (0x02U)  /* 内部电源过压 */
#define VINT_STATE_OK                                   (0x00U)  /* 内部电源正常 */

/* ================================================================
 *  SPI 帧格式
 *  16-bit: [15]=R/W, [14:9]=Addr, [8:1]=Data,[1]=odd/even
 * ================================================================ */
#define PMIC_SPI_FRAME_READ                             (0x0000U)
#define PMIC_SPI_FRAME_WRITE                            (0x8000U)
#define PMIC_SPI_ADDR_SHIFT                             (8U)
#define PMIC_SPI_DATA_MASK                              (0x00FFU)
#define PMIC_SPI_ADDR_MASK                              (0x7FU)
/* ================================================================
 *  寄存器地址
 * ================================================================ */

#define CPDDPMIC_REG_DEVCFG0_rw                         (0x00U)  /* bit7唤醒定时器使能(VKTIMEN) bit6唤醒定时器周期选择(VKTIMCYC) bit5:4保留 bit3:0进入STANDBY/SLEEP状态转换延时(TRDEL) */
#define CPDDPMIC_REG_DEVCFG1_rw                         (0x01U)  /* bit7:4保留 bit3:0 nRESET释放延时配置(RESDEL)，范围200us~60ms */
#define CPDDPMIC_REG_DEVCFG2_rw                         (0x02U)  /* bit7外部buck调节器状态(EXSEL,只读) bit6外部buck使能状态(BSTEN,只读) bit5降压转换器频率选择状态(FSW,只读) bit4 LDO_uc电流监控使能(CMONEN,rw)*/
#define CPDDPMIC_REG_PROTCFG_rw                         (0x03U)  /* bit7:0保护密钥(KEY)，写入32bit序列解锁受保护寄存器；AF H KEY=解锁全部，DF H KEY=锁定，其他为部分解锁/锁定 */
#define CPDDPMIC_REG_SYSPCFG0_rwp                       (0x04U)  /* bit7:1保留 bit0 LDO_STBY使能(STBYEN) 0=禁用 1=使能 */
#define CPDDPMIC_REG_SYSPCFG1_rwp                       (0x05U)  /* bit7:5 SS2引脚拉低延时(SS2DEL) bit4 SLEEP下ERR监控使能(ERRSLPEN) bit3 ERR引脚监控使能(ERREN) bit2 ERR监控恢复使能(ERRRECEN) bit1:0 ERR恢复延时时间(ERRRECTIM) */
#define CPDDPMIC_REG_WDCFG0_rwp                         (0x06U)  /* bit7:4窗口看门狗错误阈值(WWDETHR) bit3窗口看门狗使能(WWDEN) bit2功能看门狗使能(FWDEN) bit1窗口看门狗触发源选择(WWDTSEL) bit0看门狗周期时间(WDCYC) 0=0.1ms 1=1ms tick period */
#define CPDDPMIC_REG_WDCFG1_rwp                         (0x07U)  /* bit7保留 bit6看门狗周期10倍分频使能(WDCYCDIV) bit5保留 bit4 SLEEP状态看门狗使能(WDSPLEN) bit3:0功能看门狗错误计数器阈值(FWDETHR) */
#define CPDDPMIC_REG_FWDCFG_rwp                         (0x08U)  /* bit7:5保留 bit4:0功能看门狗心跳周期(WIDHBTP)，以50个看门狗周期(WDCFG0.WDCYC)为倍数定义，范围50wd~1600wd cycles */
#define CPDDPMIC_REG_WWDCFG0_rwp                        (0x09U)  /* bit7:5保留 bit4:0窗口看门狗T_WIN下限，以50个看门狗周期为倍数，范围50wd~1600wd cycles */
#define CPDDPMIC_REG_WWDCFG1_rwp                        (0x0AU)  /* bit7:5保留 bit4:0窗口看门狗T_MARGIN上限，以50个看门狗周期为倍数，范围50wd~1600wd cycles */
#define CPDDPMIC_REG_RSYSPCFG0_r                        (0x0BU)  /* bit7:1保留 bit0 LDO_STBY使能状态(STBYEN) 0=禁用 1=使能 */
#define CPDDPMIC_REG_RSYSPCFG1_r                        (0x0CU)  /* bit7:5 SS2拉低延时状态(SS2DEL) bit4 SLEEP下ERR监控使能状态(ERRSLPEN) bit3 ERR引脚监控使能状态(ERREN) bit2 ERR恢复使能状态(ERRRECEN) bit1:0 ERR恢复延时状态(ERRRECTIM) */
#define CPDDPMIC_REG_RWDCFG0_r                          (0x0DU)  /* bit7:4窗口看门狗错误阈值状态(WWDETHR) bit3窗口看门狗使能状态(WWDEN) bit2功能看门狗使能状态(FWDEN) bit1窗口看门狗触发选择状态(WWDTSEL) bit0看门狗周期时间状态(WDCYC) */
#define CPDDPMIC_REG_RWDCFG1_r                          (0x0EU)  /* bit7保留 bit6看门狗周期10倍分频状态(WDCYCDIV) bit5保留 bit4 SLEEP状态看门狗使能状态(WDSPLEN) bit3:0功能看门狗错误阈值状态(FWDETHR) */
#define CPDDPMIC_REG_RFWDCFG_r                          (0x0FU)  /* bit7:5保留 bit4:0功能看门狗心跳周期状态(WIDHBTP) */
#define CPDDPMIC_REG_RWWDCFG0_r                         (0x10U)  /* bit7:5保留 bit4:0窗口看门狗T_MIN下限状态 */
#define CPDDPMIC_REG_RWWDCFG1_r                         (0x11U)  /* bit7:5保留 bit4:0窗口看门狗T_MARGIN上限状态 */
#define CPDDPMIC_REG_WKTIMCFG0_rw                       (0x12U)  /* bit7:0唤醒定时器值低字节(TIM/ALL) */
#define CPDDPMIC_REG_WKTIMCFG1_rw                       (0x13U)  /* bit7:0唤醒定时器值中间字节(TIM/ALM) */
#define CPDDPMIC_REG_WKTIMCFG2_rw                       (0x14U)  /* bit7:0唤醒定时器值高字节(TIM/ALH) */
#define CPDDPMIC_REG_DEVCTRL_rw                         (0x15U)  /* bit7 Tracker2使能请求(TRK2EN) bit6 Tracker1使能请求(TRK1EN) bit5 LDO_com使能请求(COMEN) bit4 VCO使能请求(VMONEN) bit3 VR使能请求 bit2:0状态请求(STATEREQ,rwhc) 010=NORMAL 101=WAKE 100=STANDBY */
#define CPDDPMIC_REG_DEVCTRLN_rw                        (0x16U)  /* bit7 Tracker2反相使能请求(TRK2EN) bit6 Tracker1反相使能请求(TRK1EN) bit5 LDO_com反相使能请求(COMEN) bit4 VCO反相使能请求(VMONEN) bit3 EXWEN反相使能请求(VREFEN) bit2 VR反相使能请求 bit1:0反相状态请求(STATEREQ,nvhc) */
#define CPDDPMIC_REG_WWDSCMD_rw                         (0x17U)  /* bit7上次SPI触发状态(TRIG_STATUS,只读) bit6:1保留 bit0窗口看门狗SPI触发命令(TRIG,rw)，写TRIG_STATUS的bit取反值到TRIG bit */
#define CPDDPMIC_REG_FWDRSP_rw                          (0x18U)  /* bit7:0功能看门狗响应字节(FWDPRSP)，写入功能看门狗响应字节到此寄存器 */
#define CPDDPMIC_REG_FWDRSPSYNC_rw                      (0x19U)  /* bit7:0功能看门狗心跳同步响应(FWDPRSP)，写入后硬件自动重启心跳计时 */
#define CPDDPMIC_REG_SYSFAIL_rw1c                       (0x1AU)  /* bit7 INIT失败标志(INTF) bit6 ABIST错误中断标志(ABISTERR) bit5:3保留 bit2电压监控失败标志(VMONF) bit1过温故障标志(OTF) bit0电压选择失败标志(VOLSELER) 写1清除 */
#define CPDDPMIC_REG_INITERR_rw1c                       (0x1BU)  /* bit7硬复位标志(HARDERS) bit6软复位标志(SOFTRES) bit5 MCU监控失败标志(ERRF) bit4功能看门狗错误计数器溢出标志(FWDF) bit3窗口看门狗错误计数器溢出标志(WWDF) bit2电压监控失败标志(VMONF) bit1:0保留 写1清除 */
#define CPDDPMIC_REG_IF_rw1c                            (0x1CU)  /* bit7中断未服务超时标志(INTMISS) bit6 ABIST操作完成标志(ABIST) bit5过温故障中断标志(OTF) bit4过温警告中断标志(OTW) bit3监控激活中断标志(MON) bit2 SPI中断标志(WK) bit1唤醒中断标志(WK) bit0系统中断标志(SYS) 写1清除 */
#define CPDDPMIC_REG_SYSSF_rw1c                         (0x1DU)  /* bit7:6保留 bit5请求转换失败标志(NO_OP) bit4低功耗转换失败标志(TRFAIL) bit3 ERR监控标志(ERRMISS) bit2功能看门狗中断标志(FWDE) bit1窗口看门狗中断标志(WWDE) bit0保护配置位激活标志(CFGE) 写1清除 */
#define CPDDPMIC_REG_WKSF_rw1c                          (0x1EU)  /* bit7 WK引脚输入状态(WKST,只读) bit6 EN引脚输入状态(ENST,只读) bit5保留 bit4 SPI指令从SLEEP进入WAKE的标志(WKSPI) bit3唤醒定时器唤醒标志(WKTM) bit2 LDO_uc电流监控器唤醒标志(CMON) bit1 EN信号唤醒标志(EN) bit0 WK信号唤醒标志(WK) 写1清除 */
#define CPDDPMIC_REG_SPISF_rw1c                         (0x1FU)  /* bit7:5保留 bit4 LOCK/UNLOCK过程错误标志(LOCK) bit3 SPI帧持续时间错误标志(DURE) bit2保留 bit1 SPI帧长度无效标志(LENE) bit0 SPI帧奇偶校验错误标志(PARE) 写1清除 */
#define CPDDPMIC_REG_MONSF0_rw1c                        (0x20U)  /* bit7 Tracker2短路到地的标志(TRK2SG) bit6 Tracker1短路到地的标志(TRK1SG) bit5 LDO_ref短路到地的标志(VREFSG) bit4 LDO_com短路到地的标志(COMSG) bit3外部buck短路到地的标志(VMONSG) bit2 LDO_STBY短路到地的标志(STBYSG) bit1 LDO_uc短路到地的标志(UCSG) bit0预调节器短路到地的标志(PREGSG) 写1清除 */
#define CPDDPMIC_REG_MONSF1_rw1c                        (0x21U)  /* bit7 Tracker2过压(TRK2OV) bit6 Tracker1过压(TRK1OV) bit5 LDO_ref过压(VREFTOV) bit4 LDO_com过压(COMTOV) bit3外部buck过压(VMONTOV) bit2 LDO_STBY过压(STBYTOV) bit1 LDO_uc过压(UCOV) bit0预调节器过压(PREGTOV) 写1清除 */
#define CPDDPMIC_REG_MONSF2_rw1c                        (0x22U)  /* bit7 Tracker2欠压(TRK2UV) bit6 Tracker1欠压(TRK1UV) bit5 LDO_ref欠压(VREFUV) bit4 LDO_com欠压(COMUV) bit3外部buck欠压(VMONUV) bit2 LDO_STBY欠压(STBYUV) bit1 LDO_uc欠压(UCUV) bit0预调节器欠压(PREGUV) 写1清除 */
#define CPDDPMIC_REG_MONSF3_rw1c                        (0x23U)  /* bit7偏置电流过高(BIASHI) bit6偏置电流过低(BIASLOW) bit5带隙比较器过压(BG12OV) bit4带隙比较器欠压(BG12UV) bit3内部post buck短路(LVBKSG) bit2内部post buck过压(LVBKOV) bit1内部post buck欠压(LVBKUV) bit0电源电压VIN过压(VBATOV) 写1清除 */
#define CPDDPMIC_REG_OTFAIL_rw1c                        (0x24U)  /* bit7监控过温(MON) bit6:5保留 bit4 LDO_uc过温(COM) bit3内部post buck过温(LVBK) bit2保留 bit1 LDO过温(UC) bit0预调节器过温(PREG) 写1清除 */
#define CPDDPMIC_REG_OTWRNSF_rw1c                       (0x25U)  /* bit7:6保留 bit5 LDO_ref过载警告(VREF) bit4 LDO_com过温警告(COM) bit3内部post buck过温警告(LVBK) bit2 LDO_STBY过载警告(STDBY) bit1 LDO_uc过温警告(UC) bit0预调节器过温警告(PREG) 写1清除 */
#define CPDDPMIC_REG_VMONSTAT_r                         (0x26U)  /* bit7 Tracker2电压就绪(TRK2ST) bit6 Tracker1电压就绪(TRK1ST) bit5 LDO_ref电压就绪(VREFST) bit4 LDO_com电压就绪(COMST) bit3外部buck电压就绪(VMONST) bit2 LDO_STBY电压就绪(STBYST) bit1内部post buck电压就绪(LVBKST) bit0预调节器电压就绪(PREGST) */
#define CPDDPMIC_REG_DEVSTAT_r                          (0x27U)  /* bit7 Tracker2电压使能状态(TRK2EN) bit6 Tracker1电压使能状态(TRK1EN) bit5 LDO_com使能状态(COMEN) bit4 STBY LDO使能状态(STBYEN) bit3 LDO_ref使能状态(VREFEN) bit2:0设备状态(STATE) 000=NONE 001=INIT 010=NORMAL 011=SLEEP */
#define CPDDPMIC_REG_PROTSTAT_r                         (0x28U)  /* bit7第4个保护密钥字节有效(KEY4OK) bit6第3个保护密钥字节有效(KEY3OK) bit5第2个保护密钥字节有效(KEY2OK) bit4第1个保护密钥字节有效(KEY1OK) bit3:1保留 bit0保护寄存器锁状态(LOCK) 0=未锁定 1=已锁定 */
#define CPDDPMIC_REG_WWDSTAT_r                          (0x29U)  /* bit7:4保留 bit3:0窗口看门狗错误计数器状态(WWDECNT) */
#define CPDDPMIC_REG_FWDSTAT0_r                         (0x2AU)  /* bit7保留 bit6功能看门狗响应检查错误状态(FWDRSPOK) 0=响应错误 1=响应正确 bit5:4功能看门狗响应计数器值(FWDRSPC) bit3:0功能看门狗错误计数器状态(FWDECNT) */
#define CPDDPMIC_REG_FWDSTAT1_r                         (0x2BU)  /* bit7:4保留 bit3:0功能看门狗错误计数器状态(FWDECNT) */
#define CPDDPMIC_REG_ABIST_CTRL0_rw                     (0x2CU)  /* bit7:4 ABIST操作状态(STATUS,只读) bit3安全路径选择(INT) 0=与安全相关比较器 1=非安全相关比较器 bit2单比较器测试选择(SINGLE) 0=预定义序列 1=单比较器测试 bit1全路径测试选择(PATH) 0=仅比较器 1=比较器+对应分压电阻 bit0 ABIST开始(START,nvhc) 0=操作完成 1=开始操作 */
#define CPDDPMIC_REG_ABIST_CTRL1_rw                     (0x2DU)  /* bit7:2保留 bit1 ABIST时钟检查使能(ABIST_CLK_EN,只读) 0=禁用 1=使能 bit0次级内部监控过压触发使能(OV_TRIG,rw) 0=禁用 1=使能 */
#define CPDDPMIC_REG_ABIST_SELECT0_rw                   (0x2EU)  /* bit7 TRK2 OV比较器操作(TRK2OV) bit6 TRK1 OV比较器操作(TRK1OV) bit5 LDO_ref OV比较器操作(VREFTOV) bit4 LDO_com OV比较器操作(COMTOV) bit3外部buck OV比较器操作(VMONTOV) bit2 LDO_STBY OV比较器操作(STBYTOV) bit1 LDO_uc OV比较器操作(UCOV) bit0预调节器 OV比较器操作(PREGTOV) 0=未选择 1=选择 */
#define CPDDPMIC_REG_ABIST_SELECT1_rw                   (0x2FU)  /* bit7 TRK2 UV比较器(TRK2UV) bit6 TRK1 UV比较器(TRK1UV) bit5 LDO_ref UV比较器(VREFUV) bit4 LDO_com UV比较器(COMUV) bit3外部buck UV比较器(VMONUV) bit2 LDO_STBY UV比较器(STBYUV) bit1 LDO_uc UV比较器(UCUV) bit0预调节器 UV比较器(PREGUV) 0=未选择 1=选择 */
#define CPDDPMIC_REG_ABIST_SELECT2_rw                   (0x30U)  /* bit7偏置电流过高(BIASHI) bit6偏置电流过低(BIASLOW) bit5带隙比较器OV(BG12OV) bit4带隙比较器UV(BG12UV) bit3内部post buck OV(LVBKOV) bit2内部post buck UV(LVBKUV) bit1电源电压VIN OV(VBATOV) bit0保留 0=未选择 1=选择 */
#define CPDDPMIC_REG_BCK_FREQ_CHANGE_rw                 (0x31U)  /* bit7:3保留 bit2:0 buck开关频率变化选择(BCK_FREQ_SEL) 000=无变化 001=+1.5% 010=+3% 011=+4.5% 100=无变化 101=-1.5% 110=-3% 111=-4.5% */
#define CPDDPMIC_REG_BCK_FRE_SPREAD_rw                  (0x32U)  /* bit7:0频率扩展百分比(FRE_SP_THR)，均值频率降低约F%，00000000=0% 01010101=5% 11010101=6% */
#define CPDDPMIC_REG_BCK_MAIN_CTRL_rw                   (0x33U)  /* bit7更新忙标志(BUSY,只读) 0=更新完成 1=更新进行中 bit6数据有效/更新命令(DATA_VALID,nv) 写1启动buck调节器更新操作 bit5:0保留 */
#define CPDDPMIC_REG_LVDVS_rw                           (0x34U)  /* bit7保留 bit6:0内部post buck输出电压配置(LVDVS)，范围0.72V~1.50V，0000000=0.72V 0010000=0.80V 0101000=1.00V 1000000=1.20V 1011000=1.35V 1111111=1.50V */
#define CPDDPMIC_REG_LVDVSN_rw                          (0x35U)  /* bit7保留 bit6:0内部post buck输出电压反相配置(LVDVSN)，为LVDVS的取反值，用于SPI传输校验 */
#define CPDDPMIC_REG_FCR_rw                             (0x36U)  /* bit7:2保留 bit1 VR_OV进入FAILSAFE状态使能(VR_OV_FS) 0=进入FAILSAFE 1=保持当前状态 bit0 LDO_uc电流限制(LDO_UC_CUR) 0=600mA 1=850mA */
#define CPDDPMIC_REG_MCSMON_rw                          (0x3CU)  /* bit7 MCU编程支持使能(PROG,rw) 0=SPI禁用 1=SPI使能(或PROG引脚) bit6 MCU编程支持使能状态(MPSIN,只读) bit5:0保留 */
#define CPDDPMIC_REG_GTM_r                              (0x3FU)  /* bit7:2保留 bit1测试模式反相状态(NTM,只读) 0=测试模式 1=正常模式 bit0测试模式状态(TM,只读) 0=正常模式 1=测试模式 */

/* ================================================================
 *  寄存器初始化数据定义
 * ================================================================ */

#define CPDDPMIC_REG_DEVCFG0_rw_Initdata                (0x08U)  /* 地址0x00寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_DEVCFG1_rw_Initdata                (0x06U)  /* 地址0x01寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_DEVCFG2_rw_Initdata                (0x1CU)  /* 地址0x02寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_SYSPCFG0_rwp_Initdata              (0x01U)  /* 地址0x04寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_SYSPCFG1_rwp_Initdata              (0x00U)  /* 地址0x05寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_WDCFG0_rwp_Initdata                (0x90U)  /* 地址0x06寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_WDCFG1_rwp_Initdata                (0x49U)  /* 地址0x07寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_FWDCFG_rwp_Initdata                (0x0BU)  /* 地址0x08寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_WWDCFG0_rwp_Initdata               (0x00U)  /* 地址0x09寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_WWDCFG1_rwp_Initdata               (0x03U)  /* 地址0x0A寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_WKTIMCFG0_rw_Initdata              (0x00U)  /* 地址0x12寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_WKTIMCFG1_rw_Initdata              (0x00U)  /* 地址0x13寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_WKTIMCFG2_rw_Initdata              (0x00U)  /* 地址0x14寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_SYSFAIL_rw1c_Initdata              (0xFFU)  /* 地址0x1A寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_INITERR_rw1c_Initdata              (0xFFU)  /* 地址0x1B寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_IF_rw1c_Initdata                   (0xFFU)  /* 地址0x1C寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_SYSSF_rw1c_Initdata                (0xFFU)  /* 地址0x1D寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_WKSF_rw1c_Initdata                 (0xFFU)  /* 地址0x1E寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_SPISF_rw1c_Initdata                (0xFFU)  /* 地址0x1F寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_MONSF0_rw1c_Initdata               (0xFFU)  /* 地址0x20寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_MONSF1_rw1c_Initdata               (0xFFU)  /* 地址0x21寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_MONSF2_rw1c_Initdata               (0xFFU)  /* 地址0x22寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_MONSF3_rw1c_Initdata               (0xFFU)  /* 地址0x23寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_OTFAIL_rw1c_Initdata               (0xFFU)  /* 地址0x24寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_OTWRNSF_rw1c_Initdata              (0xFFU)  /* 地址0x25寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_ABIST_CTRL0_rw_Initdata            (0x00U)  /* 地址0x2C寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_ABIST_CTRL1_rw_Initdata            (0x00U)  /* 地址0x2D寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_ABIST_SELECT0_rw_Initdata          (0x00U)  /* 地址0x2E寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_ABIST_SELECT1_rw_Initdata          (0x00U)  /* 地址0x2F寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_ABIST_SELECT2_rw_Initdata          (0x00U)  /* 地址0x30寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_BCK_FREQ_CHANGE_rw_Initdata        (0x00U)  /* 地址0x31寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_BCK_FRE_SPREAD_rw_Initdata         (0x00U)  /* 地址0x32寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_BCK_MAIN_CTRL_rw_Initdata          (0x00U)  /* 地址0x33寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_LVDVS_rw_Initdata                  (0x4EU)  /* 地址0x34寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_LVDVSN_rw_Initdata                 (0x31U)  /* 地址0x35寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_FCR_rw_Initdata                    (0x01U)  /* 地址0x36寄存器初始化时写入的数据 */
#define CPDDPMIC_REG_MCSMON_rw_Initdata                 (0x00U)  /* 地址0x3C寄存器初始化时写入的数据 */

#endif /* PMIC_CFG_H */
