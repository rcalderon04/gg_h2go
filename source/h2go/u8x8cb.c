/*
  u8x8cb.c

  This file implements hardware-specific functions that the u8g2 lib wants to use.

  see: https://github.com/olikraus/u8g2/wiki/Porting-to-new-MCU-platform

*/

//#include "chip.h"
#include <pin_mux.h>
#include <fsl_gpio.h>
#include <fsl_i2c.h>
#include <fsl_spi.h>
#include <fsl_debug_console.h>

#include "systick_delay.h"
#include "u8g2/u8x8.h"
#include "u8g2/u8g2.h"	//<-- for custom sendbuffer

#include <peripherals.h>

#define EXAMPLE_I2C_MASTER_BASE (I2C0_BASE)
#define EXAMPLE_I2C_MASTER ( (I2C_Type *) EXAMPLE_I2C_MASTER_BASE )

#define OLED_SPI_MASTER SPI0_PERIPHERAL
#define OLED_SPI_SSEL kSPI_Ssel0Assert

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

		i2c_transaction.slaveAddress = u8x8_GetI2CAddress(u8x8) >> 1;

		// no subaddressing going on
		i2c_transaction.subaddressSize = 0;	// 2 bytes
		//i2c_transaction.subaddress = 0xF32D;	// read status register

		i2c_transaction.data = buffer;
		i2c_transaction.dataSize = buf_idx;

		i2c_transaction.direction = kI2C_Write;
		i2c_transaction.flags = kI2C_TransferDefaultFlag;

		// execute the transaction
		retval = I2C_MasterTransferBlocking(EXAMPLE_I2C_MASTER,&i2c_transaction);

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

uint8_t u8x8_gpio_and_delay_spi(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
	switch(msg)
	{
	case U8X8_MSG_GPIO_AND_DELAY_INIT:	// called once during init phase of u8g2/u8x8
	    break;							// can be used to setup pins
	case U8X8_MSG_DELAY_NANO:			// delay arg_int * 1 nano second
	    break;
	case U8X8_MSG_DELAY_100NANO:		// delay arg_int * 100 nano seconds
	    break;
	case U8X8_MSG_DELAY_10MICRO:		// delay arg_int * 10 micro seconds
	    break;
	case U8X8_MSG_DELAY_MILLI:			// delay arg_int * 1 milli second
	    break;
	case U8X8_MSG_DELAY_I2C:				// arg_int is the I2C speed in 100KHz, e.g. 4 = 400 KHz
	    break;							// arg_int=1: delay by 5us, arg_int = 4: delay by 1.25us
	case U8X8_MSG_GPIO_D0:				// D0 or SPI clock pin: Output level in arg_int
	//case U8X8_MSG_GPIO_SPI_CLOCK:
	    break;
	case U8X8_MSG_GPIO_D1:				// D1 or SPI data pin: Output level in arg_int
	//case U8X8_MSG_GPIO_SPI_DATA:
	    break;
	case U8X8_MSG_GPIO_D2:				// D2 pin: Output level in arg_int
	    break;
	case U8X8_MSG_GPIO_D3:				// D3 pin: Output level in arg_int
	    break;
	case U8X8_MSG_GPIO_D4:				// D4 pin: Output level in arg_int
	    break;
	case U8X8_MSG_GPIO_D5:				// D5 pin: Output level in arg_int
	    break;
	case U8X8_MSG_GPIO_D6:				// D6 pin: Output level in arg_int
	    break;
	case U8X8_MSG_GPIO_D7:				// D7 pin: Output level in arg_int
	    break;
	case U8X8_MSG_GPIO_E:				// E/WR pin: Output level in arg_int
	    break;
	case U8X8_MSG_GPIO_CS:				// CS (chip select) pin: Output level in arg_int
	    break;
	case U8X8_MSG_GPIO_DC:				// DC (data/cmd, A0, register select) pin: Output level in arg_int
		break;
	case U8X8_MSG_GPIO_RESET:			// Reset pin: Output level in arg_int
		if (arg_int == 0) {
			// sending command
			GPIO_PortClear(BOARD_H2GO_INITSPI_OLED_OLED_RST_GPIO,
					       BOARD_H2GO_INITSPI_OLED_OLED_RST_PORT,
						   1 << BOARD_H2GO_INITSPI_OLED_OLED_RST_PIN); // RST LOW = Assert RST
		    SysTick_Delay_Milliseconds(10U);  // Delay 10ms
		} else {
			// sending data
			GPIO_PortSet(BOARD_H2GO_INITSPI_OLED_OLED_RST_GPIO,
					     BOARD_H2GO_INITSPI_OLED_OLED_RST_PORT,
						 1 << BOARD_H2GO_INITSPI_OLED_OLED_RST_PIN);   // RST HIGH
		}
	    break;
	case U8X8_MSG_GPIO_CS1:				// CS1 (chip select) pin: Output level in arg_int
	  break;
	case U8X8_MSG_GPIO_CS2:				// CS2 (chip select) pin: Output level in arg_int
	  break;
	case U8X8_MSG_GPIO_I2C_CLOCK:		// arg_int=0: Output low at I2C clock pin
	  break;							// arg_int=1: Input dir with pullup high for I2C clock pin
	case U8X8_MSG_GPIO_I2C_DATA:			// arg_int=0: Output low at I2C data pin
	  break;							// arg_int=1: Input dir with pullup high for I2C data pin
	case U8X8_MSG_GPIO_MENU_SELECT:
	  u8x8_SetGPIOResult(u8x8, /* get menu select pin state */ 0);
	  break;
	case U8X8_MSG_GPIO_MENU_NEXT:
	  u8x8_SetGPIOResult(u8x8, /* get menu next pin state */ 0);
	  break;
	case U8X8_MSG_GPIO_MENU_PREV:
	  u8x8_SetGPIOResult(u8x8, /* get menu prev pin state */ 0);
	  break;
	case U8X8_MSG_GPIO_MENU_HOME:
	  u8x8_SetGPIOResult(u8x8, /* get menu home pin state */ 0);
	  break;
	default:
	  u8x8_SetGPIOResult(u8x8, 1);			// default return value
	  break;
  }
  return 1;
}
// setup SPI transfer for u8g2 library, based on polled_master example from NXP SDK
uint8_t u8x8_byte_LPC845_hw_spi(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
    uint8_t *data;
	spi_transfer_t xfer = {0};
	spi_ssel_t oled_spi_ssel = OLED_SPI_SSEL;
    switch(msg)
    {
    //Send one or more bytes, located at arg_ptr, arg_int contains the number of bytes.
	case U8X8_MSG_BYTE_SEND:
		data = (uint8_t *)arg_ptr;
        /*Select Slave SSEL*/
		OLED_SPI_MASTER->TXCTL = (OLED_SPI_MASTER->TXCTL & ~(kSPI_SselDeAssertAll))
				                  | ((uint32_t)oled_spi_ssel & (uint32_t)kSPI_SselDeAssertAll);

		/*Start Transfer*/
	    xfer.txData      = data;
	    xfer.rxData      = 0U;
	    xfer.dataSize    = arg_int;
		xfer.configFlags = kSPI_EndOfTransfer | kSPI_EndOfFrame |  kSPI_ReceiveIgnore;
		/* Transfer data in polling mode. */
		SPI_MasterTransferBlocking(OLED_SPI_MASTER, &xfer);
		break;

	//Send once during the init phase of the display.
	case U8X8_MSG_BYTE_INIT:
	    break;

	//Set the level of the data/command pin. arg_int contains the expected output level.
	case U8X8_MSG_BYTE_SET_DC:
        if (arg_int == 0) {
        	// sending command
    		GPIO_PortClear(BOARD_H2GO_INITSPI_OLED_OLED_DC_GPIO,
    				       BOARD_H2GO_INITSPI_OLED_OLED_DC_PORT,
						   1 << BOARD_H2GO_INITSPI_OLED_OLED_DC_PIN); // DC LOW
        } else {
        	// sending data
    		GPIO_PortSet(BOARD_H2GO_INITSPI_OLED_OLED_DC_GPIO,
    				     BOARD_H2GO_INITSPI_OLED_OLED_DC_PORT,
						 1 << BOARD_H2GO_INITSPI_OLED_OLED_DC_PIN); // DC HIGH
        }
		break;

	case U8X8_MSG_BYTE_START_TRANSFER:
	    break;

	case U8X8_MSG_BYTE_END_TRANSFER:
	    break;
	default:
	    return 0;
	}
    return 1;
}

// help function
void OLED_Command(uint8_t Cmd)
{
	spi_transfer_t xfer = {0};

	//NC: GPIO_PortSet does not do anything since CS is part of SPI pins
	GPIO_PortClear(BOARD_H2GO_INITSPI_OLED_OLED_DC_GPIO,
			       BOARD_H2GO_INITSPI_OLED_OLED_DC_PORT,
				   1 << BOARD_H2GO_INITSPI_OLED_OLED_DC_PIN); // DC LOW = Command

	/*Start Transfer*/

	// SPI shoudl already by configured to toggle the SSEL properly?

	xfer.txData = (uint8_t *)&Cmd;
	xfer.rxData = 0;
	xfer.dataSize = sizeof(Cmd);
	xfer.configFlags = kSPI_EndOfTransfer | kSPI_EndOfFrame |  kSPI_ReceiveIgnore;

	/* Transfer data in polling mode. */
	SPI_MasterTransferBlocking(OLED_SPI_MASTER, &xfer);

}

#define OLED_SETSTARTLINE 							(0x40)
#define OLED_SETLOWCOLUMN 							(0x00)
#define OLED_SETHIGHCOLUMN 							(0x10)
void h2go_faster_u8g2_spi_send_buffer(u8g2_t* u8g2)	{
	spi_transfer_t xfer = {0};
	uint16_t transfersize;
	uint8_t* txptr;

    /*Select Slave SSEL*/
	const spi_ssel_t oled_spi_ssel = OLED_SPI_SSEL;
	OLED_SPI_MASTER->TXCTL = (OLED_SPI_MASTER->TXCTL & ~(kSPI_SselDeAssertAll))
			                  | ((uint32_t)oled_spi_ssel & (uint32_t)kSPI_SselDeAssertAll);


	// ----- SEND COMMANDS TO DISPLAY
	OLED_Command(0xb0);	//<-- sets page start address to 0 (b0 ~ b7)
	OLED_Command(OLED_SETLOWCOLUMN | 0x0);  // low col = 0
	OLED_Command(OLED_SETHIGHCOLUMN | 0x0);  // hi col = 0
	OLED_Command(OLED_SETSTARTLINE | 0x0); // line #0


	// ----- SEND ENTIRE BUFFER FROM U8G2 LIBRARY TO THE DISPLAY
	// set DC pin
	GPIO_PortSet(BOARD_H2GO_INITSPI_OLED_OLED_DC_GPIO,
			     BOARD_H2GO_INITSPI_OLED_OLED_DC_PORT,
				 1 << BOARD_H2GO_INITSPI_OLED_OLED_DC_PIN);   // DC HIGH

	transfersize = 1024U; //<-- hardcoded for full framebuffer 128x64 bits
	txptr = u8g2->tile_buf_ptr;


	// start transfer
	xfer.txData = txptr;
	xfer.rxData = 0;
	xfer.dataSize = transfersize;
	xfer.configFlags = kSPI_EndOfTransfer | kSPI_EndOfFrame |  kSPI_ReceiveIgnore;

	/* Transfer data in polling mode. */
	SPI_MasterTransferBlocking(OLED_SPI_MASTER, &xfer);
}
