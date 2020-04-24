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

#define SPI_UNIT_TEST SPI1_PERIPHERAL

//static axis3bit16_t data_raw_acceleration;
//static axis1bit16_t data_raw_temperature;
//static float acceleration_mg[3];
//static float temperature_degC;
static uint8_t whoamI;
//static uint8_t tx_buffer[1000];

void unit_test_stm3xa(void)
{
	/* Initialize mems driver interface */
	stmdev_ctx_t dev_ctx;

	dev_ctx.write_reg = platform_write_spi;
	dev_ctx.read_reg = platform_read_spi;
	dev_ctx.handle = SPI_UNIT_TEST;

	/* Initialize platform specific hardware */
//	platform_init();

	/* Check device ID */
	lis2de12_device_id_get(&dev_ctx, &whoamI);
	if (whoamI != LIS2DE12_ID)
	{
		while(1)
		{
			/* manage here device not found */
		}
	}

	/* Enable Block Data Update */
	lis2de12_block_data_update_set(&dev_ctx, PROPERTY_ENABLE);

	/* Set Output Data Rate to 1Hz */
	lis2de12_data_rate_set(&dev_ctx, LIS2DE12_ODR_1Hz);

	/* Set full scale to 2g */
	lis2de12_full_scale_set(&dev_ctx, LIS2DE12_2g);

	/* Enable temperature sensor */
	lis2de12_temperature_meas_set(&dev_ctx, LIS2DE12_TEMP_ENABLE);

//	/* Read samples in polling mode (no int) */
//	while(1)
//	{
//	lis2de12_reg_t reg;
//
//	/* Read output only if new value available */
//	lis2de12_xl_data_ready_get(&dev_ctx, &reg.byte);
//	if (reg.byte)
//	{
//	  /* Read accelerometer data */
//	  memset(data_raw_acceleration.u8bit, 0x00, 3*sizeof(int16_t));
//	  lis2de12_acceleration_raw_get(&dev_ctx, data_raw_acceleration.u8bit);
//	  acceleration_mg[0] =
//		lis2de12_from_fs2_to_mg(data_raw_acceleration.i16bit[0]);
//	  acceleration_mg[1] =
//		lis2de12_from_fs2_to_mg(data_raw_acceleration.i16bit[1]);
//	  acceleration_mg[2] =
//		lis2de12_from_fs2_to_mg(data_raw_acceleration.i16bit[2]);
//
//	  sprintf((char*)tx_buffer, "Acceleration [mg]:%4.2f\t%4.2f\t%4.2f\r\n",
//			  acceleration_mg[0], acceleration_mg[1], acceleration_mg[2]);
//	  tx_com(tx_buffer, strlen((char const*)tx_buffer));
//	}
//
//	lis2de12_temp_data_ready_get(&dev_ctx, &reg.byte);
//	if (reg.byte)
//	{
//	  /* Read temperature data */
//	  memset(data_raw_temperature.u8bit, 0x00, sizeof(int16_t));
//	  lis2de12_temperature_raw_get(&dev_ctx, data_raw_temperature.u8bit);
//	  temperature_degC =
//		lis2de12_from_lsb_to_celsius(data_raw_temperature.i16bit);
//
//	  sprintf((char*)tx_buffer,
//			  "Temperature [degC]:%6.2f\r\n",
//			  temperature_degC);
//	  tx_com(tx_buffer, strlen((char const*)tx_buffer));
//	}
//	}
}
