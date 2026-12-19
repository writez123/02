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
 *  @file               : J1939Dcm_Cfg.h
 *  @author             : iSoft
 *  @date               : 2026-05-17 13:11:03
 *  @vendor             : iSoft
 *  @description        : 
 *  @specification(S)   : AUTOSAR Classic Platform R19-11
 *  @toolVersion        : 2.2.0.3
 */
/*==============================================================================*/

/*******************************************************************************
**                      Revision Control History                              **
*******************************************************************************/

#ifndef J1939DCM_CFG_H
#define J1939DCM_CFG_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Std_Types.h"

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
/* Check if the J1939RM module exists in the configuration project */
#define J1939DCM_ASSOCIATED_WITH_J1939RM            STD_OFF

/*Size of common buffer (in Bytes). The buffer size should be as large as the
longest command or response message*/
#define J1939DCM_COMMON_BUFFER_SIZE                 500u

/*Size of DM01 buffer (in Bytes). The buffer size should be as large as the
 * longest DM01 response message*/
#define J1939DCM_DM01_BUFFER_SIZE                   500u

/*maximum DTC counter to process in DM01 in BAM mode*/
#define J1939DCM_DM01_DTC_NUMBER_MAX                17u

/* Size of DM35 buffer; The buffer size should be as large as the longest DM35 response message */
#define J1939DCM_DM35_BUFFER_SIZE                   100u

/* maximum DTC counter to process in DM35 in BAM mode */
#define J1939DCM_DM35_DTC_NUMBER_MAX                5u

/*Max number of SPN in Data Stream in all nodes*/
#define J1939DCM_DM24_SPN_IN_DATA_STREAM_MAX        0u

/*Switches the Default Error Tracer (Det) detection and notification ON or OFF*/
#define J1939DCM_DEV_ERROR_DETECT                   STD_ON

/*Maximum threshold of DTCs filtered in a single MainFunction cycle*/
#define J1939DCM_MAX_DTCS_PER_MAIN_FUNCTION         17u

/*Maximum threshold of FreezeFrames filtered in a single MainFunction cycle*/
#define J1939DCM_MAX_FREEZEFRAMES_PER_MAIN_FUNCTION 0u

/*Maximum threshold of Ratios filtered in a single MainFunction cycle*/
#define J1939DCM_MAX_RATIOS_PER_MAIN_FUNCTION       0u

/*Pre-processor switch for enabling version info API support*/
#define J1939DCM_VERSION_INFO_API                   STD_OFF

/*maximum number of channel in J1939DCM module*/
#define J1939DCM_CHANNEL_NUMBER_MAX                 1u

/*maximum number of nodes in J1939DCM module, the same with J1939NM*/
#define J1939DCM_NODE_NUMBER_MAX                    1u

/* Call cycle in seconds of J1939Dcm_MainFunction */
#define J1939DCM_MAINFUNCTION_PERIOD                10u

/*symbols generated for RXPDU*/
#define J1939DCM_RX_PDU_NUMBER_MAX                  0u

/*symbols generated for TXPDU*/
#define J1939DCM_TX_PDU_NUMBER_MAX                  1u
#define J1939DCM_TX_PDU_0                           0u /* J1939DcmTxPdu,J1939DCM_CAN1_Tx_0x18FECA32_DM1 */

/********switch symbols for DMx support****************/

/*DM01: Active Diagnostic Trouble Codes*/
#define J1939DCM_DM01_SUPPORT       STD_ON

/*DM02: Previously Active Diagnostic Trouble Codes*/
#define J1939DCM_DM02_SUPPORT       STD_OFF

/*DM03: Diagnostic Data Clear/Reset for Previously Active DTCs*/
#define J1939DCM_DM03_SUPPORT       STD_OFF

/*DM04: Freeze Frame Parameters*/
#define J1939DCM_DM04_SUPPORT       STD_OFF

/*DM05: Diagnostic Readiness 1*/
#define J1939DCM_DM05_SUPPORT       STD_OFF

/*DM06: Emission Related Pending DTCs*/
#define J1939DCM_DM06_SUPPORT       STD_OFF

/*DM07: Command Non-continuously Monitored Test*/
#define J1939DCM_DM07_SUPPORT       STD_OFF

/*DM08: Test Results for Non-continuously Monitored Systems*/
#define J1939DCM_DM08_SUPPORT       STD_OFF

/*DM09: Oxygen Sensor Test Results*/
#define J1939DCM_DM09_SUPPORT       STD_OFF

/*DM10: Non-continuously Monitored System Test Identifiers Support*/
#define J1939DCM_DM10_SUPPORT       STD_OFF

/*DM11: Diagnostic Data Clear/Reset for Active DTCs*/
#define J1939DCM_DM11_SUPPORT       STD_OFF

/*DM12: Emissions Related Active DTCs*/
#define J1939DCM_DM12_SUPPORT       STD_OFF

/*DM13: Stop Start Broadcast*/
#define J1939DCM_DM13_SUPPORT       STD_OFF

/*DM14: Memory Access Request*/
#define J1939DCM_DM14_SUPPORT       STD_OFF

/*DM15: Memory Access Response*/
#define J1939DCM_DM15_SUPPORT       STD_OFF

/*DM16: Binary Data Transfer*/
#define J1939DCM_DM16_SUPPORT       STD_OFF

/*DM17: Boot Load Data*/
#define J1939DCM_DM17_SUPPORT       STD_OFF

/*DM18: Data Security*/
#define J1939DCM_DM18_SUPPORT       STD_OFF

/*DM19: Calibration Information*/
#define J1939DCM_DM19_SUPPORT       STD_OFF

/*DM20: Monitor Performance Ratio*/
#define J1939DCM_DM20_SUPPORT       STD_OFF

/*DM21: Diagnostic Readiness 2*/
#define J1939DCM_DM21_SUPPORT       STD_OFF

/*DM22: Individual Clear/Reset of Active and Previously Active DTC*/
#define J1939DCM_DM22_SUPPORT       STD_OFF

/*DM23: Emission Related Previously Active DTCs*/
#define J1939DCM_DM23_SUPPORT       STD_OFF

/*DM24: SPN Support*/
#define J1939DCM_DM24_SUPPORT       STD_OFF

/*DM25: Expanded Freeze Frame*/
#define J1939DCM_DM25_SUPPORT       STD_OFF

/*DM26: Diagnostic Readiness 3*/
#define J1939DCM_DM26_SUPPORT       STD_OFF

/*DM27: All Pending DTCs*/
#define J1939DCM_DM27_SUPPORT       STD_OFF

/*DM28: Permanent DTCs*/
#define J1939DCM_DM28_SUPPORT       STD_OFF

/*DM29: Regulated DTC Counts*/
#define J1939DCM_DM29_SUPPORT       STD_OFF

/*DM30: Scaled Test Results*/
#define J1939DCM_DM30_SUPPORT       STD_OFF

/*DM31: DTC to Lamp Association*/
#define J1939DCM_DM31_SUPPORT       STD_OFF

/*DM32: Regulated Exhaust Emission Level Exceedance*/
#define J1939DCM_DM32_SUPPORT       STD_OFF

/*DM33: Emission Increasing Auxiliary Emission Control Device Active Time*/
#define J1939DCM_DM33_SUPPORT       STD_OFF

/*DM34: NTE Status*/
#define J1939DCM_DM34_SUPPORT       STD_OFF

/*DM35: Immediate Fault Status*/
#define J1939DCM_DM35_SUPPORT       STD_OFF

/*DM36: Harmonized Roadworthiness - Vehicle (HRWV)*/
#define J1939DCM_DM36_SUPPORT       STD_OFF

/*DM37: Harmonized Roadworthiness - System (HRWS)*/
#define J1939DCM_DM37_SUPPORT       STD_OFF

/*DM38: Harmonized Global Regulation Description (HGRD)*/
#define J1939DCM_DM38_SUPPORT       STD_OFF

/*DM39: Harmonized Cumulative Continuous Malfunction Indicator - System (HCMI)*/
#define J1939DCM_DM39_SUPPORT       STD_OFF

/*DM40: Harmonized B1 Failure Counts (HB1C)*/
#define J1939DCM_DM40_SUPPORT       STD_OFF

/*DM41: DTCs - A, Pending*/
#define J1939DCM_DM41_SUPPORT       STD_OFF

/*DM42: DTCs - A, Confirmed and Active*/
#define J1939DCM_DM42_SUPPORT       STD_OFF

/*DM43: DTCs - A, Previously Active*/
#define J1939DCM_DM43_SUPPORT       STD_OFF

/*DM44: DTCs - B1, Pending*/
#define J1939DCM_DM44_SUPPORT       STD_OFF

/*DM45: DTCs - B1, Confirmed and Active*/
#define J1939DCM_DM45_SUPPORT       STD_OFF

/*DM46: DTCs - B1, Previously Active*/
#define J1939DCM_DM46_SUPPORT       STD_OFF

/*DM47: DTCs - B2, Pending*/
#define J1939DCM_DM47_SUPPORT       STD_OFF

/*DM48: DTCs - B2, Confirmed and Active*/
#define J1939DCM_DM48_SUPPORT       STD_OFF

/*DM49: DTCs - B2, Previously Active*/
#define J1939DCM_DM49_SUPPORT       STD_OFF

/*DM50: DTCs - C, Pending*/
#define J1939DCM_DM50_SUPPORT       STD_OFF

/*DM51: DTCs - C, Confirmed and Active*/
#define J1939DCM_DM51_SUPPORT       STD_OFF

/*DM52: DTCs - C, Previously Active*/
#define J1939DCM_DM52_SUPPORT       STD_OFF

/*DM53: Active Service Only DTCs*/
#define J1939DCM_DM53_SUPPORT       STD_OFF

/*DM54: Previously Active Service Only DTCs*/
#define J1939DCM_DM54_SUPPORT       STD_OFF

/*DM55: Clear All Service Only DTCs*/
#define J1939DCM_DM55_SUPPORT       STD_OFF

/*DM56: Engine Emissions Certification Information*/
#define J1939DCM_DM56_SUPPORT       STD_OFF

/*DM57: OBD Information*/
#define J1939DCM_DM57_SUPPORT       STD_OFF

#endif /* J1939DCM_CFG_H */

