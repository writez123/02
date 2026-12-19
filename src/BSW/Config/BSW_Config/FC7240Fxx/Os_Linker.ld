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
 * @file              : Os_Linker.ld
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:21
 * @customer          : iSoft
 * @description       : Configuration parameter of OS
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

/* ================================================= global symbol test================================================= */
SECTIONS
{
  .DEFAULT_CODE  ALIGN(4):
  {
    "*(CODE.GLOBAL.OS.*)"
    . = ALIGN(4);
  } > PFLASH
  
  .DEFAULT_CODE_FAST  ALIGN(4):
  {
    __code_fast_start = .;
    "*(CODE_FAST.GLOBAL.OS.*)"
    . = ALIGN(4);
    __code_fast_end = .;
  } > PFLASH
  
  .DEFAULT_CONST  ALIGN(4):
  {
    "*(CONST.GLOBAL.OS.*)"
    . = ALIGN(4);
  } > PFLASH

  .DEFAULT_CONFIG_DATA ALIGN(4):
  {
    "*(CONFIG_DATA.GLOBAL.OS.*)"
    . = ALIGN(4);
  } > PFLASH

  .DEFAULT_VAR_CLONE (NOLOAD) ALIGN(4):
  {
    __os_var_clone_global_start = .;
    "*(VAR_CLONE.GLOBAL.OS.*)"
    . = ALIGN(4);
    __os_var_clone_global_end = .;
  } > DTCM

  .VAR_CLEARED_CORE0 (NOLOAD) ALIGN(4):
  {
    __os_cleared_core0_start = .;
    "*(VAR_CLEARED.CORE0.OS.*)"
    . = ALIGN(4);
    __os_cleared_core0_end = .;
  } > DTCM

  .DEFAULT_VAR_CLEARED (NOLOAD) ALIGN(4):
  {
    __os_cleared_global_start = .;
    "*(VAR_CLEARED.GLOBAL.OS.*)"
    . = ALIGN(4);
    __os_cleared_global_end = .;
  } > DTCM

}



/* ============================================= code section allocation  =========================================== */



/* OS-Application Data */
