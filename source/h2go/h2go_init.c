/*
 * h2go_init.c
 *
 *  Created on: Mar 31, 2020
 *      Author: sghionea
 */

#include "h2go_init.h"

void H2GO_Init(void)
{
    // configure the SysTick timer for our sw-delay functions
	SysTick_Setup();

	// initialize OLED
	disp_init();
    disp_screen_blank();

    // initialize button interrupt
    h2go_buttons_init();

	// calls LED config routines setup by MCUXpresso tool
	//BOARD_InitLEDsPins();	//<-- now enabled by default in MCUXpresso tool, no longer needed

	// calls I2C pin setup routines by MCUXpresso tool
	//BOARD_H2GO_InitI2CPINS(); //<-- now enabled by default in MCUXpresso tool, no longer needed
}
