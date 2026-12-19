#ifndef _IOHWAB_H_
#define _IOHWAB_H_

#define  ERROR_S16				0x7FFF
#define  ERROR_U16				0xFFFFU

#define ADC_IPHA            ADC0_HW_GRP_RES[0]      //ADC0_SE1  (PTE5)
#define ADC_IPHB            ADC1_HW_GRP_RES[0]      //ADC1_SE1  (PTD0)
#define ADC_IPHC            ADC1_HW_GRP_RES[1]      //ADC1_SE5  (PTD1)
#define ADC_MR_SIN1         ADC0_HW_GRP_RES[1]      //ADC0_SE4  (PTE4)
#define ADC_MR_SIN2         ADC0_HW_GRP_RES[2]      //ADC0_SE12 (PTE9)
#define ADC_MR_COS1         ADC1_HW_GRP_RES[2]      //ADC1_SE4  (PTE11)
#define ADC_MR_COS2         ADC1_HW_GRP_RES[3]      //ADC1_SE12 (PTC10)
#define ADC_MOSFET_TEMP     ADC0_SW_GRP_RES[1]      //ADC0_SE28 (PTA16)
#define ADC_VREF_OP         ADC0_SW_GRP_RES[0]      //ADC0_SE25 (PTE6)
#define ADC_VSENSOR_MCU     ADC0_SW_GRP_RES[2]      //ADC0_SE10 (PTD16)
#define ADC_VBUS_MUC        ADC1_SW_GRP_RES[0]      //ADC1_SE14 (PTC12)

/*Determine if the voltage is too high:Greater than 18V (1024 times)*/
#define  IOHWAB_BATVOLT_VBUS_HIGH 				18432U

/*Determine if the voltage is too high:Greater than 16V (1024 times)*/
#define  IOHWAB_BATVOLT_VBUS_HIGH_LITTLE 				16384U

/*Determine if the voltage is turn normal:Less than 15.5V (1024 times)*/
#define  IOHWAB_BATVOLT_VBUS_HIGH_RECOVERABLE 	15872U

/*Determine if the voltage is too low:Less than 7V (1024 times)*/
#define  IOHWAB_BATVOLT_VBUS_LOW				7168U

/*Determine if the voltage is too low:Less than 9V (1024 times)*/
#define  IOHWAB_BATVOLT_VBUS_LOW_LITTLE 				9216U

/*Determine if the voltage is turn normal:Greater than 9.5V (1024 times)*/
#define  IOHWAB_BATVOLT_VBUS_LOW_RECOVERABLE	9728U


/*Determine if the voltage is turn normal:Less than 15.75V (1024 times)*/
//#define  IOHWAB_BATVOLT_VBUS_HIGH_RECOVERABLE_LITTLE  	16128U

/*Determine if the voltage is turn normal:Greater than 9.25V (1024 times)*/
//#define  IOHWAB_BATVOLT_VBUS_LOW_RECOVERABLE_LITTLE 	9472U

/*Determine if the voltage is turn normal:Less than 17.75V (1024 times)*/
//#define  IOHWAB_BATVOLT_VBUS_HIGH_RECOVERABLE_HLITTLE  	18176U

/*Determine if the voltage is turn normal:Greater than 7.25V (1024 times)*/
//#define  IOHWAB_BATVOLT_VBUS_LOW_RECOVERABLE_HLITTLE 	7472U


/*Determine if the voltage is too high:Greater than 18.25V (1024 times)*/
#define  IOHWAB_DRIVOLT_VBUS_HIGH 				18438U

/*Determine if the voltage is turn normal:Less than 16V (1024 times)*/
#define  IOHWAB_DRIVOLT_VBUS_HIGH_RECOVERABLE 	15360U

/*Determine if the voltage is too low:Less than 6.75V (1024 times)*/
#define  IOHWAB_DRIVOLT_VBUS_LOW				7168U

/*Determine if the voltage is turn normal:Greater than 9V (1024 times)*/
#define  IOHWAB_DRIVOLT_VBUS_LOW_RECOVERABLE	10240U

/*Determine if the voltage is too high:Greater than 16.25V (1024 times)*/
#define  IOHWAB_DRIVOLT_VBUS_HIGH_LITTLE 				16384U

/*Determine if the voltage is too low:Less than 8.75V (1024 times)*/
#define  IOHWAB_DRIVOLT_VBUS_LOW_LITTLE 				9216U

/*Determine if the voltage is turn normal:Less than 15.75V (1024 times)*/
//#define  IOHWAB_DRIVOLT_VBUS_HIGH_RECOVERABLE_LITTLE  	16128U

/*Determine if the voltage is turn normal:Greater than 9.25V (1024 times)*/
//#define  IOHWAB_DRIVOLT_VBUS_LOW_RECOVERABLE_LITTLE 	9472U

/*Determine if the voltage is turn normal:Less than 17.75V (1024 times)*/
//#define  IOHWAB_DRIVOLT_VBUS_HIGH_RECOVERABLE_HLITTLE  	18176U

/*Determine if the voltage is turn normal:Greater than 7.25V (1024 times)*/
//#define  IOHWAB_DRIVOLT_VBUS_LOW_RECOVERABLE_HLITTLE 	7472U


/*Determine if the voltage is too high:Greater than 5.5V (1024 times)*/
#define  IOHWAB_SENSORVOLT_HIGH 				5632U

/*Determine if the voltage is too low:Less than 4.55V (1024 times)*/
#define  IOHWAB_SENSORVOLT_LOW					4660U


/*Determine if the temperature is too high:Greater than 90 (8 times)*/
#define  IOHWAB_TEMPERATURE_MHIGH 				720

/*Determine if the temperature is too high:Greater than 65 (8 times)*/
#define  IOHWAB_TEMPERATURE_HIGH 				520

/*Determine if the temperature is too low:Less than -40 (8 times)*/
#define  IOHWAB_TEMPERATURE_LOW					-320

/*Determine if the voltage is turn normal:Less than 65 (8 times)*/
#define  IOHWAB_TEMPERATURE_RECOVERABLE_HIGH 	520

/*Determine if the voltage is turn normal:Less than 80 (8 times)*/
#define  IOHWAB_TEMPERATURE_RECOVERABLE_MHIGH 	640

/*Determine if the voltage is turn normal:Less than -36 (8 times)*/
#define  IOHWAB_TEMPERATURE_RECOVERABLE_SCULOW         -288

/*Determine if the voltage is turn normal:Less than -37 (8 times)*/
#define  IOHWAB_TEMPERATURE_RECOVERABLE_PMSLOW         -296

/* Absolute value threshold of the difference between PMS and SCU */
#define  IOHWAB_TEMPERATURE_DIFFERENCE         72


/*Determine if the AD is too high:Greater than 4080 */
#define  IOHWAB_HARDWARE_AD_HIGH				4080U

/*Determine if the AD is too low:Less than 100 */
#define  IOHWAB_HARDWARE_AD_LOW				    100U


/*Calculate the voltage value:((((AD/4095)*5)*1024)/0.0833) */
// #define  IOHWAB_BATVOLT(AD)						(uint16)(((((float32)AD) / 819) * 1024) / 0.0833)
#define  IOHWAB_BATVOLT(AD)						(uint16)(((((float32)AD) /4095*3.3) * 1024) / 0.0833)

/*Calculate the voltage value:((((AD/4095)*5)*1024)/0.0833) */
// #define  IOHWAB_DRIVOLT(AD)						(uint16)(((((float32)AD) / 819) * 1024) / 0.0833)
#define  IOHWAB_DRIVOLT(AD)						(uint16)(((((float32)AD) /4095*3.3) * 1024) / 0.0833)
/*Calculate the voltage value:((( (AD/4095)*5)/0.25)*1024) */
#define  IOHWAB_SENSORVOLT(AD)					((((float32)AD) * 4096U) / 4095 *3.3)

/*Calculate the temperature value:(((AD/7.505)-273.15)*8)  (8 times)*/
#define  IOHWAB_MCUTEMP(TEMP)					(((TEMP/7.505)-273.15)*8.0)

/*Calculate the voltage value:(((AD / 4095) * 5) * 1000)  (1000 times)*/
#define  IOHWAB_MOSVOLT(AD)						((AD * 1000) / 819)

/*Calculate the temperature value:((AD * 8) / 100) (8 times)*/
#define  IOHWAB_MOSTEMP(TEMP)					((TEMP * 8) / 100)


/* High Threshold for NTC Voltage: 4750 (1000 times)*/
#define IOHWAB_NTC_VOLTAGE_HIGH_THRESHOLD		4750

/* Low Threshold for NTC Voltage: 150 (1000 times)*/
#define IOHWAB_NTC_VOLTAGE_LOW_THRESHOLD		150

/* High Threshold for NTC temperature : 720 (8 times)*/
#define IOHWAB_NTC_TEMP_HIGH_THRESHOLD			720

/* Low Threshold for NTC temperature : -320 (8 times)*/
#define IOHWAB_NTC_TEMP_LOW_THRESHOLD			-320

// 电池电压使能条件阈值定义 (u16p10 格式)
#define BAT_VOLT_ENABLE_MIN_U16P10    7372U    // 电压使能最小值
#define BAT_VOLT_ENABLE_MAX_U16P10    15872U   // 电压使能最大值
#define BAT_VOLT_DISABLE_LOW_U16P10   7168U    // 低压禁用阈值
#define BAT_VOLT_DISABLE_HIGH_U16P10  16384U   // 高压禁用阈值


#endif