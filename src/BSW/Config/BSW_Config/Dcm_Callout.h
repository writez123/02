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
 *  @file               : Dcm_Callout.h
 *  @author             : iSoft
 *  @date               : 2026-10-26 17:51:58
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

#ifndef DCM_CALLOUT_H_
#define DCM_CALLOUT_H_

#include "Rte_Dcm_Type.h"

/********* PreConditon Check ***********************/
/*PreConditon Check*/
/** DO NOT CHANGE THIS COMMENT!
 * <USERBLOCK Dcm_Rte_PreConditonCheck>
 */

/* custom code.... */
extern Std_ReturnType Dcm_Rte_PreConditonCheck;

/** DO NOT CHANGE THIS COMMENT!
 * </USERBLOCK>
 */
extern Std_ReturnType RTE_PreConditonCheck(void);

extern Std_ReturnType SchM_PerformReset(Rte_ModeType_DcmEcuReset Reset);

/***************************Did Part****************************************/

/***************************Routine Part****************************************/

/***************************Security Part****************************************/
/* PRQA S 0777,0779++ */ /* MISRA Rule 1.3,5.1,5.2 */
extern  Std_ReturnType  Rte_CompareKey_0x2( const  uint8*  Key,Dcm_OpStatusType  OpStatus,Dcm_NegativeResponseCodeType*  ErrorCode );
extern  Std_ReturnType  Rte_CompareKey_0x1( const  uint8*  Key,Dcm_OpStatusType  OpStatus,Dcm_NegativeResponseCodeType*  ErrorCode );

extern  Std_ReturnType  Rte_GetSecurityAttemptCounter_0x2( Dcm_OpStatusType  OpStatus,  uint8*  AttemptCounter );
extern  Std_ReturnType  Rte_GetSecurityAttemptCounter_0x1( Dcm_OpStatusType  OpStatus,  uint8*  AttemptCounter );

extern  Std_ReturnType  Rte_GetSeed_0x2(Dcm_OpStatusType OpStatus,uint8* Seed,Dcm_NegativeResponseCodeType* ErrorCode);
extern  Std_ReturnType  Rte_GetSeed_0x1(Dcm_OpStatusType OpStatus,uint8* Seed,Dcm_NegativeResponseCodeType* ErrorCode);

extern  Std_ReturnType  Rte_SetSecurityAttemptCounter_0x2( Dcm_OpStatusType  OpStatus,  uint8  AttemptCounter );
extern  Std_ReturnType  Rte_SetSecurityAttemptCounter_0x1( Dcm_OpStatusType  OpStatus,  uint8  AttemptCounter );
/* PRQA S 0777,0779-- */ /* MISRA Rule 1.3,5.1,5.2 */

#endif /* DCM_CALLOUT_H_ */

