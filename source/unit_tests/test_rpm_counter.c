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
#include "../h2go/rpm_counter.h"
#include "systick_delay.h"

#define OLED_ON    // comment to use OLED in unit test

#ifdef OLED_ON
#include "../u8g2/u8g2.h"
#include <h2go/display.h>
#endif

h2go_rpm_pulse_info_t h2go_rpm_data;

void unit_test_rpm_counter_system()	{

	PRINTF("UNIT TEST: rpm counter....\r\n");
#ifdef OLED_ON
	disp_init();
#endif

	// INITIALIZE AND START THE RPM-COUNTER SYSTEM
	h2go_rpm_counter_init();

	// rpm-counter is now running

	// display information from rpm-counter to the screen
	while(1)	{

		// idle-loop until callback ready
		// (this limits the refresh-rate to the OLED)
		SysTick_Delay_Milliseconds(1000);

		SCT_readRPM(&h2go_rpm_data);
		if ((h2go_rpm_data.counts_repetitionRate == 0) && (h2go_rpm_data.counts_pulseWidth == 0)){
			PRINTF("<UNIT_TEST_RPM_COUNTER_SYSTEM>RPM=%i(%iHz), Full Width Counts=%i Half Width Count=%i\r\n",
				0,
				0,
				(int) h2go_rpm_data.counts_repetitionRate,
				(int) h2go_rpm_data.counts_pulseWidth);
		} else {
			PRINTF("<UNIT_TEST_RPM_COUNTER_SYSTEM>RPM=%4i(%3iHz), Full Width Counts=%i Half Width Count=%i\r\n",
				(int) (60.0 * (H2GO_RPM_TIMEOUT_100KHZ_COUNTS/h2go_rpm_data.counts_repetitionRate)),
				(int) (H2GO_RPM_TIMEOUT_100KHZ_COUNTS/h2go_rpm_data.counts_repetitionRate),
				(int) h2go_rpm_data.counts_repetitionRate,
				(int) h2go_rpm_data.counts_pulseWidth);
		}

#ifdef OLED_ON
		disp_screen_rpmUTest(h2go_rpm_data.counts_repetitionRate, h2go_rpm_data.counts_pulseWidth);
#endif
		//GPIO_PortSet(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);	//<-- turn off GREEN LED
	}
}


