/*
 * nonvolatile_data.c
 *
 *  Created on: Apr 10, 2020
 *      Author: sghionea
 */


#include "fsl_debug_console.h"

#include "fsl_iap.h"
#include "nonvolatile_data.h"

#include <cr_section_macros.h>

//-- use almost directly from IAP_FLASH sdk demo

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DEMO_IAP_FLASH_SECTOR (63)
#define DEMO_IAP_FLASH_NUMBER_OF_WAIT_STATES (2)

/*******************************************************************************
 * Variables
 ******************************************************************************/
//static uint32_t s_PageBuf[FSL_FEATURE_SYSCON_FLASH_PAGE_SIZE_BYTES / sizeof(uint32_t)];
//static uint32_t s_IapFlashPageNum =
//    FSL_FEATURE_SYSCON_FLASH_SECTOR_SIZE_BYTES / FSL_FEATURE_SYSCON_FLASH_PAGE_SIZE_BYTES;
static uint32_t s_IapFlashPage =
    (FSL_FEATURE_SYSCON_FLASH_SECTOR_SIZE_BYTES / FSL_FEATURE_SYSCON_FLASH_PAGE_SIZE_BYTES) * DEMO_IAP_FLASH_SECTOR;

h2go_nonvolatile_storage_t NVSTORAGE;


// https://community.nxp.com/thread/389102

// added --undefined=MY_TEST_ARRAY in linker arguments / project settings
// https://www.avrfreaks.net/forum/keep-and-wl-gc-sections

const uint8_t MY_TEST_ARRAY[1024] __attribute__((section(".H2GO_NONVOLATILE_SECTION"))) = {0x00};
//__RODATA(H2GO_NONVOLATILE_SECTION) const uint8_t MY_TEST_ARRAY[1024] = {0x66};
//static const void * testPtrToNotGarbageCollect;

void nvstorage_read_existing()	{

    uint32_t i;
    uint32_t memoryAddress;
    uint8_t* ptr;
    h2go_nonvolatile_storage_t* ptrDataStruct;

    status_t status;
#if (defined(FSL_FEATURE_IAP_HAS_FLASH_SIGNATURE_READ) && FSL_FEATURE_IAP_HAS_FLASH_SIGNATURE_READ) || \
    (defined(FSL_FEATURE_IAP_HAS_FLASH_EXTENDED_SIGNATURE_READ) && FSL_FEATURE_IAP_HAS_FLASH_EXTENDED_SIGNATURE_READ)
    uint32_t flashSignature[4];
#endif

    // SEARCH THE NV STORAGE FLASH SECTOR FOR LATEST
    PRINTF("Search flash sector %d for last written memory slot for our data structure\r\n", DEMO_IAP_FLASH_SECTOR);
    const uint8_t CONST_NUM_DATASTRUCT_IN_SECTOR = FSL_FEATURE_SYSCON_FLASH_SECTOR_SIZE_BYTES / sizeof(h2go_nonvolatile_storage_t);	//<-- should be 4
    uint8_t MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT;
//    // scroll-backwards through flash-memory, looking for where we last wrote
//    for(i = CONST_NUM_DATASTRUCT_IN_SECTOR; i>0; i--)	{
//    	memoryAddress = FSL_FEATURE_SYSCON_FLASH_SECTOR_SIZE_BYTES * DEMO_IAP_FLASH_SECTOR + ((i-1)*(sizeof(h2go_nonvolatile_storage_t)));
//    	PRINTF("searching location addr=0x%lx\r\n", memoryAddress);
//    	ptrDataStruct = (h2go_nonvolatile_storage_t*)(memoryAddress-1);
//
//    	// a non-zero value in the incrementing counter means this is written data
//    	if( ptrDataStruct->fields.incrementing_irrigation_service_counter>0 )	{
//    		break;	//<-- exit the for-loop, we have found our current slot
//    	}
//    }
    // scroll-forwards through flash-memory
	for(i = 0; i<CONST_NUM_DATASTRUCT_IN_SECTOR; i++)	{
		//memoryAddress = FSL_FEATURE_SYSCON_FLASH_SECTOR_SIZE_BYTES * DEMO_IAP_FLASH_SECTOR + ((i-1)*(sizeof(h2go_nonvolatile_storage_t)));
		memoryAddress = (FSL_FEATURE_SYSCON_FLASH_SECTOR_SIZE_BYTES * DEMO_IAP_FLASH_SECTOR) + (i*sizeof(h2go_nonvolatile_storage_t));
		PRINTF("searching location addr=0x%lx\r\n", memoryAddress);
		ptrDataStruct = (h2go_nonvolatile_storage_t*)(memoryAddress);

		// a non-zero value in the incrementing counter means this is written data
		if( ptrDataStruct->fields.incrementing_irrigation_service_counter>0 )	{
			break;	//<-- exit the for-loop, we have found our current slot
		}
	}
    MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT = i;
    PRINTF("last found location index=%u\r\n", MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT);

    // empty reference
    //testPtrToNotGarbageCollect = &MY_TEST_ARRAY[100];
    //PRINTF("MYTESTARRAY %u\r\n",MY_TEST_ARRAY[5]);


    //PRINTF("\r\nIAP Flash example\r\n");

//    PRINTF("\r\nWriting flash sector %d\r\n", DEMO_IAP_FLASH_SECTOR);
//    /* Erase sector before writing */
//    IAP_PrepareSectorForWrite(DEMO_IAP_FLASH_SECTOR, DEMO_IAP_FLASH_SECTOR);
//    IAP_EraseSector(DEMO_IAP_FLASH_SECTOR, DEMO_IAP_FLASH_SECTOR, SystemCoreClock);
//    /* Generate data to be written to flash */
//    for (i = 0; i < FSL_FEATURE_SYSCON_FLASH_PAGE_SIZE_BYTES; i++)
//    {
//        *(((uint8_t *)(&s_PageBuf[0])) + i) = i;
//    }
//    /* Program sector */
//    for (i = 0; i < s_IapFlashPageNum; i++)
//    {
//        IAP_PrepareSectorForWrite(DEMO_IAP_FLASH_SECTOR, DEMO_IAP_FLASH_SECTOR);
//        status = IAP_CopyRamToFlash((s_IapFlashPage + i) * FSL_FEATURE_SYSCON_FLASH_PAGE_SIZE_BYTES, &s_PageBuf[0],
//                                    FSL_FEATURE_SYSCON_FLASH_PAGE_SIZE_BYTES, SystemCoreClock);
//        if (status != kStatus_IAP_Success)
//        {
//            PRINTF("\r\nWrite to flash page failed\r\n");
//            break;
//        }
//    }
}
