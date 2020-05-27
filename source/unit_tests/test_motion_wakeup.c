/*
 * test_motion_wakeup.c
 *
 *  Created on: Apr 30, 2020
 *      Author: nchaimanonart
 */

#include <fsl_power.h>
#include <fsl_clock.h>
#include <clock_config.h>
#include <peripherals.h>
#include <stdio.h>
#include "systick_delay.h"
#include "fsl_debug_console.h"
#include "stm3xa_interface.h"
#include "display.h"
#include "h2go.h"

#define SPI_UNIT_TEST SPI0_PERIPHERAL

static uint8_t whoamI;

void PreEnterLowPower(void)
{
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
}

/*
 * Callback function when wakeup pin is active.
 */
void PINT_CALLBACK4_WAKEUP(pint_pin_int_t pintr, uint32_t pmatch_status)
{
    /* do nothing here */
}

/*
 * Callback function when accelerometer int1 pin is active.
 */
void PINT_CALLBACK5_ACCEL_INT1(pint_pin_int_t pintr, uint32_t pmatch_status)
{
    /* do nothing here */
}

/*
 * Callback function when accelerometer int2 pin is active.
 */
void PINT_CALLBACK6_ACCEL_INT2(pint_pin_int_t pintr, uint32_t pmatch_status)
{
    /* do nothing here */
}


/*!
 * @brief unit_test_motion_wakeup function
 */
void unit_test_motion_wakeup(void)
{

    PRINTF("<unit_test_motion_wakeup> Wake up from deep power down by LIS12DE\r\n");
	disp_screen_string("UTest: Motion WakeUp");

	stmdev_ctx_t dev_ctx;
	lis2de12_reg_t reg_val;

	dev_ctx.write_reg = platform_write_spi;
	dev_ctx.read_reg = platform_read_spi;
	dev_ctx.handle = SPI_UNIT_TEST;

	/* Check device ID */
	lis2de12_device_id_get(&dev_ctx, &whoamI);
	if (whoamI != LIS2DE12_ID)
	{
		while(1)
		{
			/* manage here device not found */
		}
	}
	PRINTF("<UNIT_TEST_STM3XA> WhoAmI = %i\r\n", whoamI);

	PRINTF("<UNIT_TEST_STM3XA> BEGIN: Setting up accelerometer\r\n");

	/* CTRL_REG3 (22h): IA1 interrupt on INT1 pin */
	reg_val.ctrl_reg3.i1_click   = false;
	reg_val.ctrl_reg3.i1_ia1     = true;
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
	lis2de12_full_scale_set(&dev_ctx, LIS2DE12_2g);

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
	lis2de12_int1_gen_threshold_set(&dev_ctx, 54);

	/* INT1_DURATION (33h): INT1 Duration set */
	/* recommended duration = 6×(1/25 Hz) = 240 ms */
	lis2de12_int2_gen_duration_set(&dev_ctx, 6);

	/* CTRL_REG1 (20h): Start sensor at ODR 25Hz, Low-power mode */
	lis2de12_data_rate_set(&dev_ctx, LIS2DE12_ODR_25Hz);

	PRINTF("<UNIT_TEST_STM3XA> DONE: Setting up accelerometer\r\n");

	/**** ENDING ACCELEROMETER SETUP ****/


	/* prepare to enter low power mode */
    PRINTF("<unit_test_motion_wakeup> pre-enter low power\r\n");
	PreEnterLowPower();

    SysTick_Delay_Milliseconds(1000U);

	/* Enable wakeup for PinInt3. */
	PRINTF("<unit_test_motion_wakeup> Enable wakeup pin\r\n");
	disp_screen_string("Enable WakeUp Pin");

	EnableDeepSleepIRQ(PIN_INT4_IRQn);
	DisableDeepSleepIRQ(WKT_IRQn);
	POWER_EnableWakeupPinForDeepPowerDown(true, true);

    SysTick_Delay_Milliseconds(1000U);
	h2go_leds_blink(H2GO_LED_BLUE, 50, 2);

	/* Enter deep power down mode. */
	PRINTF("<unit_test_motion_wakeup> Enter Deep Power Down Mode\r\n");
	POWER_EnterDeepPowerDownMode();

}
