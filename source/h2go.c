/*
 * h2go.c
 *
 *  Created on: May 22, 2020
 *      Author: nchaimanonart
 */

#include "h2go.h"
#include "display.h"

/*! @brief storage location for serial number */
#include "version.h"
// this section is 64-bytes!
// main flash section ends at fc00 (Fc00-4000 is the sector 63 nonvolatile ram)
const char H2GO_GIT_TAG[16] __attribute__((section(".H2GO_ID_SECTION"))) = GIT_TAG;
const char H2GO_GIT_COMMIT[16] __attribute__((section(".H2GO_ID_SECTION"))) = GIT_COMMIT;
// H2GO_SERIAL_NUMBER to be written at mass-production by JLINK scripts tool or .hex file modification
const char H2GO_SERIAL_NUMBER[32] __attribute__((section(".H2GO_ID_SECTION"))) = H2GO_SN;

void h2go_leds_blink(h2go_led_t h2go_led, uint32_t on_time, uint8_t number_of_blink) {

	uint8_t i=0;

	for (i = 0; i < number_of_blink; i++)
	{
		switch (h2go_led) {
			case (H2GO_LED_RED):
				GPIO_PortSet(BOARD_INITLEDSPINS_LED_RED_GPIO,
						     BOARD_INITLEDSPINS_LED_RED_PORT,
							 1 << BOARD_INITLEDSPINS_LED_RED_PIN);
			    SysTick_Delay_Milliseconds(on_time);
				GPIO_PortClear(BOARD_INITLEDSPINS_LED_RED_GPIO,
						       BOARD_INITLEDSPINS_LED_RED_PORT,
							   1 << BOARD_INITLEDSPINS_LED_RED_PIN);
		        break;
			case (H2GO_LED_GREEN):
				GPIO_PortSet(BOARD_INITLEDSPINS_LED_GRN_GPIO,
						     BOARD_INITLEDSPINS_LED_GRN_PORT,
							 1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
			    SysTick_Delay_Milliseconds(on_time);
				GPIO_PortClear(BOARD_INITLEDSPINS_LED_GRN_GPIO,
						       BOARD_INITLEDSPINS_LED_GRN_PORT,
							   1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
		        break;
			case (H2GO_LED_BLUE):
				GPIO_PortSet(BOARD_INITLEDSPINS_LED_BLUE_GPIO,
						     BOARD_INITLEDSPINS_LED_BLUE_PORT,
							 1 << BOARD_INITLEDSPINS_LED_BLUE_PIN);
			    SysTick_Delay_Milliseconds(on_time);
				GPIO_PortClear(BOARD_INITLEDSPINS_LED_BLUE_GPIO,
						       BOARD_INITLEDSPINS_LED_BLUE_PORT,
							   1 << BOARD_INITLEDSPINS_LED_BLUE_PIN);
		        break;
			case (H2GO_LED_CHARGE_RED):
				GPIO_PortSet(BOARD_INITLEDSPINS_LED_CHG1_GPIO,
							 BOARD_INITLEDSPINS_LED_CHG1_PORT,
							 1 << BOARD_INITLEDSPINS_LED_CHG1_PIN);
			    SysTick_Delay_Milliseconds(on_time);
				GPIO_PortClear(BOARD_INITLEDSPINS_LED_CHG1_GPIO,
						       BOARD_INITLEDSPINS_LED_CHG1_PORT,
							   1 << BOARD_INITLEDSPINS_LED_CHG1_PIN);
		        break;
		    case (H2GO_LED_CHARGE_GREEN):
				GPIO_PortSet(BOARD_INITLEDSPINS_LED_CHG2_GPIO,
						     BOARD_INITLEDSPINS_LED_CHG2_PORT,
							 1 << BOARD_INITLEDSPINS_LED_CHG2_PIN);
		        SysTick_Delay_Milliseconds(on_time);
				GPIO_PortClear(BOARD_INITLEDSPINS_LED_CHG2_GPIO,
						       BOARD_INITLEDSPINS_LED_CHG2_PORT,
							   1 << BOARD_INITLEDSPINS_LED_CHG2_PIN);
		        break;
		    default:
				break;
		}
        SysTick_Delay_Milliseconds(on_time);
	}


}


void h2go_leds_firework(void) {
	h2go_leds_blink(H2GO_LED_RED, SYSTICK_200MSEC, 1);
	h2go_leds_blink(H2GO_LED_GREEN, SYSTICK_200MSEC, 1);
	h2go_leds_blink(H2GO_LED_BLUE, SYSTICK_200MSEC, 1);
}

void h2go_leds_rpm(uint32_t* p_rpm) {
	uint32_t rpm;
	rpm = *p_rpm;
	if (rpm < H2GO_RPM_MINIMUM) {
		GPIO_PortClear(BOARD_INITLEDSPINS_LED_RED_GPIO,
				       BOARD_INITLEDSPINS_LED_RED_PORT,
					   1 << BOARD_INITLEDSPINS_LED_RED_PIN);
		GPIO_PortClear(BOARD_INITLEDSPINS_LED_GRN_GPIO,
				       BOARD_INITLEDSPINS_LED_GRN_PORT,
					   1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
	} else if ((rpm >= H2GO_RPM_MINIMUM) && (rpm < H2GO_RPM_MAXIMUM)) {
		GPIO_PortClear(BOARD_INITLEDSPINS_LED_RED_GPIO,
				       BOARD_INITLEDSPINS_LED_RED_PORT,
					   1 << BOARD_INITLEDSPINS_LED_RED_PIN);
		GPIO_PortSet(BOARD_INITLEDSPINS_LED_GRN_GPIO,
				       BOARD_INITLEDSPINS_LED_GRN_PORT,
					   1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
	} else {
		GPIO_PortSet(BOARD_INITLEDSPINS_LED_RED_GPIO,
				       BOARD_INITLEDSPINS_LED_RED_PORT,
					   1 << BOARD_INITLEDSPINS_LED_RED_PIN);
		GPIO_PortClear(BOARD_INITLEDSPINS_LED_GRN_GPIO,
				       BOARD_INITLEDSPINS_LED_GRN_PORT,
					   1 << BOARD_INITLEDSPINS_LED_GRN_PIN);
	}
}

void h2go_pwr_init(STC3115_ConfigData_TypeDef *p_configData, STC3115_BatteryData_TypeDef *p_batteryData) {

	BOARD_H2GO_Init_PWR_Peripherals();  //Activate Low Battery Alarm Interrupt
	GasGauge_Reset();
	SysTick_Delay_Milliseconds(SYSTICK_200MSEC);

	/* Initialize Gas Gauge */
	if (GasGauge_Initialization(p_configData, p_batteryData) != STC3115_OK){
		/*I2C ERROR!*/
	}
	if (STC3115_CheckI2cDeviceId() == STC3115_OK) {
		/*Communication OK!*/
		disp_screen_string("Battery Gauge OK!");
	} else {
		/*Communication ERROR!*/
	}

}

int32_t h2go_pwr_read(STC3115_ConfigData_TypeDef *p_configData, STC3115_BatteryData_TypeDef *p_batteryData) {

	int32_t SOC_value = 0;

	if (GasGauge_Task(p_configData, p_batteryData) > 0) {
		/* Get Gas Gauge values */
		SOC_value = p_batteryData->HRSOC >> 9U;
		//disp_screen_battery((uint8_t) (SOC_value));	//Display Battery Status on OLED
		//disp_screen_stc3115UTest(p_batteryData);
	} else {
		SOC_value = -1;
		disp_screen_string("BattData(NotRDY)");
	}
    return SOC_value;
}


void h2go_enter_lpw(void) {
    /* switch main clock source to FRO18M */
    POWER_DisablePD(kPDRUNCFG_PD_FRO_OUT);
    POWER_DisablePD(kPDRUNCFG_PD_FRO);
    CLOCK_SetMainClkSrc(kCLOCK_MainClkSrcFro);
    CLOCK_SetFroOscFreq(kCLOCK_FroOscOut18M);
    CLOCK_SetFroOutClkSrc(kCLOCK_FroSrcFroOsc);

    /*
     * system osc power down
     * application should decide if more part need to power down to achieve better power consumption
     */
    POWER_EnablePD(kPDRUNCFG_PD_SYSOSC);
    CLOCK_DisableClock(kCLOCK_Iocon);
//    CLOCK_DisableClock(kCLOCK_Uart0);

	/* Enable wakeup for PinInt4. */
	EnableDeepSleepIRQ(PIN_INT4_IRQn);
	DisableDeepSleepIRQ(WKT_IRQn);
	POWER_EnableWakeupPinForDeepPowerDown(true, true);

	/* Enter deep power down mode. */
	POWER_EnterDeepPowerDownMode();
}


void h2go_motion_wakeup_init(bool motion_wakeup) {

    /* Wake up from deep power down by LIS12DE */
//	disp_screen_string("UTest: Motion WakeUp");

	stmdev_ctx_t dev_ctx;
	lis2de12_reg_t reg_val;
	uint8_t whoamI;

	dev_ctx.write_reg = platform_write_spi;
	dev_ctx.read_reg = platform_read_spi;
	dev_ctx.handle = SPI0_PERIPHERAL;

	/* Check device ID */
	lis2de12_device_id_get(&dev_ctx, &whoamI);
	if (whoamI != LIS2DE12_ID)
	{
		while(1)
		{
			/* manage here device not found */
		}
	}

	/**** Setting up accelerometer ******/

	/* CTRL_REG3 (22h): IA1 interrupt on INT1 pin */
	reg_val.ctrl_reg3.i1_click   = false;
	reg_val.ctrl_reg3.i1_ia1     = motion_wakeup;
	reg_val.ctrl_reg3.i1_ia2     = false;
	reg_val.ctrl_reg3.i1_zyxda   = false;
	reg_val.ctrl_reg3.not_used_02= false;
	reg_val.ctrl_reg3.i1_wtm     = false;
	reg_val.ctrl_reg3.i1_overrun = false;
	reg_val.ctrl_reg3.not_used_01= false;
	lis2de12_pin_int1_config_set(&dev_ctx, &reg_val.ctrl_reg3);

	/* CTRL_REG6 (25h): Set active low on INT1 pin */
	reg_val.ctrl_reg6.i2_click     = false;
	reg_val.ctrl_reg6.i2_ia1       = false;
	reg_val.ctrl_reg6.i2_ia2       = false;
	reg_val.ctrl_reg6.i2_boot      = false;
	reg_val.ctrl_reg6.i2_act       = false;
	reg_val.ctrl_reg6.not_used_02  = false;
	reg_val.ctrl_reg6.int_polarity = true; // '1' active low
	reg_val.ctrl_reg6.not_used_01  = false;
	lis2de12_pin_int2_config_set(&dev_ctx, &reg_val.ctrl_reg6);

	/* CTRL_REG4 (23h): Set Full-scale to +/-2g */
//	lis2de12_full_scale_set(&dev_ctx, LIS2DE12_2g);
	lis2de12_full_scale_set(&dev_ctx, LIS2DE12_4g);

	/* INT1_CFG (30h): INT1 Configuration */
	/* Set to detect the movement (active interrupt duration = 1/ODR)  */
	reg_val.int1_cfg.aoi  = false;
	reg_val.int1_cfg._6d  = true;
	reg_val.int1_cfg.xhie = true;
	reg_val.int1_cfg.xlie = true;
	reg_val.int1_cfg.yhie = true;
	reg_val.int1_cfg.ylie = true;
	reg_val.int1_cfg.zhie = true;
	reg_val.int1_cfg.zlie = true;
	lis2de12_int1_gen_conf_set(&dev_ctx, &reg_val.int1_cfg);

	/* INT1_THS (32h): INT1 Threshold set */
	/* 1 LSB = 16 mg @ FS = ±2 g */
	/* recommended threshold = 54×16 mg = 864 mg */
//	lis2de12_int1_gen_threshold_set(&dev_ctx, 54);
	lis2de12_int1_gen_threshold_set(&dev_ctx, 54);

	/* INT1_DURATION (33h): INT1 Duration set */
	/* recommended duration = 6×(1/25 Hz) = 240 ms */
//	lis2de12_int2_gen_duration_set(&dev_ctx, 6);
	lis2de12_int2_gen_duration_set(&dev_ctx, 50);

	/* CTRL_REG1 (20h): Start sensor at ODR 25Hz, Low-power mode */
	lis2de12_data_rate_set(&dev_ctx, LIS2DE12_ODR_25Hz);

	/**** ENDING ACCELEROMETER SETUP ****/

}
