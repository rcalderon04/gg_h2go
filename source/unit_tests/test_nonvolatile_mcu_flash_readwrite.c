/*
 * test_nonvolatile_mcu_flash_readwrite.c
 *
 *  Created on: Apr 10, 2020
 *      Author: sghionea
 */


#include "fsl_debug_console.h"
#include "../h2go/nonvolatile_data.h"

void unit_test_nonvolatile_mcu_flash_readwrite()	{
	PRINTF("<unit_test_stc3115>BEGINNING OF UNIT TEST: nonvolatile readwrite mcu flash\r\n");

	nvstorage_read_existing();

	// do not continue
	while(1){}
}
