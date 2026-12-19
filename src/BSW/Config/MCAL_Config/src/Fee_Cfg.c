
/**
*   @file
*
*   @addtogroup FEE
*   @{
*/
#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
                                         INCLUDE FILES
==================================================================================================*/
#include "Fee_Cfg.h"

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/


/*==================================================================================================
                                       GLOBAL VARIABLES
==================================================================================================*/




#define FEE_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Fee_MemMap.h"


/* Configuration of chunk group FeeChunkGroup_0 */
static const Fee_ChunkType Fee_FeeChunkGroup_0[2] =
{
    /* FeeChunk_0 */
    {
        0U,/* Start address */
        8192U /* Size */
    },
    /* FeeChunk_1 */
    {
        8192U,/* Start address */
        8192U /* Size */
    }
};

/* Configuration of chunk group set */
const Fee_ChunkGroupType Fee_Cfg_ChunkGrps[FEE_NUM_OF_CHUNK_GROUPS] =
{
    
    /* FeeChunkGroup_0 */
    {
        Fee_FeeChunkGroup_0, /* Chunk set */
        2U, /* Number of chunks */
        0U /* Size of the reserved area */
    }
};

/* Configuration of Fee blocks */
const Fee_BlockConfigType Fee_Cfg_BlockConfig[FEE_CFG_NUM_OF_BLOCKS] =
{
    /* FeeBlock_ConfigID */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_ConfigID, /* FeeBlockNumber symbol */
        16U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_ConfigID_Redundant */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_ConfigID_Redundant, /* FeeBlockNumber symbol */
        16U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_DCM */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_DCM, /* FeeBlockNumber symbol */
        16U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_DCM_Redundant */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_DCM_Redundant, /* FeeBlockNumber symbol */
        16U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_UDS_InternalData */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_UDS_InternalData, /* FeeBlockNumber symbol */
        400U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_UDS_InternalData_Redundant */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_UDS_InternalData_Redundant, /* FeeBlockNumber symbol */
        400U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_All_EventEntry */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_All_EventEntry, /* FeeBlockNumber symbol */
        1024U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_All_EventEntry_Redundant */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_All_EventEntry_Redundant, /* FeeBlockNumber symbol */
        1024U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_CtCddMotPos */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_CtCddMotPos, /* FeeBlockNumber symbol */
        40U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_CtCddMotPos_Redundant */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_CtCddMotPos_Redundant, /* FeeBlockNumber symbol */
        40U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_AngleOffset */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_AngleOffset, /* FeeBlockNumber symbol */
        8U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_AngleOffset_Redundant */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_AngleOffset_Redundant, /* FeeBlockNumber symbol */
        8U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_SEndSdyAngle */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_SEndSdyAngle, /* FeeBlockNumber symbol */
        8U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_SEndSdyAngle_Redundant */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_SEndSdyAngle_Redundant, /* FeeBlockNumber symbol */
        8U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_DMS_St */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_DMS_St, /* FeeBlockNumber symbol */
        8U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_DMS_St_Redundant */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_DMS_St_Redundant, /* FeeBlockNumber symbol */
        8U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_Pdc */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_Pdc, /* FeeBlockNumber symbol */
        8U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_Pdc_Redundant */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_Pdc_Redundant, /* FeeBlockNumber symbol */
        8U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_FricComp */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_FricComp, /* FeeBlockNumber symbol */
        8U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_App_FricComp_Redundant */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_App_FricComp_Redundant, /* FeeBlockNumber symbol */
        8U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_DID_0xF190_VIN */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_DID_0xF190_VIN, /* FeeBlockNumber symbol */
        24U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    },
    /* FeeBlock_DID_0xF190_VIN_Redundant */
    {
        FeeConf_FeeBlockConfiguration_FeeBlock_DID_0xF190_VIN_Redundant, /* FeeBlockNumber symbol */
        24U, /* FeeBlockSize */
        0U, /* FeeChunkGroup */
        (boolean)FALSE,/* FeeImmediateData */
        FEE_PROJECT_RESERVED /* Fee Block Assignment to a project */
    }
};

#define FEE_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Fee_MemMap.h"

#ifdef __cplusplus
}
#endif
/** @}*/
