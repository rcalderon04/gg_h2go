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
static uint8_t vbus_status = 0;


void ctimer_match0_callback(uint32_t flags){

	/* NOTE: SysTick_Delay_Milliseconds() cannot be implemented in this call back */

	uint32_t rpm = 0;

	/* check if USB plugged in */
	vbus_status =	GPIO_PinRead(BOARD_H2GO_INITPWR_MGN_VBUS_DET_GPIO,
			                     BOARD_H2GO_INITPWR_MGN_VBUS_DET_PORT,
			                     BOARD_H2GO_INITPWR_MGN_VBUS_DET_PIN);

    /* check if there is a shut down request */
    if ((button_is_received_SW1long() == true)|(ctimer_idle_count == H2GO_IDLE_TIME)) {

/* TODO: gracefully shut down */

    	/* For Advanced HW, the unit is completely shut off. */
		h2go_unit_mode = H2GO_OFF_MODE;
		GPIO_PortClear(BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_GPIO,
				       BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_PORT,
					   1 << BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_PIN);

		/* For MVP HW, the unit will be put to deep power down*/
		disp_screen_string("GOOD BYE");
        h2go_enter_lpw();
    }

    /* Read RPM and decode to LED */
    SCT_readRPM(&h2go_rpm_data);
	disp_screen_rpmUTest(h2go_rpm_data.counts_repetitionRate, h2go_rpm_data.counts_pulseWidth);
	rpm = (60.0 * (H2GO_RPM_TIMEOUT_100KHZ_COUNTS/h2go_rpm_data.counts_repetitionRate));
	h2go_leds_rpm(&rpm);

	/* Check if the unit is idle?
	 * If the hall-effect is running or charger plugged-in, it will never go to sleep*/
	if ((rpm == 0) && (vbus_status == false)) {
		ctimer_idle_count++;  // Add idle timer
	} else {
		ctimer_idle_count=0;  // Reset idle timer
	}


    /* toggle red led */
    GPIO_PortToggle(GPIO, BOARD_LED_CHG1_PORT, 1u << BOARD_LED_CHG1_PIN);

    /* Every 1 Minute do the following*/
    if (ctimer_count == H2GO_BATTERY_STATUS_INTERVAL) {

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
    ctimer_count++;

}

//#ifndef H2GO_RUN_UNIT_TESTS   // guarding the same function when doing a unit test.
/*
 * Callback function when vbus pin is detected.
 */
void PINT_CALLBACK3_VBUSDET(pint_pin_int_t pint_int, uint32_t pin_num)
{
	vbus_status =	GPIO_PinRead(BOARD_H2GO_INITPWR_MGN_VBUS_DET_GPIO,
			                     BOARD_H2GO_INITPWR_MGN_VBUS_DET_PORT,
			                     BOARD_H2GO_INITPWR_MGN_VBUS_DET_PIN);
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
//#endif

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
     *   (3) Short pass transistor --> H2GO_OFF_MODE
     * Configuration (1) and (2) should only be used.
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
	} else {
		GPIO_PortClear(BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_GPIO,
				       BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_PORT,
					   1 << BOARD_H2GO_INITPWR_MGN_MCU_HOLD_PWR_PIN);
		h2go_unit_mode = H2GO_OFF_MODE;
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

	switch (h2go_unit_mode) {
		case H2GO_NORMAL_MODE:
			disp_screen_string("H2GO_NORMAL_MODE");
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
    h2go_motion_wakeup_init();

	/* Initialize CTIMER0 */
	BOARD_H2GO_Init_CTM_Peripherals();
    CTIMER_StartTimer(CTIMER0_PERIPHERAL);


    /* SOFTWARE-BLINK THE RED LED*/
    /* Force the counter to be placed into memory. */
    volatile static int i = 0 ;
    /* Enter an infinite loop, just incrementing a counter. */
    while(1) {
        i++ ;

        // wait
        SysTick_Delay_Milliseconds(SYSTICK_1SEC);

//        // toggle red led
//        GPIO_PortToggle(GPIO, BOARD_LED_CHG1_PORT, 1u << BOARD_LED_CHG1_PIN);

    }
    return 0 ;
}
