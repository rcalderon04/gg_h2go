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
#include "display.h"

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
    uint8_t sw = 1;
	// program loop
	while(1)	{
		__WFI();	// sleep? until interrupt wakes us

		// some type of interrupt happened

		// check what happened?
		if( button_is_received_SW1short() ) {
			PRINTF("<UNIT_TEST_BUTTONS> SW1 was pushed\r\n");
		    sw = 1;
			disp_screen_buttonUTest(&sw, true);
		}

		if( button_is_received_SW1long() ) {
			PRINTF("<UNIT_TEST_BUTTONS> SW1 was held LONG-TIME\r\n");
			sw = 1;
			disp_screen_buttonUTest(&sw, false);
			h2go_leds_blink(H2GO_LED_CHARGE_RED, 50, 1);
		}

		if( button_is_received_SW2short() ) {
			PRINTF("<UNIT_TEST_BUTTONS> SW2 was pushed\r\n");
			sw = 2;
			disp_screen_buttonUTest(&sw, true);
		}

		if( button_is_received_SW2long() ) {
			PRINTF("<UNIT_TEST_BUTTONS> SW2 was held LONG-TIME\r\n");
			sw = 2;
			disp_screen_buttonUTest(&sw, false);
			h2go_leds_blink(H2GO_LED_CHARGE_GREEN, 50, 1);
		}

	}

}


