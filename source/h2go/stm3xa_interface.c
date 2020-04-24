/*
 * stm3xa_interface.c
 *
 *  Created on: Apr 23, 2020
 *      Author: nchaimanonart
 */

/* Includes ------------------------------------------------------------------*/
#include "stm3xa_interface.h"


/*
 * @brief  Write device register using spi (LPC845)
 *
 * @param  handle    spi base
 * @param  reg       register to write
 * @param  bufp      pointer to data to write in register reg
 * @param  len       number of consecutive register to write
 *
 */
int32_t platform_write_spi(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len)
{
    uint8_t i=0;
	spi_transfer_t xfer = {0};
    uint8_t txBuffer[len+1];  // plus the address

    if (len > 1) {
    	txBuffer[0] = (reg | (STM_3XA_WRITE_BIT << 7) | (STM_3XA_MULTIPLE_BYTE << 6));
    } else {
    	txBuffer[0] = (reg | (STM_3XA_WRITE_BIT << 7));
    }

    for (i=0; i<len; i++) {
    	txBuffer[i+1] = *(bufp + i);
    }

    /*Start Transfer*/
    xfer.txData      = txBuffer;
    xfer.rxData      = 0U;
    xfer.dataSize    = len+1;
	xfer.configFlags = kSPI_EndOfTransfer | kSPI_EndOfFrame | kSPI_ReceiveIgnore;
	/* Transfer data in polling mode. */
	SPI_MasterTransferBlocking((SPI_Type *) handle, &xfer);

    return 0;
}

/*
 * @brief  Read device register using spi (LPC845)
 *
 * @param  handle    spi base
 * @param  reg       register to read
 * @param  bufp      pointer to buffer that store the data read
 * @param  len       number of consecutive register to read
 *
 */
int32_t platform_read_spi(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len)
{
	spi_transfer_t xfer = {0};
    uint8_t txBuffer;  // address

    if (len > 1) {
    	txBuffer = (reg | (STM_3XA_READ_BIT << 7) | (STM_3XA_MULTIPLE_BYTE << 6));
    } else {
    	txBuffer = (reg | (STM_3XA_READ_BIT << 7));
    }

    /*Start Transfer*/
    xfer.txData      = &txBuffer;
    xfer.rxData      = bufp;
    xfer.dataSize    = len+1;
	xfer.configFlags = kSPI_EndOfTransfer | kSPI_EndOfFrame;
	/* Transfer data in polling mode. */
	SPI_MasterTransferBlocking((SPI_Type *) handle, &xfer);

	return 0;
}
