/*
  u8x8cb.c

  This file implements hardware-specific functions that the u8g2 lib wants to use.

  see: https://github.com/olikraus/u8g2/wiki/Porting-to-new-MCU-platform

*/

//#include "chip.h"
#include <pin_mux.h>
#include <fsl_gpio.h>
#include <fsl_i2c.h>
#include <fsl_debug_console.h>

#include "systick_delay.h"
#include "u8g2/u8x8.h"

#define EXAMPLE_I2C_MASTER_BASE (I2C0_BASE)
#define EXAMPLE_I2C_MASTER ( (I2C_Type *) EXAMPLE_I2C_MASTER_BASE )

uint8_t u8x8_gpio_and_delay_h2go(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
	switch(msg)
	{
	case U8X8_MSG_GPIO_AND_DELAY_INIT:
		// --simon: pins will be set using PIN tool in MCUXpresso

		// --simon: assume SysTick delay has already been initialized elsewhere


		break;
	case U8X8_MSG_DELAY_NANO:
		/* not required for SW I2C */
		break;

	case U8X8_MSG_DELAY_10MICRO:
		/* not used at the moment */
		break;

	case U8X8_MSG_DELAY_100NANO:
		/* not used at the moment */
		break;

	case U8X8_MSG_DELAY_MILLI:
		//delay_micro_seconds(arg_int*1000UL); //<-- original
		SysTick_Delay_Milliseconds(arg_int);	//<-- simon
		break;

	case U8X8_MSG_DELAY_I2C:
		/* arg_int is 1 or 4: 100KHz (5us) or 400KHz (1.25us) */
		//delay_micro_seconds(arg_int<=2?5:1);	//<-- original
		//SysTick_Delay_Microseconds(arg_int<=2?5:1);	//<-- simon
		break;

	case U8X8_MSG_GPIO_I2C_CLOCK:
		if ( arg_int == 0 )
		{
			//Chip_GPIO_SetPinDIROutput(LPC_GPIO_PORT, I2C_CLOCK_PORT, I2C_CLOCK_PIN);
			//Chip_GPIO_SetPinOutLow(LPC_GPIO_PORT, I2C_CLOCK_PORT, I2C_CLOCK_PIN);
			//LPC845_SERIES
		}
		else
		{
			//Chip_GPIO_SetPinOutHigh(LPC_GPIO, I2C_CLOCK_PORT, I2C_CLOCK_PIN);
			//Chip_GPIO_SetPinDIRInput(LPC_GPIO_PORT, I2C_CLOCK_PORT, I2C_CLOCK_PIN);
		}
		break;
	case U8X8_MSG_GPIO_I2C_DATA:
		if ( arg_int == 0 )
		{
			//Chip_GPIO_SetPinDIROutput(LPC_GPIO_PORT, I2C_DATA_PORT, I2C_DATA_PIN);
			//Chip_GPIO_SetPinOutLow(LPC_GPIO_PORT, I2C_DATA_PORT, I2C_DATA_PIN);
		}
		else
		{
			//Chip_GPIO_SetPinOutHigh(LPC_GPIO, I2C_DATA_PORT, I2C_DATA_PIN);
			//Chip_GPIO_SetPinDIRInput(LPC_GPIO_PORT, I2C_DATA_PORT, I2C_DATA_PIN);
		}
		break;
		/*
    case U8X8_MSG_GPIO_MENU_SELECT:
      u8x8_SetGPIOResult(u8x8, Chip_GPIO_GetPinState(LPC_GPIO, KEY_SELECT_PORT, KEY_SELECT_PIN));
      break;
    case U8X8_MSG_GPIO_MENU_NEXT:
      u8x8_SetGPIOResult(u8x8, Chip_GPIO_GetPinState(LPC_GPIO, KEY_NEXT_PORT, KEY_NEXT_PIN));
      break;
    case U8X8_MSG_GPIO_MENU_PREV:
      u8x8_SetGPIOResult(u8x8, Chip_GPIO_GetPinState(LPC_GPIO, KEY_PREV_PORT, KEY_PREV_PIN));
      break;

    case U8X8_MSG_GPIO_MENU_HOME:
      u8x8_SetGPIOResult(u8x8, Chip_GPIO_GetPinState(LPC_GPIO, KEY_HOME_PORT, KEY_HOME_PIN));
      break;
		 */
	default:
		u8x8_SetGPIOResult(u8x8, 1);
		break;
	}
	return 1;
}

// setup I2C transfer for u8g2 library, based on polled_master example from NXP SDK
uint8_t u8x8_byte_i2c_h2go(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
	static uint8_t buffer[32];		/* u8g2/u8x8 will never send more than 32 bytes between START_TRANSFER and END_TRANSFER */
	static uint8_t buf_idx;
	uint8_t *data;
	status_t retval        = kStatus_Fail;
	i2c_master_transfer_t i2c_transaction;

	switch(msg)
	{
	case U8X8_MSG_BYTE_SEND:
		// actually, we will add the data to a local buffer (and send at once)
		data = (uint8_t *)arg_ptr;
		while( arg_int > 0 )
		{
			buffer[buf_idx++] = *data;
			data++;
			arg_int--;
		}
		break;

	case U8X8_MSG_BYTE_INIT:
		/* add your custom code to init i2c subsystem */

		// --simon: I2C is already done by MCUXpress configuration in BOARD_InitPeripherals()

		break;

	case U8X8_MSG_BYTE_SET_DC:
		/* ignored for i2c */
		break;

	case U8X8_MSG_BYTE_START_TRANSFER:
		buf_idx = 0;
		break;

	case U8X8_MSG_BYTE_END_TRANSFER:
		// everything is actually done here in this step

		//i2c_transfer(u8x8_GetI2CAddress(u8x8) >> 1, buf_idx, buffer);


		i2c_transaction.slaveAddress = u8x8_GetI2CAddress(u8x8) >> 1;

		// no subaddressing going on
		i2c_transaction.subaddressSize = 0;	// 2 bytes
		i2c_transaction.subaddress = 0xF32D;	// read status register

		i2c_transaction.data = buffer;
		i2c_transaction.dataSize = buf_idx;

		i2c_transaction.direction = kI2C_Write;
		i2c_transaction.flags = kI2C_TransferDefaultFlag;

		// execute the transaction
		retval = I2C_MasterTransferBlocking(EXAMPLE_I2C_MASTER,&i2c_transaction);

//		PRINTF("retval = %d",retval);
//		if(retval == kStatus_Success)	{
//			PRINTF("....success...");
//			if( (bytes[0]==0x80) && (bytes[1]==0x10))
//				PRINTF("found proper SHT31 status register default values!\n");
//			else
//				PRINTF("wrong/unexpected values were read\n");
//		}	else{
//			PRINTF("...retval FAILURE\n");
//		}

		if(retval != kStatus_Success){
			//I2C error occurred of some type
			PRINTF("U8X8_MSG_BYTE_END_TRANSFER I2C retval: %d\r\n",retval);
			return 0;
		}

		break;

	default:
		return 0;
	}
	return 1;
}
