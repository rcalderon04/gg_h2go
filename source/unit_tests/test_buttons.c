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

	h2go_buttons_init();

	// now the button pushes are raising flags in the status structure as well as toggling board LED's

	// EVALBOARD SW2(WAKE) == H2GO SW1 and will toggle the GREEN LED (IT IS ACTIVE-LOW SWITCH)
	// Externally connected switch to EVALBOARD J2 PIN 0 (PIO0_1) == H2GO SW2 and will toggle the RED LED (IT IS ACTIVE-HIGH SWITCH)
	// Pushing any of the switches for >= 2 seconds will toggle the BLUE LED

	// now what? do nothing...
//	while(1)	{
//		__WFI();		// idle-loop, wait-for-interrupt?
//	}

}


