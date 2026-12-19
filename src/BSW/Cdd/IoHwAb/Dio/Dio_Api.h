#ifndef _DIO_API_H_
#define _DIO_API_H_

#include "Dio.h"
#include "Std_types.h"

/* DriverOut */
Std_ReturnType Dio_Api_DisableDriverOut(void);
Std_ReturnType Dio_Api_EnableDriverOut(void);

/* DriverSleep */
Std_ReturnType Dio_Api_DisableDriverSleep(void);
Std_ReturnType Dio_Api_EnableDriverSleep(void);

/* EmergencyStop */
//Std_ReturnType Dio_Api_DisableEmergencyStop(void);
//Std_ReturnType Dio_Api_EnableEmergencyStop(void);

/* VCTRL_MCU */
Std_ReturnType Dio_Api_DisableVctrl(void);
Std_ReturnType Dio_Api_EnableVctrl(void);

/* PMIC_DEBUG */
Std_ReturnType Dio_Api_DisablePmicDebug(void);
Std_ReturnType Dio_Api_EnablePmicDebug(void);


/* MCU_WDTIN */
Std_ReturnType Dio_Api_FlipWdtIn(void);

/* IGN_FB_MCU */
Dio_LevelType Dio_Api_GetIGNSt(void);

/* PMIC_SAFE_OUT */
Dio_LevelType Dio_Api_GetPMICSafeOutSt(void);

/* PMIC_DIAG */
Dio_LevelType Dio_Api_GetPmicDiag(void);

#endif
