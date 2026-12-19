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
 * @file              : Rte_Cbk.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:14
 * @customer          : iSoft
 * @description       : Callback header file
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/
 
#ifndef RTE_CBK_H
#define RTE_CBK_H
/* PRQA S 1513, 1510, 1707 EOF */ /* VL_Rte_Redeclaration */
/* PRQA S 1712 EOF */ /* VL_Rte_SimilarIdentifier */
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_Internal.h"
#include "Rte_DataHandleType.h"
/*******************************************************************************
**                      Global Macros                                         **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Declaration                               **
*******************************************************************************/

/*******************************************************************************
**                      Global Functions                                      **
*******************************************************************************/

/* COM Callbacks Function */
void Rte_COMCbk_ComSignal_CanNmEira_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2E0_Sig_1_U48_CAN1_Rx_0x2E0_SecOC_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN_TSyn_Rx_CAN1_Rx_0x2D0_TSyn_Slave_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2B1_Cyclic_PN29_Sig_CAN1_Rx_0x2B1_Cyclic_PN29_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2B0_Cyclic_PN17_Sig_CAN1_Rx_0x2B0_Cyclic_PN17_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A0_Sig_2_U2_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A0_Sig_1_U1_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A0_Sig_7_U31_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A0_Sig_6_U23_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A0_Sig_5_U15_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A0_Sig_4_U6_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A0_Sig_3_U4_CAN1_Rx_0x2A0_Cyclic_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A1_Sig_2_U2_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A1_Sig_1_U1_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A1_Sig_7_U32_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A1_Sig_6_U24_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A1_Sig_5_U16_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A1_Sig_4_U8_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A1_Sig_3_U4_CAN1_Rx_0x2A1_Event_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbkRxTOut_CAN1_Rx_0x2A2_Sig_8_U8_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_7_U7_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_6_U6_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_3_U3_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_12_U32_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_11_U24_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_10_U16_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_5_U5_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_4_U4_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_2_U2_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_1_U1_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A2_Sig_9_U12_CAN1_Rx_0x2A2_Mixed_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_11_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_10_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_9_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_8_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_7_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_6_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_5_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_4_U32_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_3_U16_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_2_U8_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_1_U4_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x2A3_Sig_RollingCounter_CAN1_Rx_0x2A3_Cyclic_Counter_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_CAN1_Rx_0x18501032_J1939Rx01_Sig_1_U8_N40_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbk_Rx_0x2C0_E2E_P01_CAN1_Rx_0x2C0_E2E_P01_CONTROLLER_0_ECU_Rx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3E0_Sig_1_U48_CAN1_Tx_0x3E0_SecOC_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN_TSyn_Tx_CAN1_Tx_0x3D0_TSyn_Master_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3B1_Cyclic_PN29_Sig_CAN1_Tx_0x3B1_Cyclic_PN29_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3B0_Cyclic_PN17_Sig_CAN1_Tx_0x3B0_Cyclic_PN17_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_2_U2_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_1_U1_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_7_U31_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_6_U23_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_5_U15_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_4_U6_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A0_Sig_3_U4_CAN1_Tx_0x3A0_Cyclic_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_2_U2_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_1_U1_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_7_U32_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_6_U24_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_5_U16_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_4_U8_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A1_Sig_3_U4_CAN1_Tx_0x3A1_Event_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_8_U8_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_7_U7_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_6_U6_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_5_U5_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_12_U32_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_11_U24_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_10_U16_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_4_U4_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_3_U3_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_2_U2_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_1_U1_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A2_Sig_9_U12_CAN1_Tx_0x3A2_Mixed_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_11_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_10_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_9_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_8_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_7_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_6_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_5_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_4_U32_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_3_U16_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_2_U8_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_1_U4_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x3A3_Sig_RollingCounter_CAN1_Tx_0x3A3_Cyclic_Counter_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_CAN1_Tx_0x18401032_J1939tx01_Sig_1_U8_N40_CONTROLLER_0_ECU_Tx(void);

void Rte_COMCbkTAck_Tx_0x3C0_E2E_P01_CAN1_Tx_0x3C0_E2E_P01_CONTROLLER_0_ECU_Tx(void);



#endif /* RTE_CBK_H */

