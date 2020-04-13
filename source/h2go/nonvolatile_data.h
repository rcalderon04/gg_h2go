/*
 * nonvolatile_data.h
 *
 *  Created on: Apr 10, 2020
 *      Author: sghionea
 */

#ifndef H2GO_NONVOLATILE_DATA_H_
#define H2GO_NONVOLATILE_DATA_H_

// from datasheet:
// The LPC84x contain up to 64 KB of on-chip flash program memory. The flash memory
// supports a 64 Byte page size with page write and erase.

/*
 from digging deeper into flash structure:
 1. the FLASH PAGE SIZE = 64 bytes		(FSL_FEATURE_SYSCON_FLASH_PAGE_SIZE_BYTES)
 2. the FLASH SECTOR SIZE = 1024 bytes	(FSL_FEATURE_SYSCON_FLASH_SECTOR_SIZE_BYTES)
 3. the FLASH SIZE = 65536 bytes			(FSL_FEATURE_SYSCON_FLASH_SIZE_BYTES)

 this means that...
 	 - there are 64 sectors
*/

/*
 *
 * LET'S RESERVE THE LAST SECTOR (#63) FOR OUR NONVOLATILE STORAGE
 *
 * This means the program flash usage size cannot exceed 64512 bytes
 *
 * 64512 - 65536 will be for our reading/writing purposes
 *
 */


/*
 * LOOKING AT fsl_iap.h/.c it appears that we have some limitations:
 *
 * IAP_CopyRamToFlash() function:
 * The addresses should be a 256 byte boundary and the number of bytes should be 256 | 512 |
 * 1024 | 4096
 *
 */



// 1. the structure below is 64 bytes (1 page size)
// 2. 4 structures can fit in the 1024-byte sector on the MCU


// THIS STRUCTURE IS INTENDED TO BE WRITTEN EACH TIME THE DEVICE IS TURNED OFF. THEN IT WILL BE READ AGAIN AT STARTUP.
// THIS STRUCTURE BELOW MUST BE EVENLY DIVISIBLE by 1024-bytes (integer-numbers must fit in the 1024-byte sector size)
typedef struct h2go_nonvolatile_storage_fields	{
	// --- 64 BYTES ---

	// 4 bytes
	uint32_t incrementing_irrigation_service_counter;	//<-- incremented each time the device is turned off (each time flash written)

	// 60 bytes
	char last_hash[60];

} h2go_nonvolatile_storage_fields_t;
typedef union {
	h2go_nonvolatile_storage_fields_t fields;
	uint8_t bytes[64];
} h2go_nonvolatile_storage_t;



extern h2go_nonvolatile_storage_t NVSTORAGE;	//<-- defined in the .C file, accessible by main program
void nvstorage_read_startup();
bool nvstorage_write();

uint8_t nvstorage_debug_get_last_memory_slot_index();


#endif /* H2GO_NONVOLATILE_DATA_H_ */
