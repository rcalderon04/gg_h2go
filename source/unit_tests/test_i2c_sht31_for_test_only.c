/*
 * This example is intended to test that some basic I2C communications are working, with a SHT31 connected to the board.
 */
#include "fsl_i2c.h"
#include "fsl_debug_console.h"

#define EXAMPLE_I2C_MASTER_BASE (I2C0_BASE)
#define I2C_MASTER_CLOCK_FREQUENCY CLOCK_GetMainClkFreq()
#define WAIT_TIME 10U
#define EXAMPLE_I2C_MASTER ( (I2C_Type *) EXAMPLE_I2C_MASTER_BASE )

//#define I2C_MASTER_SLAVE_ADDR_7BIT 0x7EU
#define I2C_BAUDRATE 100000U

void i2c_init2()	{
    i2c_master_config_t masterConfig;

    /* Select the main clock as source clock of I2C0. */
    CLOCK_Select(kI2C0_Clk_From_MainClk);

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

bool i2c_probe(uint8_t slaveAddr)	{
//	volatile status_t retval;
//	i2c_master_transfer_t i2c_transaction;
//
//	i2c_transaction.slaveAddress = slaveAddr;
//
//	i2c_transaction.subaddressSize = 0;	// 2 bytes
//	//i2c_transaction.subaddress = 14208;	// read serial number
//
//	//i2c_transaction.data = bytes;
//	i2c_transaction.dataSize = 0;
//
//	i2c_transaction.direction = kI2C_Write;
//
//	//i2c_transaction.flags = kI2C_TransferDefaultFlag;
//	i2c_transaction.flags = kI2C_TransferDefaultFlag;
//
//
//
//	//	if(retval == kStatus_Success)	{
//	//		PRINTF("success");
//	//	}
//
//	if(retval == kStatus_Success)	{
//		return true;
//	}
//
	return false;
}

void unit_test_i2c_sht31()	{
	volatile status_t retval;
	uint8_t bytes[3];

	PRINTF("UNIT TEST: I2C communication to SHT31.....");

	// INIT
	// -- INIT IS NOW BEING DONE THRU MXUXpresso IDE/tool
	//i2c_init2();

	// probe for devices
//	if( i2c_probe(0x44<<1) )
//		PRINTF("UNIT TEST: I2C 0x44<<1 found\r\n");
//	if( i2c_probe(0x44) )
//		PRINTF("UNIT TEST: I2C 0x44 found\r\n");



	// SHT31 probe
	//I2C_Type *base, i2c_master_transfer_t *xfer
	i2c_master_transfer_t i2c_transaction;
	i2c_transaction.slaveAddress = (0x44U);
	i2c_transaction.subaddressSize = 2;	// 2 bytes

	i2c_transaction.data = bytes;
	i2c_transaction.dataSize = 3;

	//i2c_transaction.subaddress = 14208;	// read serial number
	i2c_transaction.subaddress = 0xF32D;	// read status register

	i2c_transaction.direction = kI2C_Read;

	//i2c_transaction.flags = kI2C_TransferDefaultFlag;
	i2c_transaction.flags = kI2C_TransferDefaultFlag;

	retval = I2C_MasterTransferBlocking(EXAMPLE_I2C_MASTER,&i2c_transaction);
	PRINTF("retval = %d",retval);
	if(retval == kStatus_Success)	{
		PRINTF("....success...");
		if( (bytes[0]==0x80) && (bytes[1]==0x10))
			PRINTF("found proper SHT31 status register default values!\n");
		else
			PRINTF("wrong/unexpected values were read\n");
	}	else{
		PRINTF("...retval FAILURE\n");
	}
}
