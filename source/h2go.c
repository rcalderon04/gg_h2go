/*
 * h2go.c
 *
 *  Created on: May 22, 2020
 *      Author: nchaimanonart
 */

#include "h2go.h"

void h2go_leds_blink(h2go_led_t h2go_led, uint32_t on_time, uint8_t number_of_blink) {

	uint8_t i=0;

	for (i = 0; i < number_of_blink; i++)
	{
		switch (h2go_led) {
			case (H2GO_LED_RED):
				GPIO_PortSet(BOARD_INITLEDSPINS_LED_RED_GPIO,
						     BOARD_INITLEDSPINS_LED_RED_PORT,
							 1 << BOARD_INITLEDSPINS_LED_RED_PIN);
			    SysTick_Delay_Milliseconds(on_time);
				GPIO_PortClear(BOARD_INITLEDSPINS_LED_RED_GPIO,
						       BOARD_INITLEDSPINS_LED_RED_PORT,
							   1 << BOARD_INITLEDSPINS_LED_RED_PIN);
		        break;
			case (H2GO_LED_GREEN):
				GPIO_PortSet(BOARD_INITLEDSPINS_LED_GRN_GPIO,
						     BOARD_INITLEDSPINS_LED_GRN_PORT,
							 1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
			    SysTick_Delay_Milliseconds(on_time);
				GPIO_PortClear(BOARD_INITLEDSPINS_LED_GRN_GPIO,
						       BOARD_INITLEDSPINS_LED_GRN_PORT,
							   1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
		        break;
			case (H2GO_LED_BLUE):
				GPIO_PortSet(BOARD_INITLEDSPINS_LED_BLUE_GPIO,
						     BOARD_INITLEDSPINS_LED_BLUE_PORT,
							 1 << BOARD_INITLEDSPINS_LED_BLUE_PIN);
			    SysTick_Delay_Milliseconds(on_time);
				GPIO_PortClear(BOARD_INITLEDSPINS_LED_BLUE_GPIO,
						       BOARD_INITLEDSPINS_LED_BLUE_PORT,
							   1 << BOARD_INITLEDSPINS_LED_BLUE_PIN);
		        break;
			case (H2GO_LED_CHARGE_RED):
				GPIO_PortSet(BOARD_INITLEDSPINS_LED_CHG1_GPIO,
							 BOARD_INITLEDSPINS_LED_CHG1_PORT,
							 1 << BOARD_INITLEDSPINS_LED_CHG1_PIN);
			    SysTick_Delay_Milliseconds(on_time);
				GPIO_PortClear(BOARD_INITLEDSPINS_LED_CHG1_GPIO,
						       BOARD_INITLEDSPINS_LED_CHG1_PORT,
							   1 << BOARD_INITLEDSPINS_LED_CHG1_PIN);
		        break;
		    case (H2GO_LED_CHARGE_GREEN):
				GPIO_PortSet(BOARD_INITLEDSPINS_LED_CHG2_GPIO,
						     BOARD_INITLEDSPINS_LED_CHG2_PORT,
							 1 << BOARD_INITLEDSPINS_LED_CHG2_PIN);
		        SysTick_Delay_Milliseconds(on_time);
				GPIO_PortClear(BOARD_INITLEDSPINS_LED_CHG2_GPIO,
						       BOARD_INITLEDSPINS_LED_CHG2_PORT,
							   1 << BOARD_INITLEDSPINS_LED_CHG2_PIN);
		        break;
		    default:
				break;
		}
        SysTick_Delay_Milliseconds(on_time);
	}


}


void h2go_leds_firework(void) {
	h2go_leds_blink(H2GO_LED_RED, SYSTICK_200MSEC, 1);
	h2go_leds_blink(H2GO_LED_GREEN, SYSTICK_200MSEC, 1);
	h2go_leds_blink(H2GO_LED_BLUE, SYSTICK_200MSEC, 1);
}

void h2go_leds_rpm(uint32_t* p_rpm) {
	uint32_t rpm;
	rpm = *p_rpm;
	if (rpm < H2GO_RPM_MINIMUM) {
		GPIO_PortClear(BOARD_INITLEDSPINS_LED_RED_GPIO,
				       BOARD_INITLEDSPINS_LED_RED_PORT,
					   1 << BOARD_INITLEDSPINS_LED_RED_PIN);
		GPIO_PortClear(BOARD_INITLEDSPINS_LED_GRN_GPIO,
				       BOARD_INITLEDSPINS_LED_GRN_PORT,
					   1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
	} else if ((rpm >= H2GO_RPM_MINIMUM) && (rpm < H2GO_RPM_MAXIMUM)) {
		GPIO_PortClear(BOARD_INITLEDSPINS_LED_RED_GPIO,
				       BOARD_INITLEDSPINS_LED_RED_PORT,
					   1 << BOARD_INITLEDSPINS_LED_RED_PIN);
		GPIO_PortSet(BOARD_INITLEDSPINS_LED_GRN_GPIO,
				       BOARD_INITLEDSPINS_LED_GRN_PORT,
					   1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
	} else {
		GPIO_PortSet(BOARD_INITLEDSPINS_LED_RED_GPIO,
				       BOARD_INITLEDSPINS_LED_RED_PORT,
					   1 << BOARD_INITLEDSPINS_LED_RED_PIN);
		GPIO_PortClear(BOARD_INITLEDSPINS_LED_GRN_GPIO,
				       BOARD_INITLEDSPINS_LED_GRN_PORT,
					   1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
	}
}

