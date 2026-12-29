


/**
 * @file   
 * @brief       SA47321 PMIC 驱动子函数库实现
 * @author      DTF-SWE03
 * @version     V1.0.0
 * @date        2026-08-04
 * @note        本文件实现 PMIC 芯片的所有底层操作函数
 *              <br>函数可作为库被上层 CpCddPmic.c 调用
 */

#include "pmic.h"

/* ================================================================
 *  全局变量（统一初始化）
 * ================================================================ */

 /* 普通变量 */
uint8 EN_Refresh_Window_Watchdog_u8p0 = 0x00U;                      //看门狗使能                                          
uint8 EN_ON_Once_u8p0 = 0x01U;                                      //每次上电后调用一次的标志位
uint16 Spi_Rdata_u16p0 = 0x0000U;                                   //SPI接收16位数据
uint8 Sys_State_u8p0 = 0x00U;                                       //系统工作模式

/* 诊断状态变量 */
uint8 Spi_State_u8p0 = SPI_STATE_OK;                                //SPI诊断状态
uint8 Spi_State_Timeout_cnt_u8p0 = 0U;                               //SPI超时故障计数
uint8 Spi_State_Datafail_cnt_u8p0 = 0U;                              //SPI数据错误计数
uint8 Spi_State_Parityfail_cnt_u8p0 = 0U;                            //SPI奇偶校验错误计数
uint8 INIT_State_u8p0 = INIT_STATE_OK;                              //INIT模式初始化诊断状态
Data_Register Check_Register = {0x00U,0x00U,0x00U,0x00U,0x00U,0x00U,0x00U,0x00U,0x00U,0x00U,0x00U,0x00U,0x00U,0x00U,0x00U};       //读取诊断寄存器的数据
Volt_State Check_Output = {VT2_STATE_OK,VT1_STATE_OK,VR_STATE_OK,VCO_STATE_OK,VMON_STATE_OK,VSTBY_STATE_OK,
                          VUC_STATE_OK,VPRE_STATE_OK,VBG12_STATE_OK,VLVBK_STATE_OK,VBAT_STATE_OK};                 //输出端口的诊断状态
Volt_State Check_ABIST = {VT2_STATE_OK,VT1_STATE_OK,VR_STATE_OK,VCO_STATE_OK,VMON_STATE_OK,VSTBY_STATE_OK,
                          VUC_STATE_OK,VPRE_STATE_OK,VBG12_STATE_OK,VLVBK_STATE_OK,VBAT_STATE_OK};                 //自检后输出端口的诊断状态
OVER_TEMPERATURE_STATE Check_Temp = {OTMON_STATE_OK,OTCOM_STATE_OK,OTLVBK_STATE_OK,OTUC_STATE_OK,OTPREG_STATE_OK}; //过温相关部分的诊断状态
uint8 INVSE_State_u8p0 = INVSE_STATE_OK;                            //内部电压选择是否正确的诊断状态
uint8 ERR_State_u8p0 = ERR_STATE_OK;                                //ERR的诊断状态
uint8 WWD_State_u8p0 = WWD_STATE_OK;                                //WWD的诊断状态
uint8 VMON_State_u8p0 = VMON_STATE_OK;                              //VMON的诊断状态(未使用，只做判断)
uint8 INTMISS_State_u8p0 = INTMISS_STATE_OK;                        //中断是否被及时服务的诊断状态
OVER_TEMPERATURE_WARNING_STATE Check_Temp_Warning = {OTWR_STATE_OK,OTWCOM_STATE_OK,OTWLVBK_STATE_OK,
                                                    OTWSTDBY_STATE_OK,OTWUC_STATE_OK,OTWPREG_STATE_OK};            //过温警告相关部分的诊断状态
uint8 IBIAS_State_u8p0 = IBIAS_STATE_OK;                            //BIAS的诊断状态
uint8 IBIAS_ABIST_State_u8p0 = IBIAS_STATE_OK;                      //自检时BIAS的诊断状态
uint8 Lock_State_u8p0 = LOCK_STATE_OK;                              //解锁或锁定被保护寄存器是否成功的诊断状态
uint8 VINT_ABIST_State_u8p0 = VINT_STATE_OK;                        //自检内部电源是否正常的诊断状态

uint8 Check_Byself_Result_u8p0 = 0x00U;                             //1C寄存器结果
uint8 ABIST_State_u8p0 = ABIST_STATE_START;                         //自检进程状态
uint8 ABIST_Result_u8p0 = PMIC_PENDING;                             //自检结果             

uint8 ABIST_Result_Safe_u8p0 = 0U;
Data_Register Check_Register_Safe = {};

uint8 ABIST_Result_Int_u8p0 = 0U;
Data_Register Check_Register_Int = {};

/* ================================================================
 *  函数名称:   Pmic_Spi_Tdata_Build_Frame
 *
 *  函数描述:   拼接函数，根据对寄存器的读写需求，将地址和待发送的8位数据及奇偶校验位拼接成可被SPI直接发送的16位数据
 *
 *  输入变量:   1.RW_u16p0 : 读寄存器还是写寄存器
 *             2.Addr_u8p0: 寄存器地址
 *             3.Data_u8p0: 要发送的8位数据
 *
 *  输出变量:   无  
 *
 *  返回值  :   uint16 可被SPI直接发送的16位数据
 *
 * ================================================================ */
uint16 Pmic_Spi_Tdata_Build_Frame(uint16 RW_u16p0, uint8 Addr_u8p0, uint8 Data_u8p0)
{
    // 1. 边界截断
    uint16 Cmd_Bit_u16p0 = (RW_u16p0 & 0x8000U);                            // bit15 R/W位
    uint16 Addr_6bit_u16p0 = (((uint16)Addr_u8p0<<9U) & 0x7E00U);           // 6bit地址
    uint16 Data_8bit_u16p0 = ((uint16)Data_u8p0<<1U);                       // 8bit数据

    // 2.拼装数据，bit0先置0
    uint16 Frame_u16p0 = 0x0000U;
    Frame_u16p0 = Cmd_Bit_u16p0|Addr_6bit_u16p0|Data_8bit_u16p0;

    // 3.统计frame_u16p0里面1的个数
    uint16 Bits_Val_u16p0 = Frame_u16p0>>1U;
    uint8 Cnt_One_u8p0 = 0U;

    for(uint8 i = 0U; i < 15U; i++)
    {
        if(Bits_Val_u16p0 & 0x0001U)
        {
            Cnt_One_u8p0++;
        }
        Bits_Val_u16p0 = Bits_Val_u16p0>>1U;
    }

    // 4.奇校验：1的总数为奇数 T=1，偶数 T=0
    uint16 Parity_T_u16p0 = ( (Cnt_One_u8p0 % 2U) == 1U ) ? 1U : 0U;

    // 5.把校验位填入最低bit0
    Frame_u16p0 |= Parity_T_u16p0;

    return Frame_u16p0;
}

/* ================================================================
 *  函数名称:   Pmic_SpiXfer
 *
 *  函数描述:   帧通信，完成一次SPI通信，接收的16位数据会直接存入全局变量Spi_Rdata_u16p0中
 *
 *  输入变量:   TxFrame_u16p0: SPI要发送的16位数据
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Pmic_SpiXfer(uint16 TxFrame_u16p0)
{
    uint16 Spi_Txdata_u16p0 = TxFrame_u16p0;

    Spi_SetupEB(SpiConf_SpiChannel_SpiChannel_SA47321,(uint8 *)&Spi_Txdata_u16p0,(uint8 *)&Spi_Rdata_u16p0,2U);
    Spi_SyncTransmit( SpiConf_SpiSequence_SpiSequence_SA47321 );
}

/* ================================================================
 *  函数名称:   Pmic_WriteRegister
 *
 *  函数描述:   写寄存器，对指定的寄存器写入数据
 *
 *  输入变量:   1.Addr_u08p0  : 寄存器地址
 *             2.Data_u08p0  : 要发送的8位数据
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Pmic_WriteRegister(uint8 Addr_u08p0, uint8 Data_u08p0)
{
    uint16 TxFrame_u16p0;

    TxFrame_u16p0 = Pmic_Spi_Tdata_Build_Frame(PMIC_SPI_FRAME_WRITE, Addr_u08p0, Data_u08p0);
    Pmic_SpiXfer(TxFrame_u16p0);
}

/* ================================================================
 *  函数名称:   Pmic_ReadRegister
 *
 *  函数描述:   读寄存器，对指定的寄存器读出数据
 *
 *  输入变量:   Addr_u08p0    : 寄存器地址
 *
 *  输出变量:   DataPtr_u08p0 : 存放读出的数据  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Pmic_ReadRegister(uint8 Addr_u08p0, uint8 *DataPtr_u08p0)
{
    uint16 TxFrame_u16p0;
    uint16 RxFrame_u16p0;

    TxFrame_u16p0 = Pmic_Spi_Tdata_Build_Frame(PMIC_SPI_FRAME_READ, Addr_u08p0, 0x00U);
    Pmic_SpiXfer(TxFrame_u16p0);
    RxFrame_u16p0 = Spi_Rdata_u16p0;
    *DataPtr_u08p0 = (uint8)((RxFrame_u16p0>>1U) & PMIC_SPI_DATA_MASK);
}

/* ================================================================
 *  函数名称:   Unlock_Protect_Register
 *
 *  函数描述:   解锁被保护的寄存器
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Unlock_Protect_Register(void)
{
    Pmic_WriteRegister(0x03U,0xABU);
    Pmic_WriteRegister(0x03U,0xEFU);
    Pmic_WriteRegister(0x03U,0x56U);
    Pmic_WriteRegister(0x03U,0x12U);
}

/* ================================================================
 *  函数名称:   Lock_Protect_Register
 *
 *  函数描述:   锁定受保护的寄存器
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Lock_Protect_Register(void)
{
    Pmic_WriteRegister(0x03U,0xDFU);
    Pmic_WriteRegister(0x03U,0x34U);
    Pmic_WriteRegister(0x03U,0xBEU);
    Pmic_WriteRegister(0x03U,0xCAU);
}

/* ================================================================
 *  函数名称:   Refresh_Window_Watchdog_SPI
 *
 *  函数描述:   SPI软件喂狗
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Refresh_Window_Watchdog_SPI(void)                          
{
    uint8 Watchdog_Frame_u8p0 = 0x00U;
    if(1U == EN_Refresh_Window_Watchdog_u8p0)
    {
        Pmic_ReadRegister(0x17U,&Watchdog_Frame_u8p0);
        Watchdog_Frame_u8p0 = Watchdog_Frame_u8p0>>7U;
        Watchdog_Frame_u8p0 = (~Watchdog_Frame_u8p0) & 0x01U;
        Pmic_WriteRegister(0x17U,Watchdog_Frame_u8p0);        
    }

}

/* ================================================================
 *  函数名称:   Refresh_Window_Watchdog_WWD
 *
 *  函数描述:   窗口看门狗硬件喂狗，每1ms任务周期调用一次，
 *              按 CPDDPMIC_WWD_FEED_PERIOD_MS(100ms) 周期输出一次合法的WDI触发脉冲
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Refresh_Window_Watchdog_WWD(void)                         
{
    /* 本函数每1ms调用一次；运行配置 TMIN=50ms、TMARGIN=200ms，
       因此每 CPDDPMIC_WWD_FEED_PERIOD_MS(100ms) 输出一次 WDI 高脉冲再拉低，
       由下降沿触发一次合法的窗口看门狗服务。 */
    static uint16 WWD_Time_Cnt_u16p0 = 0U;
    if(1U == EN_Refresh_Window_Watchdog_u8p0)
    {      
        if(WWD_Time_Cnt_u16p0 == 0U)
        {
            Dio_WriteChannel(DioConf_DioChannel_MCU_WDTIN, 1U);    
        }
        else if(WWD_Time_Cnt_u16p0 == 1U)
        {
            Dio_WriteChannel(DioConf_DioChannel_MCU_WDTIN, 0U);
        }
        else 
        {
            ;
        }
        WWD_Time_Cnt_u16p0++;
        if(WWD_Time_Cnt_u16p0 >= CPDDPMIC_WWD_FEED_PERIOD_MS)
        {
            WWD_Time_Cnt_u16p0 = 0U;
        }
    }
    else
    {
        WWD_Time_Cnt_u16p0 = 0U;
        Dio_WriteChannel(DioConf_DioChannel_MCU_WDTIN, 1U);
    }
}

// void Refresh_Functional_Watchdog(void)                           //功能看门狗喂狗,1ms一次
// {
//     uint8 Watchdog_Frame_u8p0 = 0;
//     uint8 WDG_question_u8p0 = 0;
//     const FuncWdgRespType *pWdgResp = NULL;
//     if(1 == EN_Refresh_Window_Watchdog)
//     {
//         Pmic_ReadRegister(0x2b, &WDG_question_u8p0);
//         if(WDG_question_u8p0 < 16U)
//         {
//             pWdgResp = &gWdgRespTable[WDG_question_u8p0];
//             Pmic_WriteRegister(0x18, pWdgResp->resp3);
//             Pmic_WriteRegister(0x18, pWdgResp->resp2);
//             Pmic_WriteRegister(0x18, pWdgResp->resp1);
//             Pmic_WriteRegister(0x19, pWdgResp->resp0);
//         }
//         else
//         {
//             ;
//         }
//     }

// }

/* ================================================================
 *  函数名称:   Register_Init
 *
 *  函数描述:   寄存器初始化
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Register_Init(void)
{
    Pmic_WriteRegister(CPDDPMIC_REG_DEVCFG0_rw,CPDDPMIC_REG_DEVCFG0_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_DEVCFG1_rw,CPDDPMIC_REG_DEVCFG1_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_DEVCFG2_rw,CPDDPMIC_REG_DEVCFG2_rw_Initdata);

    Unlock_Protect_Register();
    Pmic_WriteRegister(CPDDPMIC_REG_SYSPCFG0_rwp,CPDDPMIC_REG_SYSPCFG0_rwp_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_SYSPCFG1_rwp,CPDDPMIC_REG_SYSPCFG1_rwp_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_WDCFG0_rwp,CPDDPMIC_REG_WDCFG0_rwp_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_WDCFG1_rwp,CPDDPMIC_REG_WDCFG1_rwp_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_FWDCFG_rwp,CPDDPMIC_REG_FWDCFG_rwp_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_WWDCFG0_rwp,CPDDPMIC_REG_WWDCFG0_rwp_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_WWDCFG1_rwp,CPDDPMIC_REG_WWDCFG1_rwp_Initdata);
    Lock_Protect_Register();

    Pmic_WriteRegister(CPDDPMIC_REG_WKTIMCFG0_rw,CPDDPMIC_REG_WKTIMCFG0_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_WKTIMCFG1_rw,CPDDPMIC_REG_WKTIMCFG1_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_WKTIMCFG2_rw,CPDDPMIC_REG_WKTIMCFG2_rw_Initdata);

    Pmic_WriteRegister(CPDDPMIC_REG_SYSFAIL_rw1c,CPDDPMIC_REG_SYSFAIL_rw1c_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_INITERR_rw1c,CPDDPMIC_REG_INITERR_rw1c_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_IF_rw1c,CPDDPMIC_REG_IF_rw1c_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_SYSSF_rw1c,CPDDPMIC_REG_SYSSF_rw1c_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_WKSF_rw1c,CPDDPMIC_REG_WKSF_rw1c_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_SPISF_rw1c,CPDDPMIC_REG_SPISF_rw1c_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_MONSF0_rw1c,CPDDPMIC_REG_MONSF0_rw1c_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_MONSF1_rw1c,CPDDPMIC_REG_MONSF1_rw1c_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_MONSF2_rw1c,CPDDPMIC_REG_MONSF2_rw1c_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_MONSF3_rw1c,CPDDPMIC_REG_MONSF3_rw1c_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_OTFAIL_rw1c,CPDDPMIC_REG_OTFAIL_rw1c_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_OTWRNSF_rw1c,CPDDPMIC_REG_OTWRNSF_rw1c_Initdata);

    Pmic_WriteRegister(CPDDPMIC_REG_ABIST_CTRL0_rw,CPDDPMIC_REG_ABIST_CTRL0_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_ABIST_CTRL1_rw,CPDDPMIC_REG_ABIST_CTRL1_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_ABIST_SELECT0_rw,CPDDPMIC_REG_ABIST_SELECT0_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_ABIST_SELECT1_rw,CPDDPMIC_REG_ABIST_SELECT1_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_ABIST_SELECT2_rw,CPDDPMIC_REG_ABIST_SELECT2_rw_Initdata);

    Pmic_WriteRegister(CPDDPMIC_REG_BCK_FREQ_CHANGE_rw,CPDDPMIC_REG_BCK_FREQ_CHANGE_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_BCK_FRE_SPREAD_rw,CPDDPMIC_REG_BCK_FRE_SPREAD_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_BCK_MAIN_CTRL_rw,CPDDPMIC_REG_BCK_MAIN_CTRL_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_LVDVS_rw,CPDDPMIC_REG_LVDVS_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_LVDVSN_rw,CPDDPMIC_REG_LVDVSN_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_FCR_rw,CPDDPMIC_REG_FCR_rw_Initdata);
    Pmic_WriteRegister(CPDDPMIC_REG_MCSMON_rw,CPDDPMIC_REG_MCSMON_rw_Initdata);

}

/* ================================================================
 *  函数名称:   Go_to_NORMAL
 *
 *  函数描述:   进入NORMAL模式
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Go_to_NORMAL(void)
{
    Pmic_WriteRegister(0x15U,0xFAU);                              //spi指令，进入normal状态
    Pmic_WriteRegister(0x16U,0x05U);
}

// void Go_to_SLEEP(void)
// {
//     Pmic_WriteRegister(0x15,0xFB);                              //spi指令，进入sleep状态
//     Pmic_WriteRegister(0x16,0x04);
// }

/* ================================================================
 *  函数名称:   Go_to_STANDBY
 *
 *  函数描述:   进入STANDBY模式
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Go_to_STANDBY(void)
{
    Pmic_WriteRegister(0x15U,0xFCU);                              //spi指令，进入standby状态
    Pmic_WriteRegister(0x16U,0x03U);
}

/* ================================================================
 *  函数名称:   Check_Byself_SS
 *
 *  函数描述:   启动安全状态自检
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */

void Check_Byself_SS(void)
{
    Clear_ABIST();                                                          //清除诊断寄存器
    Pmic_WriteRegister(0x2EU,0x27U);                                        //安全状态自检配置自检项
    Pmic_WriteRegister(0x2FU,0x06U);
    Pmic_WriteRegister(0x30U,0xC7U);

    Pmic_WriteRegister(0x15U,0xF8U);                                        //使能所有输出端口
    Pmic_WriteRegister(0x16U,0x07U);

    Pmic_WriteRegister(0x2CU,0x03U);                                        //启动自检
}

/* ================================================================
 *  函数名称:   Getdata_SS
 *
 *  函数描述:   获取安全状态自检数据
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */

void Getdata_SS(void)
{
    Pmic_ReadRegister(0x1AU,&Check_Register_Safe.address_0x1A_u8p0);
    Pmic_ReadRegister(0x1BU,&Check_Register_Safe.address_0x1B_u8p0);
    Pmic_ReadRegister(0x1CU,&Check_Register_Safe.address_0x1C_u8p0);
    Pmic_ReadRegister(0x21U,&Check_Register_Safe.address_0x21_u8p0);
    Pmic_ReadRegister(0x22U,&Check_Register_Safe.address_0x22_u8p0);
    Pmic_ReadRegister(0x23U,&Check_Register_Safe.address_0x23_u8p0);
    ABIST_Result_Safe_u8p0 = Check_Byself_Result_u8p0;                  
}

/* ================================================================
 *  函数名称:   Check_Byself_INT
 *
 *  函数描述:   启动中断自检
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */

void Check_Byself_INT(void)
{
    Clear_ABIST();                                                          //清除诊断寄存器
    Pmic_WriteRegister(0x2EU,0xD0U);                                        //中断自检配置自检项
    Pmic_WriteRegister(0x2FU,0xF1U);
    Pmic_WriteRegister(0x30U,0x30U);

    Pmic_WriteRegister(0x15U,0xF8U);                                        //使能所有输出端口
    Pmic_WriteRegister(0x16U,0x07U);

    Pmic_WriteRegister(0x2CU,0x0BU);                                        //启动自检
}

/* ================================================================
 *  函数名称:   Getdata_INT
 *
 *  函数描述:   获取中断自检数据
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */

void Getdata_INT(void)
{
    Pmic_ReadRegister(0x1AU,&Check_Register_Int.address_0x1A_u8p0);
    Pmic_ReadRegister(0x1BU,&Check_Register_Int.address_0x1B_u8p0);
    Pmic_ReadRegister(0x1CU,&Check_Register_Int.address_0x1C_u8p0);
    Pmic_ReadRegister(0x21U,&Check_Register_Int.address_0x21_u8p0);
    Pmic_ReadRegister(0x22U,&Check_Register_Int.address_0x22_u8p0);
    Pmic_ReadRegister(0x23U,&Check_Register_Int.address_0x23_u8p0);
    ABIST_Result_Int_u8p0 = Check_Byself_Result_u8p0;                  
}

/* ================================================================
 *  函数名称:   Check_Byself
 *
 *  函数描述:   启动芯片自检
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   自检结果
 *
 * ================================================================ */

uint8 Check_Byself(void)
{
    uint8 ABIST_Return_u8p0 = PMIC_PENDING;

    Pmic_ReadRegister(0x2CU,&Check_Byself_Result_u8p0);                         //读取自检结果
    if((Check_Byself_Result_u8p0&0x01U) == 0U)                                  
    {
        switch(ABIST_State_u8p0)
        {
            case ABIST_STATE_START:                                             //开始安全自检
            {
                Check_Byself_SS();                                             
                ABIST_State_u8p0 = ABIST_STATE_SAFE;
            } break;
            case ABIST_STATE_SAFE:                                              //安全自检完成，记录数据，开始中断自检
            {
                Getdata_SS();                                                   //获取安全状态自检数据
                Check_Byself_INT();                                             //启动中断状态自检
                ABIST_State_u8p0 = ABIST_STATE_INT;
            } break;
            case ABIST_STATE_INT:                                               //中断自检完成，记录数据
            {
                Getdata_INT();                                                  //获取中断状态自检数据
                ABIST_State_u8p0 = ABIST_STATE_END;
            } break;
            case ABIST_STATE_END:                                               //自检完成，返回自检结果
            {
                if(((ABIST_Result_Safe_u8p0&0xF0U) == 0x50U) && ((Check_Register_Safe.address_0x1A_u8p0&0x04) == 0x04U) && ((Check_Register_Safe.address_0x1B_u8p0&0x04) == 0x04U) &&
                ((Check_Register_Safe.address_0x1C_u8p0&0x40) == 0x40U) && ((Check_Register_Safe.address_0x21_u8p0&0x27) == 0x27U) && ((Check_Register_Safe.address_0x22_u8p0&0x06) == 0x06U) &&
                ((Check_Register_Safe.address_0x23_u8p0&0xC7) == 0xC7U))        //安全自检成功
                {
                    ABIST_Return_u8p0 = PMIC_OK;
                    ABIST_Result_u8p0 = PMIC_OK;
                }
                else
                {
                    ABIST_Result_u8p0 |= PMIC_ABIST_SAFE_FAIL;
                    ABIST_Return_u8p0 = PMIC_NOT_OK;
                }
                if(((ABIST_Result_Int_u8p0&0xF0U) == 0x50U) && ((Check_Register_Int.address_0x1A_u8p0) == 0x00U) && ((Check_Register_Int.address_0x1B_u8p0) == 0x00U) &&
                ((Check_Register_Int.address_0x1C_u8p0&0x48) == 0x48U) && ((Check_Register_Int.address_0x21_u8p0&0xD0) == 0xD0U) && ((Check_Register_Int.address_0x22_u8p0&0xF1) == 0xF1U) &&
                ((Check_Register_Int.address_0x23_u8p0&0x30) == 0x30U))         //中断自检成功
                {
                    ;
                }
                else 
                {
                    ABIST_Result_u8p0 |= PMIC_ABIST_INT_FAIL;
                    ABIST_Return_u8p0 = PMIC_NOT_OK;
                }
            } break;
            default:
                break;
        }
    }
    return ABIST_Return_u8p0;
}

// uint8 con = 1;

//  void Check_Byself(void)                    //测试用代码
// {
//     if(con)
//     {
//         Clear_ABIST();

//         Pmic_WriteRegister(0x2EU,0x27U);                                        //安全状态自检配置自检项
//         Pmic_WriteRegister(0x2FU,0x06U);
//         Pmic_WriteRegister(0x30U,0xC7U);

//         Pmic_WriteRegister(0x15U,0xF8U);
//         Pmic_WriteRegister(0x16U,0x07U);

//         Pmic_WriteRegister(0x2CU,0x03U);                                        //启动自检

//         Pmic_ReadRegister(0x2CU,&Check_Byself_Result_u8p0);                     //读取自检结果
//         while((Check_Byself_Result_u8p0&0x01U) == 1U)                           //等待自检完成
//         {
//             Pmic_ReadRegister(0x2CU,&Check_Byself_Result_u8p0);
//         }

//         Pmic_ReadRegister(0x1AU,&Check_Register.address_0x1A_u8p0);             //读取诊断结果，寄存器0x1A的值应为0x04
//         Pmic_ReadRegister(0x1BU,&Check_Register.address_0x1B_u8p0);             //寄存器0x1B的值应为0x04
//         Pmic_ReadRegister(0x1CU,&Check_Register.address_0x1C_u8p0);             //寄存器0x1C的值应为0xC0
//         Pmic_ReadRegister(0x21U,&Check_Register.address_0x21_u8p0);             //寄存器0x21的值应为0x27
//         Pmic_ReadRegister(0x22U,&Check_Register.address_0x22_u8p0);             //寄存器0x22的值应为0x06
//         Pmic_ReadRegister(0x23U,&Check_Register.address_0x23_u8p0);             //寄存器0x23的值应为0xC7
//     }

//     else 
//     {
//         Clear_ABIST();

//         Pmic_WriteRegister(0x2EU,0xD0U);                                        //中断状态自检配置自检项
//         Pmic_WriteRegister(0x2FU,0xF1U);
//         Pmic_WriteRegister(0x30U,0x30U);

//         Pmic_WriteRegister(0x15U,0xF8U);
//         Pmic_WriteRegister(0x16U,0x07U);
        
//         Pmic_WriteRegister(0x2CU,0x0BU);                                        //启动自检

//         Pmic_ReadRegister(0x2CU,&Check_Byself_Result_u8p0);                     //读取自检结果
//         while((Check_Byself_Result_u8p0&0x01U) == 1U)                           //等待自检完成
//         {
//             Pmic_ReadRegister(0x2CU,&Check_Byself_Result_u8p0);
//         }

//         Pmic_ReadRegister(0x1AU,&Check_Register.address_0x1A_u8p0);             //读取诊断结果，寄存器0x1A的值应为0x00
//         Pmic_ReadRegister(0x1BU,&Check_Register.address_0x1B_u8p0);             //寄存器0x1B的值应为0x00
//         Pmic_ReadRegister(0x1CU,&Check_Register.address_0x1C_u8p0);             //寄存器0x1C的值应为0xC8
//         Pmic_ReadRegister(0x21U,&Check_Register.address_0x21_u8p0);             //寄存器0x21的值应为0xD0
//         Pmic_ReadRegister(0x22U,&Check_Register.address_0x22_u8p0);             //寄存器0x22的值应为0xF1
//         Pmic_ReadRegister(0x23U,&Check_Register.address_0x23_u8p0);             //寄存器0x23的值应为0x30
//     }

// }

/* ================================================================
 *  函数名称:   Clear_ABIST
 *
 *  函数描述:   清除自检所造成的标志位变化
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
uint8 Clear_ABIST(void)
{

    uint8 Clear_ABIST_Status_u8p0 = PMIC_PENDING;

    Pmic_WriteRegister(0x15U,0xF8U);
    Pmic_WriteRegister(0x16U,0x07U);

    Pmic_WriteRegister(0x1AU,0xFFU);
    Pmic_WriteRegister(0x1BU,0xFFU);
    Pmic_WriteRegister(0x1CU,0xFFU);
    Pmic_WriteRegister(0x1DU,0xFFU);
    Pmic_WriteRegister(0x1EU,0xFFU);
    Pmic_WriteRegister(0x1FU,0xFFU);
    Pmic_WriteRegister(0x20U,0xFFU);
    Pmic_WriteRegister(0x21U,0xFFU);
    Pmic_WriteRegister(0x22U,0xFFU);
    Pmic_WriteRegister(0x23U,0xFFU);
    Pmic_WriteRegister(0x24U,0xFFU);
    Pmic_WriteRegister(0x25U,0xFFU);

    Pmic_ReadRegister(0x1AU,&Check_Register.address_0x1A_u8p0);
    Pmic_ReadRegister(0x1BU,&Check_Register.address_0x1B_u8p0);
    Pmic_ReadRegister(0x1CU,&Check_Register.address_0x1C_u8p0);
    Pmic_ReadRegister(0x20U,&Check_Register.address_0x20_u8p0);
    Pmic_ReadRegister(0x21U,&Check_Register.address_0x21_u8p0);
    Pmic_ReadRegister(0x22U,&Check_Register.address_0x22_u8p0);
    Pmic_ReadRegister(0x23U,&Check_Register.address_0x23_u8p0);
    Pmic_ReadRegister(0x24U,&Check_Register.address_0x24_u8p0);
    Pmic_ReadRegister(0x25U,&Check_Register.address_0x25_u8p0);

    if((Check_Register.address_0x1A_u8p0 == 0x00U) && (Check_Register.address_0x1B_u8p0 == 0x00U) && (Check_Register.address_0x1C_u8p0 == 0x00U) &&
       (Check_Register.address_0x20_u8p0 == 0x00U) && (Check_Register.address_0x21_u8p0 == 0x00U) && (Check_Register.address_0x22_u8p0 == 0x00U) &&
       (Check_Register.address_0x23_u8p0 == 0x00U) && (Check_Register.address_0x24_u8p0 == 0x00U) && (Check_Register.address_0x25_u8p0 == 0x00U))
    {
        Clear_ABIST_Status_u8p0 = PMIC_OK;
    }
    else
    {
        Clear_ABIST_Status_u8p0 = PMIC_NOT_OK;
    }

    return Clear_ABIST_Status_u8p0;

}

/* ================================================================
 *  函数名称:   ABIST_CheckDiag
 *
 *  函数描述:   自检结果诊断
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void ABIST_CheckDiag(void)
{
    Pmic_ReadRegister(0x2EU,&Check_Register.address_0x2E_u8p0);       
    Pmic_ReadRegister(0x2FU,&Check_Register.address_0x2F_u8p0);
    Pmic_ReadRegister(0x30U,&Check_Register.address_0x30_u8p0);

    Check_ABIST.VT2_u8p0   = ((Check_Register.address_0x2E_u8p0&0x80U)>>6U) + ((Check_Register.address_0x2F_u8p0&0x80U)>>5U);
    Check_ABIST.VT1_u8p0   = ((Check_Register.address_0x2E_u8p0&0x40U)>>5U) + ((Check_Register.address_0x2F_u8p0&0x40U)>>4U);
    Check_ABIST.VR_u8p0    = ((Check_Register.address_0x2E_u8p0&0x20U)>>4U) + ((Check_Register.address_0x2F_u8p0&0x20U)>>3U);
    Check_ABIST.VCO_u8p0   = ((Check_Register.address_0x2E_u8p0&0x10U)>>3U) + ((Check_Register.address_0x2F_u8p0&0x10U)>>2U);
    Check_ABIST.VMON_u8p0  = ((Check_Register.address_0x2E_u8p0&0x08U)>>2U) + ((Check_Register.address_0x2F_u8p0&0x08U)>>1U);
    Check_ABIST.VSTBY_u8p0 = ((Check_Register.address_0x2E_u8p0&0x04U)>>1U) + (Check_Register.address_0x2F_u8p0&0x04U)      ;
    Check_ABIST.VUC_u8p0   = (Check_Register.address_0x2E_u8p0&0x02U)       + ((Check_Register.address_0x2F_u8p0&0x02U)<<1U);
    Check_ABIST.VPRE_u8p0  = ((Check_Register.address_0x2E_u8p0&0x01U)<<1U) + ((Check_Register.address_0x2F_u8p0&0x01U)<<2U);

    IBIAS_ABIST_State_u8p0 = ((Check_Register.address_0x30_u8p0&0x80U)>>7U) + ((Check_Register.address_0x30_u8p0&0x40U)>>5U);
    Check_ABIST.VBG12_u8p0 = ((Check_Register.address_0x30_u8p0&0x20U)>>4U) + ((Check_Register.address_0x30_u8p0&0x10U)>>2U);
    VINT_ABIST_State_u8p0  = (Check_Register.address_0x30_u8p0&0x08U)>>2U;
    Check_ABIST.VLVBK_u8p0 = ((Check_Register.address_0x30_u8p0&0x04U)>>1U) + ((Check_Register.address_0x30_u8p0&0x02U)<<1U);
    Check_ABIST.VBAT_u8p0  = (Check_Register.address_0x30_u8p0&0x01U)<<1U;

    // Pmic_WriteRegister(0x2E,0x00);
    // Pmic_WriteRegister(0x2F,0x00);
    // Pmic_WriteRegister(0x30,0x00);
}

/* ================================================================
 *  函数名称:   VOUT_CheckDiag
 *
 *  函数描述:   自检结果诊断
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void VOUT_CheckDiag(void)
{
    Pmic_ReadRegister(0x20U,&Check_Register.address_0x20_u8p0);       
    Pmic_ReadRegister(0x21U,&Check_Register.address_0x21_u8p0);
    Pmic_ReadRegister(0x22U,&Check_Register.address_0x22_u8p0);
    Pmic_ReadRegister(0x23U,&Check_Register.address_0x23_u8p0);

    Check_Output.VT2_u8p0   = ((Check_Register.address_0x20_u8p0&0x80U)>>7U) + ((Check_Register.address_0x21_u8p0&0x80U)>>6U) + ((Check_Register.address_0x22_u8p0&0x80U)>>5U);
    Check_Output.VT1_u8p0   = ((Check_Register.address_0x20_u8p0&0x40U)>>6U) + ((Check_Register.address_0x21_u8p0&0x40U)>>5U) + ((Check_Register.address_0x22_u8p0&0x40U)>>4U);
    Check_Output.VR_u8p0    = ((Check_Register.address_0x20_u8p0&0x20U)>>5U) + ((Check_Register.address_0x21_u8p0&0x20U)>>4U) + ((Check_Register.address_0x22_u8p0&0x20U)>>3U);
    Check_Output.VCO_u8p0   = ((Check_Register.address_0x20_u8p0&0x10U)>>4U) + ((Check_Register.address_0x21_u8p0&0x10U)>>3U) + ((Check_Register.address_0x22_u8p0&0x10U)>>2U);
    Check_Output.VMON_u8p0  = ((Check_Register.address_0x20_u8p0&0x08U)>>3U) + ((Check_Register.address_0x21_u8p0&0x08U)>>2U) + ((Check_Register.address_0x22_u8p0&0x08U)>>1U);
    Check_Output.VSTBY_u8p0 = ((Check_Register.address_0x20_u8p0&0x04U)>>2U) + ((Check_Register.address_0x21_u8p0&0x04U)>>1U) + ((Check_Register.address_0x22_u8p0&0x04U)    );
    Check_Output.VUC_u8p0   = ((Check_Register.address_0x20_u8p0&0x02U)>>1U) + ((Check_Register.address_0x21_u8p0&0x02U)    ) + ((Check_Register.address_0x22_u8p0&0x02U)<<1U);
    Check_Output.VPRE_u8p0  = ((Check_Register.address_0x20_u8p0&0x01U)    ) + ((Check_Register.address_0x21_u8p0&0x01U)<<1U) + ((Check_Register.address_0x22_u8p0&0x01U)<<2U);
    
    IBIAS_State_u8p0        = ((Check_Register.address_0x23_u8p0&0x80U)>>7U) + ((Check_Register.address_0x23_u8p0&0x40U)>>5U);
    Check_Output.VBG12_u8p0 = ((Check_Register.address_0x23_u8p0&0x20U)>>4U) + ((Check_Register.address_0x23_u8p0&0x10U)>>2U);
    Check_Output.VLVBK_u8p0 = ((Check_Register.address_0x23_u8p0&0x08U)>>3U) + ((Check_Register.address_0x23_u8p0&0x04U)>>1U) + (uint8)(((uint16)Check_Register.address_0x23_u8p0&0x02U)<<1U) ;
    Check_Output.VBAT_u8p0  = (uint8)(Check_Register.address_0x23_u8p0&0x01U)<<1U;

    // Pmic_WriteRegister(0x20,0xFF);
    // Pmic_WriteRegister(0x21,0xFF);
    // Pmic_WriteRegister(0x22,0xFF);
    // Pmic_WriteRegister(0x23,0xFF);
}


/* ================================================================
 *  函数名称:   OVER_TEMPERATURE_CheckDiag
 *
 *  函数描述:   过温结果诊断
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void OVER_TEMPERATURE_CheckDiag(void)
{
    Pmic_ReadRegister(0x24U,&Check_Register.address_0x24_u8p0);

    Check_Temp.OTMON_u8p0  = (Check_Register.address_0x24_u8p0&0x80U)>>7U;
    Check_Temp.OTCOM_u8p0  = (Check_Register.address_0x24_u8p0&0x10U)>>4U;
    Check_Temp.OTLVBK_u8p0 = (Check_Register.address_0x24_u8p0&0x08U)>>3U;
    Check_Temp.OTUC_u8p0   = (Check_Register.address_0x24_u8p0&0x02U)>>1U;
    Check_Temp.OTPREG_u8p0 = (Check_Register.address_0x24_u8p0&0x01U)    ;

    //Pmic_WriteRegister(0x24,0xFF);
}

/* ================================================================
 *  函数名称:   OVER_TEMPERATURE_WARNING_CheckDiag
 *
 *  函数描述:   过温警告结果诊断
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void OVER_TEMPERATURE_WARNING_CheckDiag(void)
{
    Pmic_ReadRegister(0x25U,&Check_Register.address_0x25_u8p0);

    Check_Temp_Warning.OTWR_u8p0      = (Check_Register.address_0x25_u8p0&0x20U)>>5U;
    Check_Temp_Warning.OTWCOM_u8p0    = (Check_Register.address_0x25_u8p0&0x10U)>>4U;
    Check_Temp_Warning.OTWLVBK_u8p0   = (Check_Register.address_0x25_u8p0&0x08U)>>3U;
    Check_Temp_Warning.OTWSTDBY_u8p0  = (Check_Register.address_0x25_u8p0&0x04U)>>2U;
    Check_Temp_Warning.OTWUC_u8p0     = (Check_Register.address_0x25_u8p0&0x02U)>>1U;
    Check_Temp_Warning.OTWPREG_u8p0   = (Check_Register.address_0x25_u8p0&0x01U)    ;

    //Pmic_WriteRegister(0x25,0xFF);
}

/* ================================================================
 *  函数名称:   SPI_CheckDiag
 *
 *  函数描述:   SPI结果诊断
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void SPI_CheckDiag(void)
{
    Pmic_ReadRegister(0x1FU,&Check_Register.address_0x1F_u8p0);

    Lock_State_u8p0 = (Check_Register.address_0x1F_u8p0&0x10U)>>4U;     //受保护寄存器解锁或锁定故障
    if(Check_Register.address_0x1F_u8p0&0x08U)
    {
        Spi_State_Timeout_cnt_u8p0++;
        if(Spi_State_Timeout_cnt_u8p0 > 2U)
        {
            Spi_State_u8p0 = SPI_STATE_TIMEOUT;
        }
        Pmic_WriteRegister(0x1FU,0xFFU);
    }
    else if(Check_Register.address_0x1F_u8p0&0x02U)
    {
        Spi_State_Datafail_cnt_u8p0++;
        if(Spi_State_Datafail_cnt_u8p0 > 2U)
        {
            Spi_State_u8p0 = SPI_STATE_DATAFAIL;
        }
        Pmic_WriteRegister(0x1FU,0xFFU);
    }
    else if(Check_Register.address_0x1F_u8p0&0x01U)
    {
        Spi_State_Parityfail_cnt_u8p0++;
        if(Spi_State_Parityfail_cnt_u8p0 > 2U)
        {
            Spi_State_u8p0 = SPI_STATE_PARITYFAIL;
        }
        Pmic_WriteRegister(0x1FU,0xFFU);
    }
    else 
    {
        Spi_State_Datafail_cnt_u8p0 = 0;
        Spi_State_Parityfail_cnt_u8p0 = 0;
        Spi_State_Timeout_cnt_u8p0 = 0;
        Spi_State_u8p0 = SPI_STATE_OK;
    }

    //Pmic_WriteRegister(0x1F,0xFF);
}

/* ================================================================
 *  函数名称:   Pmic_CheckDiag_Readdata
 *
 *  函数描述:   PMIC诊断数据获取
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */

void Pmic_CheckDiag_Readdata(void)
{
    Pmic_ReadRegister(0x1AU,&Check_Register.address_0x1A_u8p0);
    Pmic_ReadRegister(0x1BU,&Check_Register.address_0x1B_u8p0);
    Pmic_ReadRegister(0x1CU,&Check_Register.address_0x1C_u8p0);
    Pmic_ReadRegister(0x1DU,&Check_Register.address_0x1D_u8p0);
    Pmic_ReadRegister(0x1EU,&Check_Register.address_0x1E_u8p0);
    Pmic_ReadRegister(0x1FU,&Check_Register.address_0x1F_u8p0);
    Pmic_ReadRegister(0x20U,&Check_Register.address_0x20_u8p0);
    Pmic_ReadRegister(0x21U,&Check_Register.address_0x21_u8p0);
    Pmic_ReadRegister(0x22U,&Check_Register.address_0x22_u8p0);
    Pmic_ReadRegister(0x23U,&Check_Register.address_0x23_u8p0);
    Pmic_ReadRegister(0x24U,&Check_Register.address_0x24_u8p0);
    Pmic_ReadRegister(0x25U,&Check_Register.address_0x25_u8p0);
    Pmic_ReadRegister(0x2EU,&Check_Register.address_0x2E_u8p0);
    Pmic_ReadRegister(0x2FU,&Check_Register.address_0x2F_u8p0);
    Pmic_ReadRegister(0x30U,&Check_Register.address_0x30_u8p0);
}

/* ================================================================
 *  函数名称:   Pmic_CheckDiag
 *
 *  函数描述:   PMIC系统整体诊断
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Pmic_CheckDiag(void)
{

    Pmic_CheckDiag_Readdata();                                          //读取诊断寄存器数据

    // if(Check_Byself_Result_u8p0 == ABIST_STATE_FAIL)                    //自检失败
    // {
    //     ABIST_CheckDiag();
    // }

    if((Check_Register.address_0x1C_u8p0&0x08U) == 0x08U)              //电压输出故障，检测寄存器0x20(短路),0x21(过压),0x22(欠压),0x23
    {
        VOUT_CheckDiag();
    }

    if((Check_Register.address_0x1A_u8p0&0x02U) == 0x02U)              //过温故障，检测寄存器0x24
    {
        OVER_TEMPERATURE_CheckDiag();
    }

    if((Check_Register.address_0x1C_u8p0&0x10U) == 0x10U)               //过温警告,检测寄存器0x25
    {
        OVER_TEMPERATURE_WARNING_CheckDiag();
    }

    if((Check_Register.address_0x1C_u8p0&0x04U) == 0x04U)               //SPI故障,检测寄存器0x1F
    {
        SPI_CheckDiag();
    }

    INVSE_State_u8p0 = Check_Register.address_0x1A_u8p0&0x01U;              //内部电压选择故障
    INIT_State_u8p0  = ((Check_Register.address_0x1A_u8p0&0x80U)>>7U) + ((Check_Register.address_0x1B_u8p0&0x80U)>>6U)
                  + ((Check_Register.address_0x1B_u8p0&0x40U)>>4U);          //初始化故障 
    ERR_State_u8p0 = (Check_Register.address_0x1B_u8p0&0x20U)>>5U;           //ERR故障
    WWD_State_u8p0 = (Check_Register.address_0x1B_u8p0&0x08U)>>3U;           //WWD故障
    VMON_State_u8p0 = (Check_Register.address_0x1B_u8p0&0x04U)>>2U;          //电压检测器故障,若发生会导致进INIT
    INTMISS_State_u8p0 = (Check_Register.address_0x1C_u8p0&0x80U)>>7U;       //中断发生未及时服务

    // Pmic_WriteRegister(0x1A,0xFF);
    // Pmic_WriteRegister(0x1B,0xFF);
    // Pmic_WriteRegister(0x1C,0xFF);
}

/* ================================================================
 *  函数名称:   Go_to_test
 *
 *  函数描述:   进入测试模式
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Go_to_test(void)
{
    Unlock_Protect_Register();
    Pmic_WriteRegister(0x05U,0x00U);                             //关闭ERROR
    Pmic_WriteRegister(0x06U,0x90U);                             //关闭窗口看门狗
    Lock_Protect_Register();
    Go_to_NORMAL();
    EN_Refresh_Window_Watchdog_u8p0 = 0U;
}

/* ================================================================
 *  函数名称:   Pmic_Init
 *
 *  函数描述:   PMIC系统初始化（旧实现，保留备查）
 *
 * ================================================================ */
#if 0
void Pmic_Init(void)
{
    uint8 Pmic_Init_Return_u8p0 = PMIC_PENDING;

    Register_Init();

    Dio_WriteChannel(DioConf_DioChannel_PMIC_DEBUG, 0U);        //PROG拉低
    Dio_WriteChannel(DioConf_DioChannel_VCTRL_MCU, 0U);         //WAKE拉低

    Pmic_WriteRegister(0x15U,0xF8U);
    Pmic_WriteRegister(0x16U,0x07U);  

    if(Dio_ReadChannel(DioConf_DioChannel_IGN_FB_MCU) == 1U)
    {
        Go_to_NORMAL();                                        //进入NORMAL                                             
        Go_to_STANDBY();                                       //进入STANDBY 
    }       

    EN_Refresh_Window_Watchdog_u8p0 = 0U;                             //关闭喂狗

    //return Pmic_Init_Return_u8p0;

}
#endif

/* ================================================================
 *  内部辅助：完成PMIC寄存器配置、引脚初值与输出使能（不发起状态切换）
 * ================================================================ */
static void Pmic_ConfigHardware(void)
{
    Register_Init();

    Dio_WriteChannel(DioConf_DioChannel_PMIC_DEBUG, 0U);        /* PROG拉低，正常工作模式 */
    Dio_WriteChannel(DioConf_DioChannel_VCTRL_MCU, 0U);         /* WAKE拉低 */

    Pmic_WriteRegister(0x15U,0xF8U);                            /* 各输出使能，STATEREQ=NONE */
    Pmic_WriteRegister(0x16U,0x07U);                            /* 反相数据 */

    EN_Refresh_Window_Watchdog_u8p0 = 0U;                       /* 初始化阶段不软件喂狗 */
}

/* ================================================================
 *  函数名称:   Pmic_EarlyInit
 *
 *  函数描述:   上电早期初始化（由EcuM_AL_DriverInitBswM调用）
 *              在PMIC上电默认的INIT定时器(典型600ms)内尽早完成寄存器配置、
 *              关闭ERR引脚监控(ERREN=0)与窗口看门狗(WWDEN=0)，
 *              并设置PROG/WAKE引脚初始电平；不在此处做电源状态切换。
 *
 *  输入变量:   无
 *  输出变量:   无
 *  返回值  :   无
 *
 * ================================================================ */
void Pmic_EarlyInit(void)
{
    Pmic_ConfigHardware();
}

/* ================================================================
 *  函数名称:   Pmic_CfgInit
 *
 *  函数描述:   PMIC配置初始化服务（供状态机调用）
 *              Step0: 写入完整配置并等待保护寄存器配置生效(>60us)
 *              Step1: 回读受保护配置状态，确认ERR监控/WWD均已关闭
 *              返回 PMIC_OK / PMIC_PENDING / PMIC_NOT_OK
 *
 * ================================================================ */
static uint8 Pmic_CfgInitSeqStep_u8p0 = 0U;

uint8 Pmic_CfgInit(void)
{
    uint8 Pmic_CfgInit_Return_u8p0 = PMIC_PENDING;
    uint8 Rsyspcfg1_u8p0 = 0xFFU;
    uint8 Rwwdcfg0_u8p0 = 0xFFU;

    if (Pmic_CfgInitSeqStep_u8p0 == 0U)
    {
        Pmic_ConfigHardware();
        Pmic_CfgInitSeqStep_u8p0 = 1U;
        Pmic_CfgInit_Return_u8p0 = PMIC_PENDING;
    }
    else if (Pmic_CfgInitSeqStep_u8p0 == 1U)
    {
        /* 调用方需保证两次调用间隔 >60us（状态机周期任务） */
        Pmic_ReadRegister(CPDDPMIC_REG_RSYSPCFG1_r,&Rsyspcfg1_u8p0);
        Pmic_ReadRegister(CPDDPMIC_REG_RWDCFG0_r,&Rwwdcfg0_u8p0);

        if ((Rsyspcfg1_u8p0 == 0x00U) && (Rwwdcfg0_u8p0 == 0x90U))
        {
            Pmic_CfgInitSeqStep_u8p0 = 2U;
            Pmic_CfgInit_Return_u8p0 = PMIC_OK;
        }
        else
        {
            Pmic_CfgInitSeqStep_u8p0 = 0U;
            Pmic_CfgInit_Return_u8p0 = PMIC_NOT_OK;
        }
    }
    else
    {
        Pmic_CfgInit_Return_u8p0 = PMIC_OK;
    }

    return Pmic_CfgInit_Return_u8p0;
}

/* ================================================================
 *  函数名称:   Pmic_CheckSelfTest
 *  函数描述:   PMIC ABIST自检服务（供状态机调用）
 * ================================================================ */
uint8 Pmic_CheckSelfTest(void)
{
    return Check_Byself();
}

/* ================================================================
 *  函数名称:   Pmic_ClearFault
 *  函数描述:   清除PMIC故障/诊断标志服务（供状态机调用）
 * ================================================================ */
uint8 Pmic_ClearFault(void)
{
    return Clear_ABIST();
}

/* ================================================================
 *  函数名称:   Pmic_InitVal
 *  函数描述:   PMIC软件全局变量与状态初始化服务（供状态机调用）
 * ================================================================ */
void Pmic_InitVal(void)
{
    Pmic_Initval();
    Pmic_CfgInitSeqStep_u8p0 = 0U;
}

/* ================================================================
 *  函数名称:   Pmic_SetNormalMode
 *  函数描述:   INIT→NORMAL状态切换服务（供状态机调用）
 * ================================================================ */
uint8 Pmic_SetNormalMode(void)
{
    return Pmic_Work();
}

/* ================================================================
 *  函数名称:   Pmic_Initval
 *
 *  函数描述:   PMIC全局变量初始化
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Pmic_Initval(void)
{
    EN_Refresh_Window_Watchdog_u8p0 = 0U;                                                                 
    EN_ON_Once_u8p0 = 1U;                                                                            
    Spi_Rdata_u16p0 = 0U;                                                                   
    Sys_State_u8p0 = 0x00U;
    Spi_State_u8p0 = SPI_STATE_OK;
    Spi_State_Datafail_cnt_u8p0 = 0;
    Spi_State_Parityfail_cnt_u8p0 = 0;
    Spi_State_Timeout_cnt_u8p0 = 0;
    INIT_State_u8p0 = INIT_STATE_OK;
    Check_Register.address_0x1A_u8p0 = 0x00U;
    Check_Register.address_0x1B_u8p0 = 0x00U;
    Check_Register.address_0x1C_u8p0 = 0x00U;
    Check_Register.address_0x1D_u8p0 = 0x00U;
    Check_Register.address_0x1E_u8p0 = 0x00U;
    Check_Register.address_0x1F_u8p0 = 0x00U;
    Check_Register.address_0x20_u8p0 = 0x00U;
    Check_Register.address_0x21_u8p0 = 0x00U;
    Check_Register.address_0x22_u8p0 = 0x00U;
    Check_Register.address_0x23_u8p0 = 0x00U;
    Check_Register.address_0x24_u8p0 = 0x00U;
    Check_Register.address_0x25_u8p0 = 0x00U;
    Check_Register.address_0x2E_u8p0 = 0x00U;
    Check_Register.address_0x2F_u8p0 = 0x00U;
    Check_Register.address_0x30_u8p0 = 0x00U;
    Check_Output.VT2_u8p0 = 0x00U;
    Check_Output.VT1_u8p0 = 0x00U;
    Check_Output.VR_u8p0 = 0x00U;
    Check_Output.VCO_u8p0 = 0x00U;
    Check_Output.VMON_u8p0 = 0x00U;
    Check_Output.VSTBY_u8p0 = 0x00U;
    Check_Output.VUC_u8p0 = 0x00U;
    Check_Output.VPRE_u8p0 = 0x00U;
    Check_Output.VBG12_u8p0 = 0x00U;
    Check_Output.VLVBK_u8p0 = 0x00U;
    Check_Output.VBAT_u8p0 = 0x00U;
    Check_ABIST.VT2_u8p0 = 0x00U;
    Check_ABIST.VT1_u8p0 = 0x00U;
    Check_ABIST.VR_u8p0 = 0x00U;
    Check_ABIST.VCO_u8p0 = 0x00U;
    Check_ABIST.VMON_u8p0 = 0x00U;
    Check_ABIST.VSTBY_u8p0 = 0x00U;
    Check_ABIST.VUC_u8p0 = 0x00U;
    Check_ABIST.VPRE_u8p0 = 0x00U;
    Check_ABIST.VBG12_u8p0 = 0x00U;
    Check_ABIST.VLVBK_u8p0 = 0x00U;
    Check_ABIST.VBAT_u8p0 = 0x00U;
    Check_Temp.OTMON_u8p0 = 0x00U;
    Check_Temp.OTCOM_u8p0 = 0x00U;
    Check_Temp.OTLVBK_u8p0 = 0x00U;
    Check_Temp.OTUC_u8p0 = 0x00U;
    Check_Temp.OTPREG_u8p0 = 0x00U;
    INVSE_State_u8p0 = INVSE_STATE_OK;                          
    ERR_State_u8p0 = ERR_STATE_OK;                          
    WWD_State_u8p0 = WWD_STATE_OK;                             
    VMON_State_u8p0 = VMON_STATE_OK;                            
    INTMISS_State_u8p0 = INTMISS_STATE_OK; 
    Check_Temp_Warning.OTWR_u8p0 = 0x00U;
    Check_Temp_Warning.OTWCOM_u8p0 = 0x00U;
    Check_Temp_Warning.OTWLVBK_u8p0 = 0x00U;
    Check_Temp_Warning.OTWSTDBY_u8p0 = 0x00U;
    Check_Temp_Warning.OTWUC_u8p0 = 0x00U;
    Check_Temp_Warning.OTWPREG_u8p0 = 0x00U;
    IBIAS_State_u8p0 = IBIAS_STATE_OK;                           
    IBIAS_ABIST_State_u8p0 = IBIAS_STATE_OK;                   
    Lock_State_u8p0 = LOCK_STATE_OK;                           
    VINT_ABIST_State_u8p0 = VINT_STATE_OK;
    Check_Byself_Result_u8p0 = 0U;
    ABIST_State_u8p0 = ABIST_STATE_START;
    ABIST_Result_u8p0 = PMIC_PENDING;
    ABIST_Result_Safe_u8p0 = 0U;
    Check_Register_Safe.address_0x1A_u8p0 = 0U;
    Check_Register_Safe.address_0x1B_u8p0 = 0U;
    Check_Register_Safe.address_0x1C_u8p0 = 0U;
    Check_Register_Safe.address_0x21_u8p0 = 0U;
    Check_Register_Safe.address_0x22_u8p0 = 0U;
    Check_Register_Safe.address_0x23_u8p0 = 0U; 
    ABIST_Result_Int_u8p0 = 0U;
    Check_Register_Int.address_0x1A_u8p0 = 0U;
    Check_Register_Int.address_0x1B_u8p0 = 0U;
    Check_Register_Int.address_0x1C_u8p0 = 0U;
    Check_Register_Int.address_0x21_u8p0 = 0U;
    Check_Register_Int.address_0x22_u8p0 = 0U;
    Check_Register_Int.address_0x23_u8p0 = 0U;          
}

/* ================================================================
 *  函数名称:   Pmic_Work
 *
 *  函数描述:   PMIC系统正常工作，按步骤完成INIT→NORMAL切换：
 *              1) 关闭ERR引脚监控，配置WWD为SPI触发模式并等待配置生效(>60us)
 *              2) 通过WWDSCMD(0x17)完成一次合法窗口看门狗服务
 *              3) 等待>60us后按DEVCTRL(0x15)->DEVCTRLN(0x16)顺序发Go to NORMAL
 *              4) 轮询DEVSTAT进入NORMAL后，配置运行态WWD(WDI引脚触发)并使能喂狗
 *
 *  输入变量:   无
 *
 *  输出变量:   无
 *
 *  返回值  :   PMIC_OK / PMIC_PENDING / PMIC_NOT_OK
 *
 * ================================================================ */
uint8 Pmic_Work(void)
{
    uint8 Pmic_Work_Return_u8p0 = PMIC_PENDING;
    uint8 WwdCmd_u8p0 = 0U;
    static uint8 Pmic_WorkSeqStep = 0U;

    if(EN_ON_Once_u8p0 == 1U)
    {
        Pmic_WorkSeqStep = 1U;

        /* Step1: 关闭 ERR 引脚监控(ERREN=0)；WWD 先配置为 SPI 触发模式并给足窗口，
           用于在 INIT 状态内完成一次合法喂狗，满足 INIT→NORMAL 的前提条件 */
        Unlock_Protect_Register();
        Pmic_WriteRegister(0x05U,0x00U);   /* SYSPCFG1: bit3 ERREN=0 (ERR monitor off) */
        Pmic_WriteRegister(0x06U,0x9BU);   /* WDCFG0: WWDEN=1,FWDEN=0,WWDTSEL=1(SPI),WDCYC=1(1ms) */
        Pmic_WriteRegister(0x07U,0x09U);   /* WDCFG1: WDCYCDIV=0,WDSPLEN=0,FWDETHR=9 */
        Pmic_WriteRegister(0x09U,0x00U);   /* WWDCFG0: CW=0 -> TMIN=50 cycles=50ms */
        Pmic_WriteRegister(0x0AU,0x1FU);   /* WWDCFG1: OW=31 -> TMARGIN=1600 cycles=1.6s */
        Lock_Protect_Register();
        EN_Refresh_Window_Watchdog_u8p0 = 0U;
        EN_ON_Once_u8p0 = 0U;
    }
    else
    {
        Pmic_WorkSeqStep++;

        if (Pmic_WorkSeqStep == 2U)
        {
            /* Step2: LOCK 后已过 2ms(>60us 配置生效时间)，用 SPI 方式喂一次窗口看门狗 */
            Pmic_ReadRegister(0x17U,&WwdCmd_u8p0);
            Pmic_WriteRegister(0x17U, (uint8)(((~(WwdCmd_u8p0>>7U)) & 0x01U)));
            Pmic_Work_Return_u8p0 = PMIC_PENDING;
        }
        else if (Pmic_WorkSeqStep == 3U)
        {
            /* Step3: 喂狗后已过 2ms(>60us)，按手册要求先 DEVCTRL(0x15) 后紧接反相的 DEVCTRLN(0x16) */
            Go_to_NORMAL();
            Pmic_Work_Return_u8p0 = PMIC_PENDING;
        }
        else
        {
            Pmic_ReadRegister(0x27U,&Sys_State_u8p0);

            if ((Sys_State_u8p0 & 0x07U) == 0x02U)
            {
                /* 已进入 NORMAL：配置窗口看门狗为运行态(WDI 引脚触发)并使能喂狗
                   WDCFG0=0x99: WWDEN=1,FWDEN=0,WWDTSEL=0(WDI pin),WDCYC=1(1ms tick)
                   WDCFG1=0x09: WDCYCDIV=0,WDSPLEN=0,FWDETHR=9
                   WWDCFG0=0x00: TMIN=50 cycles=50ms
                   WWDCFG1=0x03: TMARGIN=200 cycles=200ms
                   SYSPCFG1 保持 ERREN=0(ERR监控关闭)，避免无 ERR 信号触发故障 */
                Unlock_Protect_Register();
                Pmic_WriteRegister(0x05U,0x00U);
                /* 调试期：WDCFG0=0x90 关闭窗口看门狗(WWDEN=0)，避免调试器 Halt 时被 PMIC 复位；
                   量产必须恢复为 0x99(WWDEN=1) 且 EN_Refresh_Window_Watchdog_u8p0 = 1 */
                Pmic_WriteRegister(0x06U,0x90U);
                Pmic_WriteRegister(0x07U,0x09U);
                Pmic_WriteRegister(0x09U,0x00U);
                Pmic_WriteRegister(0x0AU,0x03U);
                Lock_Protect_Register();
                EN_Refresh_Window_Watchdog_u8p0 = 0U;
                Pmic_Work_Return_u8p0 = PMIC_OK;
            }
            else if (Pmic_WorkSeqStep >= 100U)
            {
                /* 约 200ms 内仍未进入 NORMAL，判定失败 */
                Pmic_Work_Return_u8p0 = PMIC_NOT_OK;
            }
            else
            {
                Pmic_Work_Return_u8p0 = PMIC_PENDING;
            }
        }
    }

    return Pmic_Work_Return_u8p0;
}

/* ================================================================
 *  函数名称:   PmiC_Off
 *
 *  函数描述:   PMIC系统下电
 *
 *  输入变量:   无
 *
 *  输出变量:   无  
 *
 *  返回值  :   无
 *
 * ================================================================ */
void Pmic_Off(void)
{
    Dio_WriteChannel(DioConf_DioChannel_VCTRL_MCU, 0U);

    Pmic_ReadRegister(0x27U,&Sys_State_u8p0);

    EN_ON_Once_u8p0 = 1;

    Unlock_Protect_Register();
    Pmic_WriteRegister(0x05U,0x00U);                          //关闭ERROR
    Pmic_WriteRegister(0x06U,0x90U);                          //关闭看门狗
    Lock_Protect_Register();

    EN_Refresh_Window_Watchdog_u8p0 = 0U;

    //Clear_ABIST();

    if((Sys_State_u8p0&0x07) == 0x2U)
    {
        Go_to_STANDBY();
    }
    else if((Sys_State_u8p0&0x07) == 0x01U)
    {
        Go_to_NORMAL();
        Go_to_STANDBY();
    }
    else 
    {
        Go_to_STANDBY();
    }

}

uint8 wwd_state = 0U;
uint8 flag = 0U;
uint8 flag1 = 1U;

void Pmic_Test(void)
{
    Pmic_CheckDiag_Readdata();
    Pmic_ReadRegister(0x27U,&Sys_State_u8p0);
    if(flag1)
    {
        Go_to_NORMAL();
        flag1 = 0U;
    }

    if(Dio_ReadChannel(DioConf_DioChannel_IGN_FB_MCU) == 1U)     //进STANDBY
    {
        EN_ON_Once_u8p0 = 1U;
        Pmic_Off();
    }
    else                                                        //正常工作模式
    {
        Pmic_Work();
        EN_ON_Once_u8p0 = 0U;
    }

    if(flag)
    {
        Clear_ABIST();
        Check_Byself();
        flag = 0U;
    }

    if(wwd_state == 1U)
    {
        Clear_ABIST();
        wwd_state = 0U;
    }

    //Go_to_test();

    // Pmic_ReadRegister(0x1B,&wwd_state);
    // if(flag)
    // {
    //     Pmic_WriteRegister(0x1B,0xFF);
    //     flag = 0;
    // }
    
}
