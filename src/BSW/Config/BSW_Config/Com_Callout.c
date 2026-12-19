/*==============================================================================*/
/**
 *
 * Copyright (C) iSOFT   (2023)
 *
 * All rights reserved.
 *
 * This document contains proprietary information belonging to iSOFT.
 * Passing on and copying of this document, and communication
 * of its contents is not permitted without prior written authorization.
 * 
 ********************************************************************************
 * 
 *  @MCU                : FC7240F2MDS
 *  @file               : Com_Callout.c
 *  @author             : iSoft
 *  @date               : 2026-10-26 17:51:58
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#include "ComStack_Types.h"
#include "Com_Callout.h"
/** DO NOT CHANGE THIS COMMENT!
 * <USERBLOCK User Includes>
 */
/* Header file defined by User */
/** DO NOT CHANGE THIS COMMENT!
 * </USERBLOCK>
 */

#define COM_START_SEC_CODE
#include "Com_MemMap.h"
/* PRQA S 1532 ++ */ /* MISRA Rule 8.7 */
boolean Rte_E2E_Tx_0x3C0_P01_IpduCallOut(
    PduIdType PduId,
    PduInfoType* PduInfoPtr
)
{
/** DO NOT CHANGE THIS COMMENT!
 * <USERBLOCK Rte_E2E_Tx_0x3C0_P01_IpduCallOut>
 */
/* ComIPduCallout Rte_E2E_Tx_0x3C0_P01_IpduCallOut code defined by User */
boolean ret = TRUE;
return ret;
/** DO NOT CHANGE THIS COMMENT!
 * </USERBLOCK>
 */
}
boolean Rte_E2E_Rx_0x2C0_P01_IpduCallOut(
    PduIdType PduId,
    const PduInfoType* PduInfoPtr
)
{
/** DO NOT CHANGE THIS COMMENT!
 * <USERBLOCK Rte_E2E_Rx_0x2C0_P01_IpduCallOut>
 */
/* ComIPduCallout Rte_E2E_Rx_0x2C0_P01_IpduCallOut code defined by User */
boolean ret = TRUE;
return ret;
/** DO NOT CHANGE THIS COMMENT!
 * </USERBLOCK>
 */
}
boolean IPDU_COM_CAN1_Rx_0x2A1_Callout(
    PduIdType PduId,
    const PduInfoType* PduInfoPtr
)
{
/** DO NOT CHANGE THIS COMMENT!
 * <USERBLOCK IPDU_COM_CAN1_Rx_0x2A1_Callout>
 */
/* ComIPduCallout IPDU_COM_CAN1_Rx_0x2A1_Callout code defined by User */
boolean ret = TRUE;
return ret;
/** DO NOT CHANGE THIS COMMENT!
 * </USERBLOCK>
 */
}
boolean IPDU_COM_CAN1_Rx_0x2A2_Mixed_Callout(
    PduIdType PduId,
    const PduInfoType* PduInfoPtr
)
{
/** DO NOT CHANGE THIS COMMENT!
 * <USERBLOCK IPDU_COM_CAN1_Rx_0x2A2_Mixed_Callout>
 */
/* ComIPduCallout IPDU_COM_CAN1_Rx_0x2A2_Mixed_Callout code defined by User */
boolean ret = TRUE;
return ret;
/** DO NOT CHANGE THIS COMMENT!
 * </USERBLOCK>
 */
}
/* PRQA S 1532 -- */ /* MISRA Rule 8.7 */
 #define COM_STOP_SEC_CODE
 #include "Com_MemMap.h"
/*******************************************************************************
**                      End of file                                           **
*******************************************************************************/

