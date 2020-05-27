/*
 * h2gobuttons.c
 *
 *  Created on: Mar 31, 2020
 *      Author: sghionea
 */

#include "h2gobuttons.h"
#include "systick_delay.h"	//<-- for getting current SysTick counter value

// structure definitions, used only in this file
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

// define information about the switches
// most of the macros are defined using the NXP ConfigTools for pin definitions, MRT channels, etc, so look there to modify
const h2go_button_constants_t button_constants[NBUTTONS] = {
		// SWITCH 1 information
		{
				.gpiobase = BOARD_H2GO_INITBUTTONSPINS_KEY1_GPIO,
				.gpioport = BOARD_H2GO_INITBUTTONSPINS_KEY1_PORT,
				.gpiopin  = BOARD_H2GO_INITBUTTONSPINS_KEY1_PIN,
				.mrt_longpush_channel_number = MRT0_BTN_CH0_SW1,
/* TODO: HW verification neededNC(5/21/2020)*/
//				.button_is_pushed_state = false	// this button will be an active-low input on the pin
				.button_is_pushed_state = true	// this button will be an active-high input on the pin

		},

		// SWITCH 2 information
		{
				.gpiobase = BOARD_H2GO_INITBUTTONSPINS_KEY2_GPIO,
				.gpioport = BOARD_H2GO_INITBUTTONSPINS_KEY2_PORT,
				.gpiopin  = BOARD_H2GO_INITBUTTONSPINS_KEY2_PIN,
				.mrt_longpush_channel_number = MRT0_BTN_CH1_SW2,
				.button_is_pushed_state = true	// this button will be an active-high input on the pin
		},
};

// define a structure array to hold button states, initialize to all zeroes
h2go_button_states_t h2go_button_states[NBUTTONS] = {0};




// called from main program to enable all of the button-stuff
void h2go_buttons_init()	{
	// run the ConfigTools setup for the buttons. This will map the pins properly.
	BOARD_H2GO_InitBUTTONsPins();

	// Initialize the PINT peripheral (generated in the ConfigTools) which provides GPIO-based interrupts
	// This will also initialize the MRT (multi-rate timer) peripheral
	BOARD_H2GO_Init_BTN_Peripherals();
	GPIO_PortClear(GPIO, BOARD_LED_CHG1_PORT, 1u << BOARD_LED_CHG1_PIN);	//<-- clear RED LED
	GPIO_PortClear(GPIO, BOARD_LED_CHG2_PORT, 1u << BOARD_LED_CHG2_PIN);	//<-- clear GREEN LED

}




// helper function to access GPIO-state
bool read_button_state(uint8_t button_index)	{
	return GPIO_PinRead(button_constants[button_index].gpiobase, button_constants[button_index].gpioport, button_constants[button_index].gpiopin);
}

void execute_button_isr(const uint8_t button_index){
	// SOFTWARE DEBOUNCE LOGIC

	if( read_button_state(button_index) == button_constants[button_index].button_is_pushed_state )	{
		// what it means to arrive here:
		// button is currently pushed right now when this ISR-fired

		if(h2go_button_states[button_index].currently_held){
			// do nothing

		}	else{
			h2go_button_states[button_index].currently_held = true;
			h2go_button_states[button_index].ticks_first_buttondown = SysTick_Get_Ticks();

			// start the long-hold timer
			// will expire and call interrupt in 2 seconds
			MRT_StartTimer(MRT0_BTN_PERIPHERAL, button_constants[button_index].mrt_longpush_channel_number, BUTTON_LONGPUSH_HOLD_TIME_MRT_COUNTS);
			MRT_UpdateTimerPeriod(MRT0_BTN_PERIPHERAL, button_constants[button_index].mrt_longpush_channel_number, BUTTON_LONGPUSH_HOLD_TIME_MRT_COUNTS, true);
		}

	}	else{
		// what it means to arrive here:
		// button is not pushed right now when this ISR-fired

		if(h2go_button_states[button_index].currently_held)	{
			// what it means to arrive here:
			// button-state in memory indicates that hold-down has been triggered

			// did enough-time pass?
			if( (SysTick_Get_Ticks() - h2go_button_states[button_index].ticks_first_buttondown) > (BUTTON_SHORTPUSH_HOLD_TIME_SYSTICK_COUNTS) )	{
				// what it means to arrive here:
				// sufficient time passed to register as an actual push-release cycle

				h2go_button_states[button_index].currently_held = false;

				// stop the MRT timer for this channel
				MRT_StopTimer(MRT0_BTN_PERIPHERAL, button_constants[button_index].mrt_longpush_channel_number);

				// activate short push signaling to the application
				if(button_index==0)
					GPIO_PortToggle(GPIO, BOARD_LED_CHG1_PORT, 1u << BOARD_LED_CHG1_PIN);	//<-- toggle RED LED
				else if(button_index==1)
					GPIO_PortToggle(GPIO, BOARD_LED_CHG2_PORT, 1u << BOARD_LED_CHG2_PIN);	//<-- toggle GREEN LED
				h2go_button_states[button_index].got_short_push = true;

			}	else{
				// not enough time passed (wait, debounce still active)
			}
		}	else{
			// what it means to arrive here:
			// button is not actually registered as pushed, so ignore this event (should not happen)
		}
	}
}



bool button_is_received_SW1short()	{
	bool state = h2go_button_states[0].got_short_push;
	h2go_button_states[0].got_short_push = false;	// reset the flag
	return state;
}

bool button_is_received_SW1long()	{
	bool state = h2go_button_states[0].got_long_push;
	h2go_button_states[0].got_long_push = false;	// reset the flag
	return state;
}

bool button_is_received_SW2short()	{
	bool state = h2go_button_states[1].got_short_push;
	h2go_button_states[1].got_short_push = false;	// reset the flag
	return state;
}

bool button_is_received_SW2long()	{
	bool state = h2go_button_states[1].got_long_push;
	h2go_button_states[1].got_long_push = false;	// reset the flag
	return state;
}

bool button_is_SW1_held_now()	{
	return read_button_state(0);
}

bool button_is_SW2_held_now()	{
	return read_button_state(1);
}





/// THESE ARE DECLARED BY CONFIGTOOLS IN PERIPHERALS.H
/// and we will define these callbacks and/or interrupt handlers here
void PINT_CALLBACK0_SW1(pint_pin_int_t pint_int, uint32_t pin_num)	{
	// THIS ISR WILL FIRE ON BOTH RISING-EDGES AND FALLING-EDGES FOR THE PIN

	execute_button_isr(0);	// run the isr-routine for switch 1 (index 0)

}

void PINT_CALLBACK1_SW2(pint_pin_int_t pint_int, uint32_t pin_num)	{
	// THIS ISR WILL FIRE ON BOTH RISING-EDGES AND FALLING-EDGES FOR THE PIN

	execute_button_isr(1);	// run the isr-routine for switch 2 (index 1)

}

void MRT0_IRQHandler(void)
{
//    /* Clear interrupt flags after reading.*/
//	volatile uint32_t flags0 = MRT_GetStatusFlags(MRT0, kMRT_Channel_0);
//	MRT_ClearStatusFlags(MRT0, kMRT_Channel_0, kMRT_TimerInterruptFlag);
//	volatile uint32_t flags1 = MRT_GetStatusFlags(MRT0, kMRT_Channel_1);
//	MRT_ClearStatusFlags(MRT0, kMRT_Channel_1, kMRT_TimerInterruptFlag);

	// SCAN THROUGH MRT CHANNEL NUMBERS (UP TO # OF BUTTONS)
	// clear the interrupts
	// and run proper button-handling code
	for(uint8_t mrt_ch_num = 0; mrt_ch_num<NBUTTONS; mrt_ch_num++){
		if( MRT_GetStatusFlags(MRT0, (mrt_chnl_t) mrt_ch_num) )	{
			// this MRT was activated
			// MRT_CH_NUM also corresponds to the BUTTON_INDEX
			MRT_ClearStatusFlags(MRT0, (mrt_chnl_t) mrt_ch_num, kMRT_TimerInterruptFlag);

			/* If button still held down, then take the action */
			if(read_button_state(mrt_ch_num) == button_constants[mrt_ch_num].button_is_pushed_state){

				// take action (raise long-push event to main program?)
//				GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_BLUE_PORT, 1u << BOARD_INITLEDSPINS_LED_BLUE_PIN);	//<-- toggle BLUE LED
				h2go_button_states[mrt_ch_num].got_long_push = true;

			}

			// reset the button-state whether or not button was held down
			h2go_button_states[mrt_ch_num].currently_held = false;
		}
	}
}
