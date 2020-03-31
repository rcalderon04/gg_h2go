/*
 * test_buttons.c
 *
 *  Created on: Mar 26, 2020
 *      Author: sghionea
 */

#include "fsl_debug_console.h"
#include "fsl_gpio.h"
#include "fsl_pint.h"
#include "pin_mux.h"

#include "peripherals.h"	// for the ConfigTools init functions

#include "../h2go/h2gobuttons.h"

void unit_test_buttons()	{
	PRINTF("UNIT TEST: buttons/switches....");

	// run the ConfigTools setup for the buttons. This will map the pins properly.
	BOARD_InitBUTTONsPins();

	// Initialize the PINT peripheral (generated in the ConfigTools) which provides GPIO-based interrupts
	// This will also initialize the MRT (multi-rate timer) peripheral
	BOARD_H2GO_Init_Button_Peripherals();

	// now the button pushes are raising flags in the status structure


	// now what?
	while(1)	{
		__WFI();		// idle-loop, wait-for-interrupt?
	}
}


