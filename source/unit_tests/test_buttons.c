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

void unit_test_buttons()	{
	PRINTF("UNIT TEST: buttons/switches....");

	// run the ConfigTools setup for the buttons. This will map the pins properly.
	BOARD_InitBUTTONsPins();

	// Initialize the PINT peripheral (generated in the ConfigTools) which provides GPIO-based interrupts
	BOARD_H2GO_Init_Button_Peripherals();

	// now what?
	while(1)	{
		__WFI();
	}
}


/// THESE ARE DECLARED BY CONFIGTOOLS IN PERIPHERALS.H
/// and we will define these callbacks here
/* INT_0 callback function for the PINT component */
//extern void PINT_CALLBACK0_SW2(pint_pin_int_t,uint32_t);
/* INT_1 callback function for the PINT component */
//extern void PINT_CALLBACK1_EXT_SW(pint_pin_int_t,uint32_t);

void PINT_CALLBACK0_SW2(pint_pin_int_t pint_int, uint32_t pin_num)	{
	GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_RED_PORT, 1u << BOARD_INITLEDSPINS_LED_RED_PIN);	//<-- toggle RED LED
}

void PINT_CALLBACK1_EXT_SW(pint_pin_int_t pint_int, uint32_t pin_num)	{
	GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);	//<-- toggle GREEN LED
}
