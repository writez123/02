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
 * @file              : CpApNvmInterface.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:49:51
 * @customer          : iSoft
 * @description       : CpApNvmInterface implementation sample
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_CpApNvmInterface.h"
/* Start of user include file section */
#include <string.h>
#include "NvM_Buff.h"
#include "NvM_Distribute.h"
/* End of user include file section */


#define PpNvmInterfaceServer_NvmInterface_DID_0xF190_ReadVIN_START_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpNvmInterfaceServer_NvmInterface_DID_0xF190_ReadVIN
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_GetErrorStatus(NvM_RequestResultType*);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_ReadPRAMBlock();
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

 *  ***************************
 *  The server application errors:
 *   - NVM_IS_NOT_OK    2U
 *   - NVM_IS_OK    1U
 *   - NVM_IS_PENDING    3U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpNvmInterfaceServer_NvmInterface_DID_0xF190_ReadVIN(ArrayType_NvMBlock_DID_0xF190_VIN ReadVIN)
{

    /* Local Data Declaration */


    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    static Std_ReturnType VIN_ReadStatus = RTE_E_PiNvmInterfaceServer_NVM_IS_PENDING;
    static uint32 VIN_ReadNvM_Pending_Time = 0;
    static boolean VIN_NVMWReadCnt = FALSE;
    static Std_ReturnType VIN_NVMReadSt = E_NOT_OK;
    static NvM_RequestResultType VIN_ReadNVMBlockStatus = NVM_REQ_PENDING;

    if(FALSE == VIN_NVMWReadCnt)
    {
        VIN_NVMReadSt = Rte_Call_PS_NvMBlock_DID_0xF190_VIN_ReadPRAMBlock();
        VIN_NVMWReadCnt =TRUE;
        VIN_ReadNvM_Pending_Time = 0;
    }
    else
    {

    }

    if(VIN_NVMReadSt == E_OK)
    {
        (void)Rte_Call_PS_NvMBlock_DID_0xF190_VIN_GetErrorStatus(&VIN_ReadNVMBlockStatus);
        if(NVM_REQ_PENDING != VIN_ReadNVMBlockStatus)
        {
            if((VIN_ReadNVMBlockStatus == NVM_REQ_OK) || (VIN_ReadNVMBlockStatus == NVM_REQ_RESTORED_FROM_ROM))
            {
                for(uint8 i = 0; i < 17u; i++)
                {
                    ReadVIN[i] = NvMBlock_DID_0xF190_VIN_Rambuff[i];
                }
                VIN_NVMReadSt = E_NOT_OK;
                VIN_NVMWReadCnt = FALSE;
                VIN_ReadStatus = RTE_E_PiNvmInterfaceServer_NVM_IS_OK;
            }
            else
            {
                VIN_NVMReadSt = E_NOT_OK;
                VIN_NVMWReadCnt = FALSE;
                VIN_ReadStatus = RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK;
            }
        }
        else
        {
            VIN_ReadNvM_Pending_Time++;
            VIN_ReadStatus = RTE_E_PiNvmInterfaceServer_NVM_IS_PENDING;
        }
    }
    else
    {
        VIN_NVMWReadCnt = FALSE;
        VIN_ReadStatus = RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK;
    }

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return VIN_ReadStatus;
}


#define PpNvmInterfaceServer_NvmInterface_DID_0xF190_ReadVIN_STOP_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"

#define PpNvmInterfaceServer_NvmInterface_DID_0xF190_WriteVIN_START_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpNvmInterfaceServer_NvmInterface_DID_0xF190_WriteVIN
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_GetErrorStatus(NvM_RequestResultType*);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PS_NvMBlock_DID_0xF190_VIN_WritePRAMBlock();
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

 *  ***************************
 *  The server application errors:
 *   - NVM_IS_NOT_OK    2U
 *   - NVM_IS_OK    1U
 *   - NVM_IS_PENDING    3U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpNvmInterfaceServer_NvmInterface_DID_0xF190_WriteVIN(const Dcm_DataElement_DcmDspData_0xF190_ArrayType WriteVIN)
{

    /* Local Data Declaration */


    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    static Std_ReturnType VIN_WriteStatus = RTE_E_PiNvmInterfaceServer_NVM_IS_PENDING;
    static uint32 VIN_WriteNvM_Pending_Time = 0;
    static boolean VIN_NVMWriteCnt = FALSE;
    static Std_ReturnType VIN_NVMWriteSt = E_NOT_OK;
    static NvM_RequestResultType VIN_WriteNVMBlockStatus = NVM_REQ_PENDING;

    if(FALSE == VIN_NVMWriteCnt)
    {
        for(uint8 i = 0; i < 17u; i++)
        {
            NvMBlock_DID_0xF190_VIN_Rambuff[i] = WriteVIN[i] ;
            
        }
        VIN_NVMWriteSt = Rte_Call_PS_NvMBlock_DID_0xF190_VIN_WritePRAMBlock();
        VIN_NVMWriteCnt =TRUE;
        VIN_WriteNvM_Pending_Time = 0;
    }
    else
    {

    }

    if(VIN_NVMWriteSt == E_OK)
    {
        (void)Rte_Call_PS_NvMBlock_DID_0xF190_VIN_GetErrorStatus(&VIN_WriteNVMBlockStatus);
        if(NVM_REQ_PENDING != VIN_WriteNVMBlockStatus)
        {
            if(VIN_WriteNVMBlockStatus == NVM_REQ_OK)
            {
                VIN_NVMWriteSt = E_NOT_OK;
                VIN_NVMWriteCnt = FALSE;
                VIN_WriteStatus = RTE_E_PiNvmInterfaceServer_NVM_IS_OK;
            }
            else
            {
                VIN_NVMWriteSt = E_NOT_OK;
                VIN_NVMWriteCnt = FALSE;
                VIN_WriteStatus = RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK;
            }
        }
        else
        {
            VIN_WriteNvM_Pending_Time++;
            VIN_WriteStatus = RTE_E_PiNvmInterfaceServer_NVM_IS_PENDING;
        }
    }
    else
    {
        VIN_NVMWriteCnt = FALSE;
        VIN_WriteStatus = RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK;
    }

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return VIN_WriteStatus;
}


#define PpNvmInterfaceServer_NvmInterface_DID_0xF190_WriteVIN_STOP_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"

#define PpNvmInterfaceServer_NvmInterface_WriteInitValue_START_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpNvmInterfaceServer_NvmInterface_WriteInitValue
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04(sint16);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData(const IdtMotorPosCalData *);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4(sint16);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4(sint16);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0(uint8);

 *  ***************************
 *  The server application errors:
 *  ***************************
*************************************************************************************************************************/

void PpNvmInterfaceServer_NvmInterface_WriteInitValue(void)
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


#define PpNvmInterfaceServer_NvmInterface_WriteInitValue_STOP_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"

#define PpNvmInterfaceServer_NvmInterface_WriteMotorPosition_START_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpNvmInterfaceServer_NvmInterface_WriteMotorPosition
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_Event_ID_NVM_REQ_PENDING_MOTPOS_WRITE_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_GetErrorStatus(NvM_RequestResultType*);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_RestorePRAMBlockDefaults();
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PS_NvMBlock_CtCddMotPos_WritePRAMBlock();
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

 *  ***************************
 *  The server application errors:
 *   - NVM_IS_NOT_OK    2U
 *   - NVM_IS_OK    1U
 *   - NVM_IS_PENDING    3U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpNvmInterfaceServer_NvmInterface_WriteMotorPosition(const IdtMotorPosCalData* MotorPosCalData)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    static Std_ReturnType WriteMotorPosition_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_PENDING;
    static uint32 Motpos_NvM_Pending_Time = 0;
    static boolean MotorNVMWriteCnt = FALSE;
    static Std_ReturnType MotorNVMWriteSt = E_NOT_OK;
    static NvM_RequestResultType MotorNVM_NvMultiBlockStatus = NVM_REQ_PENDING;
    const uint8* MotorPosCalData_WritePtr = NULL;

    if(FALSE == MotorNVMWriteCnt)
    {
        NvMBlock_CtCddMotPos_Rambuff[0] = (uint8)(MotorPosCalData->MotPosChannelCosAOffset_u16p0 & 0xFFU);
        NvMBlock_CtCddMotPos_Rambuff[1] = (uint8)(MotorPosCalData->MotPosChannelCosAOffset_u16p0 >> 8);

        NvMBlock_CtCddMotPos_Rambuff[2] = (uint8)(MotorPosCalData->MotPosChannelSinAOffset_u16p0 & 0xFFU);
        NvMBlock_CtCddMotPos_Rambuff[3] = (uint8)(MotorPosCalData->MotPosChannelSinAOffset_u16p0 >> 8);

        NvMBlock_CtCddMotPos_Rambuff[4] = (uint8)(MotorPosCalData->MotPosChannelCosBOffset_u16p0 & 0xFFU);
        NvMBlock_CtCddMotPos_Rambuff[5] = (uint8)(MotorPosCalData->MotPosChannelCosBOffset_u16p0 >> 8);

        NvMBlock_CtCddMotPos_Rambuff[6] = (uint8)(MotorPosCalData->MotPosChannelSinBOffset_u16p0 & 0xFFU);
        NvMBlock_CtCddMotPos_Rambuff[7] = (uint8)(MotorPosCalData->MotPosChannelSinBOffset_u16p0 >> 8);

        MotorPosCalData_WritePtr = (const uint8*)&MotorPosCalData->MotPosChannelCosAAmpInverse_f32p0;
        NvMBlock_CtCddMotPos_Rambuff[8]  = MotorPosCalData_WritePtr[0];
        NvMBlock_CtCddMotPos_Rambuff[9]  = MotorPosCalData_WritePtr[1];
        NvMBlock_CtCddMotPos_Rambuff[10] = MotorPosCalData_WritePtr[2];
        NvMBlock_CtCddMotPos_Rambuff[11] = MotorPosCalData_WritePtr[3];

        MotorPosCalData_WritePtr = (const uint8*)&MotorPosCalData->MotPosChannelSinAAmpInverse_f32p0;
        NvMBlock_CtCddMotPos_Rambuff[12] = MotorPosCalData_WritePtr[0];
        NvMBlock_CtCddMotPos_Rambuff[13] = MotorPosCalData_WritePtr[1];
        NvMBlock_CtCddMotPos_Rambuff[14] = MotorPosCalData_WritePtr[2];
        NvMBlock_CtCddMotPos_Rambuff[15] = MotorPosCalData_WritePtr[3];

        MotorPosCalData_WritePtr = (const uint8*)&MotorPosCalData->MotPosChannelCosBAmpInverse_f32p0;
        NvMBlock_CtCddMotPos_Rambuff[16] = MotorPosCalData_WritePtr[0];
        NvMBlock_CtCddMotPos_Rambuff[17] = MotorPosCalData_WritePtr[1];
        NvMBlock_CtCddMotPos_Rambuff[18] = MotorPosCalData_WritePtr[2];
        NvMBlock_CtCddMotPos_Rambuff[19] = MotorPosCalData_WritePtr[3];

        MotorPosCalData_WritePtr = (const uint8*)&MotorPosCalData->MotPosChannelSinBAmpInverse_f32p0;
        NvMBlock_CtCddMotPos_Rambuff[20] = MotorPosCalData_WritePtr[0];
        NvMBlock_CtCddMotPos_Rambuff[21] = MotorPosCalData_WritePtr[1];
        NvMBlock_CtCddMotPos_Rambuff[22] = MotorPosCalData_WritePtr[2];
        NvMBlock_CtCddMotPos_Rambuff[23] = MotorPosCalData_WritePtr[3];

        MotorPosCalData_WritePtr = (const uint8*)&MotorPosCalData->MotPosElectricAngleOffset_f32p0;
        NvMBlock_CtCddMotPos_Rambuff[24] = MotorPosCalData_WritePtr[0];
        NvMBlock_CtCddMotPos_Rambuff[25] = MotorPosCalData_WritePtr[1];
        NvMBlock_CtCddMotPos_Rambuff[26] = MotorPosCalData_WritePtr[2];
        NvMBlock_CtCddMotPos_Rambuff[27] = MotorPosCalData_WritePtr[3];

        NvMBlock_CtCddMotPos_Rambuff[28] = MotorPosCalData->MotPosCalibrationDoneFlag_u8p0;

        MotorNVMWriteSt = Rte_Call_PS_NvMBlock_CtCddMotPos_WritePRAMBlock();
        MotorNVMWriteCnt =TRUE;
        Motpos_NvM_Pending_Time = 0;
    }
    else
    {

    }

    if(MotorNVMWriteSt == E_OK)
    {
        (void)Rte_Call_PS_NvMBlock_CtCddMotPos_GetErrorStatus(&MotorNVM_NvMultiBlockStatus);
        if(NVM_REQ_PENDING != MotorNVM_NvMultiBlockStatus)
        {
            if(MotorNVM_NvMultiBlockStatus == NVM_REQ_OK)
            {
                MotorNVMWriteSt = E_NOT_OK;
                MotorNVMWriteCnt = FALSE;
                WriteMotorPosition_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_OK;
                (void)Rte_Write_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData(MotorPosCalData);
            }
            else if(MotorNVM_NvMultiBlockStatus == NVM_REQ_NOT_OK)
            {
                MotorNVMWriteSt = E_NOT_OK;
                MotorNVMWriteCnt = FALSE;
                WriteMotorPosition_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK;
            }
            else
            {
                /*do nothing*/
            }
        }
        else
        {
            Motpos_NvM_Pending_Time++;/*start count*/
            WriteMotorPosition_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_PENDING;
        }
    }
    else
    {
        MotorNVMWriteCnt = FALSE;
        WriteMotorPosition_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK;
    }

    /*80ms complete storage,2ms count plus one, >1600ms error*/
    if((Motpos_NvM_Pending_Time > 800u) && (MotorNVM_NvMultiBlockStatus == NVM_REQ_PENDING))
    {
        MotorNVMWriteCnt = FALSE;
        WriteMotorPosition_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK;
        (void)Rte_Call_Event_ID_NVM_REQ_PENDING_MOTPOS_WRITE_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
    }
    else
    {
        /*do nothing*/
    }

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return WriteMotorPosition_retValue;
}


#define PpNvmInterfaceServer_NvmInterface_WriteMotorPosition_STOP_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"

#define PpNvmInterfaceServer_NvmInterface_WriteSteeringAngle_START_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: PpNvmInterfaceServer_NvmInterface_WriteSteeringAngle
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_Event_ID_NVM_REQ_PENDING_ANGLEOFFSET_WRITE_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_GetErrorStatus(NvM_RequestResultType*);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_RestorePRAMBlockDefaults();
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************
 *  Std_ReturnType Rte_Call_PS_NvMBlock_AngleOffset_WritePRAMBlock();
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

 *  ***************************
 *  The server application errors:
 *   - NVM_IS_NOT_OK    2U
 *   - NVM_IS_OK    1U
 *   - NVM_IS_PENDING    3U
 *  ***************************
*************************************************************************************************************************/

Std_ReturnType PpNvmInterfaceServer_NvmInterface_WriteSteeringAngle(sint16 SteeringAngle_s16p4)
{

    /* Local Data Declaration */


    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    static Std_ReturnType WriteSteeringAngle_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_PENDING;
    static uint32 Angle_NvM_Pending_Time = 0;
    static boolean AngleNVMWriteCnt = FALSE;
    static Std_ReturnType AngleNVMWriteSt = E_NOT_OK;
    static NvM_RequestResultType AngleNVM_NvMultiBlockStatus = NVM_REQ_PENDING;

    if(FALSE == AngleNVMWriteCnt)
    {
        NvMBlock_AngleOffset_Rambuff[0] = (uint8)( ((uint16)SteeringAngle_s16p4) >> 8);
        NvMBlock_AngleOffset_Rambuff[1] = (uint8)( ((uint16)SteeringAngle_s16p4) & 0xFFU);
        AngleNVMWriteSt = Rte_Call_PS_NvMBlock_AngleOffset_WritePRAMBlock();
        AngleNVMWriteCnt =TRUE;
        Angle_NvM_Pending_Time = 0;
    }
    else
    {

    }

    if(AngleNVMWriteSt == E_OK)
    {
        (void)Rte_Call_PS_NvMBlock_AngleOffset_GetErrorStatus(&AngleNVM_NvMultiBlockStatus);
        if(NVM_REQ_PENDING != AngleNVM_NvMultiBlockStatus)
        {
            if(AngleNVM_NvMultiBlockStatus == NVM_REQ_OK)
            {
                AngleNVMWriteSt = E_NOT_OK;
                AngleNVMWriteCnt = FALSE;
                WriteSteeringAngle_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_OK;
                (void)Rte_Write_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04(SteeringAngle_s16p4);
                (void)Rte_Call_Event_ID_NVM_REQ_PENDING_ANGLEOFFSET_WRITE_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_PASSED);
            }
            else if(AngleNVM_NvMultiBlockStatus == NVM_REQ_NOT_OK)
            {
                AngleNVMWriteSt = E_NOT_OK;
                AngleNVMWriteCnt = FALSE;
                WriteSteeringAngle_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK;
            }
            else
            {
                /*do nothing*/
            }
        }
        else
        {
            Angle_NvM_Pending_Time++;
            WriteSteeringAngle_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_PENDING;
        }
    }
    else
    {
        AngleNVMWriteCnt = FALSE;
        WriteSteeringAngle_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK;
    }

    /*10ms complete storage,2ms counts plus one, >200ms error*/
    if((Angle_NvM_Pending_Time > 1500u) && (AngleNVM_NvMultiBlockStatus == NVM_REQ_PENDING))
    {
        AngleNVMWriteCnt = FALSE;
        WriteSteeringAngle_retValue = RTE_E_PiNvmInterfaceServer_NVM_IS_NOT_OK;
        (void)Rte_Call_Event_ID_NVM_REQ_PENDING_ANGLEOFFSET_WRITE_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
    }
    else
    {
        /*do nothing*/
    }

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

    /* return */
    return WriteSteeringAngle_retValue;
}


#define PpNvmInterfaceServer_NvmInterface_WriteSteeringAngle_STOP_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"

#define RCtApNvmInterface_2ms_START_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RCtApNvmInterface_2ms
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on TimingEvent every 2ms
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== SR interfaces =========================================== *
 *  SR Read port by dataReceivePointByArguments
 *  -------------------------------------------
 *  Std_ReturnType Rte_Read_PpDMSOutput_DMS_FunctionState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpDMSOutput_DMS_StyleSelect_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10(sint16 *);
 *  Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4(sint16 *);
 *  Std_ReturnType Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0(uint8 *);
 *  Std_ReturnType Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0(uint8 *);

 *  SR Write port by dataSendPoints
 *  -------------------------------------------
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_AngleOffset_s16p04(sint16);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_FcLongTermCompNvm_s16p10(sint16);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_MotorPosCalData(const IdtMotorPosCalData *);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnAngle_s16p4(sint16);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_NegativeLearnState_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_PdcLongTermCompNvm_s16p10(sint16);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnAngle_s16p4(sint16);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_PositiveLearnState_u8p0(uint8);
 *  Std_ReturnType Rte_Write_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0(uint8);

*************************************************************************************************************************/
boolean Tas_CleanAngle_Status = FALSE;
boolean Tas_ReStudyAngle_Status = FALSE;
boolean AppIf_ClearSoftEndStudy_flag;
void RCtApNvmInterface_2ms(void)
{

    /* Local Data Declaration */

    /*********************************************************************************************************************
    * DO NOT REMOVE THIS COMMENT!           << Start of runnable implementation >>             DO NOT REMOVE THIS COMMENT!
    * Start of example code                                                                     allows user customization
    *********************************************************************************************************************/

    static uint8 ReadPtrData_DMS_StyleSelect_u8p0 = 0;
    static uint8 ReadPtrData_NegativeLearnState_u8p0 = 0;
    static sint16 ReadPtrData_NegativeLearnAngle_s16p4 = 0;
    static uint8 ReadPtrData_PositiveLearnState_u8p0 = 0;
    static sint16 ReadPtrData_PositiveLearnAngle_s16p4 = 0;
    static sint16 ReadPtrData_Pdc_LongTermCalTorque_s16p10 = 0;
    static sint16 ReadPtrData_FricComp_LongTermCalTorque_s16p10 = 0;
    static uint8 NvM_StateMachine_SystemMode = 0;
    #if Dms_Used
    static uint8 Last_DMS_Mode = 1;
    #endif

    (void)Rte_Read_PpStateMachineOutput_StateMachine_SystemMode_u8p0(&NvM_StateMachine_SystemMode);
    if(NvM_StateMachine_SystemMode >= 4u)
    {
        (void)Rte_Read_PpDMSOutput_DMS_StyleSelect_u8p0(&ReadPtrData_DMS_StyleSelect_u8p0);
        if(ReadPtrData_DMS_StyleSelect_u8p0 != NvMBlock_DMS_St_Rambuff[0])
        {
            #if Dms_Used
            Last_DMS_Mode = NvMBlock_DMS_St_Rambuff[0];
            if(ReadPtrData_DMS_StyleSelect_u8p0 == 0xffu)
            {
                NvMBlock_DMS_St_Rambuff[0] = Last_DMS_Mode;
                (void)Rte_Write_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0(NvMBlock_DMS_St_Rambuff[0]);
            }
            #else
            if(ReadPtrData_DMS_StyleSelect_u8p0 == 0xffu)
            {
                NvMBlock_DMS_St_Rambuff[0] = 1;
                (void)Rte_Write_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0(NvMBlock_DMS_St_Rambuff[0]);
            }
            #endif
            else
            {
            
                NvMBlock_DMS_St_Rambuff[0] = ReadPtrData_DMS_StyleSelect_u8p0;
                (void)Rte_Write_PpNvmInterfaceOutput_NvmInterface_StyleSelect_u8p0(NvMBlock_DMS_St_Rambuff[0]);
            }
        }
        else
        {
            /*do nothing*/
        }
    }
    else
    {
        /*do nothing*/
    }

    if((NvM_StateMachine_SystemMode == 5u) || (NvM_StateMachine_SystemMode == 6u))
    {
        /*SEnd*/
        (void)Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnState_u8p0(&ReadPtrData_NegativeLearnState_u8p0);
        (void)Rte_Read_PpSEndSdyOutput_SoftEndStudy_NegativeLearnAngle_s16p4(&ReadPtrData_NegativeLearnAngle_s16p4);
        if(ReadPtrData_NegativeLearnState_u8p0 == 0u)
        {
            NvMBlock_SEndSdyAngle_Rambuff[2] = 0;
        }
        else if(ReadPtrData_NegativeLearnState_u8p0 == 1u)
        {
            NvMBlock_SEndSdyAngle_Rambuff[0] = (uint8)( ((uint16)ReadPtrData_NegativeLearnAngle_s16p4) >> 8 );
            NvMBlock_SEndSdyAngle_Rambuff[1] = (uint8)( ((uint16)ReadPtrData_NegativeLearnAngle_s16p4) & 0xFFU );
            NvMBlock_SEndSdyAngle_Rambuff[2] = 1;
        }
        else if(ReadPtrData_NegativeLearnState_u8p0 == 2u)
        {
            NvMBlock_SEndSdyAngle_Rambuff[0] = (uint8)( ((uint16)ReadPtrData_NegativeLearnAngle_s16p4) >> 8 );
            NvMBlock_SEndSdyAngle_Rambuff[1] = (uint8)( ((uint16)ReadPtrData_NegativeLearnAngle_s16p4) & 0xFFU );
            NvMBlock_SEndSdyAngle_Rambuff[2] = 2;
        }
        else
        {
            /*do nothing*/
        }

        (void)Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnState_u8p0(&ReadPtrData_PositiveLearnState_u8p0);
        (void)Rte_Read_PpSEndSdyOutput_SoftEndStudy_PositiveLearnAngle_s16p4(&ReadPtrData_PositiveLearnAngle_s16p4);
        if(ReadPtrData_PositiveLearnState_u8p0 == 0u)
        {
            NvMBlock_SEndSdyAngle_Rambuff[5] = 0;
        }
        else if(ReadPtrData_PositiveLearnState_u8p0 == 1u)
        {
            NvMBlock_SEndSdyAngle_Rambuff[3] = (uint8)( ((uint16)ReadPtrData_PositiveLearnAngle_s16p4) >> 8 );
            NvMBlock_SEndSdyAngle_Rambuff[4] = (uint8)( ((uint16)ReadPtrData_PositiveLearnAngle_s16p4) & 0xFFU );
            NvMBlock_SEndSdyAngle_Rambuff[5] = 1;
        }
        else if(ReadPtrData_PositiveLearnState_u8p0 == 2u)
        {
            NvMBlock_SEndSdyAngle_Rambuff[3] = (uint8)( ((uint16)ReadPtrData_PositiveLearnAngle_s16p4) >> 8 );
            NvMBlock_SEndSdyAngle_Rambuff[4] = (uint8)( ((uint16)ReadPtrData_PositiveLearnAngle_s16p4) & 0xFFU );
            NvMBlock_SEndSdyAngle_Rambuff[5] = 2;
        }
        else
        {
            /*do nothing*/
        }

        /*PDC*/
        (void)Rte_Read_PpPdcOutput_Pdc_LongTermCalTorqueMemory_s16p10(&ReadPtrData_Pdc_LongTermCalTorque_s16p10);
        NvMBlock_Pdc_LongTermCalTorque_Rambuff[0] = (uint8)( ((uint16)ReadPtrData_Pdc_LongTermCalTorque_s16p10) >> 8 );
        NvMBlock_Pdc_LongTermCalTorque_Rambuff[1] = (uint8)( ((uint16)ReadPtrData_Pdc_LongTermCalTorque_s16p10) & 0xFFU );

        /*FricComp*/
        (void)Rte_Read_PpFricCompOutput_FricComp_LongTermCalTorqueMemory_s16p10(&ReadPtrData_FricComp_LongTermCalTorque_s16p10);
        NvMBlock_FricComp_LongTermCalTorque_Rambuff[0] = (uint8)( ((uint16)ReadPtrData_FricComp_LongTermCalTorque_s16p10) >> 8 );
        NvMBlock_FricComp_LongTermCalTorque_Rambuff[1] = (uint8)( ((uint16)ReadPtrData_FricComp_LongTermCalTorque_s16p10) & 0xFFU );
    }
    else
    {
        /*do nothing*/
    }

    if((Tas_CleanAngle_Status == TRUE) || (Tas_ReStudyAngle_Status == TRUE))
    {
        AppIf_ClearSoftEndStudy_flag = 1;
        if((NvMBlock_SEndSdyAngle_Rambuff[2] == 0u)  && (NvMBlock_SEndSdyAngle_Rambuff[5] == 0u))
        {
            AppIf_ClearSoftEndStudy_flag = 0;
            Tas_CleanAngle_Status = FALSE;
            Tas_ReStudyAngle_Status = FALSE;
        }
    }
    else
    {
        /*do nothing*/
    }

    if(NvM_ReadAll_Distribute_Flag == FALSE)
    {
        (void)Rte_Call_Event_ID_NVM_READALL_TIMEOUT_FAILURE_SetEventStatus(DEM_EVENT_STATUS_FAILED);
    }
    else
    {
        /*do nothing*/
    }

    /*********************************************************************************************************************
    * End of example code                                                                       allows user customization
    * DO NOT REMOVE THIS COMMENT!           << End of runnable implementation >>               DO NOT REMOVE THIS COMMENT!
    *********************************************************************************************************************/

}


#define RCtApNvmInterface_2ms_STOP_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"

#define RctApNvmInterface_Init_START_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"
/*************************************************************************************************************************
 * Runnable Entity Name: RctApNvmInterface_Init
 *------------------------------------------------------------------------------------------------------------------------
 * Executed if at least one of the following trigger conditions occurred:
 *   - triggered on InitEvent run just once
 *************************************************************************************************************************
 *
 *************************************************************************************************************************

 * ======================================== CS interfaces =========================================== *
 *  Std_ReturnType Rte_Call_Event_ID_NVM_READALL_TIMEOUT_FAILURE_SetEventStatus(Dem_EventStatusType);
 *    ***************************
 *    Return application errors:
 *     - E_NOT_OK    1U
 *     - E_OK    0U
 *    ***************************

*************************************************************************************************************************/

void RctApNvmInterface_Init(void)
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


#define RctApNvmInterface_Init_STOP_SEC_CODE_DEFAULT
#include "CpApNvmInterface_MemMap.h"

