/*******************************************************************************
**                                                                            **
**  FILENAME    : Dio_Api.c                                                   **
**                                                                            **
**  Created on  :                                                             **
**  Author      :                                                             **
**  Vendor      :                                                             **
**  DESCRIPTION :                                                             **
**                                                                            **
**  SPECIFICATION(S) :                                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "Dio_Api.h"
#include "Dio_Api_Cfg.h"

/*******************************************************************************
**                       Function Definitions                                **
*******************************************************************************/

/* DriverOut */
Std_ReturnType Dio_Api_DisableDriverOut(void)
{
    Std_ReturnType ret = E_NOT_OK;

    Dio_WriteChannel(DioConf_DioChannel_DRIVEROUT_MCU, DIO_DISABLE_DRIVER_OUT_LEVEL);
    if(Dio_ReadChannel(DioConf_DioChannel_DRIVEROUT_MCU) == DIO_DISABLE_DRIVER_OUT_LEVEL)
    {
        ret = E_OK;
    }

    return ret;
}

Std_ReturnType Dio_Api_EnableDriverOut(void)
{
    Std_ReturnType ret = E_NOT_OK;

    Dio_WriteChannel(DioConf_DioChannel_DRIVEROUT_MCU, DIO_ENABLE_DRIVER_OUT_LEVEL);
    if(Dio_ReadChannel(DioConf_DioChannel_DRIVEROUT_MCU) == DIO_ENABLE_DRIVER_OUT_LEVEL)
    {
        ret = E_OK;
    }

    return ret;
}

/* DriverSleep */
Std_ReturnType Dio_Api_DisableDriverSleep(void)
{
    Std_ReturnType ret = E_NOT_OK;

    Dio_WriteChannel(DioConf_DioChannel_DRIVER_SLEEP, DIO_DISABLE_DRIVER_SLEEP_LEVEL);
    if(Dio_ReadChannel(DioConf_DioChannel_DRIVER_SLEEP) == DIO_DISABLE_DRIVER_SLEEP_LEVEL)
    {
        ret = E_OK;
    }

    return ret;
}

Std_ReturnType Dio_Api_EnableDriverSleep(void)
{
    Std_ReturnType ret = E_NOT_OK;

    Dio_WriteChannel(DioConf_DioChannel_DRIVER_SLEEP, DIO_ENABLE_DRIVER_SLEEP_LEVEL);
    if(Dio_ReadChannel(DioConf_DioChannel_DRIVER_SLEEP) == DIO_ENABLE_DRIVER_SLEEP_LEVEL)
    {
        ret = E_OK;
    }

    return ret;
}

/* EmergencyStop */
/* 没有外部急停输入
Std_ReturnType Dio_Api_DisableEmergencyStop(void)
{
    Std_ReturnType ret = E_NOT_OK;

    ret = E_OK;
    return ret;
}

Std_ReturnType Dio_Api_EnableEmergencyStop(void)
{
    Std_ReturnType ret = E_NOT_OK;

    ret = E_OK;
    return ret;
}
*/

/* MCU_nERROR */
/* MCU_nERROR(PTB13) 配置为 FCSMU_PIN1输出方波
Std_ReturnType Dio_Api_DisableMCUnERROR(void)
{
    Std_ReturnType ret = E_NOT_OK;

    Dio_WriteChannel(DioConf_DioChannel_MCU_nERROR, DIO_DISABLE_MCU_NERROR_LEVEL);
    if(Dio_ReadChannel(DioConf_DioChannel_MCU_nERROR) == DIO_DISABLE_MCU_NERROR_LEVEL)
    {
        ret = E_OK;
    }

    return ret;
}

Std_ReturnType Dio_Api_EnableMCUnERROR(void)
{
    Std_ReturnType ret = E_NOT_OK;

    Dio_WriteChannel(DioConf_DioChannel_MCU_nERROR, DIO_ENABLE_MCU_NERROR_LEVEL);
    if(Dio_ReadChannel(DioConf_DioChannel_MCU_nERROR) == DIO_ENABLE_MCU_NERROR_LEVEL)
    {
        ret = E_OK;
    }

    return ret;
}
*/

/* VCTRL_MCU */
Std_ReturnType Dio_Api_DisableVctrl(void)
{
    Std_ReturnType ret = E_NOT_OK;

    Dio_WriteChannel(DioConf_DioChannel_VCTRL_MCU, DIO_DISABLE_VCTRL_MCU_LEVEL);
    if(Dio_ReadChannel(DioConf_DioChannel_VCTRL_MCU) == DIO_DISABLE_VCTRL_MCU_LEVEL)
    {
        ret = E_OK;
    }

    return ret;
}

Std_ReturnType Dio_Api_EnableVctrl(void)
{
    Std_ReturnType ret = E_NOT_OK;

    Dio_WriteChannel(DioConf_DioChannel_VCTRL_MCU, DIO_ENABLE_VCTRL_MCU_LEVEL);
    if(Dio_ReadChannel(DioConf_DioChannel_VCTRL_MCU) == DIO_ENABLE_VCTRL_MCU_LEVEL)
    {
        ret = E_OK;
    }

    return ret;
}

/* PMIC_DEBUG */
Std_ReturnType Dio_Api_DisablePmicDebug(void)
{
    Std_ReturnType ret = E_NOT_OK;

    Dio_WriteChannel(DioConf_DioChannel_PMIC_DEBUG, DIO_DISABLE_PMIC_DEBUG_LEVEL);
    if(Dio_ReadChannel(DioConf_DioChannel_PMIC_DEBUG) == DIO_DISABLE_PMIC_DEBUG_LEVEL)
    {
        ret = E_OK;
    }

    return ret;
}

Std_ReturnType Dio_Api_EnablePmicDebug(void)
{
    Std_ReturnType ret = E_NOT_OK;

    Dio_WriteChannel(DioConf_DioChannel_PMIC_DEBUG, DIO_ENABLE_PMIC_DEBUG_LEVEL);
    if(Dio_ReadChannel(DioConf_DioChannel_PMIC_DEBUG) == DIO_ENABLE_PMIC_DEBUG_LEVEL)
    {
        ret = E_OK;
    }

    return ret;
}

/* MCU_WDTIN */
Std_ReturnType Dio_Api_FlipWdtIn(void)
{
    Std_ReturnType ret = E_NOT_OK;
    Dio_LevelType LevelBefore = Dio_ReadChannel(DioConf_DioChannel_MCU_WDTIN);
    Dio_LevelType LevelAfter  = Dio_FlipChannel(DioConf_DioChannel_MCU_WDTIN);

    if (LevelBefore != LevelAfter)
    {
        ret = E_OK;
    }

    return ret;
}

/* Driver_FAULTn */
/* Driver_FAULTn (PTE14)配置为FTU_FLT0 不是GPIO口
Dio_LevelType Dio_Api_GetDriverFaultSt(void)
{
    return Dio_ReadChannel(DioConf_DioChannel_DRIVER_FAULTn);
}
*/

/* IGN_FB_MCU */
Dio_LevelType Dio_Api_GetIGNSt(void)
{
    return Dio_ReadChannel(DioConf_DioChannel_IGN_FB_MCU);
}

/* PMIC_SAFE_OUT */
Dio_LevelType Dio_Api_GetPMICSafeOutSt(void)
{
    return Dio_ReadChannel(DioConf_DioChannel_PMIC_SAFE_OUT);
}

/* PMIC_DIAG */
Dio_LevelType Dio_Api_GetPmicDiag(void)
{
    return Dio_ReadChannel(DioConf_DioChannel_PMIC_DIAG);
}

