/*
 * h2gobuttons.h
 *
 *  Created on: Mar 31, 2020
 *      Author: sghionea
 */

#ifndef H2GO_H2GOBUTTONS_H_
#define H2GO_H2GOBUTTONS_H_

#include "fsl_gpio.h"

#include "peripherals.h"
#include "pin_mux.h"

#define NBUTTONS 2

typedef struct	{
	//constants
	GPIO_Type *gpiobase;
	uint32_t gpioport;
	uint32_t gpiopin;
	mrt_chnl_t mrt_longpush_channel_number;
	bool button_is_pushed_state;
} h2go_button_constants_t;

typedef struct	{
	//states
	bool currently_held;
	uint32_t ticks_first_buttondown;
	bool got_short_push;
	bool got_long_push;
} h2go_button_states_t;

//extern h2go_button_states_t h2go_button_states[NBUTTONS];



//2000 ms
#define BUTTON_LONGPUSH_HOLD_TIME_MRT_COUNTS 18000000U*2

//200  ms
#define BUTTON_SHORTPUSH_HOLD_TIME_SYSTICK_COUNTS 150U





void h2go_buttons_init();

// accessor-functions for button status flags (these are to be polled by controlling program, upon wake by interrupt)
bool button_is_received_SW1short();
bool button_is_received_SW1long();
bool button_is_received_SW2short();
bool button_is_received_SW2long();
bool button_is_SW1_held_now();
bool button_is_SW2_held_now();




#endif /* H2GO_H2GOBUTTONS_H_ */
