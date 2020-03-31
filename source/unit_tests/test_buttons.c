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

//#include "button.h"

#include "systick_delay.h"

#include "../h2go/h2gobuttons.h"


button_state_t button_states[NBUTTONS] = {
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

void unit_test_buttons()	{
	PRINTF("UNIT TEST: buttons/switches....");

	// run the ConfigTools setup for the buttons. This will map the pins properly.
	BOARD_InitBUTTONsPins();

	// Initialize the PINT peripheral (generated in the ConfigTools) which provides GPIO-based interrupts
	BOARD_H2GO_Init_Button_Peripherals();

	// TRYING OUT THE COMPONENTS IN "COMPONENT" FOLDER
	/*
    timerConfig.instance    = 0U;
    timerConfig.srcClock_Hz = TIMER_SOURCE_CLOCK;
    TM_Init(&timerConfig);

//	 *   uint32_t s_buttonHandleBuffer[((BUTTON_HANDLE_SIZE + sizeof(uint32_t) - 1) / sizeof(uitn32_t))];
//	 *   button_handle_t s_buttonHandle = (button_handle_t)&s_buttonHandleBuffer[0];
//	 *   button_config_t buttonConfig;
//	 *   buttonConfig.gpio.port = 0;
//	 *   buttonConfig.gpio.pin = 1;
//	 *   buttonConfig.gpio.pinStateDefault = 0;
//	 *   BUTTON_Init(s_buttonHandle, &buttonConfig);

	button_status_t button_status;
	uint32_t s_buttonHandleBuffer[((BUTTON_HANDLE_SIZE + sizeof(uint32_t) - 1) / sizeof(uint32_t))];
	button_handle_t s_buttonHandle = (button_handle_t)&s_buttonHandleBuffer[0];
	button_config_t buttonConfig;
	buttonConfig.gpio.port = BOARD_INITBUTTONSPINS_EXT_SW_PORT;
	buttonConfig.gpio.pin = BOARD_INITBUTTONSPINS_EXT_SW_PIN;
	buttonConfig.gpio.pinStateDefault = 0;
	button_status = BUTTON_Init(s_buttonHandle, &buttonConfig);
	*/

	// CONFIGURE THE MRT PERIPHERAL TO HANDLE TIMING OUR BUTTON PUSHES
	//MRT_StartTimer(MRT0_PERIPHERAL, MRT0_CH0_SW1, MRT0_CH0_SW1_TICKS);
	//MRT_StartTimer(MRT0_PERIPHERAL, MRT0_CH0_SW2, MRT0_CH0_SW1_TICKS);



	// now what?
	while(1)	{
		__WFI();		// idle-loop, wait-for-interrupt?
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


bool readbutton_ext()	{
	return GPIO_PinRead(BOARD_INITBUTTONSPINS_EXT_SW_GPIO, BOARD_INITBUTTONSPINS_EXT_SW_PORT, BOARD_INITBUTTONSPINS_EXT_SW_PIN);
}
volatile uint32_t ticks_last_pushed_extsw;
volatile bool currently_held_extsw;

void PINT_CALLBACK1_EXT_SW(pint_pin_int_t pint_int, uint32_t pin_num)	{
	// SW2 IS NORMALLY HIGH
	const bool button_is_pushed = true;
	//const bool button_is_open = !button_is_pushed;
	//if( readbutton_ext()==true )

	// SOFTWARE DEBOUNCE
	if( readbutton_ext()==button_is_pushed )	{
		// button is currently pushed right now

		if(currently_held_extsw){
			// do nothing

		}	else{
			currently_held_extsw = true;
			ticks_last_pushed_extsw = SysTick_Get_Ticks();

			// start the long-hold timer
			MRT_StartTimer(MRT0_PERIPHERAL, MRT0_CH1_SW2, LONGPUSH_BUTTON_HOLD_TIME_MRT_COUNTS);	// will expire and call interrupt in 2 seconds
		}

	}	else{
		// button is not pushed right now

		if(currently_held_extsw)	{
			// did enough-time pass?
			if( SysTick_Get_Ticks() - ticks_last_pushed_extsw > (100U) )	{
				// sufficient time passed to register as an actual push-release cycle

				currently_held_extsw = false;

				// stop the MRT timer for this channel
				MRT_StopTimer(MRT0_PERIPHERAL, MRT0_CH1_SW2);

				// activate short push signaling to the application
				GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);	//<-- toggle GREEN LED

			}	else{
				// not enough time passed (debounce still active)
			}
		}	else{
			// button is not actually registered as pushed, so ignore this event (should not happen)
		}
	}

	//GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);	//<-- toggle GREEN LED
}

void MRT0_IRQHandler(void)
{
    /* Clear interrupt flag.*/
	volatile uint32_t flags0 = MRT_GetStatusFlags(MRT0, kMRT_Channel_0);
	volatile uint32_t flags1 = MRT_GetStatusFlags(MRT0, kMRT_Channel_1);
	MRT_ClearStatusFlags(MRT0, kMRT_Channel_0, kMRT_TimerInterruptFlag);
	MRT_ClearStatusFlags(MRT0, kMRT_Channel_1, kMRT_TimerInterruptFlag);

	/* Cancel the button-held-down-flag */
	currently_held_extsw = false;

    /* Toggle BLUE led */
    GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_BLUE_PORT, 1u << BOARD_INITLEDSPINS_LED_BLUE_PIN);	//<-- toggle BLUE LED


////    if (mrtEnableCount == true)
////    {
////        mrtCountValue++;
////        if (mrtCountValue == (1 << mrtDividerValue))
////        {
////            mrtIsrFlag = true;
////        }
////    }
////    else
////    {
////        mrtIsrFlag = true;
////    }
//
///* Add for ARM errata 838869, affects Cortex-M4, Cortex-M4F Store immediate overlapping
//  exception return operation might vector to incorrect interrupt */
//#if defined __CORTEX_M && (__CORTEX_M == 4U)
//    __DSB();
//#endif
}
