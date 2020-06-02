/*
 * test_power_meas.c
 *
 *  Created on: Jun 2, 2020
 *      Author: sghionea
 */


#include "stc3115/stc3115_Driver.h"
#include "LPC845.h"
#include "fsl_debug_console.h"
#include "systick_delay.h"

#include <peripherals.h>

#define OLED_ON    // comment to use OLED in unit test
#ifdef OLED_ON
	#include "../u8g2/u8g2.h"
	#include "h2go/display.h"
#endif

#include "h2go.h"

#define GASGAUGE_PERIOD 1000U
#define GAS_GAUGE_MEASURING_AVERAGES 10U

STC3115_ConfigData_TypeDef STC3115_ConfigData2;
STC3115_BatteryData_TypeDef STC3115_BatteryData2;

float avg_current = 0;
float avg_voltage = 0;

void update_gasgauge_data()	{
	GasGauge_Task(&STC3115_ConfigData2, &STC3115_BatteryData2);
}

void measure_average_voltage_and_current(const char* disp_string)	{
	int32_t display_number;
	int32_t SOC_value = 0;

	avg_current = 0;

	//discard first few results
	for(uint8_t i = 0; i < GAS_GAUGE_MEASURING_AVERAGES; i++)	{
		// query gasgauge data
		update_gasgauge_data();

		// wait a period
		SysTick_Delay_Milliseconds(100U);
	}

	for(uint8_t i = 0; i < GAS_GAUGE_MEASURING_AVERAGES; i++)	{
		// wait a period
		SysTick_Delay_Milliseconds(GASGAUGE_PERIOD);

		// query gasgauge data
		update_gasgauge_data();

		// sum values
		avg_current += (float) (STC3115_BatteryData2.Current);

	}

	SOC_value = STC3115_BatteryData2.HRSOC >> 9U;
	// average values (divide by observations)
	// trouble with these average readings, will just use the last one (don't use this average)
	avg_current = avg_current / ((float) GAS_GAUGE_MEASURING_AVERAGES);

	// wake screen up if we put it to sleep
	disp_unsleep();

	// test1
	disp_screen_battery((uint8_t) (SOC_value));	//Display Battery Status on OLED
	disp_screen_stc3115UTest(&STC3115_BatteryData2);

	// wait to read the screen
//	SysTick_Delay_Milliseconds(2000U);
//	display_number = (int32_t) (avg_current*1e3);
//	disp_screen_printf(disp_string, &display_number);
	SysTick_Delay_Milliseconds(5000U);

	// display blank
	disp_screen_blank();
}

void unit_test_power_meas()	{

	#if 1
		// turn the 2 status leds off
		GPIO_PortClear(GPIO, BOARD_LED_CHG2_PORT, 1u << BOARD_LED_CHG2_PIN);
		GPIO_PortClear(GPIO, BOARD_LED_CHG1_PORT, 1u << BOARD_LED_CHG1_PIN);
	#endif

	#if 0
		// RPM LED RED
		GPIO_PortSet(BOARD_INITLEDSPINS_LED_RED_GPIO,
					   BOARD_INITLEDSPINS_LED_RED_PORT,
					   1 << BOARD_INITLEDSPINS_LED_RED_PIN);
		GPIO_PortClear(BOARD_INITLEDSPINS_LED_GRN_GPIO,
					   BOARD_INITLEDSPINS_LED_GRN_PORT,
					   1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
	#endif

	#if 0
		// RPM LED GREEN
		GPIO_PortClear(BOARD_INITLEDSPINS_LED_RED_GPIO,
					   BOARD_INITLEDSPINS_LED_RED_PORT,
					   1 << BOARD_INITLEDSPINS_LED_RED_PIN);
		GPIO_PortSet(BOARD_INITLEDSPINS_LED_GRN_GPIO,
					   BOARD_INITLEDSPINS_LED_GRN_PORT,
					   1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
	#endif

	// init earlier
	disp_init();

    // stc3115 start
    BOARD_H2GO_Init_PWR_Peripherals();			//Activate Low Battery Alarm Interrupt
	GasGauge_Reset();

	/* Initialize Gas Gauge */
	if (GasGauge_Initialization(&STC3115_ConfigData2, &STC3115_BatteryData2) != STC3115_OK){
		PRINTF("<unit_test_stc3115>I2C ERROR!\r\n");
	}
	if (STC3115_CheckI2cDeviceId() == STC3115_OK) {
		PRINTF("<unit_test_stc3115>Check STC3115 ID --> OK!\r\n");
	} else {
		PRINTF("<unit_test_stc3115>Check STC3115 ID --> ERROR!\r\n");
	}

	disp_screen_string("Test start 8s");
	//update_gasgauge_data();
    SysTick_Delay_Milliseconds(1000U);

    disp_screen_string("Test start 7s");
    //update_gasgauge_data();
    SysTick_Delay_Milliseconds(1000U);

    disp_screen_string("Test start 6s");
    //update_gasgauge_data();
    SysTick_Delay_Milliseconds(1000U);

    disp_screen_string("Test start 5s");
    //update_gasgauge_data();
    SysTick_Delay_Milliseconds(1000U);

    disp_screen_string("Test start 4s");
    //update_gasgauge_data();
    SysTick_Delay_Milliseconds(1000U);

    disp_screen_string("Test start 3s");
    //update_gasgauge_data();
    SysTick_Delay_Milliseconds(1000U);

    disp_screen_string("Test start 2s");
    //update_gasgauge_data();
    SysTick_Delay_Milliseconds(1000U);

    disp_screen_string("Test start 1s");
    //update_gasgauge_data();
    SysTick_Delay_Milliseconds(1000U);

	// TEST1: SCREEN WHITE
    disp_screen_allwhite();
    SysTick_Delay_Milliseconds(1000U);
    measure_average_voltage_and_current("test1:");

    // TEST2: SCREEN LOGO
    disp_screen_logo();
    SysTick_Delay_Milliseconds(1000U);
    measure_average_voltage_and_current("test2:");

    // TEST3: SCREEN BLANK
    disp_screen_blank();
    //disp_sleep();
    SysTick_Delay_Milliseconds(1000U);
    measure_average_voltage_and_current("test3:");

    // TEST4: SCREEN SLEEP
    //disp_screen_blank();
    disp_sleep();
    SysTick_Delay_Milliseconds(1000U);
    measure_average_voltage_and_current("test4:");






	// stop gasgauge task and safe recent result/config into ram.
	if (GasGauge_Stop() == STC3115_OK) {
		//PRINTF("<unit_test_stc3115>STC3115 STOP--> OK!\r\n");
	} else {
		//PRINTF("<unit_test_stc3115>STC3115 STOP --> ERROR!\r\n");
	}
	//PRINTF("<unit_test_stc3115>END OF UNIT TEST: stc3115 driver\r\n");
	disp_screen_string("POWER TEST DONE");
}
