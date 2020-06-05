/*
 * test_stc3115.c
 *
 *  Created on: Apr 2, 2020
 *      Author: Nattapon Chaimanonart
 */

#include "stc3115/stc3115_Driver.h"
#include <stdio.h>
#include "fsl_debug_console.h"
#include <fsl_pint.h>
#include <fsl_gpio.h>
#include "systick_delay.h"
#include <pin_mux.h>
#include <peripherals.h>

#define OLED_ON    // comment to use OLED in unit test
#ifdef OLED_ON
#include "../u8g2/u8g2.h"
#include "h2go/display.h"
#endif

#define GASGAUGE_PERIOD 4000U
#define ALARM_VOLTAGE_THRESHOLD_HIGH 4000U
#define ALARM_VOLTAGE_THRESHOLD_LOW  3000U
#define ALARM_SOC_THRESHOLD_HIGH 50U
#define ALARM_SOC_THRESHOLD_LOW 10U

int32_t SOC_value = 0;
int test_case = 1;
STC3115_ConfigData_TypeDef STC3115_ConfigData;
STC3115_BatteryData_TypeDef STC3115_BatteryData;

// guarding the same function defined in H2GO_LPC845_Project.c
#ifdef H2GO_RUN_UNIT_TESTS
/*
 * Callback function when vbus pin is detected.
 */
void PINT_CALLBACK3_VBUSDET(pint_pin_int_t pint_int, uint32_t pin_num)
{
	disp_screen_string("Battery Charging");
}
#endif

void PINT_CALLBACK2_BATTALM(pint_pin_int_t pint_int, uint32_t pin_num)	{
	uint8_t alarm_pin = 1;
	int alarm_trigger_status=0;

	PRINTF("<PINT_CALLBACK2_BATTALM>:BATTERY LOW\r\n");
	if (GasGauge_Task(&STC3115_ConfigData, &STC3115_BatteryData) >= 0) {
		/* Print Gas Gauge values */
		PRINTF("<PINT_CALLBACK2_BATTALM>Vbat: %imV, I=%imA SoC=%i%%, RemainCap=%imAh, T=%idegreeC,"
				" P=%i StatusW=0x%04X, CC=%dSeconds, OCV=%imV, RemainTime=%i\r\n",
			STC3115_BatteryData.Voltage,
			STC3115_BatteryData.Current,
			STC3115_BatteryData.HRSOC >> 9U,
			STC3115_BatteryData.ChargeValue,
			STC3115_BatteryData.Temperature,
			STC3115_BatteryData.Presence,
			STC3115_BatteryData.StatusWord,
			STC3115_BatteryData.ConvCounter >> 1U,
			STC3115_BatteryData.OCV,
			STC3115_BatteryData.RemTime);
	}
	// THIS ISR WILL FIRE WHEN ALM PIN IS ACTIVE LOW.
	alarm_pin = GPIO_PinRead(BOARD_H2GO_INITPWR_MGN_STC3115_ALM_GPIO,
							 BOARD_H2GO_INITPWR_MGN_STC3115_ALM_PORT,
							 BOARD_H2GO_INITPWR_MGN_STC3115_ALM_PIN);
	alarm_trigger_status = STC3115_AlarmGet();
	if ((alarm_pin == 0) && (alarm_trigger_status >0)) {
		switch (alarm_trigger_status){
			case 1:
				PRINTF("<PINT_CALLBACK2_BATTALM>Triggered by : SOC\r\n");
#ifdef OLED_ON
				disp_screen_string("SOC INT");
#endif
				STC3115_AlarmSetSOCThreshold(&STC3115_ConfigData,ALARM_SOC_THRESHOLD_LOW);
				break;
			case 2:
				PRINTF("<PINT_CALLBACK2_BATTALM>Triggered by : Voltage\r\n");
#ifdef OLED_ON
				disp_screen_string("Volt INT");
#endif
				STC3115_AlarmSetVoltageThreshold(&STC3115_ConfigData,ALARM_VOLTAGE_THRESHOLD_LOW);
				break;
			case 3:
				PRINTF("<PINT_CALLBACK2_BATTALM>Trigger by : Both SOC and Voltage\r\n");
#ifdef OLED_ON
				disp_screen_string("SOC&Vol INT");
#endif
				STC3115_AlarmSetVoltageThreshold(&STC3115_ConfigData,ALARM_VOLTAGE_THRESHOLD_LOW);
				STC3115_AlarmSetSOCThreshold(&STC3115_ConfigData,10);
				break;
			default:
				break;
		}
		if (STC3115_AlarmClear() == STC3115_OK) {
			PRINTF("<PINT_CALLBACK2_BATTALM>Alarm Clear\r\n");
			alarm_pin = GPIO_PinRead(BOARD_H2GO_INITPWR_MGN_STC3115_ALM_GPIO,
									 BOARD_H2GO_INITPWR_MGN_STC3115_ALM_PORT,
									 BOARD_H2GO_INITPWR_MGN_STC3115_ALM_PIN);
			PRINTF("<PINT_CALLBACK2_BATTALM>Alarm PIN = %i\r\n", alarm_pin);
		} else {
			PRINTF("<PINT_CALLBACK2_BATTALM>Alarm Clear ERROR!\r\n");
		}
	}
}

void unit_test_stc3115(void)
{

	PRINTF("<unit_test_stc3115>BEGINNING OF UNIT TEST: stc3115 driver\r\n");
	BOARD_H2GO_Init_PWR_Peripherals();  //Activate Low Battery Alarm Interrupt

#ifdef OLED_ON
	disp_init();
	disp_screen_string("UTest: STC3115");
#endif

	PRINTF("<unit_test_stc3115>stc3115 reset\r\n");
	GasGauge_Reset();
    SysTick_Delay_Milliseconds(GASGAUGE_PERIOD);

	/* Initialize Gas Gauge */ 
	if (GasGauge_Initialization(&STC3115_ConfigData, &STC3115_BatteryData) != STC3115_OK){
		PRINTF("<unit_test_stc3115>I2C ERROR!\r\n");
	}
	if (STC3115_CheckI2cDeviceId() == STC3115_OK) {
		PRINTF("<unit_test_stc3115>Check STC3115 ID --> OK!\r\n");
	} else {
		PRINTF("<unit_test_stc3115>Check STC3115 ID --> ERROR!\r\n");
	}

    SysTick_Delay_Milliseconds(GASGAUGE_PERIOD);

	while( test_case <= 3 )
	{

		if (GasGauge_Task(&STC3115_ConfigData, &STC3115_BatteryData) >= 0) {
			/* Print Gas Gauge values */
			PRINTF("<unit_test_stc3115>Vbat: %imV, I=%imA SoC=%i%%, RemainCap=%imAh, T=%idegreeC,"
					" P=%i StatusW=0x%04X, CC=%dSeconds, OCV=%imV, RemainTime=%i Testcase=%i\r\n",
				STC3115_BatteryData.Voltage,
				STC3115_BatteryData.Current,
				STC3115_BatteryData.HRSOC >> 9U,
				STC3115_BatteryData.ChargeValue,
				STC3115_BatteryData.Temperature,
				STC3115_BatteryData.Presence,
				STC3115_BatteryData.StatusWord,
				STC3115_BatteryData.ConvCounter >> 1U,
				STC3115_BatteryData.OCV,
				STC3115_BatteryData.RemTime,
				test_case);
#ifdef OLED_ON
                SOC_value = STC3115_BatteryData.HRSOC >> 9U;
			    disp_screen_battery((uint8_t) (SOC_value));	//Display Battery Status on OLED
			    disp_screen_stc3115UTest(&STC3115_BatteryData);
#endif
		}
        switch (test_case) {
        	case 1:  //set Alarm by increasing alarm voltage threshold
    			STC3115_AlarmSetVoltageThreshold(&STC3115_ConfigData,ALARM_VOLTAGE_THRESHOLD_HIGH);
    			break;
        	case 2:  //set Alarm by increasing alarm SOC threshold
				STC3115_AlarmSetSOCThreshold(&STC3115_ConfigData,ALARM_SOC_THRESHOLD_HIGH);
				break;
        	case 3:  //set Alarm by increasing both alarm SOC and alarm voltage threshold
				STC3115_AlarmSetSOCThreshold(&STC3115_ConfigData,ALARM_SOC_THRESHOLD_HIGH);
    			STC3115_AlarmSetVoltageThreshold(&STC3115_ConfigData,ALARM_VOLTAGE_THRESHOLD_HIGH);
    			break;
        	default:
        		break;
        }

	    SysTick_Delay_Milliseconds(GASGAUGE_PERIOD);
	    test_case++;

	}

	// stop gasgauge task and safe recent result/config into ram.
	if (GasGauge_Stop() == STC3115_OK) {
		PRINTF("<unit_test_stc3115>STC3115 STOP--> OK!\r\n");
	} else {
		PRINTF("<unit_test_stc3115>STC3115 STOP --> ERROR!\r\n");
	}
	PRINTF("<unit_test_stc3115>END OF UNIT TEST: stc3115 driver\r\n");

}

