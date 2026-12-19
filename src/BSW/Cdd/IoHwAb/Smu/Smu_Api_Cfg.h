#ifndef _SMU_API_CFG_H_
#define _SMU_API_CFG_H_

#include "Std_Types.h"

#define FCSMU_BASE          0x4000F000UL
#define FCSMU_CTRL          (*(volatile uint32*)(FCSMU_BASE + 0x00))
#define FCSMU_OPRK          (*(volatile uint32*)(FCSMU_BASE + 0x04))
#define FCSMU_SOCTRL        (*(volatile uint32*)(FCSMU_BASE + 0x08))
#define FCSMU_FE0           (*(volatile uint32*)(FCSMU_BASE + 0x40))
#define FCSMU_STATUS        (*(volatile uint32*)(FCSMU_BASE + 0x6C))
#define FCSMU_SOUT_EN0      (*(volatile uint32*)(FCSMU_BASE + 0xC0))
#define FCSMU_TEMP_UNLOK    (*(volatile uint32*)(FCSMU_BASE + 0x94))



#endif
