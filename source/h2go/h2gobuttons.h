/*
 * h2gobuttons.h
 *
 *  Created on: Mar 31, 2020
 *      Author: sghionea
 */

#ifndef H2GO_H2GOBUTTONS_H_
#define H2GO_H2GOBUTTONS_H_

#include "peripherals.h"
#include "pin_mux.h"

#define NBUTTONS 2
typedef struct	{
	GPIO_Type *gpiobase;
	uint32_t gpioport;
	uint32_t gpiopin;
	mrt_chnl_t mrt_longpush_channel_number;
	bool button_is_pushed_state;
} button_state_t;

#define LONGPUSH_BUTTON_HOLD_TIME_MRT_COUNTS 18000000U*2


#endif /* H2GO_H2GOBUTTONS_H_ */
