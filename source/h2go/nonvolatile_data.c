/*
 * nonvolatile_data.c
 *
 *  Created on: Apr 10, 2020
 *      Author: sghionea
 */


#include "fsl_debug_console.h"

#include "fsl_iap.h"
#include "nonvolatile_data.h"

#include <string.h>		// for memcpy() and memset() function

//-- rely heavily on IAP_FLASH sdk demo for guidance

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DEMO_IAP_FLASH_SECTOR (63)
#define DEMO_IAP_FLASH_NUMBER_OF_WAIT_STATES (2)

/*******************************************************************************
 * Variables, Externally Accessible
 ******************************************************************************/
h2go_nonvolatile_storage_t NVSTORAGE;			// <-- this variable will be externally controllable by main program


/*******************************************************************************
 * Variables, Internal/Local Only
 ******************************************************************************/
uint8_t MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT;
bool WAS_MEMORY_BLANK;

// https://community.nxp.com/thread/389102

// added --undefined=MY_TEST_ARRAY in linker arguments / project settings
// https://www.avrfreaks.net/forum/keep-and-wl-gc-sections
// initialize all bytes in the data storage FLASH section to 0xFF
// we initialize to 0xFF because when FlashSector is mass-erased later-on, it is set to 0xFF
const uint8_t MY_TEST_ARRAY[1024] __attribute__((section(".H2GO_NONVOLATILE_SECTION"))) = {[0 ... 1023] = 0xFF};



const uint8_t CONST_NUM_DATASTRUCT_IN_SECTOR = FSL_FEATURE_SYSCON_FLASH_SECTOR_SIZE_BYTES / sizeof(h2go_nonvolatile_storage_t);	//<-- should be 4



/*******************************************************************************
 * Local Function
 ******************************************************************************/
uint32_t convert_nvstorage_slot_index_to_memory_address(uint8_t memory_slot_index){
	return (FSL_FEATURE_SYSCON_FLASH_SECTOR_SIZE_BYTES * DEMO_IAP_FLASH_SECTOR) + (memory_slot_index*sizeof(h2go_nonvolatile_storage_t));
}



/*******************************************************************************
 * Externally-available Functions
 ******************************************************************************/
void nvstorage_read_startup()	{

    uint32_t i;
    uint32_t memoryAddress;
    h2go_nonvolatile_storage_t* ptrDataStruct;

    // SEARCH THE NV STORAGE FLASH SECTOR FOR LATEST
    PRINTF("Search flash sector %d for last written memory slot for our data structure\r\n", DEMO_IAP_FLASH_SECTOR);

    // search backwards through flash memory sector, searching for latest
    MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT = 0;
	for(i = CONST_NUM_DATASTRUCT_IN_SECTOR; i>0; i--)	{
		memoryAddress = convert_nvstorage_slot_index_to_memory_address(i-1);	//memory address
		PRINTF("searching location slot=%u addr=0x%lx\r\n", i-1, memoryAddress);
		ptrDataStruct = (h2go_nonvolatile_storage_t*)(memoryAddress);

		// a non-0xFFFFFFFF value in the incrementing counter means this is written data (unless this has been used 2^31 times!!! unlikely)
		// this is because when flash is erased it is set to 0xFF
		//if( ptrDataStruct->fields.incrementing_irrigation_service_counter>0 )	{
		if( ptrDataStruct->fields.incrementing_irrigation_service_counter!=0xFFFFFFFF )	{
			MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT = i-1;

		    // copy the FLASH data to the NVSTORAGE structure in ram
		    memcpy(&NVSTORAGE , ptrDataStruct, sizeof(h2go_nonvolatile_storage_t));

			break;	//<-- exit the for-loop, we have found our current slot
		}
	}

    if(i==0)	{
    	// did not find any last slot
    	// data will be blank
    	MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT = 0;

    	// initialize datastructure with defaults (all zeroes)
    	memset(&NVSTORAGE, 0, sizeof(h2go_nonvolatile_storage_t));

    	// set a flag saying that memory was blank
    	WAS_MEMORY_BLANK = true;
    }

    PRINTF("last found location index=%u\r\n", MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT);

}



bool nvstorage_write()	{
	status_t status;


	//-- DETERMINE NEXT AVAILABLE MEMORY SLOT
	// WE NEED TO WRITE TO THE NEXT-AVAILABLE MEMORY SLOT/INDEX.
	// IF WE ARE AT THE END (already was last slot) THEN ENTIRE
	// SECTOR MUST BE ERASED
	if(MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT == (CONST_NUM_DATASTRUCT_IN_SECTOR-1))	{
		// WE WERE ALREADY IN THE LAST SLOT. ERASE ENTIRE SECTOR FIRST.
		status = IAP_PrepareSectorForWrite(DEMO_IAP_FLASH_SECTOR, DEMO_IAP_FLASH_SECTOR);
        if (status != kStatus_IAP_Success)
        {
            PRINTF("\r\nPrepare flash sector for write failed\r\n");
            return false;
        }
		status = IAP_EraseSector(DEMO_IAP_FLASH_SECTOR, DEMO_IAP_FLASH_SECTOR, SystemCoreClock);
        if (status != kStatus_IAP_Success)
        {
            PRINTF("\r\nErase flash sector for failed\r\n");
            return false;
        }

		// set the index to ZERO
		MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT = 0;
	}	else{
		// increment the index by one if memory was not blank at bootup
		if(!WAS_MEMORY_BLANK)
			MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT++;
		else
			MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT = 0;	//<-- should already be zero, but just in case
	}

	//-- WRITE THE NVSTORAGE STRUCTURE TO THE PROPER-LOCATION IN FLASH
	status = IAP_PrepareSectorForWrite(DEMO_IAP_FLASH_SECTOR, DEMO_IAP_FLASH_SECTOR);
	if (status != kStatus_IAP_Success)
	{
		PRINTF("\r\nPrepare flash sector for write failed\r\n");
		return false;
	}
	status = IAP_CopyRamToFlash(
				/* dstAddr */
				convert_nvstorage_slot_index_to_memory_address(MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT),

				/* srcAddr */
				(uint32_t*) &NVSTORAGE,

				/* numOfBytes, must be either 64,128,256,512,1024 */
				sizeof(h2go_nonvolatile_storage_t),

				/* straight from example, something about the clock */
				SystemCoreClock
			);
	if (status != kStatus_IAP_Success)
	{
		PRINTF("\r\nWrite nvstorage datastructure to flash has failed\r\n");
		return false;
	}

	//-- VERIFY THE WRITTEN DATA
	status = IAP_Compare(
			/* dstAddr */
			convert_nvstorage_slot_index_to_memory_address(MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT),

			/* srcAddr */
			(uint32_t*) &NVSTORAGE,

			/* numOfBytes, must be either 64,128,256,512,1024 */
			sizeof(h2go_nonvolatile_storage_t)
	);
    if (status != kStatus_IAP_Success)
    {
        PRINTF("\r\nVerify of written nvstorage datastructure to flash has failed\r\n");
        return false;
    }


    //EVERYTHING WRITTEN-PROPERLY NOW!
    return true;
}

uint8_t nvstorage_debug_get_last_memory_slot_index()	{
	return MEM_INDEX_OF_LAST_POPULATED_DATASTRUCT;
}
