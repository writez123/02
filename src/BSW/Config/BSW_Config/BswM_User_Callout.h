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
**  FILENAME    : BswM_User_Callout.h                                         **
**                                                                            **
**  Created on  :                                                             **
**  Author      :                                                             **
**  Vendor      :                                                             **
**  DESCRIPTION : BswM pre-compile configuration MACROs                       **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform R19-11                      **
**                                                                            **
*******************************************************************************/
#ifndef BSWM_USER_CALLOUT_H
#define BSWM_USER_CALLOUT_H

#define REQID_KL15    15
#define KL15_ON 0
#define KL15_OFF 1

#define REQID_Program   20
#define ProgramTrue 0
#define ProgramFalse 1

#define REQID_TBOXINDSLEEP 600
#define TBOXIND_SLEEP 2
#define TBOXIND_NOTSLEEP 0

#define GENERIC_CANSMBUSOFF_NO_COM 						0
#define GENERIC_CANSMBUSOFF_BUSOFF_SILENT				1

#define GENERIC_COMCONTROL_ON      				        1
#define GENERIC_COMCONTROL_OFF              			0

#define GENERIC_ECU_SLEEP_ALLOWED 			            1
#define GENERIC_ECU_SLEEP_NOT_ALLOWED               	0


#define BL_SOFTVERSION         0x8009ffc0u   //Boot version address
#define BASE_BL_SOFTVERSION    0x80077fc0u   //BaseaseBoot version address

typedef struct
{
	char customerinformation[6];
	char hardtype[7];
    char versionnum[2];
    char subversionnum[2];
    char rsvd[4];
}AppSoftVersionTypes;

typedef struct
{
	char customerinformation[3];
	char hardtype[6];
    char versionnum[1];
    char subversionnum[2];
    char rsvd[2];
}BootSoftVersionTypes;

typedef struct
{
  char customerinformation[3];
  char hardtype[5];
  char versionnum[1];
  char subversionnum[2];
  char rsvd[2];
}BaseBootSoftVersionTypes;

extern void GeneralRequestCheck(void);
extern void BswMEcuMStateSwitchRun(void);
extern void GeneralRequestProgramCheck(void);
extern void BswM_WdgEnable(void);

#endif
