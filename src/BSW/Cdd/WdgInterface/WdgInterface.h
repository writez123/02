#ifndef WDGINTERFACE_H
#define WDGINTERFACE_H
#include "Std_Types.h"
#include "WdgIf.h"

#define WDG_TIMEOUT_MS 36U

extern boolean Wdg_Disable;

Std_ReturnType Wdg_SetMode(WdgIf_ModeType Mode);
void Wdg_SetTriggerCondition(uint16 Timeout);
void Wdg_Trigger(void);
void Wdg_Notification(void);
boolean Wdg_GetSafetyActionPending(void);
void Wdg_ClearSafetyActionPending(void);


#endif


