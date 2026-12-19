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
 * @file              : Os_Alarm_Cfg.c
 * @license           : 
 * @licenseExpiryDate : 
 * @date              : 2026-10-26 17:52:20
 * @customer          : iSoft
 * @description       : Configuration parameter of OS
 * @toolVersion       : 2.2.0.3
 **********************************************************************************************************************/

/* =================================================== inclusions =================================================== */
#include "Os_Alarm.h"
#include "Os_Appl.h"
#include "Os_Task.h"
#include "Os_Kernel.h"
#include "Os_Counter.h"
#include "Os_Event.h"
#include "Os_Hook.h"
#include "Os_Err.h"

/* ===================================================== macros ===================================================== */

/* ================================================ type definitions ================================================ */

/* ========================================== internal function declarations ======================================== */
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_BSW_179_1ms_Core0(void);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_BSW_159_2ms_Core0(void);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_BSW_139_5ms_Core0(void);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_BSW_119_10ms_Core0(void);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_175_1ms_Core0(void);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_155_2ms_Core0(void);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_135_5ms_Core0(void);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_115_10ms_Core0(void);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_95_20ms_Core0(void);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_75_50ms_Core0(void);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_55_100ms_Core0(void);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

/* ============================================ internal data definitions =========================================== */

/* ============================================ external data definitions =========================================== */

/* ========================================== external function definitions ========================================= */

/* ========================================== internal function definitions ========================================= */

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_BSW_179_1ms_Core0(void)
{
    StatusType status = E_OK;
    status = Os_ActivateTask(OsTask_Trusted_BSW_179_1ms_Core0);
    if (status != E_OK)
    {
        /* PRQA S 3678 ++ */ /* VL_Os_3678 */
        Os_SCBType *pScb = Os_GetCurrentContext();
        /* PRQA S 3678 -- */
        Os_TraceErrorHook(OSError_Save_ActivateTask(OsTask_Trusted_BSW_179_1ms_Core0),
                          OSServiceId_ActivateTask,
                          status, pScb); /* PRQA S 3138, 3141 */ /* VL_Os_PlatformNoDef */
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_BSW_159_2ms_Core0(void)
{
    StatusType status = E_OK;
    status = Os_ActivateTask(OsTask_Trusted_BSW_159_2ms_Core0);
    if (status != E_OK)
    {
        /* PRQA S 3678 ++ */ /* VL_Os_3678 */
        Os_SCBType *pScb = Os_GetCurrentContext();
        /* PRQA S 3678 -- */
        Os_TraceErrorHook(OSError_Save_ActivateTask(OsTask_Trusted_BSW_159_2ms_Core0),
                          OSServiceId_ActivateTask,
                          status, pScb); /* PRQA S 3138, 3141 */ /* VL_Os_PlatformNoDef */
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_BSW_139_5ms_Core0(void)
{
    StatusType status = E_OK;
    status = Os_ActivateTask(OsTask_Trusted_BSW_139_5ms_Core0);
    if (status != E_OK)
    {
        /* PRQA S 3678 ++ */ /* VL_Os_3678 */
        Os_SCBType *pScb = Os_GetCurrentContext();
        /* PRQA S 3678 -- */
        Os_TraceErrorHook(OSError_Save_ActivateTask(OsTask_Trusted_BSW_139_5ms_Core0),
                          OSServiceId_ActivateTask,
                          status, pScb); /* PRQA S 3138, 3141 */ /* VL_Os_PlatformNoDef */
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_BSW_119_10ms_Core0(void)
{
    StatusType status = E_OK;
    status = Os_ActivateTask(OsTask_Trusted_BSW_119_10ms_Core0);
    if (status != E_OK)
    {
        /* PRQA S 3678 ++ */ /* VL_Os_3678 */
        Os_SCBType *pScb = Os_GetCurrentContext();
        /* PRQA S 3678 -- */
        Os_TraceErrorHook(OSError_Save_ActivateTask(OsTask_Trusted_BSW_119_10ms_Core0),
                          OSServiceId_ActivateTask,
                          status, pScb); /* PRQA S 3138, 3141 */ /* VL_Os_PlatformNoDef */
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_175_1ms_Core0(void)
{
    StatusType status = E_OK;
    status = Os_ActivateTask(OsTask_Trusted_SWC_175_1ms_Core0);
    if (status != E_OK)
    {
        /* PRQA S 3678 ++ */ /* VL_Os_3678 */
        Os_SCBType *pScb = Os_GetCurrentContext();
        /* PRQA S 3678 -- */
        Os_TraceErrorHook(OSError_Save_ActivateTask(OsTask_Trusted_SWC_175_1ms_Core0),
                          OSServiceId_ActivateTask,
                          status, pScb); /* PRQA S 3138, 3141 */ /* VL_Os_PlatformNoDef */
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_155_2ms_Core0(void)
{
    StatusType status = E_OK;
    status = Os_ActivateTask(OsTask_Trusted_SWC_155_2ms_Core0);
    if (status != E_OK)
    {
        /* PRQA S 3678 ++ */ /* VL_Os_3678 */
        Os_SCBType *pScb = Os_GetCurrentContext();
        /* PRQA S 3678 -- */
        Os_TraceErrorHook(OSError_Save_ActivateTask(OsTask_Trusted_SWC_155_2ms_Core0),
                          OSServiceId_ActivateTask,
                          status, pScb); /* PRQA S 3138, 3141 */ /* VL_Os_PlatformNoDef */
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_135_5ms_Core0(void)
{
    StatusType status = E_OK;
    status = Os_ActivateTask(OsTask_Trusted_SWC_135_5ms_Core0);
    if (status != E_OK)
    {
        /* PRQA S 3678 ++ */ /* VL_Os_3678 */
        Os_SCBType *pScb = Os_GetCurrentContext();
        /* PRQA S 3678 -- */
        Os_TraceErrorHook(OSError_Save_ActivateTask(OsTask_Trusted_SWC_135_5ms_Core0),
                          OSServiceId_ActivateTask,
                          status, pScb); /* PRQA S 3138, 3141 */ /* VL_Os_PlatformNoDef */
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_115_10ms_Core0(void)
{
    StatusType status = E_OK;
    status = Os_ActivateTask(OsTask_Trusted_SWC_115_10ms_Core0);
    if (status != E_OK)
    {
        /* PRQA S 3678 ++ */ /* VL_Os_3678 */
        Os_SCBType *pScb = Os_GetCurrentContext();
        /* PRQA S 3678 -- */
        Os_TraceErrorHook(OSError_Save_ActivateTask(OsTask_Trusted_SWC_115_10ms_Core0),
                          OSServiceId_ActivateTask,
                          status, pScb); /* PRQA S 3138, 3141 */ /* VL_Os_PlatformNoDef */
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_95_20ms_Core0(void)
{
    StatusType status = E_OK;
    status = Os_ActivateTask(OsTask_Trusted_SWC_95_20ms_Core0);
    if (status != E_OK)
    {
        /* PRQA S 3678 ++ */ /* VL_Os_3678 */
        Os_SCBType *pScb = Os_GetCurrentContext();
        /* PRQA S 3678 -- */
        Os_TraceErrorHook(OSError_Save_ActivateTask(OsTask_Trusted_SWC_95_20ms_Core0),
                          OSServiceId_ActivateTask,
                          status, pScb); /* PRQA S 3138, 3141 */ /* VL_Os_PlatformNoDef */
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_75_50ms_Core0(void)
{
    StatusType status = E_OK;
    status = Os_ActivateTask(OsTask_Trusted_SWC_75_50ms_Core0);
    if (status != E_OK)
    {
        /* PRQA S 3678 ++ */ /* VL_Os_3678 */
        Os_SCBType *pScb = Os_GetCurrentContext();
        /* PRQA S 3678 -- */
        Os_TraceErrorHook(OSError_Save_ActivateTask(OsTask_Trusted_SWC_75_50ms_Core0),
                          OSServiceId_ActivateTask,
                          status, pScb); /* PRQA S 3138, 3141 */ /* VL_Os_PlatformNoDef */
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
static void AlarmCallback_OsAlarm_Trusted_SWC_55_100ms_Core0(void)
{
    StatusType status = E_OK;
    status = Os_ActivateTask(OsTask_Trusted_SWC_55_100ms_Core0);
    if (status != E_OK)
    {
        /* PRQA S 3678 ++ */ /* VL_Os_3678 */
        Os_SCBType *pScb = Os_GetCurrentContext();
        /* PRQA S 3678 -- */
        Os_TraceErrorHook(OSError_Save_ActivateTask(OsTask_Trusted_SWC_55_100ms_Core0),
                          OSServiceId_ActivateTask,
                          status, pScb); /* PRQA S 3138, 3141 */ /* VL_Os_PlatformNoDef */
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
static const Os_AlarmAutostartCfgType Os_AlarmAutostartCfg_OsAlarm_Trusted_BSW_179_1ms_Core0 =
{
    510U,                      /*osAlarmStartTime*/
    10U,                      /*osAlarmCycleTime*/
    OSDEFAULTAPPMODE,               /*osAlarmAppMode*/
    OS_ALARM_AUTOSTART_RELATIVE,   /*osAlarmAutostartType*/
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
static const Os_AlarmAutostartCfgType Os_AlarmAutostartCfg_OsAlarm_Trusted_BSW_159_2ms_Core0 =
{
    520U,                      /*osAlarmStartTime*/
    20U,                      /*osAlarmCycleTime*/
    OSDEFAULTAPPMODE,               /*osAlarmAppMode*/
    OS_ALARM_AUTOSTART_RELATIVE,   /*osAlarmAutostartType*/
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
static const Os_AlarmAutostartCfgType Os_AlarmAutostartCfg_OsAlarm_Trusted_BSW_139_5ms_Core0 =
{
    550U,                      /*osAlarmStartTime*/
    50U,                      /*osAlarmCycleTime*/
    OSDEFAULTAPPMODE,               /*osAlarmAppMode*/
    OS_ALARM_AUTOSTART_RELATIVE,   /*osAlarmAutostartType*/
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
static const Os_AlarmAutostartCfgType Os_AlarmAutostartCfg_OsAlarm_Trusted_BSW_119_10ms_Core0 =
{
    600U,                      /*osAlarmStartTime*/
    100U,                      /*osAlarmCycleTime*/
    OSDEFAULTAPPMODE,               /*osAlarmAppMode*/
    OS_ALARM_AUTOSTART_RELATIVE,   /*osAlarmAutostartType*/
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
static const Os_AlarmAutostartCfgType Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_175_1ms_Core0 =
{
    510U,                      /*osAlarmStartTime*/
    10U,                      /*osAlarmCycleTime*/
    OSDEFAULTAPPMODE,               /*osAlarmAppMode*/
    OS_ALARM_AUTOSTART_RELATIVE,   /*osAlarmAutostartType*/
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
static const Os_AlarmAutostartCfgType Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_155_2ms_Core0 =
{
    520U,                      /*osAlarmStartTime*/
    20U,                      /*osAlarmCycleTime*/
    OSDEFAULTAPPMODE,               /*osAlarmAppMode*/
    OS_ALARM_AUTOSTART_RELATIVE,   /*osAlarmAutostartType*/
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
static const Os_AlarmAutostartCfgType Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_135_5ms_Core0 =
{
    550U,                      /*osAlarmStartTime*/
    50U,                      /*osAlarmCycleTime*/
    OSDEFAULTAPPMODE,               /*osAlarmAppMode*/
    OS_ALARM_AUTOSTART_RELATIVE,   /*osAlarmAutostartType*/
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
static const Os_AlarmAutostartCfgType Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_115_10ms_Core0 =
{
    600U,                      /*osAlarmStartTime*/
    100U,                      /*osAlarmCycleTime*/
    OSDEFAULTAPPMODE,               /*osAlarmAppMode*/
    OS_ALARM_AUTOSTART_RELATIVE,   /*osAlarmAutostartType*/
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
static const Os_AlarmAutostartCfgType Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_95_20ms_Core0 =
{
    700U,                      /*osAlarmStartTime*/
    200U,                      /*osAlarmCycleTime*/
    OSDEFAULTAPPMODE,               /*osAlarmAppMode*/
    OS_ALARM_AUTOSTART_RELATIVE,   /*osAlarmAutostartType*/
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
static const Os_AlarmAutostartCfgType Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_75_50ms_Core0 =
{
    1000U,                      /*osAlarmStartTime*/
    500U,                      /*osAlarmCycleTime*/
    OSDEFAULTAPPMODE,               /*osAlarmAppMode*/
    OS_ALARM_AUTOSTART_RELATIVE,   /*osAlarmAutostartType*/
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
static const Os_AlarmAutostartCfgType Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_55_100ms_Core0 =
{
    1500U,                      /*osAlarmStartTime*/
    1000U,                      /*osAlarmCycleTime*/
    OSDEFAULTAPPMODE,               /*osAlarmAppMode*/
    OS_ALARM_AUTOSTART_RELATIVE,   /*osAlarmAutostartType*/
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1531 ++ */ /* VL_QAC_OneRefSymbol */
const Os_AlarmCfgType Os_AlarmCfg[CFG_ALARM_MAX] =
/* PRQA S 1531 -- */
{
    {
        &Os_AlarmAutostartCfg_OsAlarm_Trusted_BSW_179_1ms_Core0,  /*osAlarmAutostartRef*/
        &AlarmCallback_OsAlarm_Trusted_BSW_179_1ms_Core0,            /*osAlarmCallback*/
        OS_CORE_ID_0,
        SystemTimer_Core_0,         /*osAlarmCounter*/
    },
    {
        &Os_AlarmAutostartCfg_OsAlarm_Trusted_BSW_159_2ms_Core0,  /*osAlarmAutostartRef*/
        &AlarmCallback_OsAlarm_Trusted_BSW_159_2ms_Core0,            /*osAlarmCallback*/
        OS_CORE_ID_0,
        SystemTimer_Core_0,         /*osAlarmCounter*/
    },
    {
        &Os_AlarmAutostartCfg_OsAlarm_Trusted_BSW_139_5ms_Core0,  /*osAlarmAutostartRef*/
        &AlarmCallback_OsAlarm_Trusted_BSW_139_5ms_Core0,            /*osAlarmCallback*/
        OS_CORE_ID_0,
        SystemTimer_Core_0,         /*osAlarmCounter*/
    },
    {
        &Os_AlarmAutostartCfg_OsAlarm_Trusted_BSW_119_10ms_Core0,  /*osAlarmAutostartRef*/
        &AlarmCallback_OsAlarm_Trusted_BSW_119_10ms_Core0,            /*osAlarmCallback*/
        OS_CORE_ID_0,
        SystemTimer_Core_0,         /*osAlarmCounter*/
    },
    {
        &Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_175_1ms_Core0,  /*osAlarmAutostartRef*/
        &AlarmCallback_OsAlarm_Trusted_SWC_175_1ms_Core0,            /*osAlarmCallback*/
        OS_CORE_ID_0,
        SystemTimer_Core_0,         /*osAlarmCounter*/
    },
    {
        &Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_155_2ms_Core0,  /*osAlarmAutostartRef*/
        &AlarmCallback_OsAlarm_Trusted_SWC_155_2ms_Core0,            /*osAlarmCallback*/
        OS_CORE_ID_0,
        SystemTimer_Core_0,         /*osAlarmCounter*/
    },
    {
        &Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_135_5ms_Core0,  /*osAlarmAutostartRef*/
        &AlarmCallback_OsAlarm_Trusted_SWC_135_5ms_Core0,            /*osAlarmCallback*/
        OS_CORE_ID_0,
        SystemTimer_Core_0,         /*osAlarmCounter*/
    },
    {
        &Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_115_10ms_Core0,  /*osAlarmAutostartRef*/
        &AlarmCallback_OsAlarm_Trusted_SWC_115_10ms_Core0,            /*osAlarmCallback*/
        OS_CORE_ID_0,
        SystemTimer_Core_0,         /*osAlarmCounter*/
    },
    {
        &Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_95_20ms_Core0,  /*osAlarmAutostartRef*/
        &AlarmCallback_OsAlarm_Trusted_SWC_95_20ms_Core0,            /*osAlarmCallback*/
        OS_CORE_ID_0,
        SystemTimer_Core_0,         /*osAlarmCounter*/
    },
    {
        &Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_75_50ms_Core0,  /*osAlarmAutostartRef*/
        &AlarmCallback_OsAlarm_Trusted_SWC_75_50ms_Core0,            /*osAlarmCallback*/
        OS_CORE_ID_0,
        SystemTimer_Core_0,         /*osAlarmCounter*/
    },
    {
        &Os_AlarmAutostartCfg_OsAlarm_Trusted_SWC_55_100ms_Core0,  /*osAlarmAutostartRef*/
        &AlarmCallback_OsAlarm_Trusted_SWC_55_100ms_Core0,            /*osAlarmCallback*/
        OS_CORE_ID_0,
        SystemTimer_Core_0,         /*osAlarmCounter*/
    },
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_ACBType Os_ACB_OsAlarm_Trusted_BSW_179_1ms_Core0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_ACBType Os_ACB_OsAlarm_Trusted_BSW_159_2ms_Core0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_ACBType Os_ACB_OsAlarm_Trusted_BSW_139_5ms_Core0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_ACBType Os_ACB_OsAlarm_Trusted_BSW_119_10ms_Core0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_ACBType Os_ACB_OsAlarm_Trusted_SWC_175_1ms_Core0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_ACBType Os_ACB_OsAlarm_Trusted_SWC_155_2ms_Core0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_ACBType Os_ACB_OsAlarm_Trusted_SWC_135_5ms_Core0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_ACBType Os_ACB_OsAlarm_Trusted_SWC_115_10ms_Core0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_ACBType Os_ACB_OsAlarm_Trusted_SWC_95_20ms_Core0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_ACBType Os_ACB_OsAlarm_Trusted_SWC_75_50ms_Core0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"
static Os_ACBType Os_ACB_OsAlarm_Trusted_SWC_55_100ms_Core0;
#define OS_STOP_SEC_VAR_CLEARED_CORE0_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1531 ++ */ /* VL_QAC_OneRefSymbol */
Os_ACBType* const Os_ACB[CFG_ALARM_MAX] =
/* PRQA S 1531 -- */
{
    /* Core0 */
    &Os_ACB_OsAlarm_Trusted_BSW_179_1ms_Core0,
    &Os_ACB_OsAlarm_Trusted_BSW_159_2ms_Core0,
    &Os_ACB_OsAlarm_Trusted_BSW_139_5ms_Core0,
    &Os_ACB_OsAlarm_Trusted_BSW_119_10ms_Core0,
    &Os_ACB_OsAlarm_Trusted_SWC_175_1ms_Core0,
    &Os_ACB_OsAlarm_Trusted_SWC_155_2ms_Core0,
    &Os_ACB_OsAlarm_Trusted_SWC_135_5ms_Core0,
    &Os_ACB_OsAlarm_Trusted_SWC_115_10ms_Core0,
    &Os_ACB_OsAlarm_Trusted_SWC_95_20ms_Core0,
    &Os_ACB_OsAlarm_Trusted_SWC_75_50ms_Core0,
    &Os_ACB_OsAlarm_Trusted_SWC_55_100ms_Core0,
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"
/* PRQA S 1533 ++*/  /* VL_QAC_OneRefSymbol */
const Os_AlarmIndexType Os_AlarmIdRange[OS_AUTOSAR_CORES] =
/* PRQA S 1533 -- */
{
    /* Core0 */
    {CFG_ALARM_ID_CORE0_BEGIN, CFG_ALARM_ID_CORE0_END},
};
#define OS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Os_MemMap.h"

/* PRQA S 6520, 6610, 6620 EOF */ /* VL_MTR_Os_STVAR, VL_MTR_Os_STCDN, VL_MTR_Os_STSCT */
