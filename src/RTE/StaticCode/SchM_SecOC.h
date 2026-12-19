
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
 * @file              : SchM_SecOC.h
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:14
 * @customer          : iSoft
 * @description       : Module Interlink Header
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/
/* PRQA S 1513, 3451, 3449 EOF */ /* VL_Rte_Redeclaration */
/* PRQA S 1753 EOF */ /* VL_Rte_NoDefination */
/* PRQA S 1709 EOF */ /* VL_Rte_UniqueDefinition */
#ifndef SCHM_SECOC_H
#define SCHM_SECOC_H

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */
#include "SchM_SecOC_Type.h"




extern void SecOC_MainFunctionRx(void);
extern void SecOC_MainFunctionTx(void);


/* ExclusiveArea : TxData */
extern void SchM_Enter_SecOC_TxData(void);
extern void SchM_Exit_SecOC_TxData(void);
/* ExclusiveArea : RxData */
extern void SchM_Enter_SecOC_RxData(void);
extern void SchM_Exit_SecOC_RxData(void);
/* ExclusiveArea : Authentication */
extern void SchM_Enter_SecOC_Authentication(void);
extern void SchM_Exit_SecOC_Authentication(void);










#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* SCHM_SECOC_H */

