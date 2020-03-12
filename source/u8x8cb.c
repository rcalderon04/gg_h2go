/*
  u8x8cb.c

  This file implements hardware-specific functions that the u8g2 lib wants to use.

  see: https://github.com/olikraus/u8g2/wiki/Porting-to-new-MCU-platform

*/

//#include "chip.h"
#include <pin_mux.h>
#include <fsl_gpio.h>
#include <fsl_i2c.h>

#include "systick_delay.h"
#include "u8g2/u8x8.h"

#define EXAMPLE_I2C_MASTER_BASE (I2C0_BASE)
#define I2C_MASTER_CLOCK_FREQUENCY CLOCK_GetMainClkFreq()
#define WAIT_TIME 10U
#define EXAMPLE_I2C_MASTER ( (I2C_Type *) EXAMPLE_I2C_MASTER_BASE )

//#define I2C_MASTER_SLAVE_ADDR_7BIT 0x7EU
#define I2C_BAUDRATE 100000U
//#define I2C_DATA_LENGTH 33U

/* although we use SW I2C, use the HW pins for later upgrade */
//#define I2C_CLOCK_PIN 13
//#define I2C_CLOCK_PORT 0
//#define I2C_DATA_PIN  17
//#define I2C_DATA_PORT 0

uint8_t u8x8_gpio_and_delay_h2go(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
	switch(msg)
	{
	case U8X8_MSG_GPIO_AND_DELAY_INIT:
		/* only support for software I2C*/
		// -- original example
		//      Chip_IOCON_PinMuxSet(LPC_IOCON, IOCON_PIO13, PIN_MODE_PULLUP);	/* clk */
		//      Chip_IOCON_PinMuxSet(LPC_IOCON, IOCON_PIO17, PIN_MODE_PULLUP);	/* data */
		//      Chip_GPIO_SetPinDIRInput(LPC_GPIO_PORT, I2C_CLOCK_PORT, I2C_CLOCK_PIN);
		//      Chip_GPIO_SetPinDIRInput(LPC_GPIO_PORT, I2C_DATA_PORT, I2C_DATA_PIN);

		// -- simon, pins will be set using PIN tool in MCUXpresso
		// TODO: add here

		// --simon, assume SysTick delay has already been initialized elsewhere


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

//--forward declaration
void i2c_init();

// setup I2C transfer for u8g2 library, based on polled_master example from NXP SDK
uint8_t u8x8_byte_i2c_h2go(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
	static uint8_t buffer[32];		/* u8g2/u8x8 will never send more than 32 bytes between START_TRANSFER and END_TRANSFER */
	static uint8_t buf_idx;
	uint8_t *data;
	//uint8_t deviceAddress = 0x01U;
	uint8_t deviceAddress;

	status_t reVal        = kStatus_Fail;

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
		i2c_init();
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

		// SEND START
		deviceAddress = u8x8_GetI2CAddress(u8x8) >> 1;
		reVal = I2C_MasterStart(EXAMPLE_I2C_MASTER, deviceAddress, kI2C_Write);
		if(reVal != kStatus_Success)	{
			// error
			return 0;
		}

//		// SEND ADDRESS
//		deviceAddress = u8x8_GetI2CAddress(u8x8)>>1;
//		reVal = I2C_MasterWriteBlocking(EXAMPLE_I2C_MASTER, &deviceAddress, 1, kI2C_TransferNoStopFlag);
//		if (reVal != kStatus_Success)
//		{
//			// error
//			return 0;
//		}

		// SEND DATA
		reVal = I2C_MasterWriteBlocking(EXAMPLE_I2C_MASTER, buffer, buf_idx, kI2C_TransferDefaultFlag);
		//reVal = I2C_MasterWriteBlocking(EXAMPLE_I2C_MASTER, buffer, buf_idx, kI2C_TransferNoStartFlag);
		if (reVal != kStatus_Success)
		{
			return 0;
		}

		// SEND STOP
		reVal = I2C_MasterStop(EXAMPLE_I2C_MASTER);
		if (reVal != kStatus_Success)
		{
			return 0;
		}
		break;

	default:
		return 0;
	}
	return 1;
}

void i2c_init()	{
    i2c_master_config_t masterConfig;

    /*
     * masterConfig.debugEnable = false;
     * masterConfig.ignoreAck = false;
     * masterConfig.pinConfig = kI2C_2PinOpenDrain;
     * masterConfig.baudRate_Bps = 100000U;
     * masterConfig.busIdleTimeout_ns = 0;
     * masterConfig.pinLowTimeout_ns = 0;
     * masterConfig.sdaGlitchFilterWidth_ns = 0;
     * masterConfig.sclGlitchFilterWidth_ns = 0;
     */
    I2C_MasterGetDefaultConfig(&masterConfig);

    /* Change the default baudrate configuration */
    masterConfig.baudRate_Bps = I2C_BAUDRATE;

    /* Initialize the I2C master peripheral */
    I2C_MasterInit(EXAMPLE_I2C_MASTER, &masterConfig, I2C_MASTER_CLOCK_FREQUENCY);
}
