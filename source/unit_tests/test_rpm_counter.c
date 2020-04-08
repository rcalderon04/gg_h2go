/*
 * test_rpm_counter.c
 *
 *  Created on: Mar 20, 2020
 *      Author: sghionea
 */

#include "fsl_debug_console.h"
#include "fsl_gpio.h"
#include "pin_mux.h"

#include "../h2go.h"
#include <h2go/display.h>
#include "../h2go/rpm_counter.h"
#include "systick_delay.h"

#include <stdlib.h>	//<-- for iota string conversion

#include "../u8g2/u8g2.h"
extern u8g2_t u8g2;	// for oled


void unit_test_rpm_counter_system()	{
	PRINTF("UNIT TEST: rpm counter....");

	disp_init();

	// INITIALIZE AND START THE RPM-COUNTER SYSTEM
	h2go_rpm_counter_init();

	// rpm-counter is now running

	// display information from rpm-counter to the screen
	char strout[64];
	while(1)	{
		// coordinates for drawing things to screen
		uint8_t y;
		const uint8_t yi = 14;
		const uint8_t x1 = 0;
		const uint8_t x2 = 60;

		// idle-loop until callback ready
		// (this limits the refresh-rate to the OLED)
		SysTick_Delay_Milliseconds(1000);

		if(h2go_rpm_overflow)	{
			//GPIO_PortClear(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);	//<-- turn on GREEN LED

			u8g2_ClearBuffer(&u8g2);
			//picture loop
			u8g2_FirstPage(&u8g2);
			do
			{
				y = 14;

				// draw H2GO
				u8g2_SetFontMode(&u8g2, 1);	// Transparent
				u8g2_SetFontDirection(&u8g2, 0);
				u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);

				u8g2_DrawStr(&u8g2, x1, y, "No RPM Input");
				y+=yi;
				u8g2_DrawStr(&u8g2, x1, y, "Motorcycle Off?");
			} while( u8g2_NextPage(&u8g2) );

			h2go_rpm_overflow = false;
			h2go_rpm_callback_ready = false;

		}	else if(h2go_rpm_callback_ready)	{

			//GPIO_PortClear(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);	//<-- turn on GREEN LED

			u8g2_ClearBuffer(&u8g2);
			//picture loop
			u8g2_FirstPage(&u8g2);
			do
			{
				y = 14;

				// draw battery
				//drawelement_battery(50);	//percentage

				// draw H2GO
				u8g2_SetFontMode(&u8g2, 1);	// Transparent
				u8g2_SetFontDirection(&u8g2, 0);
				u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);

				u8g2_DrawStr(&u8g2, x1, y, "CRR :");
				itoa(h2go_rpm_info.counts_repetitionRate, strout, 10);
				u8g2_DrawStr(&u8g2, x2, y, strout);
				y+=yi;

				u8g2_DrawStr(&u8g2, x1, y, "CPW :");
				itoa(h2go_rpm_info.counts_pulseWidth, strout, 10);
				u8g2_DrawStr(&u8g2, x2, y, strout);
				y+=yi;

				u8g2_DrawStr(&u8g2, x1, y, "Hz  :");
				itoa((uint8_t) (100000.0/h2go_rpm_info.counts_repetitionRate), strout, 10);
				//sprintf(strout,"%.2f Hz",100000.0/rpminfo.counts_repetitionRate);
				u8g2_DrawStr(&u8g2, x2, y, strout);
				y+=yi;

				u8g2_DrawStr(&u8g2, x1, y, "RPM :");
				itoa((uint32_t) (60.0 * (100000.0/h2go_rpm_info.counts_repetitionRate)), strout, 10);
				u8g2_DrawStr(&u8g2, x2, y, strout);

			} while( u8g2_NextPage(&u8g2) );

			h2go_rpm_callback_ready = false;
		}

		//GPIO_PortSet(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);	//<-- turn off GREEN LED
	}
}


