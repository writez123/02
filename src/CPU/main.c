#include "Common_Cfg.h"
//#include "Mpu.h"
//#include "UART.h"
//#include "Mpu.h"
#include "Interrupt_manager.h"
#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
//#include "Eth.h"
//#include "EthTrcv.h"
//#include "Pwm.h"
#include "Gpt.h"
//#include "Wdg_174_Instance1.h"
//#include "Wdg_174_Instance2.h"
//#include "Adc.h"
//#include "Lin.h"
#include "Spi.h"
//#include "Icu.h"
//#include "Fls.h"
//#include "Fee.h"
#include "EcuM.h"

/************** global variables **************/


/************** extern function ***************/

/**************** main function ***************/

int main(void)
{
    boolean bReturnFlag = true;

    Mcu_Init(&Mcu_Config);
    Mcu_InitClock(McuConf_McuClockSettingConfig_MCU_Demo_FOSC40M);

    while (MCU_PLL_LOCKED != Mcu_GetPllStatus())
    {
    }
    Mcu_DistributePllClock();
    
    EcuM_Init();

    while (1)
    {
        ;
    }
    return 0;
}


