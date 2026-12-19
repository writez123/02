
#ifndef FEE_CFG_H
#define FEE_CFG_H


#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
                                         INCLUDE FILES
 1) system and project includes
 2) needed interfaces from external units
 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Fee_Types.h"


/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
extern void NvM_JobEndNotification( void) ;
extern void NvM_JobErrorNotification( void );
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define FEE_CFG_AR_RELEASE_MAJOR_VERSION        4
#define FEE_CFG_AR_RELEASE_MINOR_VERSION        6
#define FEE_CFG_AR_RELEASE_REVISION_VERSION     0
#define FEE_CFG_SW_MAJOR_VERSION                1
#define FEE_CFG_SW_MINOR_VERSION                4
#define FEE_CFG_SW_PATCH_VERSION                1
#define FEE_CFG_VENDOR_ID                       174

/*==================================================================================================
                                       DEFINES AND MACROS
==================================================================================================*/


/**
 * @brief Pre-processor switch to enable and disable development error detection
 */
#define FEE_DEV_ERROR_DETECT                      (STD_ON)

/**
 * @brief Pre-processor switch to enable/disable the DET runtime error reporting.
 */
#define FEE_DISABLE_DET_RUNTIME_REPORT_ERROR_STATUS     (STD_OFF)

/**
 * @brief Pre-processor switch to enable / disable the API to read out the modules version information 
 */
#define FEE_VERSION_INFO_API                      (STD_ON)

/**
 * @brief Compiler switch to enable/disable the SetMode functionality of the module
 */
#define FEE_SETMODE_API_SUPPORTED                 (STD_ON)

/**
 * @brief Pre-processor switch to enable /disable the Fls_Cancel function of the module 
 */
#define FEE_CANCEL_API                            (STD_OFF)

/**
 * @brief The size in bytes to which logical blocks shall be aligned
 */
#define FEE_VIRTUAL_PAGE_SIZE                     (8U)

/**
 * @brief Job end notification routine provided by the upper layer module 
 */
#define FEE_NVM_JOB_END_NOTIFICATION              NvM_JobEndNotification();
/**
 * @brief Job error notification routine provided by the upper layer module 
 */
#define FEE_NVM_JOB_ERROR_NOTIFICATION            NvM_JobErrorNotification();
/**
 * @brief The Offset of flag status part in the chunk header
 */
#define FEE_CHUNK_HEADER_STATUS_OFFSET            (16U)

/**
 * @brief The Offset of flag status part in the block header 
 */
#define FEE_BLOCK_HEADER_STATUS_OFFSET            (16U)

/**
 * @brief Number of configured Fee chunk groups 
 */
#define FEE_NUM_OF_CHUNK_GROUPS                   (1U)

/**
 * @brief Number of configured Fee blocks 
 */
#define FEE_CFG_NUM_OF_BLOCKS                     (22U)

/**
 * @brief Maximum number of Fee blocks in all project versions and configurations
 */
#define FEE_MAX_NUM_OF_BLOCKS_IN_FUTURE                      ((FEE_CFG_NUM_OF_BLOCKS))

/**
 * @brief Management overhead per logical block in bytes
 */
#define FEE_BLOCK_OVERHEAD                        (32U)

/**
 * @brief Management overhead per logical chunk in bytes 
 */
#define FEE_CHUNK_OVERHEAD                        (32U)

/**
 * @brief Size of the data buffer in bytes 
 */
#define FEE_DATA_BUFFER_SIZE                      (32U)

/**
 * @brief The contents of an erased flash memory cell 
 */
#define FEE_ERASED_VALUE                          (0xffU)

/** 
 * @brief Value of the block and chunk validation flag 
 */
#define FEE_VALIDATED_VALUE                       (0x81U)

/**
 * @brief Value of the block and chunk invalidation flag 
 */
#define FEE_INVALIDATED_VALUE                     (0x18U)

/**
 * @brief If reset, power loss etc. occurs here, neither newly nor previously written data is available 
 */
#define FEE_BLOCK_ALWAYS_AVAILABLE                (STD_ON)

/**
 * @brief This configuration defines weather Fee should swap foreign blocks found in flash at swap or not 
 */
#define FEE_FOREIGN_BLOCKS_SUPPORT                (STD_OFF)

#if (FEE_FOREIGN_BLOCKS_SUPPORT == STD_ON)
/**
 * @brief This configuration defines for which project the Fee configuration is used 
 */
#define FEE_BOOTLOADER_CONFIG                     (STD_OFF)
#endif

/**
 * @brief Symbolic names of configured Fee blocks 
 */
#define FeeConf_FeeBlockConfiguration_FeeBlock_ConfigID     (256U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_ConfigID_Redundant     (257U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_DCM     (512U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_DCM_Redundant     (513U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_UDS_InternalData     (768U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_UDS_InternalData_Redundant     (769U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_All_EventEntry     (1024U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_All_EventEntry_Redundant     (1025U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_CtCddMotPos     (1280U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_CtCddMotPos_Redundant     (1281U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_AngleOffset     (1536U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_AngleOffset_Redundant     (1537U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_SEndSdyAngle     (1792U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_SEndSdyAngle_Redundant     (1793U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_DMS_St     (2048U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_DMS_St_Redundant     (2049U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_Pdc     (2304U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_Pdc_Redundant     (2305U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_FricComp     (2560U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_App_FricComp_Redundant     (2561U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_DID_0xF190_VIN     (2816U)
#define FeeConf_FeeBlockConfiguration_FeeBlock_DID_0xF190_VIN_Redundant     (2817U)
#define FEE_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Fee_MemMap.h"
/**
 * @brief Configuration of chunk group set 
 */
extern const Fee_ChunkGroupType Fee_Cfg_ChunkGrps[ FEE_NUM_OF_CHUNK_GROUPS ];

/**
 * @brief Configuration of Fee blocks
 */
extern const Fee_BlockConfigType Fee_Cfg_BlockConfig[ FEE_CFG_NUM_OF_BLOCKS ];

#define FEE_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Fee_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* FEE_CFG_H */
