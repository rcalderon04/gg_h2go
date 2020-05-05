/*
 * test_stm3xa.c
 *
 *  Created on: Apr 23, 2020
 *      Author: nchaimanonart
 */

#include "stm3xa_interface.h"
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
#include <h2go/display.h>
#endif

#define SPI_UNIT_TEST SPI0_PERIPHERAL

static axis3bit16_t data_raw_acceleration;
static axis1bit16_t data_raw_temperature;
static float acceleration_mg[3];
static float temperature_degC;
static int32_t temperature_degC_round;
static int32_t acceleration_mg_round[3];
static uint8_t whoamI;

void unit_test_stm3xa(void)
{

#ifdef OLED_ON
	disp_init();
#endif

	/* Initialize mems driver interface */
	stmdev_ctx_t dev_ctx;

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
	PRINTF("<UNIT_TEST_STM3XA>WhoAmI = %i\r\n", whoamI);

	/* Enable Block Data Update */
	lis2de12_block_data_update_set(&dev_ctx, PROPERTY_ENABLE);

	/* Set Output Data Rate to 1Hz */
	lis2de12_data_rate_set(&dev_ctx, LIS2DE12_ODR_1Hz);

	/* Set full scale to 2g */
	lis2de12_full_scale_set(&dev_ctx, LIS2DE12_2g);

	/* Enable temperature sensor */
	lis2de12_temperature_meas_set(&dev_ctx, LIS2DE12_TEMP_ENABLE);

	/* Read samples in polling mode (no int) */
	while(1)
	{
	    lis2de12_reg_t reg;

		/* Read output only if new value available */
		lis2de12_xl_data_ready_get(&dev_ctx, &reg.byte);
		if (reg.byte)
		{
			/* Read accelerometer data */
			memset(data_raw_acceleration.u8bit, 0x00, 3*sizeof(int16_t));
			lis2de12_acceleration_raw_get(&dev_ctx, data_raw_acceleration.u8bit);
			acceleration_mg[0] = lis2de12_from_fs2_to_mg(data_raw_acceleration.i16bit[0]);
			acceleration_mg_round[0] = (int32_t)acceleration_mg[0];
			acceleration_mg[1] = lis2de12_from_fs2_to_mg(data_raw_acceleration.i16bit[1]);
			acceleration_mg_round[1] = (int32_t)acceleration_mg[1];
			acceleration_mg[2] = lis2de12_from_fs2_to_mg(data_raw_acceleration.i16bit[2]);
			acceleration_mg_round[2] = (int32_t)acceleration_mg[2];

			PRINTF("Acceleration [mg]:%i\t%i\t%i\r\n",
				    acceleration_mg_round[0],
					acceleration_mg_round[1],
					acceleration_mg_round[2]);
#ifdef OLED_ON
		    disp_screen_st3xaUTest(acceleration_mg_round, &temperature_degC_round);
#endif
		}

		lis2de12_temp_data_ready_get(&dev_ctx, &reg.byte);
		if (reg.byte)
		{
			/* Read temperature data */
			memset(data_raw_temperature.u8bit, 0x00, sizeof(int16_t));
			lis2de12_temperature_raw_get(&dev_ctx, data_raw_temperature.u8bit);
			temperature_degC =
			lis2de12_from_lsb_to_celsius(data_raw_temperature.i16bit);
			temperature_degC_round = (int32_t) temperature_degC;
			PRINTF("Temperature [degC]:%d\r\n", (int32_t)temperature_degC_round);
#ifdef OLED_ON
		    disp_screen_st3xaUTest(acceleration_mg_round, &temperature_degC_round);
#endif
		}

	}

	PRINTF("<UNIT_TEST_STM3XA> done\r\n");

}
