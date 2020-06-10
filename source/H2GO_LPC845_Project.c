/*
 * Copyright 2016-2020 NXP
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * o Redistributions of source code must retain the above copyright notice, this list
 *   of conditions and the following disclaimer.
 *
 * o Redistributions in binary form must reproduce the above copyright notice, this
 *   list of conditions and the following disclaimer in the documentation and/or
 *   other materials provided with the distribution.
 *
 * o Neither the name of NXP Semiconductor, Inc. nor the names of its
 *   contributors may be used to endorse or promote products derived from this
 *   software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
 
/**
 * @file    H2GO_LPC845_Project.c
 * @brief   Application entry point.
 */
#include <stdio.h>
//#include "board.h"
#include "fsl_gpio.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "LPC845.h"
#include "fsl_debug_console.h"
/* TODO: insert other include files here. */
#include "h2go.h"
#include "h2go\h2go_init.h"
#include "systick_delay.h"
#include "h2gobuttons.h"
#include "h2go\display.h"
#include "unit_tests\unit_tests.h"
#include "h2go\rpm_counter.h"
#include "stc3115_Driver.h"

/* TODO: insert other definitions and declarations here. */
h2go_unit_mode_t h2go_unit_mode = H2GO_DEFAULT_MODE;

static int32_t SOC_value = 0;
static STC3115_ConfigData_TypeDef STC3115_ConfigData;
static STC3115_BatteryData_TypeDef STC3115_BatteryData;

static uint8_t ctimer_count = 0;
static uint8_t ctimer_idle_count = 0;
static h2go_rpm_pulse_info_t h2go_rpm_data;
static bool vbus_status = false;

static uint32_t ctimer_service_counter = 0;
static uint32_t rpm = 0;
static bool H2GO_MVP_HW = false;
static H2GO_Events_Triggered h2go_events;
static h2go_display_mode display_mode = H2GO_SCREEN_0_TIME;
static h2go_service_mode service_mode = H2GO_SERVICE_MODE_READY;

static char h2go_serial_number[32];
static char * p_memoryAddress;


/*
 * @brief   FORWARD FUNCTION DECLARATIONS
 */
void h2go_periodic_processor();
void h2go_rpm_processor();

/*
 * @brief   ISR CALLBACKS
 */
void ctimer_match0_callback(uint32_t flags){
	h2go_events.bits.periodic_ctimer0 = true;
}

#ifndef H2GO_RUN_UNIT_TESTS   // guarding the same function defined in test_stc3115.c
/*
 * Callback function when vbus pin is detected.
 */
void PINT_CALLBACK3_VBUSDET(pint_pin_int_t pint_int, uint32_t pin_num)
{
	h2go_events.bits.vbus_detect_chg = true;
}
#endif

/* This h2go_periodic_processor() gets call every other ctimer_match0_callback
 *
 */
void h2go_periodic_processor()	{

	/* Update The Display */
	disp_screen_main(
			service_mode,
			display_mode,
			(STC3115_BatteryData.HRSOC >> 9U), /* battery SOC */
			vbus_status, /* usb connected or not */
			rpm,
			ctimer_service_counter, /* seconds of service running */
			(STC3115_BatteryData.Voltage)
	);

	/* This is not redundant. It is to prevent unit waking up while USB charging
     * is on. Since the USB is on, there is no interrupt to update vbus_status.
     * Therefore, vbus_status = false, which will put unit back to sleep.
     * */
    // Read VBUS state and update our internal flag
	vbus_status =	GPIO_PinRead(BOARD_H2GO_INITPWR_MGN_VBUS_DET_GPIO,
								 BOARD_H2GO_INITPWR_MGN_VBUS_DET_PORT,
								 BOARD_H2GO_INITPWR_MGN_VBUS_DET_PIN);

	/* Check if the unit is idle?
	 * If the hall-effect is running or charger plugged-in, it will never go to sleep*/
	if ((rpm == 0) && (vbus_status == false)) {
		ctimer_idle_count++;  // Add idle timer
	} else {
		ctimer_idle_count=0;  // Reset idle timer
	}

    /* Every H2GO_BATTERY_STATUS_INTERVAL*0.5 Second do the following
     *  divide interval by 2 because this is now being called every OTHER ctimer
     * */
    if (ctimer_count >= H2GO_BATTERY_STATUS_INTERVAL) {

    	/* Read status of battery */
    	SOC_value = h2go_pwr_read(&STC3115_ConfigData, &STC3115_BatteryData);
    	/* toggle green led */
        GPIO_PortToggle(GPIO, BOARD_LED_CHG2_PORT, 1u << BOARD_LED_CHG2_PIN);
        /* reset timer */
        ctimer_count = 0;
    }

	/* WARNING Low Battery */
	if (vbus_status == false) {
		// Blinking BLUE LED when the battery is low and not charging
		if ((SOC_value < SOC_THRESHOLD) && (SOC_value > 0)) {
			GPIO_PortToggle(BOARD_INITLEDSPINS_LED_BLUE_GPIO,
						   BOARD_INITLEDSPINS_LED_BLUE_PORT,
						   1 << BOARD_INITLEDSPINS_LED_BLUE_PIN);
		} else {
			GPIO_PortClear(BOARD_INITLEDSPINS_LED_BLUE_GPIO,
						   BOARD_INITLEDSPINS_LED_BLUE_PORT,
						   1 << BOARD_INITLEDSPINS_LED_BLUE_PIN);
		}
	} else {
		// Turn BLUE LED off when charging is done
		if (SOC_value > SOC_FULL_CHARGE) {
			GPIO_PortClear(BOARD_INITLEDSPINS_LED_BLUE_GPIO,
						 BOARD_INITLEDSPINS_LED_BLUE_PORT,
						 1 << BOARD_INITLEDSPINS_LED_BLUE_PIN);
		} else {
			GPIO_PortSet(BOARD_INITLEDSPINS_LED_BLUE_GPIO,
						 BOARD_INITLEDSPINS_LED_BLUE_PORT,
						 1 << BOARD_INITLEDSPINS_LED_BLUE_PIN);
		}

	}
}

void h2go_rpm_processor()	{
	/* Process RPM Inputs, Read RPM and decode to LED */
    SCT_readRPM(&h2go_rpm_data);
	//disp_screen_rpmUTest(h2go_rpm_data.counts_repetitionRate, h2go_rpm_data.counts_pulseWidth);
//	rpm = (60.0 * (H2GO_RPM_TIMEOUT_100KHZ_COUNTS/h2go_rpm_data.counts_repetitionRate));
	rpm = (60.0 * (H2GO_RPM_TIMEOUT_4MHZ_COUNTS/h2go_rpm_data.counts_repetitionRate));
	h2go_leds_rpm(&rpm);	//<-- RPM LED control

	// transitions between H2GO service-modes
	switch(service_mode){
		case H2GO_SERVICE_MODE_READY:
		case H2GO_SERVICE_MODE_PAUSED:
			if(rpm > 1200)	{
				//service is starting
				service_mode = H2GO_SERVICE_MODE_RUNNING;
			}
			break;

		case H2GO_SERVICE_MODE_RUNNING:
			if(rpm < 980){
				//service is pausing
				service_mode = H2GO_SERVICE_MODE_PAUSED;

				// force screen to show the time regardless of what it was set to before
				display_mode = H2GO_SCREEN_0_TIME;
			}
			break;

		default:
			break;
	}
}

/* This h2go_mainloop() gets call every ctimer_match0_callback
 *
 */

void h2go_mainloop()	{
	//-------------- WAIT FOREVER FOR EVENTS TO PROCESS --------------
	/* This loop will consume and process events if any exist.
	 *
	 * If no events pending, then will enter sleep mode and wait to be woken up by interrupts.
	 *
	 */
	// BEGIN: main h2go loop
	while(h2go_unit_mode != H2GO_OFF_MODE)	{
		// CHECK FOR CERTAIN EVENTS
		// if new rpm result ready, set this event bit
		//h2go_events.bits.new_rpm_result = SCT_newRPMready(); // (UNUSED right now?)

		// buttons
		h2go_events.bits.button_long_sw1 = button_is_received_SW1long();
		h2go_events.bits.button_short_sw2 = button_is_received_SW2short();

		// BEGIN:EVENT-PROCESSOR
		while(h2go_events.vector != 0)	{
			// SOME EVENTS ARE PENDING

			// ---------------
			//process periodic timer
			// ---------------
			if (h2go_events.bits.periodic_ctimer0) {
				//reset the event flag
				h2go_events.bits.periodic_ctimer0 = false;

				/* toggle red led */
				GPIO_PortToggle(GPIO, BOARD_LED_CHG1_PORT, 1u << BOARD_LED_CHG1_PIN);

				// increment counter
				ctimer_count++;

				// every ctimer0 interval run the RPM processor, which determines service state, timing, led update, etc
				h2go_rpm_processor();

				// everything interesting happens in this one function!
				//h2go_periodic_processor();
				// every 2nd ctimer0 run the periodic_processor, which will update the screen, etc (1/second?)
				if ( (ctimer_count % 2) == 0 ) {

					// increment service time counter if we are running
					if (service_mode == H2GO_SERVICE_MODE_RUNNING) {
						ctimer_service_counter++;
					}

					h2go_periodic_processor();
				}


				// are we idle for too long, and we must shutdown?
				if( (ctimer_idle_count >= H2GO_IDLE_TIME) ){
					// change modes
					h2go_unit_mode = H2GO_OFF_MODE;
				}

			}

			// ---------------
			// process vbus detection
			// ---------------
			if(h2go_events.bits.vbus_detect_chg)	{
				//reset the event flag
				h2go_events.bits.vbus_detect_chg = false;

				// Read VBUS state and update our internal flag
				vbus_status =	GPIO_PinRead(BOARD_H2GO_INITPWR_MGN_VBUS_DET_GPIO,
											 BOARD_H2GO_INITPWR_MGN_VBUS_DET_PORT,
											 BOARD_H2GO_INITPWR_MGN_VBUS_DET_PIN);

				// Control BLUE-LED based on VBUS status
				if (vbus_status == true) {
					GPIO_PortSet(BOARD_INITLEDSPINS_LED_BLUE_GPIO,
								 BOARD_INITLEDSPINS_LED_BLUE_PORT,
								 1 << BOARD_INITLEDSPINS_LED_BLUE_PIN);
				} else {
					GPIO_PortClear(BOARD_INITLEDSPINS_LED_BLUE_GPIO,
								   BOARD_INITLEDSPINS_LED_BLUE_PORT,
								   1 << BOARD_INITLEDSPINS_LED_BLUE_PIN);
				}
			}


			// ---------------
			// process long-press-SW1 turn off
			// ---------------
			/*
			 * check if there is a shut down request with SW1
			 * (would only happen in Advanced Version)
			 *
			 * */
			if ( h2go_events.bits.button_long_sw1 ) {
				// reset the event-flag
				h2go_events.bits.button_long_sw1 = false;

				// change modes
				h2go_unit_mode = H2GO_OFF_MODE;
			}

			// ---------------
			// process SW2 short-press
			// ---------------
			/*
			 * check if we need to cycle screens with ADV
			 * (would only happen in Advanced Version)
			 *
			 * */
			if ( h2go_events.bits.button_short_sw2 ) {
				// reset the event-flag
				h2go_events.bits.button_short_sw2 = false;

				// cycle screen-modes

				// if at end, go back to beginning of screen list
				if(display_mode==H2GO_SCREEN_1_RPM)
					display_mode = H2GO_SCREEN_0_TIME;
				else
					display_mode++;

				// redraw the screen right-now (to prevent observable lag)
				disp_screen_main(
						service_mode,
						display_mode,
						(STC3115_BatteryData.HRSOC >> 9U), /* battery SOC */
						vbus_status, /* usb connected or not */
						rpm,
						ctimer_service_counter, /* seconds of service running */
						(STC3115_BatteryData.Voltage)
				);
			}

			// ---------------
			// process new rpm result ready
			// ---------------
			// all of this work will be done inside h2go_periodic_processor()
			//
			// we don't need to do it here more frequently;
			//
			// but if we wanted to process the LED faster than display update, this is where we could do it very quickly
			//
			/*
			if(h2go_events.bits.new_rpm_result)	{
				//reset the event flag
				h2go_events.bits.new_rpm_result = false;

				//read RPM and decode to LED
				SCT_readRPM(&h2go_rpm_data);
				//disp_screen_rpmUTest(h2go_rpm_data.counts_repetitionRate, h2go_rpm_data.counts_pulseWidth);
				rpm = (60.0 * (H2GO_RPM_TIMEOUT_100KHZ_COUNTS/h2go_rpm_data.counts_repetitionRate));
				h2go_leds_rpm(&rpm);
			}
			*/



		}	// END: EVENT-PROCESSOR

		// WE ARE DONE WITH ALL EVENTS FOR NOW; WAIT FOR ANY INTERRUPT TO OCCUR (basic sleepmode)
		/*
		 * Simon thoughts:
		 *  - an actual sleepmode may not be possible here because we are using the systick for delay
		 *  - every 1 millisecond by force the system will wakeup to execute the systick timer
		 *  - maybe it's okay to try a real sleep?
		 *  - actual sleep here can make debugging very difficult
		 *
		 */
		if(h2go_unit_mode != H2GO_OFF_MODE)
			__WFI();	// wait for interrupt (sleepmode)

		// start the loop over again

	}	// END: main h2go loop

	return;
}




/*
 * @brief   Application entry point.
 */
int main(void) {

  	/* Init board hardware. */
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals(); //All PINTs needs to be updated together one time.

/* TODO: Hardware verification before removing */
//  	/* Init FSL debug console. */
//    BOARD_InitDebugConsole();

    /* H2GO INITIALIZATION */
    H2GO_Init();
    GPIO_PortToggle(GPIO, BOARD_LED_CHG1_PORT, 1u << BOARD_LED_CHG1_PIN);
    h2go_leds_firework();
    h2go_events.vector = 0b00000000;
    // Copy serial number in flash to ram
	p_memoryAddress = (char*) H2GO_SERIAL_NUMBER_MEM_LOC;	//memory address
    memcpy(h2go_serial_number , p_memoryAddress, 32);
	disp_screen_string(h2go_serial_number);


    /* H2GO UNIT-TESTS? */
    PRINTF("Hello H2GOv3 World!\r\n");
#ifdef H2GO_RUN_UNIT_TESTS
	GPIO_PortSet(BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_GPIO,
			     BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_PORT,
				 1 << BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_PIN);
	H2GO_Unit_Tests_Run_All();
	while (1);  //don't go pass this point to main program
#endif

    /* Check KEY1 & KEY2 for turn on mode
     * H2GO_OFF_MODE    : KEY1 released before 2 seconds
     * H2GO_NORMAL_MODE : KEY1 held after 2 seconds with KEY2 released
     * H2GO_SERVICE_MODE: KEY1 held after 2 seconds with KEY2 held
     * H2GO_ENGINEERING_MODE: KEY1 held after logo screen with KEY2 short
     *                        pressed during logo screen
     */

    /* MVP Hardware configuration:
     *   (1) Short SW1 --> H2GO_NORMAL_MODE
     *   (2) Short SW1 & Short pass transistor  --> H2GO_NORMAL_MODE
     *   (3) Short pass transistor --> H2GO_NORMAL_MODE
     * Configuration (3) is used in this case.
     */
    SysTick_Delay_Milliseconds(H2GO_MCU_HOLD_PWR_TICK_COUNTS);
	if (button_is_SW1_held_now() == true) {
		GPIO_PortSet(BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_GPIO,
				     BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_PORT,
					 1 << BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_PIN);
		if (button_is_SW2_held_now() ==  true) {
			h2go_unit_mode = H2GO_SERVICE_MODE;
		} else {
			h2go_unit_mode = H2GO_NORMAL_MODE;
		}
	}
		// ----- MVP DETECTION -----
    if ((h2go_serial_number[0]=='M')&&(h2go_serial_number[1]=='V')
    		                        &&(h2go_serial_number[2]=='P')) {
		H2GO_MVP_HW = true;
		// ----- MVP DETECTION -----
	}

	if (h2go_unit_mode == H2GO_OFF_MODE) {
		while (1);
	} else {
		disp_screen_blank();
		disp_screen_logo();
	    SysTick_Delay_Milliseconds(SYSTICK_2SEC);
		if ((button_is_received_SW2short() == true)
			 && (button_is_SW1_held_now() == true)) {
			h2go_unit_mode = H2GO_ENGINEERING_MODE;
		}
	}

	/*
	 *
	 * MVP-WAKEUP DETECTION
	 *
	 * Only in MVP mode will the program reset from deep power-off mode
	 *
	 * Just before we go into deep power-off, we will set the GPDATA[0] register to a known flag,
	 * to signal that we went into sleep mode.
	 *
	 */
	if(PMU->GPREG[0] == 0xDEADBEEF)	{
		H2GO_MVP_HW = true;
		disp_screen_string("MVP woke from sleep");
		SysTick_Delay_Milliseconds(2000);
	}
	PMU->GPREG[0] = 0;		//<-- reset the flag

	switch (h2go_unit_mode) {
		case H2GO_NORMAL_MODE:
			if(H2GO_MVP_HW)
				disp_screen_string("H2GO_NORMAL -MVP-");
			else
				disp_screen_string("H2GO_NORMAL");
			break;
		case H2GO_SERVICE_MODE:
			disp_screen_string("H2GO_SERVICE_MODE");
			break;
		case H2GO_ENGINEERING_MODE:
			disp_screen_string("H2GO_ENG_MODE");
			break;
		default:
			break;
	}

	/* Initialize AND START THE RPM-COUNTER SYSTEM */
	h2go_rpm_counter_init();

	/* Initialize Low Battery Alarm Interrupt and VBUS_DET */
	h2go_pwr_init(&STC3115_ConfigData, &STC3115_BatteryData);

	/* Initialize LIS2DE for motion wakeup */
//    h2go_motion_wakeup_init(true);  //activate motion wakeup
    h2go_motion_wakeup_init(false); //deactivate motion wakeup


	/* Initialize CTIMER0 */
	BOARD_H2GO_Init_CTM_Peripherals();
    CTIMER_StartTimer(CTIMER0_PERIPHERAL);

    //-------------- WAIT FOREVER FOR EVENTS TO PROCESS --------------
    // does not return until shut-off is desired
    h2go_mainloop();


    //-------------- SHUT DOWN SYSTEM/ GO TO SLEEP -------------------
    /* TODO: gracefully shut down */

	/* For Advanced HW, the unit is completely shut off. */
	h2go_unit_mode = H2GO_OFF_MODE;
	GPIO_PortClear(BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_GPIO,
				   BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_PORT,
				   1 << BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_PIN);

	/* For MVP HW, the unit will be put to deep power down*/
	disp_screen_string("TURN OFF 1SEC...");
	SysTick_Delay_Milliseconds(SYSTICK_1SEC);

	// disable screen
	disp_sleep();

	//place MCU into low power mode
    PMU->GPREG[0] = 0xDEADBEEF;	// <-- a flag, which is maintained through deep power-down
	h2go_enter_lpw();

    return 0 ;
}
