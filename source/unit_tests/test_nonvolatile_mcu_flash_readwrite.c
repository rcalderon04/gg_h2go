/*
 * test_nonvolatile_mcu_flash_readwrite.c
 *
 *  Created on: Apr 10, 2020
 *      Author: sghionea
 */


#include "fsl_debug_console.h"
#include "../h2go/nonvolatile_data.h"
#include <string.h>
#include <stdlib.h>

#define OLED_ON    // comment to use OLED in unit test

#ifdef OLED_ON
#include "../u8g2/u8g2.h"
#include <h2go/display.h>
#endif


void unit_test_nonvolatile_mcu_flash_readwrite()	{
    char buffer[63];

	PRINTF("\r\n<unit_test_nonvolatile_mcu_flash_readwrite>BEGINNING OF UNIT TEST: nonvolatile readwrite mcu flash\r\n");

#ifdef OLED_ON
	disp_init();
#endif

	// --recall from flash the last values in nvstorage structure
	// (this should be called by main program on bootup)
	nvstorage_read_startup();

#ifdef OLED_ON
	disp_screen_nvstorageUTest(
		NVSTORAGE.fields.incrementing_irrigation_service_counter,
		NVSTORAGE.fields.last_hash,
		nvstorage_debug_get_last_memory_slot_index()
	);
#endif
	PRINTF("<unit_test_nonvolatile_mcu_flash_readwrite> nvstorage restored hash: %s\r\n",  NVSTORAGE.fields.last_hash );
    srand(NVSTORAGE.fields.incrementing_irrigation_service_counter);

    // --set values in the nvstorage structure
	// set values in NVSTORAGE structure
	// increment counter
	NVSTORAGE.fields.incrementing_irrigation_service_counter++;
	// set hash-code string
	itoa(rand(), buffer, 10);
	strcpy(NVSTORAGE.fields.last_hash , buffer);
//	strcpy(NVSTORAGE.fields.last_hash , "THIS IS H2GO HASH CODE-SIMON");

	PRINTF("<unit_test_nonvolatile_mcu_flash_readwrite> nvstorage   counter: %lu\r\n", NVSTORAGE.fields.incrementing_irrigation_service_counter );
	PRINTF("<unit_test_nonvolatile_mcu_flash_readwrite> nvstorage      hash: %s\r\n",  NVSTORAGE.fields.last_hash );

	// write the new values to the flash memory
	if(nvstorage_write())
		PRINTF("<unit_test_nonvolatile_mcu_flash_readwrite> nvstorage write SUCCESS\r\n");
	else
		PRINTF("<unit_test_nonvolatile_mcu_flash_readwrite> nvstorage write FAILURE\r\n");

	// upon a reset, and call of nvstorage_read_startup(),
	// you should find that NVSTORAGE.fields.incrementing_irrigation_service_counter is remembered

	// do not continue
	while(1){}
}
