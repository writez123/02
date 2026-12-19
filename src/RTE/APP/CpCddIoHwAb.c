/**
 * COPYRIGHT
 * ---------------------------------------------------------------------------------------------------------------------
 * Copyright (c) iSOFT INFRASTRUCTURE SOFTWARE CO., LTD. This software is proprietary to
 * iSOFT INFRASTRUCTURE SOFTWARE CO., LTD., and all rights are reserved by iSOFT INFRASTRUCTURE SOFTWARE CO., LTD.
 * Without the express written permission of the company, no organization or individual may copy, install, trial,
 * distribute, or reverse engineer this software. For terms of use and further details, please refer to the End User
 * License Agreement (EULA) or contact us business@i-soft.com.cn for more assistance.
 *
 * This file contains code from iSoft, which is licensed under the LGPL-2.1. However, due to a special exception,
 * you are not required to comply with the provisions of section 6a of LGPL-2.1. Specifically, you may distribute
 * your software, including this file, under terms of your choice, including proprietary licenses, without needing to
 * provide the source code or object code as specified in section 6a. For more details, please refer to the project's
 * LICENSE and EXCEPTION files and the specific exception statement.
 * ---------------------------------------------------------------------------------------------------------------------
 * FILE DESCRIPTION
 * ---------------------------------------------------------------------------------------------------------------------
 * @MCU               : FC7240F2MDS
 * @file              : CpCddIoHwAb.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpCddIoHwAb implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpCddIoHwAb.h"
/* Start of user include file section */
#include "Dio_Api.h"
#include "Adc_Api.h"
#include "Temp_Api.h"
/* End of user include file section */

/********************************************************************************
* Function Name: IoHwAb_GetIgSt
*
* Description :Ignition Feedback Receiver.
*
* Inputs :void
*
* Outputs : void
*
* In&Outputs : void
*
* Return :uint8
*
********************************************************************************/
static uint8 IoHwAb_Get_IgSt(void)
{
	uint8 IoHwAb_Get_IgSt_Status_u08p0 = 0;

	/*Reading IO pin levels */
	IoHwAb_Get_IgSt_Status_u08p0 = Dio_ReadChannel(DioConf_DioChannel_IGN_FB_MCU);

	return IoHwAb_Get_IgSt_Status_u08p0;
}



#define PpIoHwAbServer_IoHwAb_DisableDriverOut_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_DisableDriverOut
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpIoHwAbServer_IoHwAb_DisableDriverOut(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpIoHwAbServer_IoHwAb_DisableDriverOut_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_DisableEmergencyStop_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_DisableEmergencyStop
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpIoHwAbServer_IoHwAb_DisableEmergencyStop(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpIoHwAbServer_IoHwAb_DisableEmergencyStop_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_DisableMCUnERROR_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_DisableMCUnERROR
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpIoHwAbServer_IoHwAb_DisableMCUnERROR(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpIoHwAbServer_IoHwAb_DisableMCUnERROR_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_DisableVctrl_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_DisableVctrl
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpIoHwAbServer_IoHwAb_DisableVctrl(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    //Dio_WriteChannel(DioConf_DioChannel_VCTRL_MCU, 0U);

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpIoHwAbServer_IoHwAb_DisableVctrl_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_EnableDriverOut_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_EnableDriverOut
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpIoHwAbServer_IoHwAb_EnableDriverOut(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpIoHwAbServer_IoHwAb_EnableDriverOut_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_EnableEmergencyStop_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_EnableEmergencyStop
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpIoHwAbServer_IoHwAb_EnableEmergencyStop(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpIoHwAbServer_IoHwAb_EnableEmergencyStop_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_EnableMCUnERROR_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_EnableMCUnERROR
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpIoHwAbServer_IoHwAb_EnableMCUnERROR(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpIoHwAbServer_IoHwAb_EnableMCUnERROR_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_EnableVctrl_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_EnableVctrl
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpIoHwAbServer_IoHwAb_EnableVctrl(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/




    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpIoHwAbServer_IoHwAb_EnableVctrl_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_FlipWdtIn_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_FlipWdtIn
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpIoHwAbServer_IoHwAb_FlipWdtIn(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpIoHwAbServer_IoHwAb_FlipWdtIn_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_GetDriverFaultSt_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_GetDriverFaultSt
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *   - IoHwAb_HIGH    1U
 *   - IoHwAb_LOW    2U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpIoHwAbServer_IoHwAb_GetDriverFaultSt(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpIoHwAbServer_IoHwAb_GetDriverFaultSt_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_GetPmicDiagSt_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_GetPmicDiagSt
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *   - IoHwAb_HIGH    1U
 *   - IoHwAb_LOW    2U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpIoHwAbServer_IoHwAb_GetPmicDiagSt(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpIoHwAbServer_IoHwAb_GetPmicDiagSt_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_GetPmicFFnSt_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_GetPmicFFnSt
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *   - IoHwAb_HIGH    1U
 *   - IoHwAb_LOW    2U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpIoHwAbServer_IoHwAb_GetPmicFFnSt(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpIoHwAbServer_IoHwAb_GetPmicFFnSt_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_GetPoeSt_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_GetPoeSt
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *   - IoHwAb_HIGH    1U
 *   - IoHwAb_LOW    2U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpIoHwAbServer_IoHwAb_GetPoeSt(void)
{

    /* Local Data Declaration */
    Std_ReturnType retValue = RTE_E_OK;

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return retValue;
}


#define PpIoHwAbServer_IoHwAb_GetPoeSt_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define PpIoHwAbServer_IoHwAb_WriteWdtInLow_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpIoHwAbServer_IoHwAb_WriteWdtInLow
 *************************************************************************************************************************
 *
 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpIoHwAbServer_IoHwAb_WriteWdtInLow(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define PpIoHwAbServer_IoHwAb_WriteWdtInLow_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define RCtCddIoHwAb_10ms_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtCddIoHwAb_10ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 10ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10(uint16);
 *  Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_IgSt_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_McuPmsTemp_s16p3(sint16);
 *  Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_McuScuTemp_s16p3(sint16);
 *  Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_Mos1Temp_s16p3(sint16);
 *  Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_Mos2Temp_s16p3(sint16);
 *  Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10(uint16);

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_EnableCond_DemCondition_V9_V16_On3000ms_SetEnableCondition(Boolean);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_UNDERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUPMS_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUSCU_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS1_HARDWARE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS1_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS2_HARDWARE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_MOS2_TEMP_OVERTEMPERATURE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_OVERVOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_HARDWARE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_HIGH_VOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_BATVOLT_VBUS_LOW_VOLTAGE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_ECU_TEMP_HIGH_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUPMS_TEMP_UNDERTEMPERATURE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_MCUSCU_TEMP_UNDERTEMPERATURE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_UNKNOWN_ONE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_UNKNOWN_TWO_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_MainFunction();

*************************************************************************************************************************/

void RCtCddIoHwAb_10ms(void)
{

    /* Local Data Declaration */
    uint8 IoHwAb_Ig_u8p0 = 0;
    uint16 IoHwAb_BusVolt_u16p10 = 0;
    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/
    Adc_SW_Conversion(); //ADC软件触发转换一次
    IoHwAb_BusVolt_u16p10 = Adc_Api_GetBusVolt_u16p10();
    IoHwAb_Ig_u8p0 = IoHwAb_Get_IgSt();

    /* SR Write port by dataSendPoints */
    (void)Rte_Write_PpIoHwAbOutput_IoHwAb_IgSt_u8p0(IoHwAb_Ig_u8p0);

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtCddIoHwAb_10ms_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

#define RCtCddIoHwAb_2ms_START_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtCddIoHwAb_2ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 2ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpIoHwAbOutput_IoHwAb_SensorVolt_u16p10(uint16);

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_TORQUE_SENSORVOLT_ABNORMALITY_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_IOHWAB_TORQUE_SENSOR_HARDWARE_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

*************************************************************************************************************************/

void RCtCddIoHwAb_2ms(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/



    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtCddIoHwAb_2ms_STOP_SEC_CODE_DEFAULT
#include "CpCddIoHwAb_MemMap.h"

