/*
 * test_stc3115.c
 *
 *  Created on: Apr 2, 2020
 *      Author: Nattapon Chaimanonart
 */

#include "stc3115/stc3115_Driver.h"
#include <stdio.h>
#include "fsl_debug_console.h"
#include "systick_delay.h"

#define GASGAUGE_PERIOD 4000U

void unit_test_stc3115(void)
{

    PRINTF("UNIT TEST: stc3115 driver\r\n");

	STC3115_ConfigData_TypeDef STC3115_ConfigData; 
	STC3115_BatteryData_TypeDef STC3115_BatteryData; 

	/* Initialize Gas Gauge */ 
	GasGauge_Initialization(&STC3115_ConfigData, &STC3115_BatteryData); 
	if (STC3115_CheckI2cDeviceId() == 0) {
		PRINTF("Check STC3115 ID --> OK!\r\n");
	} else {
		PRINTF("Check STC3115 ID --> ERROR!\r\n");
	}
    SysTick_Delay_Milliseconds(GASGAUGE_PERIOD);

	/* Read and print Gas Gauge values */ 
	while(1)
	{ 
		/* Update Gas Gauge driver */ 

		GasGauge_Task(&STC3115_ConfigData, &STC3115_BatteryData);
		PRINTF("Vbat: %imV, I=%imA SoC=%i\%, RemainCap=%imAh, T=%idegreeC, P=%i StatusW=0x%X, CC=%d, OCV=%imV\r\n",
			STC3115_BatteryData.Voltage,
			STC3115_BatteryData.Current,
			STC3115_BatteryData.SOC,
			STC3115_BatteryData.ChargeValue,
			STC3115_BatteryData.Temperature,
			STC3115_BatteryData.Presence,
			STC3115_BatteryData.StatusWord,
			STC3115_BatteryData.ConvCounter,
			STC3115_BatteryData.OCV);
	    SysTick_Delay_Milliseconds(GASGAUGE_PERIOD);

	} 

}

