/*
 * h2gobuttons.c
 *
 *  Created on: Mar 31, 2020
 *      Author: sghionea
 */

#include "h2gobuttons.h"
#include "systick_delay.h"	//<-- for getting current SysTick counter value

const h2go_button_constants_t button_constants[NBUTTONS] = {
		{
				.gpiobase = BOARD_INITBUTTONSPINS_EXT_SW_GPIO,
				.gpioport = BOARD_INITBUTTONSPINS_EXT_SW_PORT,
				.gpiopin  = BOARD_INITBUTTONSPINS_EXT_SW_PIN,
				.mrt_longpush_channel_number = MRT0_CH1_SW2,
				.button_is_pushed_state = true	// active-high
		},
		{
				.gpiobase = BOARD_INITBUTTONSPINS_EXT_SW_GPIO,
				.gpioport = BOARD_INITBUTTONSPINS_EXT_SW_PORT,
				.gpiopin  = BOARD_INITBUTTONSPINS_EXT_SW_PIN,
				.mrt_longpush_channel_number = MRT0_CH1_SW2,
				.button_is_pushed_state = true	// active-high
		},
};

h2go_button_states_t h2go_button_states[NBUTTONS] = {0};



bool read_button_state(uint8_t button_index)	{
	return GPIO_PinRead(button_constants[button_index].gpiobase, button_constants[button_index].gpioport, button_constants[button_index].gpiopin);
}

void execute_button_isr(const uint8_t button_index){
	// SOFTWARE DEBOUNCE
	if( read_button_state(button_index) == button_constants[button_index].button_is_pushed_state )	{
		// button is currently pushed right now when this ISR-fired

		if(h2go_button_states[button_index].currently_held){
			// do nothing

		}	else{
			h2go_button_states[button_index].currently_held = true;
			h2go_button_states[button_index].ticks_first_buttondown = SysTick_Get_Ticks();

			// start the long-hold timer
			// will expire and call interrupt in 2 seconds
			MRT_StartTimer(MRT0_PERIPHERAL, button_constants[button_index].mrt_longpush_channel_number, BUTTON_LONGPUSH_HOLD_TIME_MRT_COUNTS);
			MRT_UpdateTimerPeriod(MRT0_PERIPHERAL, button_constants[button_index].mrt_longpush_channel_number, BUTTON_LONGPUSH_HOLD_TIME_MRT_COUNTS, true);
		}

	}	else{
		// button is not pushed right now when this ISR-fired

		if(h2go_button_states[button_index].currently_held)	{
			// did enough-time pass?
			if( (SysTick_Get_Ticks() - h2go_button_states[button_index].ticks_first_buttondown) > (BUTTON_SHORTPUSH_HOLD_TIME_SYSTICK_COUNTS) )	{
				// sufficient time passed to register as an actual push-release cycle

				h2go_button_states[button_index].currently_held = false;

				// stop the MRT timer for this channel
				MRT_StopTimer(MRT0_PERIPHERAL, button_constants[button_index].mrt_longpush_channel_number);

				// activate short push signaling to the application
				GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);	//<-- toggle GREEN LED
				h2go_button_states[1].got_short_push = true;

			}	else{
				// not enough time passed (debounce still active)
			}
		}	else{
			// button is not actually registered as pushed, so ignore this event (should not happen)
		}
	}
}

/// THESE ARE DECLARED BY CONFIGTOOLS IN PERIPHERALS.H
/// and we will define these callbacks and/or interrupt handlers here


void PINT_CALLBACK0_SW2(pint_pin_int_t pint_int, uint32_t pin_num)	{
	// THIS ISR WILL FIRE ON BOTH RISING-EDGES AND FALLING-EDGES FOR THE PIN

	execute_button_isr(0);

}

void PINT_CALLBACK1_EXT_SW(pint_pin_int_t pint_int, uint32_t pin_num)	{
	// THIS ISR WILL FIRE ON BOTH RISING-EDGES AND FALLING-EDGES FOR THE PIN

	execute_button_isr(1);

}

void MRT0_IRQHandler(void)
{
    /* Clear interrupt flags after reading.*/
	volatile uint32_t flags0 = MRT_GetStatusFlags(MRT0, kMRT_Channel_0);
	MRT_ClearStatusFlags(MRT0, kMRT_Channel_0, kMRT_TimerInterruptFlag);
	volatile uint32_t flags1 = MRT_GetStatusFlags(MRT0, kMRT_Channel_1);
	MRT_ClearStatusFlags(MRT0, kMRT_Channel_1, kMRT_TimerInterruptFlag);

	/* If button still held down, then take the action */
	if(read_button_state(1) == button_constants[1].button_is_pushed_state){

		// take action (raise event to main program?)
		GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_BLUE_PORT, 1u << BOARD_INITLEDSPINS_LED_BLUE_PIN);	//<-- toggle BLUE LED
		h2go_button_states[1].got_long_push = true;

	}
	h2go_button_states[1].currently_held = false;	//<-- we will reset anyway
}
