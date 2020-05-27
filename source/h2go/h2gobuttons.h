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
#include "h2go.h"

//extern h2go_button_states_t h2go_button_states[NBUTTONS];

//2000 ms
#define BUTTON_1MSEC_TICK                         MRT0_BTN_CH0_SW1_TICKS
#define BUTTON_LONGPUSH_HOLD_TIME_MRT_COUNTS      BUTTON_1MSEC_TICK*2000U
//#define BUTTON_LONGPUSH_HOLD_TIME_MRT_COUNTS 18000000U*2

//150  ms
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
