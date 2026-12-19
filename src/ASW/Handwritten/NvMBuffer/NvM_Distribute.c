/*
 * NvM_Api.c
 *
 *  Created on: 2024-12-9
 *      Author: xjh
 */

#include "NvM_Distribute.h"
#include "Rte_Type.h"
#include "NvM_Buff.h"
#include "string.h"

static void CopyFloat32FromBuffer(const uint8 *CtCddMotPos_Rambuff, size_t offset, float32 *IdtMotorPosCalData_Dest) {
    const uint8 *CtCddMotPos_Rambuff_Byte = &CtCddMotPos_Rambuff[offset]; //Calculate source address
    uint8 *IdtMotorPosCalData_Dest_Byte = (uint8*)IdtMotorPosCalData_Dest;//Convert the target pointer to a byte pointer

    for (size_t i = 0; i < sizeof(float32); i++) {
        IdtMotorPosCalData_Dest_Byte[i] = CtCddMotPos_Rambuff_Byte[i];//Copy byte by byte to the memory pointed to by dest
    }
}

sint16 Distribute_AngleOffset_s16p04 = 0x7fff;
IdtMotorPosCalData Distribute_IdtMotorPosCalData;
uint8 Distribute_Dms = 0xff;
sint16 Distribute_NegativeLearnAngle_s16p4 = 0x7fff;
uint8  Distribute_NegativeLearnState_u8p0 = 0xff;
sint16 Distribute_PositiveLearnAngle_s16p4 = 0x7fff;
uint8  Distribute_PositiveLearnState_u8p0 = 0xff;
sint16 Distribute_Pdc_LongTermCalTorque_s16p10 = 0;
sint16 Distribute_FricComp_LongTermCalTorque_s16p10 = 0;
extern uint32 NvMInit_TimeoutCounter ;
boolean NvM_ReadAll_Distribute_Flag = TRUE;
void NvmInterface_Distribute_All(void)
{
	static uint16 Merge_AngleOffset_u16p04 = 0x7fff;
	static uint16 Merge_NegativeLearnAngle_s16p4 = 0x7fff;
	static uint16 Merge_PositiveLearnAngle_s16p4 = 0x7fff;
	static uint16 Merge_Pdc_LongTermCalTorque_s16p10 = 0;
	static uint16 Merge_FricComp_LongTermCalTorque_s16p10 = 0;

    if (NvMInit_TimeoutCounter <= NvMInit_Time)
    {
        /*AngleOffset*/
        Merge_AngleOffset_u16p04 = \
            ((((uint16)NvMBlock_AngleOffset_Rambuff[0]) << 8) | ((uint16)NvMBlock_AngleOffset_Rambuff[1] ));
        Distribute_AngleOffset_s16p04 = (sint16)Merge_AngleOffset_u16p04;

        /*MotposCal*/
        Distribute_IdtMotorPosCalData.MotPosChannelCosAOffset_u16p0 = \
            (((uint16)NvMBlock_CtCddMotPos_Rambuff[0]) | (((uint16)NvMBlock_CtCddMotPos_Rambuff[1]) << 8));
        Distribute_IdtMotorPosCalData.MotPosChannelSinAOffset_u16p0 = \
            (((uint16)NvMBlock_CtCddMotPos_Rambuff[2]) | (((uint16)NvMBlock_CtCddMotPos_Rambuff[3]) << 8));
        Distribute_IdtMotorPosCalData.MotPosChannelCosBOffset_u16p0 = \
            (((uint16)NvMBlock_CtCddMotPos_Rambuff[4]) | (((uint16)NvMBlock_CtCddMotPos_Rambuff[5]) << 8));
        Distribute_IdtMotorPosCalData.MotPosChannelSinBOffset_u16p0 = \
            (((uint16)NvMBlock_CtCddMotPos_Rambuff[6]) | (((uint16)NvMBlock_CtCddMotPos_Rambuff[7]) << 8));

        /*
         * (void)memcpy(&Distribute_IdtMotorPosCalData.MotPosChannelCosAAmpInverse_f32p0, 
         *    &NvMBlock_CtCddMotPos_Rambuff[8], sizeof(float32));
         * (void)memcpy(&Distribute_IdtMotorPosCalData.MotPosChannelSinAAmpInverse_f32p0, 
         *    &NvMBlock_CtCddMotPos_Rambuff[12], sizeof(float32));
         * (void)memcpy(&Distribute_IdtMotorPosCalData.MotPosChannelCosBAmpInverse_f32p0, 
         *    &NvMBlock_CtCddMotPos_Rambuff[16], sizeof(float32));
         * (void)memcpy(&Distribute_IdtMotorPosCalData.MotPosChannelSinBAmpInverse_f32p0, 
         *    &NvMBlock_CtCddMotPos_Rambuff[20], sizeof(float32));
         * (void)memcpy(&Distribute_IdtMotorPosCalData.MotPosElectricAngleOffset_f32p0, 
         *    &NvMBlock_CtCddMotPos_Rambuff[24], sizeof(float32));
         */

        CopyFloat32FromBuffer(NvMBlock_CtCddMotPos_Rambuff, 8,  &Distribute_IdtMotorPosCalData.MotPosChannelCosAAmpInverse_f32p0);
        CopyFloat32FromBuffer(NvMBlock_CtCddMotPos_Rambuff, 12, &Distribute_IdtMotorPosCalData.MotPosChannelSinAAmpInverse_f32p0);
        CopyFloat32FromBuffer(NvMBlock_CtCddMotPos_Rambuff, 16, &Distribute_IdtMotorPosCalData.MotPosChannelCosBAmpInverse_f32p0);
        CopyFloat32FromBuffer(NvMBlock_CtCddMotPos_Rambuff, 20, &Distribute_IdtMotorPosCalData.MotPosChannelSinBAmpInverse_f32p0);
        CopyFloat32FromBuffer(NvMBlock_CtCddMotPos_Rambuff, 24, &Distribute_IdtMotorPosCalData.MotPosElectricAngleOffset_f32p0);

        Distribute_IdtMotorPosCalData.MotPosCalibrationDoneFlag_u8p0 = NvMBlock_CtCddMotPos_Rambuff[28];

        /*Dms*/
        Distribute_Dms = NvMBlock_DMS_St_Rambuff[0];

        /*Negative and Positive LearnAngle*/
        Merge_NegativeLearnAngle_s16p4 = \
            ((((uint16)NvMBlock_SEndSdyAngle_Rambuff[0]) << 8) | ((uint16)NvMBlock_SEndSdyAngle_Rambuff[1] ));
        Distribute_NegativeLearnAngle_s16p4 = (sint16)Merge_NegativeLearnAngle_s16p4;
        Distribute_NegativeLearnState_u8p0 = NvMBlock_SEndSdyAngle_Rambuff[2];
        Merge_PositiveLearnAngle_s16p4 = \
            ((((uint16)NvMBlock_SEndSdyAngle_Rambuff[3]) << 8) | ((uint16)NvMBlock_SEndSdyAngle_Rambuff[4] ));
        Distribute_PositiveLearnAngle_s16p4 = (sint16)Merge_PositiveLearnAngle_s16p4;
        Distribute_PositiveLearnState_u8p0 = NvMBlock_SEndSdyAngle_Rambuff[5];

        /*PDC*/
        Merge_Pdc_LongTermCalTorque_s16p10 = \
            ((((uint16)NvMBlock_Pdc_LongTermCalTorque_Rambuff[0]) << 8) | ((uint16)NvMBlock_Pdc_LongTermCalTorque_Rambuff[1] ));
        Distribute_Pdc_LongTermCalTorque_s16p10 = (sint16)Merge_Pdc_LongTermCalTorque_s16p10;

        /*FricComp*/
        Merge_FricComp_LongTermCalTorque_s16p10 = \
            ((((uint16)NvMBlock_FricComp_LongTermCalTorque_Rambuff[0]) << 8) | ((uint16)NvMBlock_FricComp_LongTermCalTorque_Rambuff[1] ));
        Distribute_FricComp_LongTermCalTorque_s16p10 = (sint16)Merge_FricComp_LongTermCalTorque_s16p10;
    }
    else
    {
        NvM_ReadAll_Distribute_Flag = FALSE;
    }
    

}
