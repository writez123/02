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
 * @file              : Rte_EcuM.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:13
 * @customer          : iSoft
 * @description       : RTE implementation for EcuM
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/
 
/* PRQA S 0791, 0779, 0787, 1710, 1712 EOF */ /* VL_Rte_SimilarIdentifier */
/* PRQA S 1505, 1503, 3219, 1514 EOF */ /* VL_QAC_NoUsedApi */
/* PRQA S 3218 EOF */ /* VL_Rte_GlobalVarUsed */
/* PRQA S 2992, 2996 EOF */ /* VL_Rte_AlwaysFalse */
/* PRQA S 2872 EOF */ /* VL_Rte_DeadLoop */
/* PRQA S 1510 EOF */ /* VL_Rte_Redeclaration */
/* PRQA S 1294, 4304 EOF */ /* VL_Rte_VarInitTypeDiff */
#define RTE_CORE
#include "Rte.h"
#include "Rte_EcuM.h"
#include "Rte_CpApStateMachine.h"
#include "NvM.h"
#include "Rte_Cbk.h"
#include "Ioc.h"

/*******************************************************************************
**                      External Function                                     **
*******************************************************************************/


/*******************************************************************************
**                      External Variable                                     **
*******************************************************************************/
extern Rte_StateType Rte_State;





/*******************************************************************************
**                      Private Function Declarations                         **
*******************************************************************************/

/* Mode-Switch */
static uint8 Rte_GetExplicitIdx_currentMode_currentMode_EcuM(Rte_ModeType_EcuM_Mode modeValue);
static void Rte_MSACk_currentMode_currentMode_EcuM(void);
void Rte_ModeMachine_currentMode_currentMode_EcuM_Handle(void);



/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/




/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/





/* Mode-Switch */
/* PRQA S 3229, 3210, 3120, 0779, 0789, 3207, 3678 ++ */ /* VL_Rte_GlobalVarUsed */
#define RTE_EcuM_START_SEC_VAR_INIT_8_DEFAULT
#include "Rte_MemMap.h" 
Rte_ModeType_EcuM_Mode Rte_ModeMachine_currentMode_currentMode_Mode_EcuM [3U] = { RTE_MODE_EcuM_Mode_STARTUP , RTE_MODE_EcuM_Mode_STARTUP , RTE_MODE_EcuM_Mode_STARTUP};

#define RTE_EcuM_STOP_SEC_VAR_INIT_8_DEFAULT
#include "Rte_MemMap.h"

#define RTE_EcuM_START_SEC_VAR_INIT_UNSPECIFIED_DEFAULT
#include "Rte_MemMap.h" 
Rte_ModeMachine_Type Rte_ModeMachine_currentMode_currentMode_EcuM = 
{
    .currentMode  = &Rte_ModeMachine_currentMode_currentMode_Mode_EcuM[0],
    .nextMode     = &Rte_ModeMachine_currentMode_currentMode_Mode_EcuM[1],
    .fromMode     = &Rte_ModeMachine_currentMode_currentMode_Mode_EcuM[2],
    .qRear        = 0U,
    .qFront       = 0U,
    .inTransition = 0U,
    .fbVar        = RTE_E_NO_DATA,
};
#define RTE_EcuM_STOP_SEC_VAR_INIT_UNSPECIFIED_DEFAULT
#include "Rte_MemMap.h"


/* PRQA S 3229, 3210, 3120, 0779, 0789, 3207, 3678 -- */






/*******************************************************************************
**                      Global Function Definitions                          **
*******************************************************************************/
/* RTE-Component Interface */



/* Mode-Switch */
#define RTE_EcuM_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
Std_ReturnType SchM_Switch_currentMode_EcuM(UInt8 mode)
{
    Std_ReturnType rtn = RTE_E_OK;
    UInt8 currentMode;
        
    currentMode = Rte_ModeConvert(UInt8, Rte_ModeMachine_currentMode_currentMode_EcuM.currentMode); /* PRQA S 3432 */ /* VL_Rte_MacroUse */
    uint8 nextModeIdx = Rte_GetExplicitIdx_currentMode_currentMode_EcuM(mode);
    if (nextModeIdx >= 5U)
    {
        rtn = RTE_E_LIMIT;
        return rtn;
    }
    if (1U == Rte_ModeMachine_currentMode_currentMode_EcuM.inTransition)
    {
            rtn = RTE_E_LIMIT;
    }
    else
    {
        /* PRQA S 3432 ++ */ /* VL_Rte_MacroUse */
        Rte_ModeConvert(UInt8, Rte_ModeMachine_currentMode_currentMode_EcuM.nextMode) = mode;
        Rte_ModeConvert(UInt8, Rte_ModeMachine_currentMode_currentMode_EcuM.fromMode) = currentMode;
        /* PRQA S 3432 -- */
        Rte_ModeMachine_currentMode_currentMode_EcuM.inTransition = 1U;
        Rte_ModeMachine_currentMode_currentMode_EcuM.fbVar = RTE_E_NO_DATA;

     
           
        (void)SetEventAsyn(iSoft_Auto_OsTask_ModeManager_DEFAULT,iSoft_Auto_OsEvent_EcuM_MainFunction_currentMode); 
    }

 
    return rtn;
}
#define RTE_EcuM_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

#define RTE_EcuM_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
Std_ReturnType SchM_SwitchAck_currentMode_EcuM(void)
{    
    Std_ReturnType rtn = RTE_E_NO_DATA;
    if (Rte_ModeMachine_currentMode_currentMode_EcuM.fbVar == RTE_E_TRANSMIT_ACK)
    {
        rtn = RTE_E_TRANSMIT_ACK;
    }
    else
    {

        if (Rte_ModeMachine_currentMode_currentMode_EcuM.fbVar != RTE_E_NO_DATA)
        {
            rtn = Rte_ModeMachine_currentMode_currentMode_EcuM.fbVar;
        }
    }

    return rtn;
}
#define RTE_EcuM_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"










/*******************************************************************************
**                      Private Function Definitions                          **
*******************************************************************************/

/* Rte Mode-Switch */
#define RTE_EcuM_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
static uint8 Rte_GetExplicitIdx_currentMode_currentMode_EcuM(Rte_ModeType_EcuM_Mode modeValue)
{
    uint8 rtn = 5U;     
    switch (modeValue)
    {
        case 0:  
            rtn = 0U;
            break;
        case 1:  
            rtn = 1U;
            break;
        case 2:  
            rtn = 2U;
            break;
        case 3:  
            rtn = 3U;
            break;
        case 4:  
            rtn = 4U;
            break;
        /* PRQA S 2016 ++ */ /* VL_QAC_EmptyClause */
        default:
            break;
        /* PRQA S 2016 -- */
    }
    return rtn;
}
#define RTE_EcuM_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

#define RTE_EcuM_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
static void Rte_MSACk_currentMode_currentMode_EcuM(void)
{
    Rte_ModeMachine_currentMode_currentMode_EcuM.fbVar = RTE_E_TRANSMIT_ACK;
}
#define RTE_EcuM_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"

#define RTE_EcuM_START_SEC_CODE_DEFAULT
#include "Rte_MemMap.h" 
void Rte_ModeMachine_currentMode_currentMode_EcuM_Handle(void)
{

    if (Rte_ModeMachine_currentMode_currentMode_EcuM.inTransition == 1U) 
    {
        /* PRQA S 3432 ++ */ /* VL_Rte_MacroUse */
        Rte_ModeConvert(Rte_ModeType_EcuM_Mode, Rte_ModeMachine_currentMode_currentMode_EcuM.fromMode) 
            = Rte_ModeConvert(Rte_ModeType_EcuM_Mode, Rte_ModeMachine_currentMode_currentMode_EcuM.currentMode);
        Rte_ModeConvert(Rte_ModeType_EcuM_Mode, Rte_ModeMachine_currentMode_currentMode_EcuM.currentMode)
            = Rte_ModeConvert(Rte_ModeType_EcuM_Mode, Rte_ModeMachine_currentMode_currentMode_EcuM.nextMode);
        /* PRQA S 3432 -- */
        Rte_ModeMachine_currentMode_currentMode_EcuM.inTransition = 0U;

 
        Rte_MSACk_currentMode_currentMode_EcuM();
    }
}
#define RTE_EcuM_STOP_SEC_CODE_DEFAULT
#include "Rte_MemMap.h"



/*******************************************************************************
**                      Global Variable Definitions                          **
*******************************************************************************/

/*******************************************************************************
**                      Transformer logic Definitions                         **
*******************************************************************************/

