/*******************************************************************************
**                                                                            **
**  FILENAME    : MCAL_Test.h                                                  **
**                                                                            **
**  Created on  :                                                             **
**  Author      :                                                            **
**  Vendor      :                                                             **
**  DESCRIPTION :                                                           **
**                                                                            **
**  SPECIFICATION(S) : AUTOSAR Classic Platform 4.2.2 and R19-11              **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Includes                                              **
*******************************************************************************/
#include "Interrupt_manager.h"
#include "Pwm.h"
#include "Ftu_Reg.h"
#include "Adc.h"
#include "Spi.h"
#include "Dio.h"
#include "Icu.h"
#include "Adc_Api.h"
/*******************************************************************************
**                      Private Variable Definitions                          **
*******************************************************************************/
#define PWM_TEST        1
#define ADC_TEST        1
#define SPI_TEST        0
#define SENT_TEST       0
#define ICU_TEST        1

#define PWM_H1_AND_L1   1
#define PWM_H2_AND_L2   2
#define PWM_H3_AND_L3   3

/* FCSMU相关 */
#define FCSMU_BASE  0x4000F000UL    // FCSMU 基地址

// 寄存器地址宏
#define FCSMU_CTRL          (*(volatile uint32*)(FCSMU_BASE + 0x00))
#define FCSMU_OPRK          (*(volatile uint32*)(FCSMU_BASE + 0x04))
#define FCSMU_SOCTRL        (*(volatile uint32*)(FCSMU_BASE + 0x08))
#define FCSMU_FEO           (*(volatile uint32*)(FCSMU_BASE + 0x40))
#define FCSMU_STATUS        (*(volatile uint32*)(FCSMU_BASE + 0x6C))
#define FCSMU_SOUT_EN0      (*(volatile uint32*)(FCSMU_BASE + 0xC0))
#define FCSMU_TEMP_UNLOK    (*(volatile uint32*)(FCSMU_BASE + 0x94))

/*******************************************************************************
**                      Global Function Definitions                           **
*******************************************************************************/
void MCAL_Test(void);
void MCAL_Init(void);
void SMU_Init(void);