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
 * @file              : CpApStateMachine.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApStateMachine implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApStateMachine.h"
#include "CpApStateMachine_Cfg.h"
#include "CpApStateMachine_Callout.h"
#include "WdgM_Cfg.h"
#include "stdlib.h"
#include "WdgInterface.h"
#include "BswM_User_Callout.h"

/* MOTOR STATE */
typedef enum
{
	STATEMACHINE_INIT_VARIATE,
	STATEMACHINE_INIT_PMIC,
	STATEMACHINE_INIT_PMIC_CHECK,
	STATEMACHINE_INIT_PREDRIVE,
	STATEMACHINE_SHUTDOWN,
	STATEMACHINE_RUNINIT,
	STATEMACHINE_RUN,
	STATEMACHINE_FAULTED_SOFT_STOP,
	STATEMACHINE_FAULTED_HARD_STOP,
	STATEMACHINE_IGN_SHUTDOWN,
	STATEMACHINE_IGN_OFF,
}StateMachine_StatusType;

/* FAILURE STATE */
typedef enum 
{
	FAULTSCHECK_NO_FAULT,
	FAULTSCHECK_KEEP_RUN_FAULT,
	FAULTSCHECK_MINOR_FAULT,
	FAULTSCHECK_MAJOR_FAULT,
}StateMachine_FltStatusType;



/* Local Data Declaration  --------------------------------------------------*/

//host computer calibration

#pragma section all "GlobeCalData" 

static boolean StateMachine_AngleCalSt_flag = FALSE; //Angle calibration status (host computer calibration)
static boolean StateMachine_AngleClearSt_flag = FALSE; //Angle calibration status (host computer calibration)
static boolean StateMachine_MotorPositionCalSt_Flag = FALSE; //Motor position calibration mark (host computer calibration)
static boolean StateMachine_EngSpeedDisable_flag = FALSE; //Force engine speed state to FALSE for motor position re-learning during SHUTDOWN (host computer calibration)

#pragma section all restore


static StateMachine_FltStatusType StateMachine_FaultsState = FAULTSCHECK_NO_FAULT;
static StateMachine_FltStatusType StateMachine_FaultsState_Prev = FAULTSCHECK_NO_FAULT;

static StateMachine_StatusType StateMachine_State = STATEMACHINE_INIT_VARIATE;
static StateMachine_StatusType StateMachine_State_Prev = STATEMACHINE_INIT_VARIATE;

static boolean StateMachine_IgSt_flag = FALSE; //Ignition status flag bit
static boolean StateMachine_FadeSt_Flag = FALSE; //Slow drop complete flag bit
static boolean StateMachine_EmergencyStopSt_flag = FALSE; //Emergency stop flag bit
//Shutdown variables
static uint8 Shutdown_MotorPositionStudyState_u8p0 = InitVal; //motor position state
static uint8 Shutdown_MotorMidPointStudyState_u8p0 = FALSE; //motor midpoint state
static uint16 Shutdown_CurMidTimeOutCnt_u16p0 = InitVal;
/* Output Data */
static boolean StateMachine_AppEnableSt_flag = FALSE;   //Assist enable status bit
static boolean StateMachine_UpDownSt_flag = FALSE;      //Up/Down status bit
// static uint8 StateMachine_SystemFault_flag = FALSE;   //System fault status bit
static boolean StateMachine_IdtMotorPosCalDataOutput_flag = FALSE;   //System mode status bit
/* Input Data */
static uint16 StateMachine_EngSpeedStateSt_u16p0 = FALSE;
static uint16 StateMachine_VehicleSpeedSt_u16p6 = InitVal;
static uint16 StateMachine_BatVoltSt_u16p10 = InitVal;
static sint16 StateMachine_SteeringAngleSpeedSt_s16p3 = InitVal;
static uint8 StateMachine_IgSt_u8p0 = TRUE;  
static uint8 StateMachine_TqSumTorqueLevel_u8p0 = InitVal;
static sint16 StateMachine_TosHandTorqueSt_s16p10 = InitVal;
static IdtMotorPosCalData StateMachine_IdtMotorPosCalData; // Motor position calibration data structure
static sint16 StateMachine_AngleInitData_s16p04 = InitVal; // Angle offset value
static uint8 StateMachine_FaultAssistStateSt_u8p0 = RTE_E_PiErrorReactionService_ASSIST_ON; // Assist mode state
static uint8 StateMachine_FaultPreAlarmStateSt_u8p0 = RTE_E_PiErrorReactionService_PRE_OFF; // Predriver alarm state
static uint8 StateMachine_FaultWlpStateSt_u8p0 = RTE_E_PiErrorReactionService_WLP_OFF; // WLP state


/*********************************************************************
 * Function Name    :  StateMachine_Input
 *
 * Description      :  Input Data
 *
 * Parameter        :  void
 *
 * Return Value     :  void
 *
 * Remarks          :  
**********************************************************************/
static void StateMachine_Input(void)
{
    Rte_Read_PpComInputOutput_ComInput_EngSpeed_u16p0(&StateMachine_EngSpeedStateSt_u16p0); //PRQA S 3200
    Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6(&StateMachine_VehicleSpeedSt_u16p6); //PRQA S 3200
    Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10(&StateMachine_BatVoltSt_u16p10); //PRQA S 3200
    Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3(&StateMachine_SteeringAngleSpeedSt_s16p3); //PRQA S 3200
    Rte_Read_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0(&StateMachine_TqSumTorqueLevel_u8p0); //PRQA S 3200
    Rte_Read_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData(&StateMachine_IdtMotorPosCalData); //PRQA S 3200
    // Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04(&StateMachine_AngleInitData_s16p04);//PRQA S 3200
    Rte_Read_PpIoHwAbOutput_IoHwAb_IgSt_u8p0(&StateMachine_IgSt_u8p0); //PRQA S 3200
    // Rte_Read_PpTosOutput_Tos_HandTorque_s16p10(&StateMachine_TosHandTorqueSt_s16p10);
    StateMachine_FaultAssistStateSt_u8p0 =  Rte_Call_PpErrorReactionService_ErrorReaction_GetAssistStatus(); //Fault Assist mode state 
    StateMachine_FaultPreAlarmStateSt_u8p0 = Rte_Call_PpErrorReactionService_ErrorReaction_GetPreAlarmStatus(); //Fault Predriver alarm state
    StateMachine_FaultWlpStateSt_u8p0 = Rte_Call_PpErrorReactionService_ErrorReaction_GetWlpStatus(); //Fault WLP state
}

/*********************************************************************
 * Function Name    :  StateMachine_Output
 *
 * Description      :  Output Data
 *
 * Parameter        :  void
 *
 * Return Value     :  void
 *
 * Remarks          :  
**********************************************************************/
static void StateMachine_Output(void)
{
    Rte_Write_PpStateMachineOutput_StateMachine_AppEnable_flag(StateMachine_AppEnableSt_flag); //PRQA S 3200
    Rte_Write_PpStateMachineOutput_StateMachine_UpDown_flag(StateMachine_UpDownSt_flag); //PRQA S 3200     
    Rte_Write_PpStateMachineOutput_StateMachine_SystemFault_flag(StateMachine_FaultWlpStateSt_u8p0); //PRQA S 3200
    Rte_Write_PpStateMachineOutput_StateMachine_SystemMode_u8p0((uint8)StateMachine_State); //PRQA S 3200
   if((TRUE == StateMachine_IdtMotorPosCalData.MotPosCalibrationDoneFlag_u8p0) && (FALSE == StateMachine_IdtMotorPosCalDataOutput_flag))
   {
       Rte_Call_PpMotPosService_MotPos_CalibrationDataReadFromE2Prom(&StateMachine_IdtMotorPosCalData); //PRQA S 3200
       StateMachine_IdtMotorPosCalDataOutput_flag = TRUE;
   }
   else
   {
        ;
   }
}

/*********************************************************************
 * @Function Name    :  StateMachine_AutoAngleCal
 *
 * @Description      :  Angle Auto Calibration
 *
 * @Parameter        :  None
 *
 * @Return Value     :  None
 *
 * @Remarks          :  None
**********************************************************************/
static void StateMachine_AutoAngleCal(void)
{
    uint16 AutoAngleCal_TasStudyAngleState_u16 = InitVal;
    static uint16 AutoAngleCal_Count_u16 = InitVal;
    if(0x7FFF == StateMachine_AngleInitData_s16p04)
    {
        if(((AutoAngleCal_VehSpeed < StateMachine_VehicleSpeedSt_u16p6) && (VehSpeedInvalidVal > StateMachine_VehicleSpeedSt_u16p6)) \
        &&((AutoAngleCal_TorqueMin < StateMachine_TosHandTorqueSt_s16p10) \
        &&(AutoAngleCal_TorqueMax > StateMachine_TosHandTorqueSt_s16p10)))
        {
            AutoAngleCal_Count_u16++;
            if(AutoAngleCal_Count_u16 > AutoAngleCal_CYCLES)
            {
                AutoAngleCal_TasStudyAngleState_u16 = Rte_Call_PpTasService_Tas_StudyAngle(); //PRQA S 3200
                if(RTE_E_PiTasService_TAS_TS_OK == AutoAngleCal_TasStudyAngleState_u16)
                {
                    AutoAngleCal_Count_u16 = InitVal;
                }
                else
                {
                    ;
                }

            }
        }
        else
        {
            AutoAngleCal_Count_u16 = InitVal;
        }

    }
}


static void StateMachine_ManualAngleCal(void)
{
    uint16 ManualAngleCal_TasStudyAngleState_u16 = InitVal;
    if (StateMachine_AngleCalSt_flag == TRUE)
    {
        ManualAngleCal_TasStudyAngleState_u16 = Rte_Call_PpTasService_Tas_StudyAngle(); //PRQA S 3200
        if(RTE_E_PiTasService_TAS_TS_PENDING != ManualAngleCal_TasStudyAngleState_u16)
        {
            StateMachine_AngleCalSt_flag = FALSE;
        }
        else
        {
            ;
        }
        
    }
    else
    {
    }
}

static void StateMachine_ManualAngleClear(void)
{
    uint16 ManualAngleClear_TasClearAngleState_u16 = InitVal;
    if (StateMachine_AngleClearSt_flag == TRUE)
    {
        ManualAngleClear_TasClearAngleState_u16 = Rte_Call_PpTasService_Tas_CleanAngle(); //PRQA S 3200
        if(RTE_E_PiTasService_TAS_TS_PENDING != ManualAngleClear_TasClearAngleState_u16)
        {
            StateMachine_AngleClearSt_flag = FALSE;
        }
        else
        {
            ;
        }
        
    }
    else
    {
    }
}
/*********************************************************************
 * Function Name    :  StateMachine_IgTimeCheck
 *
 * Description      :  Ignition time check
 *
 * Parameter        :  void
 *
 * Return Value     :  boolean
 *
 * Remarks          :  FALSE:Ignition Signal not received,TRUE:Ignition Signal received
**********************************************************************/
static boolean StateMachine_IgTimeCheck(void)
{
    static uint16  IgTimeCheck_IgFilterCnt = InitVal;   //Ignition filter counter
    static boolean IgTimeCheck_IgOn_flag = FALSE; //Ignition on flag
    boolean res = FALSE;
    if(FALSE == StateMachine_IgSt_u8p0) 
    {
        IgTimeCheck_IgFilterCnt = InitVal;
        IgTimeCheck_IgOn_flag = TRUE;
        res = TRUE;
    }
    else
    {
        if(TRUE == IgTimeCheck_IgOn_flag)
        {
            IgTimeCheck_IgFilterCnt++;
            if(IGN_FILTER_CYCLES < IgTimeCheck_IgFilterCnt )   //Wait for 50 cycles
            {
                IgTimeCheck_IgFilterCnt = IGN_FILTER_CYCLES;
                res = FALSE;
            }
            else
            {
                res = TRUE;
            }

        }
        else
        {
            ;
        }

    }
    return (res);
}

/*********************************************************************
 * Function Name    :  StateMachine_EcuCloseCheck
 *
 * Description      :  ECU Close Check
 *
 * Parameter        :  None
 *
 * Return Value     :  FALSE:ECU NOT SHUTDOWN,TRUE:ECU SHUTDOWN
 *
 * Remarks          :  StateMachine_VehicleSpeedSt_u16p6
**********************************************************************/
static boolean StateMachine_EcuCloseCheck(void) 
{
    boolean res = FALSE;

    if ((FALSE == StateMachine_IgSt_flag) \
    && ((EngSpeedInvalidVal == StateMachine_EngSpeedStateSt_u16p0) || (FALSE == StateMachine_EngSpeedStateSt_u16p0))) //ignition off and engine speed is 0 or invalid
    {
        if ((VehSpeedInitVal == StateMachine_VehicleSpeedSt_u16p6) \
        || (VehSpeedInvalidVal == StateMachine_VehicleSpeedSt_u16p6)) // Vehicle speed is 0 or invalid
        {
            res = TRUE;
        }
        else
        {
            res = FALSE;
        }
    }
    else
    {
        res = FALSE;
    }
    return res;
}

/*********************************************************************
 * Function Name    :  StateMachine_AssistStartCheck
 *
 * Description      :  Assist Start Check
 *
 * Parameter        :  None
 *
 * Return Value     :  FALSE:assist not start,TRUE:assist start
 *
 * Remarks          :  None
**********************************************************************/
static boolean StateMachine_AssistStartCheck(void)
{
    boolean res = FALSE;

    if (TRUE == StateMachine_IgSt_flag)
    {
        if((TRUE == StateMachine_EngSpeedStateSt_u16p0))
        {
            res = TRUE;
        }
        else
        {
            res = FALSE;
        }

    }
    else
    {
        res = FALSE;
    }
    return res;
}
/*********************************************************************
 * Function Name    :  StateMachine_AssistStopCheck
 *
 * Description      :  assist stop check
 *
 * Parameter        :  None
 *
 * Return Value     :  FALSE:assist not stop,TRUE:assist stop
 *
 * Remarks          :  None
**********************************************************************/
#if (ENGSPEED_ACTOR == USING_ASSISTSTOP_TYPE)
static boolean StateMachine_AssistStopCheck(void)
{
    boolean res = FALSE;
    if ((FALSE == StateMachine_IgSt_flag) || (FALSE == StateMachine_EngSpeedStateSt_u16p0)) // ignition off and engine speed is 0 or invalid
    {
        if ((VehSpeedInitVal == StateMachine_VehicleSpeedSt_u16p6) \
        || (VehSpeedInvalidVal == StateMachine_VehicleSpeedSt_u16p6)) // Vehicle speed is 0 or invalid
        {
            if(TRUE == StateMachine_EngSpeedStateSt_u16p0)
            {
                res = FALSE;
            }
            else
            {
                res = TRUE;
            }
            
        }
        else
        {
            res = FALSE;
        }
    }
    else
    {
        res = FALSE;
    }


    return res;
}
#else
static boolean StateMachine_AssistStopCheck(void)
{
    boolean res = FALSE;

    if ((FALSE == StateMachine_IgSt_flag) \
    || ((EngSpeedInvalidVal == StateMachine_EngSpeedStateSt_u16p0)||(FALSE == StateMachine_EngSpeedStateSt_u16p0))) // ignition off and engine speed is 0 or invalid
    {
        if ((VehSpeedInitVal == StateMachine_VehicleSpeedSt_u16p6) \
        || (VehSpeedInvalidVal == StateMachine_VehicleSpeedSt_u16p6)) // Vehicle speed is 0 or invalid
        {
            if(TRUE == StateMachine_EngSpeedStateSt_u16p0)
            {
                res = FALSE;
            }
            else
            {
                res = TRUE;
            }
        }
        else
        {
            res = FALSE;
        }
    }
    else
    {
        res = FALSE;
    }


    return res;
}
#endif

/*********************************************************************
 * Function Name    :  StateMachine_EnableEmergencyStop
 *
 * Description      :  Emergency Stop Enable
 *
 * Parameter        :  void
 *
 * Return Value     :  void
 *
 * Remarks          :  
**********************************************************************/
static void StateMachine_EnableEmergencyStop(void)
{
    static uint16 EnableEmergencyStop_Cnt = InitVal;
    static boolean EnableEmergencyStop_Flag = FALSE;

    if(StateMachine_EmergencyStopSt_flag == FALSE)
    {
        if(FALSE == EnableEmergencyStop_Flag)
        {
            Rte_Call_PpIoHwAbServer_IoHwAb_EnableDriverOut();  //PRQA S 3200
            EnableEmergencyStop_Flag = TRUE;
        }
        if(EMERGENCYSTOP_EN_CYCLE > EnableEmergencyStop_Cnt)
        {
            EnableEmergencyStop_Cnt++;
        }
        else
        {
            Rte_Call_PpIoHwAbServer_IoHwAb_EnableEmergencyStop(); //PRQA S 3200
            StateMachine_EmergencyStopSt_flag = TRUE;   //Emergency stop Enable;
            EnableEmergencyStop_Flag = FALSE;
            EnableEmergencyStop_Cnt = InitVal;
        }

    }
    else
    {
        ;
    }


}

static void StateMachine_DisableEmergencyStop(void)
{
    static uint16 DisableEmergencyStop_Cnt = InitVal;
    static boolean DisableEmergencyStop_Flag = FALSE;

    if(StateMachine_EmergencyStopSt_flag == TRUE)
    {
        if(FALSE == DisableEmergencyStop_Flag)
        {
            Rte_Call_PpIoHwAbServer_IoHwAb_DisableEmergencyStop(); //PRQA S 3200
            DisableEmergencyStop_Flag = TRUE;
        }

        if(EMERGENCYSTOP_DIS_CYCLE > DisableEmergencyStop_Cnt)
        {
            DisableEmergencyStop_Cnt++;
        }
        else
        {
            
            Rte_Call_PpIoHwAbServer_IoHwAb_DisableDriverOut(); //Disable driver output //PRQA S 3200
            StateMachine_EmergencyStopSt_flag = FALSE;  //Emergency stop Disable;
            DisableEmergencyStop_Flag = FALSE;
            DisableEmergencyStop_Cnt = InitVal;
        }

    }
    else
    {
        ;
    }

}

/*********************************************************************
 * Function Name    :  StateMachine_EnableMotor
 *
 * Description      :  Open motor output
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
**********************************************************************/
static void StateMachine_EnableMotor(void)
{
    StateMachine_EnableEmergencyStop(); //Enable Emergency Stop
    if(TRUE == StateMachine_EmergencyStopSt_flag)
    {
        Rte_Call_PpMotCtrlService_MotCtrl_MotorOn(); //PRQA S 3200
        Rte_Call_PpMotCtrlService_MotCtrl_ResetSvgenOutput(); //PRQA S 3200
        Rte_Call_PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput(); //PRQA S 3200
        StateMachine_EmergencyStopSt_flag = TRUE;
    }
}

/*********************************************************************
 * Function Name    :  StateMachine_EnableMotor
 *
 * Description      :  Close motor output
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
**********************************************************************/
static void StateMachine_DisableMotor(void)
{
    static boolean DisMotor_Flag = FALSE;
    if(DisMotor_Flag == FALSE)
    {
        Rte_Call_PpMotCtrlService_MotCtrl_ResetSvgenOutput(); //Reset SVGEN output //PRQA S 3200
        Rte_Call_PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput(); //Disable SVGEN update output //PRQA S 3200
        Rte_Call_PpMotCtrlService_MotCtrl_MotorOff(); //Motor off //PRQA S 3200
        DisMotor_Flag = TRUE;
    }
    StateMachine_DisableEmergencyStop();
    if(FALSE == StateMachine_EmergencyStopSt_flag)
    {
        DisMotor_Flag = FALSE;
    }
}

void StateMachine_DisablePreDriver(void)
{
    Rte_Call_PpMotCtrlService_MotCtrl_ResetSvgenOutput(); //Reset SVGEN output //PRQA S 3200
    Rte_Call_PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput(); //Disable SVGEN update output //PRQA S 3200
    Rte_Call_PpMotCtrlService_MotCtrl_MotorOff(); //Motor off //PRQA S 3200
    Rte_Call_PpIoHwAbServer_IoHwAb_DisableDriverOut(); //Disable driver output //PRQA S 3200
}
/*********************************************************************
 * Function Name    :  StateMachine_CloseAssist
 *
 * Description      :  close assist
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
**********************************************************************/
static void StateMachine_CloseAssist(void)
{
    StateMachine_AppEnableSt_flag = FALSE; // Stop assist Flag
    StateMachine_DisableMotor(); // Disable motor
}

static void StateMachine_IgnitionLostCheck(void)
{
    static uint16 IgnitionLostCheck_Cnt = InitVal;
    static uint16 IgnitionLostCheck_StatusSt_u16p0 = Diagnostic_OK;
    static uint8 IgnitionLostCheck_PrevIgSt_u8p0 = InitVal;

    if((TRUE == StateMachine_EngSpeedStateSt_u16p0) || ((IgnitionLostMinVehSpeed < StateMachine_VehicleSpeedSt_u16p6) && (VehSpeedInvalidVal != StateMachine_VehicleSpeedSt_u16p6)))
    {
        if(IgnitionLostCheck_PrevIgSt_u8p0 != StateMachine_IgSt_u8p0 )
        {
            IgnitionLostCheck_PrevIgSt_u8p0 = StateMachine_IgSt_u8p0;
            IgnitionLostCheck_Cnt = InitVal;
        }

        if(FALSE == StateMachine_IgSt_u8p0) //有点火信号
        {
            if(Diagnostic_Error == IgnitionLostCheck_StatusSt_u16p0)
            {
                if(IgnitionLostRecoverTime > IgnitionLostCheck_Cnt)
                {
                    IgnitionLostCheck_Cnt++;
                }
                else
                {
                    IgnitionLostCheck_StatusSt_u16p0 = Diagnostic_OK;
                    (void)Rte_Call_Event_ID_STATEMAINCH_IGNITION_LOST_FAILURE_SetEventStatus(DEM_EVENT_STATUS_PASSED);
                    //故障恢复
                }

            }
            else
            {
                ;
            }
        }
        else
        {
            if(IgnitionLostTimeoutTime > IgnitionLostCheck_Cnt)
            {
                IgnitionLostCheck_Cnt++;
            }
            else
            {
                IgnitionLostCheck_StatusSt_u16p0 = Diagnostic_Error;
                (void)Rte_Call_Event_ID_STATEMAINCH_IGNITION_LOST_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
                //故障上报
            }

        }

    }
    else
    {
        IgnitionLostCheck_Cnt = InitVal;
    }
}

static uint16 StateMachine_CurrentLearn(void)
{
    uint16 Shutdown_CurrentMidIaState_u16p0 = InitVal;
    uint16 Shutdown_CurrentMidIbState_u16p0 = InitVal;
    uint16 Shutdown_CurrentMidIcState_u16p0 = InitVal; 
    uint16 Shutdown_CurMidValA_u16p0 = InitVal;
    uint16 Shutdown_CurMidValB_u16p0 = InitVal; 
    uint16 Shutdown_CurMidValC_u16p0 = InitVal; 
    uint16 res = CURRENTLEARN_UNKNOWM;

    Rte_Call_PpMotCtrlService_MotCtrl_CurrentMidpointDetection(0,&Shutdown_CurrentMidIaState_u16p0,&Shutdown_CurMidValA_u16p0); //PRQA S 3200
    Rte_Call_PpMotCtrlService_MotCtrl_CurrentMidpointDetection(1,&Shutdown_CurrentMidIbState_u16p0,&Shutdown_CurMidValB_u16p0); //PRQA S 3200
    Rte_Call_PpMotCtrlService_MotCtrl_CurrentMidpointDetection(2,&Shutdown_CurrentMidIcState_u16p0,&Shutdown_CurMidValC_u16p0); //PRQA S 3200
    if ((RTE_E_PiMotPosService_MotPos_Ok == Shutdown_CurrentMidIaState_u16p0) && (RTE_E_PiMotPosService_MotPos_Ok == Shutdown_CurrentMidIbState_u16p0) \
    && (RTE_E_PiMotPosService_MotPos_Ok == Shutdown_CurrentMidIcState_u16p0))
    {
        if(((CurrentMidMinVal < Shutdown_CurMidValA_u16p0)  && (CurrentMidMaxVal > Shutdown_CurMidValA_u16p0)) \
        && ((CurrentMidMinVal < Shutdown_CurMidValB_u16p0)  && (CurrentMidMaxVal > Shutdown_CurMidValB_u16p0)) \
        && ((CurrentMidMinVal < Shutdown_CurMidValC_u16p0)  && (CurrentMidMaxVal > Shutdown_CurMidValC_u16p0)))
        {
            res =  CURRENTLEARN_OK;

        }
        else
        {
            res = CURRENTLEARN_NOT_OK;
        }

    }
    else
    {
        res = CURRENTLEARN_PENDING;
        
    }
    return res;

}

/*********************************************************************
 * Function Name    :  StateMachine_FaultsCheck
 *
 * Description      :  check faults
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
**********************************************************************/
static void StateMachine_FaultsCheck(void)
{
    StateMachine_FltStatusType FaultsCheck_FltState = FAULTSCHECK_NO_FAULT;    // FAULT_DETECTION_NOT_RUN;

    if (RTE_E_PiErrorReactionService_ASSIST_ON == StateMachine_FaultAssistStateSt_u8p0)
    {
        FaultsCheck_FltState = FAULTSCHECK_NO_FAULT;
        // StateMachine_SystemFault_flag = FALSE;
    }
    else
    {
        if (RTE_E_PiErrorReactionService_ASSIST_CUTOFF == StateMachine_FaultAssistStateSt_u8p0) // Cut-off mode
        {
            FaultsCheck_FltState = FAULTSCHECK_MAJOR_FAULT;
        }
        else if (RTE_E_PiErrorReactionService_ASSIST_FADEOUT == StateMachine_FaultAssistStateSt_u8p0) // fadeout mode
        {
            FaultsCheck_FltState = FAULTSCHECK_MINOR_FAULT; 
        }
        else if (RTE_E_PiErrorReactionService_ASSIST_LIMPHOME == StateMachine_FaultAssistStateSt_u8p0) // limphome mode
        {
            FaultsCheck_FltState = FAULTSCHECK_KEEP_RUN_FAULT;
        }
        else
        {
            FaultsCheck_FltState = FAULTSCHECK_MAJOR_FAULT;
        }
        // StateMachine_SystemFault_flag = TRUE;
    }
    StateMachine_FaultsState = FaultsCheck_FltState;
    StateMachine_FaultsState_Prev = FaultsCheck_FltState;
}

/*********************************************************************
 * Function Name    :  StateMachine_InitVariate
 *
 * Description      :  Init Variate
 *
 * Parameter        :  void
 *
 * Return Value     :  void
 *
 * Remarks          :  None
**********************************************************************/
static void StateMachine_InitVariate(void)
{
    //StateMacine_InitVariate
    StateMachine_FaultsState = FAULTSCHECK_NO_FAULT;
    StateMachine_FaultsState_Prev = FAULTSCHECK_NO_FAULT;
    Rte_Call_PpIoHwAbServer_IoHwAb_DisableEmergencyStop(); //PRQA S 3200
    StateMachine_EmergencyStopSt_flag = TRUE;
    //host computer calibration
    StateMachine_AngleCalSt_flag = FALSE; //Angle calibration status (host computer calibration)
    StateMachine_MotorPositionCalSt_Flag = FALSE; //Motor position calibration mark (host computer calibration)
    StateMachine_FadeSt_Flag = FALSE; //Slow drop complete flag bit
    //Shutdown variables
    Shutdown_MotorPositionStudyState_u8p0 = FALSE; //motor position state
    Shutdown_MotorMidPointStudyState_u8p0 = FALSE; //motor midpoint state
    Shutdown_CurMidTimeOutCnt_u16p0 = InitVal; 
    /* Output Data */
    StateMachine_AppEnableSt_flag = FALSE;   //Assist enable status bit
    StateMachine_UpDownSt_flag = FALSE;      //Up/Down status bit
    // StateMachine_SystemFault_flag = FALSE;   //System fault status bit

    Rte_Call_PpPreDriveService_PreDrive_InitVal();  //Init Pre-drive parameters //PRQA S 3200
    Rte_Call_PpPmicService_Pmic_InitVal();  //Init PMIC parameters //PRQA S 3200
    StateMachine_DisablePreDriver(); //Disable pre-drive output //PRQA S 3200
    StateMachine_State = STATEMACHINE_INIT_PMIC;
    StateMachine_State_Prev = STATEMACHINE_INIT_VARIATE;
}

/*********************************************************************
 * Function Name    :  StateMachine_InitPmic
 *
 * Description      :  Desc
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
**********************************************************************/
static boolean InitPmic_SelfCheckSt_Flag = FALSE;   //Pmic Self Check Flag(Primary ignition cycle)
static uint8 InitPmic_ClearStateSt_u8p0 = InitVal; // Pmic Clear State Flag
static uint8 CheckSelfTestSt_Flag = 0;
static uint32 CheckSelfTestSt_Cnt = 0;
static uint8 CfgInit_Flag = 0;
static uint32 CfgInit_Cnt = 0;
static void StateMachine_InitPmic(void)
{
    if(InitPmic_SelfCheckSt_Flag == FALSE)
    {
        CheckSelfTestSt_Flag = Rte_Call_PpPmicService_Pmic_CheckSelfTest();
        if(RTE_E_PiPmicService_PMIC_OK == CheckSelfTestSt_Flag)
        {
            // InitPmic_ClearStateSt_u8p0 = Rte_Call_PpPmicService_Pmic_ClearFault(); // Clear PMIC fault function
            InitPmic_ClearStateSt_u8p0 = RTE_E_PiPmicService_PMIC_OK; 
            InitPmic_SelfCheckSt_Flag = TRUE;
        }
        else if(RTE_E_PiPmicService_PMIC_PENDING == CheckSelfTestSt_Flag)
        {
            CheckSelfTestSt_Cnt++;
            if(CheckSelfTestSt_Cnt >= 10000)
            {
                Rte_Call_Event_ID_STATEMAINCH_PMIC_INIT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
                StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
            }
        }
        else
        {
            Rte_Call_Event_ID_STATEMAINCH_PMIC_INIT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
            StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
        }
    }
    else
    {
        CfgInit_Flag = Rte_Call_PpPmicService_Pmic_SetNormalMode();
        if(RTE_E_PiPmicService_PMIC_OK == CfgInit_Flag)
        {
            StateMachine_State = STATEMACHINE_INIT_PMIC_CHECK;
        }
        else if(RTE_E_PiPmicService_PMIC_PENDING == CfgInit_Flag)
        {
            CfgInit_Cnt++;
            if(CfgInit_Cnt >= 10000)
            {
                Rte_Call_Event_ID_STATEMAINCH_PMIC_INIT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
                StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
            }
        }
        else
        {
            Rte_Call_Event_ID_STATEMAINCH_PMIC_INIT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
            StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
        }
    }
    StateMachine_State_Prev = STATEMACHINE_INIT_PMIC;
}

/*********************************************************************
 * Function Name    :  StateMachine_InitPmicCheck
 *
 * Description      :  Desc
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
**********************************************************************/
static void StateMachine_InitPmicCheck(void)
{
    // uint8 InitPmicCheck_SetNormalModeState_u8p0 = InitVal; // pmic set normal mode state
    // InitPmicCheck_SetNormalModeState_u8p0 = (); 
    // if(RTE_E_PiPmicService_PMIC_OK == InitPmicCheck_SetNormalModeState_u8p0) //check pmic set normal mode
    // {
        StateMachine_State = STATEMACHINE_SHUTDOWN;
        #if 0
        if (RTE_E_PiIoHwAbServer_IoHwAb_HIGH == Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt()) //check poe status
        {
            if ((StateMachin_MotorRunVoltageMax > StateMachine_BatVoltSt_u16p10 ) 
                && (StateMachin_MotorRunVoltageMin < StateMachine_BatVoltSt_u16p10) )
            {
                Rte_Call_PpIoHwAbServer_IoHwAb_EnableDriverOut(); //Enable driver output //PRQA S 3200
                BswM_WdgEnable();
                StateMachine_State = STATEMACHINE_INIT_PREDRIVE;
   
            }
            else
            {
                if(StateMachine_IgSt_flag == FALSE)
                {
                    StateMachine_State = STATEMACHINE_IGN_SHUTDOWN; 
                }
            }
            // Rte_Call_Event_ID_STATEMAINCH_POE_LOW_FAILURE_SetEventStatus(DEM_EVENT_STATUS_PASSED);
        }
        else
        {   
            Rte_Call_Event_ID_STATEMAINCH_POE_LOW_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
            StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
        }
        #endif
    // }
    // else if(RTE_E_PiPmicService_PMIC_FAIL == InitPmicCheck_SetNormalModeState_u8p0)
    // {
    //     Rte_Call_Event_ID_STATEMAINCH_PMIC_INIT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
    //     StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
    // }
    // else
    // {
    //     ;
    // }
    StateMachine_State_Prev = STATEMACHINE_INIT_PMIC_CHECK;
}

/*********************************************************************
 * Function Name    :  StateMachine_InitPredrive
 *
 * Description      :  Desc
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
**********************************************************************/
static void StateMachine_InitPredrive(void)
{
    static boolean InitPredrive_SelfCheckSt_Flag = FALSE; // pre-drive self check flag
    static uint8 InitPredrive_ClearStateSt_u8p0 = InitVal; // pre-drive clear state flag
    uint8 InitPredrive_CfgInitState_u8p0 = InitVal; // pre-drive config init state
    static uint16 InitPredrive_CheckSelfDelayCnt = InitVal;
    static uint16 InitPredrive_ClearFaultDelayCnt = InitVal;
    static uint16 InitPredrive_SpiFixFlag = FALSE;
    static uint16 InitPredrive_CheckSelfDoneFlag = FALSE;
    uint8 InitPredrive_ClearFaultRetVal = InitVal;
    uint8 InitPredrive_CheckSelfRetVal = InitVal;

    if(InitPredrive_SelfCheckSt_Flag == FALSE)
    {
        if (InitPredrive_SpiFixFlag == FALSE)
        {
            InitPredrive_ClearFaultRetVal = Rte_Call_PpPreDriveService_PreDrive_ClearFault();
            if (RTE_E_PiPreDriveService_PREDRIVE_OK == InitPredrive_ClearFaultRetVal)
            {
                InitPredrive_ClearFaultDelayCnt = InitVal;
                InitPredrive_SpiFixFlag = TRUE;
            }
            else if (RTE_E_PiPreDriveService_PREDRIVE_PENDING == InitPredrive_ClearFaultRetVal)
            {
                InitPredrive_ClearFaultDelayCnt++;
                if (PREDRIVE_FAULTCLEAR_TIMEOUT < InitPredrive_ClearFaultDelayCnt)
                {
                    InitPredrive_ClearFaultDelayCnt = InitVal;
                    Rte_Call_Event_ID_STATEMAINCH_PREDRIVE_INIT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
                    StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
                }
            }
            else
            {
                InitPredrive_ClearFaultDelayCnt = InitVal;
                Rte_Call_Event_ID_STATEMAINCH_PREDRIVE_INIT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
                StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
            }
        }
        else
        {
            if (InitPredrive_CheckSelfDoneFlag == FALSE)
            {
                InitPredrive_CheckSelfRetVal = Rte_Call_PpPreDriveService_PreDrive_CheckSelfTest();
                if (RTE_E_PiPreDriveService_PREDRIVE_OK == InitPredrive_CheckSelfRetVal)
                {
                    InitPredrive_CheckSelfDoneFlag = TRUE;
                    InitPredrive_CheckSelfDelayCnt = InitVal;
                }
                else
                {
                    if (PREDRIVE_CHECKSELF_TIMEOUT < InitPredrive_CheckSelfDelayCnt)
                    {
                        StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
                    }
                    InitPredrive_CheckSelfDelayCnt++;
                }
            }
            else
            {
                InitPredrive_ClearFaultRetVal = Rte_Call_PpPreDriveService_PreDrive_ClearFault();
                if (RTE_E_PiPreDriveService_PREDRIVE_OK == InitPredrive_ClearFaultRetVal)
                {
                    InitPredrive_ClearFaultDelayCnt = InitVal;
                    InitPredrive_SelfCheckSt_Flag = TRUE;
                    InitPredrive_ClearStateSt_u8p0 = RTE_E_PiPreDriveService_PREDRIVE_OK;
                }
                else if (RTE_E_PiPreDriveService_PREDRIVE_PENDING == InitPredrive_ClearFaultRetVal)
                {
                    InitPredrive_ClearFaultDelayCnt++;
                    if (PREDRIVE_FAULTCLEAR_TIMEOUT < InitPredrive_ClearFaultDelayCnt)
                    {
                        InitPredrive_ClearFaultDelayCnt = InitVal;
                        StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
                    }
                }
                else
                {
                    InitPredrive_ClearFaultDelayCnt = InitVal;
                    StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
                }
            }
        }
    }
    else
    {
        if(RTE_E_PiPreDriveService_PREDRIVE_OK == InitPredrive_ClearStateSt_u8p0)
        {
            InitPredrive_CfgInitState_u8p0 = Rte_Call_PpPreDriveService_PreDrive_CfgInit();
            if(RTE_E_PiPreDriveService_PREDRIVE_OK == InitPredrive_CfgInitState_u8p0)
            {
                StateMachine_State = STATEMACHINE_SHUTDOWN;
            }
            else if(RTE_E_PiPreDriveService_PREDRIVE_FAIL == InitPredrive_CfgInitState_u8p0)
            {
                StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
            }
            else
            {
                ;
            }
        }
        else
        {
            StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
        }

    }

    StateMachine_State_Prev = STATEMACHINE_INIT_PREDRIVE;
}

/*********************************************************************
 * Function Name    :  StateMachine_Shutdown
 *
 * Description      :  Motor shutdown
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
 **********************************************************************/
static void StateMachine_ShutdownFunc(void)
{
    static boolean Shutdown_CurrentMidpointCalSt_Flag = FALSE; //current midpoint calibration flag
    static uint16 Shutdown_SteeringWheelMotionless_cnt = InitVal;
    static uint16 Shutdown_CurrentLearnStateSt_u16p0 = CURRENTLEARN_UNKNOWM; // current learn state
    uint8 Shutdown_MotPosCalibrationState_u8p0 = InitVal; // motor position calibration state

    uint16 Shutdown_TempMotorSpeed_u16p3 = InitVal;
    
    
    if ((STATEMACHINE_FAULTED_SOFT_STOP  != StateMachine_State_Prev) \
    && (FALSE == StateMachine_MotorPositionCalSt_Flag ) \
    && (FALSE == Shutdown_MotorMidPointStudyState_u8p0) \
    && (TRUE == StateMachine_EmergencyStopSt_flag))
    {
        StateMachine_CloseAssist();   
    }
    else
    {
    }
    #if (USING_ANGLE_CALIBRATE_PLACE == SHUTDOWN)
    StateMachine_ManualAngleCal();
#endif
    if (TRUE == StateMachine_MotorPositionCalSt_Flag)
    {
        
        if(MotorPosStudyStep1 == Shutdown_MotorPositionStudyState_u8p0)
        {
            StateMachine_EnableMotor();
            if(TRUE == StateMachine_EmergencyStopSt_flag)
            {
                Shutdown_MotorPositionStudyState_u8p0 = MotorPosStudyStep2;
                StateMachine_IdtMotorPosCalData.MotPosCalibrationDoneFlag_u8p0 = FALSE;
            } 
            
        }
        else if(MotorPosStudyStep2 == Shutdown_MotorPositionStudyState_u8p0)
        {
            Shutdown_MotPosCalibrationState_u8p0 = Rte_Call_PpMotPosService_MotPos_CalibrationPositionSensor();
            if(RTE_E_PiMotPosService_MotPos_Pending != Shutdown_MotPosCalibrationState_u8p0) 
            {   

                Shutdown_MotorPositionStudyState_u8p0 = MotorPosStudyStep3;
            }
            else 
            {
                ;
            }   
        }
        else if(MotorPosStudyStep3 == Shutdown_MotorPositionStudyState_u8p0)
        {
            StateMachine_DisableMotor();
            if(StateMachine_EmergencyStopSt_flag == FALSE)
            {   
                StateMachine_MotorPositionCalSt_Flag = FALSE;
                Shutdown_MotorPositionStudyState_u8p0 = MotorPosStudyStep1;
            }
        }
        else
        {
            ;
        }

    }
    else
    {
        ;
    }

      
    if (TRUE == StateMachine_EcuCloseCheck()) 
    {
        StateMachine_State = STATEMACHINE_IGN_SHUTDOWN;
    }
    else 
    {
        if(TRUE == StateMachine_IdtMotorPosCalData.MotPosCalibrationDoneFlag_u8p0)  //电机位置已学习
        {
        /* 无故障 */
        if ((RTE_E_PiErrorReactionService_ASSIST_LIMPHOME == StateMachine_FaultAssistStateSt_u8p0) \
            || (RTE_E_PiErrorReactionService_ASSIST_ON == StateMachine_FaultAssistStateSt_u8p0)) 
        {
            if (TRUE == StateMachine_AssistStartCheck()) //开始助力
            {
                if (FALSE == Shutdown_CurrentMidpointCalSt_Flag)    //电流中点学习标志位，一个点火周期只学一次
                {
                    Shutdown_TempMotorSpeed_u16p3 = abs(StateMachine_SteeringAngleSpeedSt_s16p3);
                    if (StateMachin_SteeringAngleSpeed > Shutdown_TempMotorSpeed_u16p3)
                    {
                        Shutdown_SteeringWheelMotionless_cnt++;
                        Shutdown_MotorMidPointStudyState_u8p0 = TRUE;
                        if( StateMachin_SteeringAngleStopTime < Shutdown_SteeringWheelMotionless_cnt)
                        {
                            // StateMachine_EnableEmergencyStop();
                            // if(StateMachine_EmergencyStopSt_flag == TRUE)
                            // {
                            Rte_Call_PpIoHwAbServer_IoHwAb_EnableDriverOut();  //PRQA S 3200
                            Shutdown_CurrentLearnStateSt_u16p0 = StateMachine_CurrentLearn();
                            if(CURRENTLEARN_OK == Shutdown_CurrentLearnStateSt_u16p0)
                            {
                                Shutdown_MotorMidPointStudyState_u8p0 = FALSE;
                                Shutdown_CurrentMidpointCalSt_Flag = TRUE;
                            }
                            else if(CURRENTLEARN_NOT_OK == Shutdown_CurrentLearnStateSt_u16p0)
                            {
                                Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_EXCEEDED_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
                                StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
                                Shutdown_MotorMidPointStudyState_u8p0 = FALSE;
                                Shutdown_SteeringWheelMotionless_cnt = InitVal;
                            }
                            else
                            {
                                Shutdown_CurMidTimeOutCnt_u16p0++;
                                if(CURRENT_MID_TIMEOUT_TIME < Shutdown_CurMidTimeOutCnt_u16p0)
                                {
                                    // StateMachine_DisableEmergencyStop();
                                    
                                    // if(StateMachine_EmergencyStopSt_flag == FALSE)
                                    // {
                                    Rte_Call_PpIoHwAbServer_IoHwAb_DisableDriverOut(); //Disable driver output //PRQA S 3200
                                    Shutdown_CurMidTimeOutCnt_u16p0 =InitVal;
                                    Shutdown_SteeringWheelMotionless_cnt = InitVal;
                                    Shutdown_MotorMidPointStudyState_u8p0 = FALSE;
                                    StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
                                    
                                    Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
                                // }
                                    
                                }
                                else
                                {
                                    StateMachine_State = STATEMACHINE_SHUTDOWN;
                                }
                            }

                            
                        }
                    }
                    else
                    {
                        StateMachine_State = STATEMACHINE_SHUTDOWN;
                        Shutdown_SteeringWheelMotionless_cnt = InitVal;
                        Shutdown_MotorMidPointStudyState_u8p0 = FALSE;
                    }

                }
                else
                {
                    // StateMachine_DisableEmergencyStop();
                    // if(StateMachine_EmergencyStopSt_flag == FALSE)
                    // {
                        StateMachine_State = STATEMACHINE_RUNINIT;
                    // }
                }
            }
            else
            {
                StateMachine_State = STATEMACHINE_SHUTDOWN;
            }
        }
        else if(RTE_E_PiErrorReactionService_PRE_OFF == StateMachine_FaultPreAlarmStateSt_u8p0)
        {
#if(USING_DEBUG_MODE_PLACE == RELEASE)
            StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
#endif
        }
        else
        {
            StateMachine_State = STATEMACHINE_SHUTDOWN;
        }
        }
        else
        {
#if(USING_DEBUG_MODE_PLACE == RELEASE)
            if(RTE_E_PiErrorReactionService_PRE_OFF == StateMachine_FaultPreAlarmStateSt_u8p0)
            {
                StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
            }
            else
            {
                ;
            }
#endif
        }
    }
        StateMachine_State_Prev = STATEMACHINE_SHUTDOWN;
}
/*********************************************************************
 * Function Name    :  Name
 *
 * Description      :  Desc
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
**********************************************************************/
static void StateMachine_RunInitfunc(void)
{
    static boolean RunInit_RunReadySt_Flag = FALSE; //Run Ready Flag
    static uint16 RunInit_RunReadyDelayCnt = InitVal;   //Run Ready Delay Counter
    if(RunInit_RunReadySt_Flag == FALSE)
    {
        StateMachine_EnableMotor();//start pre-drive output
        if(TRUE == StateMachine_EmergencyStopSt_flag)
        {
            StateMachine_AppEnableSt_flag = TRUE;  //assist enable flag
            StateMachine_UpDownSt_flag = TRUE;     //up down flag
            RunInit_RunReadySt_Flag = TRUE;  
        }
            
    }
    else
    {
        //delay 100ms
        if (RUN_READY_DELAY_TIME < RunInit_RunReadyDelayCnt)
        {
            StateMachine_State = STATEMACHINE_RUN;
            RunInit_RunReadySt_Flag = FALSE;
            RunInit_RunReadyDelayCnt = InitVal;
        }
        else
        {
            RunInit_RunReadyDelayCnt++;
        }

    }
    
    if(RTE_E_PiErrorReactionService_PRE_OFF == StateMachine_FaultPreAlarmStateSt_u8p0)
    {
        StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
    }
    else
    {
        ;
    }
    StateMachine_State_Prev = STATEMACHINE_RUNINIT;
}

/*********************************************************************
 * Function Name    :  Name
 *
 * Description      :  Desc
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
**********************************************************************/
static void StateMachine_Runfunc(void)
{
#if (USING_ANGLE_CALIBRATE_PLACE == RUN)
    StateMachine_ManualAngleCal();
    // StateMachine_AutoAngleCal();
    StateMachine_ManualAngleClear();
#endif

    // Check fAssistState
    switch (StateMachine_FaultsState)
    {
    case FAULTSCHECK_NO_FAULT:
        // StateMachine_AppEnableSt_flag = TRUE; //PRQA S 2052
        // PpIoHwAb_EnableDriverOut(); //PRQA S 2052
        // PpPmsmEnableSvgenUpdateOutput(); //PRQA S 2052
        StateMachine_State = STATEMACHINE_RUN;
        break;
    
    case FAULTSCHECK_KEEP_RUN_FAULT:
        StateMachine_State = STATEMACHINE_RUN;
        break;
    //小故障，缓降模式
    case FAULTSCHECK_MINOR_FAULT:
        StateMachine_State = STATEMACHINE_FAULTED_SOFT_STOP;
        break;
    // 重大故障，切断助力
    case FAULTSCHECK_MAJOR_FAULT:
        if(RTE_E_PiErrorReactionService_PRE_ON == StateMachine_FaultPreAlarmStateSt_u8p0)
        {
            StateMachine_State = STATEMACHINE_FAULTED_SOFT_STOP;
        }
        else
        {
            StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
        }
        break;
    default:
        StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
        break;
    }

    //Stop Assist of Run
    if (StateMachine_AssistStopCheck() == TRUE)
    {
        StateMachine_UpDownSt_flag = FALSE; 
        if (TqSumTorqueLevelMin == StateMachine_TqSumTorqueLevel_u8p0)
        {

            // StateMachine_AppEnableSt_flag = FALSE; //PRQA S 2052
            StateMachine_State = STATEMACHINE_SHUTDOWN;
        }
        else
        {
            StateMachine_State = STATEMACHINE_RUN;
        }
    }
    else
    {
        StateMachine_UpDownSt_flag = TRUE;                                                           
    }
    StateMachine_State_Prev = STATEMACHINE_RUN;
}

/*********************************************************************
 * Function Name    :  STATEMACHINE_FAULTED_SOFT_STOP_Function
 *
 * Description      :  电机故障-软停止函数
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
**********************************************************************/
static void StateMachine_FaultedSoftStop(void)
{
    if (StateMachine_FaultsState == FAULTSCHECK_NO_FAULT) // ECU故障消失
    {
            StateMachine_State = STATEMACHINE_SHUTDOWN;
    }
    else
    {
        if(RTE_E_PiErrorReactionService_ASSIST_FADEOUT == StateMachine_FaultAssistStateSt_u8p0)
        {
            StateMachine_UpDownSt_flag = FALSE; //UpDown Start
            
            if(TqSumTorqueLevelMin == StateMachine_TqSumTorqueLevel_u8p0)
            {
                StateMachine_FadeSt_Flag = TRUE;    //UpDown ok
            }
            else
            {
                StateMachine_FadeSt_Flag = FALSE;
            }
        }
        else
        {
            StateMachine_FadeSt_Flag = TRUE;
        }
        if (StateMachine_FadeSt_Flag == TRUE)
        {
            StateMachine_CloseAssist();
            if(StateMachine_EmergencyStopSt_flag == FALSE)
            {
                StateMachine_State = STATEMACHINE_SHUTDOWN;
                StateMachine_FadeSt_Flag = FALSE;
            }

        }
        else
        {
            ;
        }
    }
        StateMachine_State_Prev = STATEMACHINE_FAULTED_SOFT_STOP;
}

/*********************************************************************
 * Function Name    :  STATEMACHINE_FAULTED_HARD_STOP_Function
 *
 * Description      :  电机故障-硬停止函数
 *
 * Parameter        :  None
 *
 * Return Value     :  None
 *
 * Remarks          :  None
**********************************************************************/
static void StateMachine_FaultedHardStop(void)
{
    if(StateMachine_FaultAssistStateSt_u8p0 == RTE_E_PiErrorReactionService_ASSIST_FADEOUT)
    {
        StateMachine_UpDownSt_flag = FALSE; 
        if(TqSumTorqueLevelMin == StateMachine_TqSumTorqueLevel_u8p0)
        {
            StateMachine_FadeSt_Flag = TRUE;
        }
        else
        {
            StateMachine_FadeSt_Flag = FALSE;
        }
    }
    else
    {
        StateMachine_FadeSt_Flag = TRUE;
    }
    if (StateMachine_FadeSt_Flag == TRUE)
    {
        StateMachine_CloseAssist();
        if (StateMachine_EcuCloseCheck() == TRUE && (StateMachine_EmergencyStopSt_flag == FALSE))
        {
            StateMachine_FadeSt_Flag = FALSE;
            StateMachine_State = STATEMACHINE_IGN_SHUTDOWN;
        }
        else
        {
           ; /*no program*/
        }
    }
    else
    {
        ;
    }
    // StateMachine_State_Prev = STATEMACHINE_FAULTED_HARD_STOP; //PRQA S 2052

}

/* 下电函数 */
static void StateMachine_IgnShutdown(void)
{
    StateMachine_CloseAssist();
    if(StateMachine_EmergencyStopSt_flag == FALSE)
    {
        StateMachine_State = STATEMACHINE_IGN_OFF;
    }
    StateMachine_State_Prev = STATEMACHINE_IGN_SHUTDOWN;
}

static void StateMachine_IgnOff(void)
{
    if (FALSE == StateMachine_EcuCloseCheck()) // 点火重新打开
    {
        StateMachine_State = STATEMACHINE_INIT_VARIATE;
    }
    else
    {
        // 进入ECUM_SHUTDOWN状态
        StateMachine_State = STATEMACHINE_IGN_OFF;
        Rte_Call_EcuM_StateRequest_ReleaseRUN(); // 释放RUN状态 //PRQA S 3200
        Rte_Call_EcuM_StateRequest_RequestPOSTRUN(); // 发送POSTRUN请求 //PRQA S 3200
    }
        StateMachine_State_Prev = STATEMACHINE_IGN_OFF;
}
/* 下电函数END */

static void StateMachine_Func(void)
{
    switch (StateMachine_State)
    {
        case STATEMACHINE_INIT_VARIATE:
            StateMachine_InitVariate();
            break;
        case STATEMACHINE_INIT_PMIC:
            StateMachine_InitPmic();
            break;
        case STATEMACHINE_INIT_PMIC_CHECK:
            StateMachine_InitPmicCheck();
            break;
        case STATEMACHINE_INIT_PREDRIVE:
            StateMachine_InitPredrive();
            break;
        case STATEMACHINE_SHUTDOWN:
            StateMachine_ShutdownFunc();
            break;
        case STATEMACHINE_RUNINIT:
            StateMachine_RunInitfunc();
            break;
        case STATEMACHINE_RUN:
            StateMachine_Runfunc();
            break;
        case STATEMACHINE_FAULTED_SOFT_STOP:
            StateMachine_FaultedSoftStop();
            break;
        case STATEMACHINE_FAULTED_HARD_STOP:
            StateMachine_FaultedHardStop();
            break;
        case STATEMACHINE_IGN_SHUTDOWN:
            StateMachine_IgnShutdown();
            break;
        case STATEMACHINE_IGN_OFF:
            StateMachine_IgnOff();
            break;
        default:
            StateMachine_State = STATEMACHINE_FAULTED_HARD_STOP;
            break;
    }


}



#define RCpApStateMachine_Function_START_SEC_CODE_DEFAULT
#include "CpApStateMachine_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCpApStateMachine_Function
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 2ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_EngSpeed_u16p0(uint16 *);
 *  Std_ReturnType Rte_Read_PpComInputOutput_ComInput_VehicleSpeed_u16p6(uint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_BatVolt_u16p10(uint16 *);
 *  Std_ReturnType Rte_Read_PpIoHwAbOutput_IoHwAb_IgSt_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_CurrentABC(MotCtrl_CurrentABC);
 *  Std_ReturnType Rte_Read_PpMotCtrlOutput_MotCtrl_SteeringAngleSpeed_s16p3(sint16 *);
 *  Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04(sint16 *);
 *  Std_ReturnType Rte_Read_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData(IdtMotorPosCalData *);
 *  Std_ReturnType Rte_Read_PpTosOutput_Tos_HandTorque_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorqueLevel_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpTqSumOutput_TqSum_RequestTorque_s16p10(sint16 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_SystemMode_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_SystemFault_flag(uint8);
 *  Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_UpDown_flag(boolean);
 *  Std_ReturnType Rte_Write_PpStateMachineOutput_StateMachine_AppEnable_flag(boolean);

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_EcuM_StateRequest_ReleasePOSTRUN();
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EcuM_StateRequest_ReleaseRUN();
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EcuM_StateRequest_RequestPOSTRUN();
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EcuM_StateRequest_RequestRUN();
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EnableCond_DemCondition_KL50_ON_SetEnableCondition(Boolean);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_EnableCond_DemCondition_KL50_ON_or_KL15_ON_SetEnableCondition(Boolean);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_EXCEEDED_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_CURRENT_MIDPOINT_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_IGNITION_LOST_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_PMIC_INIT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_POE_LOW_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_Event_ID_STATEMAINCH_PREDRIVE_INIT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetAssistStatus();
 *    ***************************
 *    Return application errors:
 *     - ASSIST_CUTOFF    4U
 *     - ASSIST_FADEOUT    3U
 *     - ASSIST_LIMPHOME    2U
 *     - ASSIST_ON    1U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetPreAlarmStatus();
 *    ***************************
 *    Return application errors:
 *     - PRE_OFF    9U
 *     - PRE_ON    8U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpErrorReactionService_ErrorReaction_GetWlpStatus();
 *    ***************************
 *    Return application errors:
 *     - WLP_OFF    5U
 *     - WLP_ON_RED    6U
 *     - WLP_ON_YELLOW    7U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableDriverOut();
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableEmergencyStop();
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableMCUnERROR();
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_DisableVctrl();
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableDriverOut();
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableEmergencyStop();
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableMCUnERROR();
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_EnableVctrl();
 *  Std_ReturnType Rte_Call_PpIoHwAbServer_IoHwAb_GetPoeSt();
 *    ***************************
 *    Return application errors:
 *     - IoHwAb_HIGH    1U
 *     - IoHwAb_LOW    2U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_CurrentMidpointDetection(uint8, uint16*, uint16*);
 *  Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_DisableSvgenUpdateOutput();
 *  Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_EnableSvgenUpdateOutput();
 *  Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_MotorOff();
 *  Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_MotorOn();
 *  Std_ReturnType Rte_Call_PpMotCtrlService_MotCtrl_ResetSvgenOutput();
 *  Std_ReturnType Rte_Call_PpMotPosService_MotPos_CalibrationDataReadFromE2Prom(IdtMotorPosCalData*);
 *  Std_ReturnType Rte_Call_PpMotPosService_MotPos_CalibrationPositionSensor();
 *    ***************************
 *    Return application errors:
 *     - MotPos_Failure    2U
 *     - MotPos_Ok    1U
 *     - MotPos_Pending    3U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpNvmInterfaceServer_NvmInterface_WriteInitValue();
 *  Std_ReturnType Rte_Call_PpPmicService_Pmic_CfgInit();
 *    ***************************
 *    Return application errors:
 *     - PMIC_FAIL    2U
 *     - PMIC_OK    1U
 *     - PMIC_PENDING    3U
 *     - PMIC_UNKNOWN    4U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpPmicService_Pmic_CheckSelfTest();
 *    ***************************
 *    Return application errors:
 *     - PMIC_FAIL    2U
 *     - PMIC_OK    1U
 *     - PMIC_PENDING    3U
 *     - PMIC_UNKNOWN    4U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpPmicService_Pmic_ClearFault();
 *    ***************************
 *    Return application errors:
 *     - PMIC_FAIL    2U
 *     - PMIC_OK    1U
 *     - PMIC_PENDING    3U
 *     - PMIC_UNKNOWN    4U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpPmicService_Pmic_InitVal();
 *  Std_ReturnType Rte_Call_PpPmicService_Pmic_SetFlashMode();
 *  Std_ReturnType Rte_Call_PpPmicService_Pmic_SetNormalMode();
 *    ***************************
 *    Return application errors:
 *     - PMIC_FAIL    2U
 *     - PMIC_OK    1U
 *     - PMIC_PENDING    3U
 *     - PMIC_UNKNOWN    4U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_CfgInit();
 *    ***************************
 *    Return application errors:
 *     - PREDRIVE_FAIL    2U
 *     - PREDRIVE_OK    1U
 *     - PREDRIVE_PENDING    3U
 *     - PREDRIVE_UNKNOWM    4U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_CheckSelfTest();
 *    ***************************
 *    Return application errors:
 *     - PREDRIVE_FAIL    2U
 *     - PREDRIVE_OK    1U
 *     - PREDRIVE_PENDING    3U
 *     - PREDRIVE_UNKNOWM    4U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_ClearFault();
 *    ***************************
 *    Return application errors:
 *     - PREDRIVE_FAIL    2U
 *     - PREDRIVE_OK    1U
 *     - PREDRIVE_PENDING    3U
 *     - PREDRIVE_UNKNOWM    4U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpPreDriveService_PreDrive_InitVal();
 *  Std_ReturnType Rte_Call_PpTasService_Tas_CleanAngle();
 *    ***************************
 *    Return application errors:
 *     - TAS_TS_NOT_OK    2U
 *     - TAS_TS_OK    1U
 *     - TAS_TS_PENDING    3U
 *    ***************************
 *  Std_ReturnType Rte_Call_PpTasService_Tas_StudyAngle();
 *    ***************************
 *    Return application errors:
 *     - TAS_TS_NOT_OK    2U
 *     - TAS_TS_OK    1U
 *     - TAS_TS_PENDING    3U
 *    ***************************

 * ======================================== Mode interfaces ========================================= *
 *  Mode Access
 *  --------------------------------
 *  UInt8 Rte_Mode_EcuM_CurrentMode_currentMode();
 *    *****************************
 *    Modes of EcuM_Mode:
 *     RTE_TRANSITION_EcuM_Mode 5U 
 *    - RTE_MODE_EcuM_Mode_STARTUP 0U
 *    - RTE_MODE_EcuM_Mode_RUN 1U
 *    - RTE_MODE_EcuM_Mode_POST_RUN 2U
 *    - RTE_MODE_EcuM_Mode_SLEEP 3U
 *    - RTE_MODE_EcuM_Mode_SHUTDOWN 4U
 *    ******************************

*************************************************************************************************************************/
uint8 RCpApStateMachine_EcuM_Status = InitVal;
void RCpApStateMachine_Function(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/
    
    StateMachine_Input();
    RCpApStateMachine_EcuM_Status = Rte_Mode_EcuM_CurrentMode_currentMode(); //PRQA S 3200
    StateMachine_IgSt_flag = StateMachine_IgTimeCheck();

    #if(USING_CAR_TYPE == ELECTRIC_CAR)
    if(TRUE == StateMachine_IgSt_flag)
    {
        StateMachine_EngSpeedStateSt_u16p0 = TRUE;
    }
    else
    {
        StateMachine_EngSpeedStateSt_u16p0 = FALSE;
    }
    #endif

    if(TRUE == StateMachine_EngSpeedDisable_flag)
    {
        StateMachine_EngSpeedStateSt_u16p0 = FALSE;
    }

    if(RTE_MODE_EcuM_Mode_RUN ==RCpApStateMachine_EcuM_Status)
    {
        StateMachine_IgnitionLostCheck();
        StateMachine_FaultsCheck();
        StateMachine_Func();
        
    }
    else if((RTE_MODE_EcuM_Mode_STARTUP == RCpApStateMachine_EcuM_Status) || (RTE_MODE_EcuM_Mode_POST_RUN == RCpApStateMachine_EcuM_Status) \
    || (RTE_MODE_EcuM_Mode_SHUTDOWN == RCpApStateMachine_EcuM_Status))
    {
        if(TRUE == StateMachine_IgSt_flag)
        {
            Rte_Call_EcuM_StateRequest_RequestRUN(); // 发送RUN请求 //PRQA S 3200
            StateMachine_State = STATEMACHINE_INIT_VARIATE; // 将ECUM_RUN的状态机设置为初始化模式
        }
        else
        {
            if(RTE_MODE_EcuM_Mode_POST_RUN == RCpApStateMachine_EcuM_Status)
            {
                Rte_Call_EcuM_StateRequest_ReleasePOSTRUN(); // 释放POSTRUN状态 //PRQA S 3200
            }
            else
            {
                ;
            }

        }
    }
    else
    {
        ; // do nothing
    }
    StateMachine_Output();
    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCpApStateMachine_Function_STOP_SEC_CODE_DEFAULT
#include "CpApStateMachine_MemMap.h"

#define WdgM_Checkpoint_10ms_START_SEC_CODE_DEFAULT
#include "CpApStateMachine_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: WdgM_Checkpoint_10ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 10ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_WdgM_LocalSupervision_CheckpointReached(WdgM_CheckpointIdType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

*************************************************************************************************************************/

void WdgM_Checkpoint_10ms(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    (void)Rte_Call_WdgM_LocalSupervision_CheckpointReached(SEPmic_WdgMCheckpoint_10ms);
    
    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define WdgM_Checkpoint_10ms_STOP_SEC_CODE_DEFAULT
#include "CpApStateMachine_MemMap.h"

