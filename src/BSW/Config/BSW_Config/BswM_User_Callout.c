/*******************************************************************************
**                                                                            **
** Copyright (C) iSOFT   (2016)                                               **
**                                                                            **
** All rights reserved.                                                       **
**                                                                            **
** This document contains proprietary information belonging to iSOFT.         **
** Passing on and copying of this document, and communication                 **
** of its contents is not permitted without prior written authorization.      **
**                                                                            **
********************************************************************************
**                                                                            **
**  FILENAME    : BswM_CallOut_Stub.c                                         **
**                                                                            **
**  Created on  :                                                             **
**  Author      :                                                             **
**  Vendor      :                                                             **
**  DESCRIPTION : BswM pre-compile configuration MACROs                       **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform R19-11                      **
**                                                                            **
*******************************************************************************/
#include "BswM_User_Callout.h"
#include "EcuM_Internal.h"
#include "BswM.h"
#include "Dio.h"
#include "CanNm.h"
#include "CpApStateMachine_Callout.h"
#include "SchM_Fee.h"
#include "SchM_NvM.h"
#include "string.h"
#include "WdgInterface.h"
#include "NvM_Distribute.h"

/* TC333 侧 NvMInit_Time 定义于 ASW/NvMBuffer/NvM_Distribute.h，DFGH01 无该模块，此处等价定义 */

uint32 NvMInit_TimeoutCounter = 0;
NvM_RequestResultType InitNvMReadAllStatus;
uint32 NVM_USE_InitTIME = 0;


#pragma section all "basebootversion" 
BaseBootSoftVersionTypes basebootSoftVersionStr;
#pragma section all restore

#pragma section all "bootversion" 
BootSoftVersionTypes bootSoftVersionStr;
#pragma section all restore

#pragma section all "appversion" 
AppSoftVersionTypes appSoftVersionStr;
#pragma section all restore


BootSoftVersionTypes* bootSoftVersionStr_Init = (BootSoftVersionTypes*)BL_SOFTVERSION;
BaseBootSoftVersionTypes* baseBootSoftVersionStr_Init = (BaseBootSoftVersionTypes*)BASE_BL_SOFTVERSION;

#pragma section all "AppSoftVersion" 
const AppSoftVersionTypes appSoftVersionStr_Init =
{
   "YJC501",
   "IMR01S ",
   "01",
   "03",
   "A   "
};
#pragma section all restore

static void Read_BootAndAppVersion()
{
	// memcpy(&appSoftVersionStr, &appSoftVersionStr_Init, sizeof(AppSoftVersionTypes));  
    // memcpy(&bootSoftVersionStr, bootSoftVersionStr_Init, sizeof(BootSoftVersionTypes));
	// memcpy(&basebootSoftVersionStr, baseBootSoftVersionStr_Init, sizeof(BaseBootSoftVersionTypes));
}

void GenericSwitch_CanSmBusOff_NoCom_CanChannel_0(void)
{
     BswM_RequestMode(240u, GENERIC_CANSMBUSOFF_NO_COM);
}

void GenericSwitch_CanSmBusOff_BusOffSilent_CanChannel_0(void)
{
    extern CONST(Com_TxModePeriodType, COM_CONST) Com_TxModeTruePeriod[COM_TX_MODE_TRUE_PERIOD_NUMBER + COM_TX_MODE_TRUE_MIXED_NOREPETITION_NUMBER];
    extern VAR(Com_TxIPduRunTimeStateType, COM_VAR) Com_TxIPduRunTimeState[COM_TXIPDU_NUMBER];
    Com_TxIPduRunTimeStateType* txIpduStatePtr;

    txIpduStatePtr = &Com_TxIPduRunTimeState[COM_TXPDU_COM_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx-COM_RXIPDU_NUMBER];
    txIpduStatePtr->PeriodCnt = Com_TxModeTruePeriod[COM_TXPDU_COM_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx-COM_RXIPDU_NUMBER].ComTxModeTimeOffset;
    
    BswM_RequestMode(240u, GENERIC_CANSMBUSOFF_BUSOFF_SILENT);
}

void BswM_ReadAll(void)
{
	Read_BootAndAppVersion();
    NvM_ReadAll();
    do
    {
        NvM_MainFunction();
        Fee_MainFunction();
        Fls_MainFunction();
        NvM_GetErrorStatus(0,&InitNvMReadAllStatus);
        NvMInit_TimeoutCounter++;
    } while ((InitNvMReadAllStatus == NVM_REQ_PENDING) && (NvMInit_TimeoutCounter <= NvMInit_Time));

	NvmInterface_Distribute_All();

    // NvmReadFlag = TRUE;
}

void BswM_WriteAll(void)
{
    NvM_WriteAll();
    do
    {
        Wdg_Trigger();
        NVM_USE_InitTIME++;
        NvM_MainFunction();
        Fee_MainFunction();
        Fls_MainFunction();
        NvM_GetErrorStatus(0,&InitNvMReadAllStatus);
        if (NVM_USE_InitTIME == 500000)
        {
            break;
        }
        else
        {
            //feed wdg 
        }
    }while(InitNvMReadAllStatus == NVM_REQ_PENDING);

}

static boolean EcuMRunTrigFlag = FALSE;
void BswM_EcuM_RequestRun(void)
{
    if(TRUE != EcuMRunTrigFlag)
    {
    	EcuMRunTrigFlag = TRUE;
        EcuM_RequestRUN(0u);
    }
}

void BswM_EcuM_ReleaseRun(void)
{
    if(FALSE != EcuMRunTrigFlag)
    {
    	EcuMRunTrigFlag = FALSE;
        EcuM_ReleaseRUN(0u);
    }
}

void BswM_EcuM_ReleasePostRun(void)
{
     /*todo*/
	EcuM_ReleasePOST_RUN(0u);
}

void BswM_EcuM_RequestPostRun(void)
{
	EcuM_RequestPOST_RUN(0u);

}


void GeneralRequestProgramCheck(void)
{
    BswM_RequestMode(REQID_Program,ProgramFalse);
}


void BswMEcuMStateSwitchRun(void)
{
    EcuMRunData.State = ECUM_STATE_RUN;
    BswM_EcuM_CurrentState(ECUM_STATE_RUN);
}

// boolean NvmReadFlag = FALSE;


void BswM_WdgDisable(void)
{
    Wdg_Disable = TRUE;
}

void BswM_WdgEnable(void)
{
    Wdg_Disable = FALSE;
}

static Dio_LevelType kl15state = STD_LOW;
void BswM_KL15Check(void)
{
	
	// uint8  sleepind = NMmMasterRunTime.NMmMasterByte0.B.NC;
	EcuM_WakeupSourceType wakeupsource = 0;
	kl15state = Dio_ReadChannel(DioConf_DioChannel_IGN_FB_MCU);
	wakeupsource = EcuM_GetPendingWakeupEvents();

	if(0 == wakeupsource)
	{
		if(STD_LOW == kl15state)
		{
			BswM_RequestMode(REQID_KL15,KL15_ON);
		}
		else
		{

			BswM_RequestMode(REQID_KL15,KL15_OFF);
		}


	}
}

void BswM_DemShutdown(void)
{
    Dem_Shutdown();
}
