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
 *  @file               : Rte_Dem.h
 *  @author             : iSoft
 *  @date               : 2026-04-08 10:54:30
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#ifndef RTEDEM_H
#define RTEDEM_H

#include "Dem_Types.h"

extern Std_ReturnType  Rte_ReadData_DID_0x0110_Data( uint8* Buffer );
extern Std_ReturnType  Rte_ReadData_DID_0x0111_Data( uint8* Buffer );

#endif /*RTEDEM_H*/
