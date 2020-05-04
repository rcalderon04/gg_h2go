/*
 * stm3xa_interface.c
 *
 *  Created on: Apr 23, 2020
 *      Author: nchaimanonart
 */

/* Includes ------------------------------------------------------------------*/
#include "stm3xa_interface.h"

static int32_t platform_clear_spi_flag(SPI_Type *);
static int32_t platform_spi_slave_sel(SPI_Type *, spi_ssel_t);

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
    uint8_t null=0;
	spi_ssel_t stm3xa_spi_ssel = SPI_SSEL;

    if (len > 1) {
    	txBuffer[0] = (reg | (STM_3XA_WRITE_BIT << 7) | (STM_3XA_MULTIPLE_BYTE << 6));
    } else {
    	txBuffer[0] = (reg | (STM_3XA_WRITE_BIT << 7));
    }

    for (i=0; i<len; i++) {
    	txBuffer[i+1] = *(bufp + i);
    }

    platform_clear_spi_flag((SPI_Type *) handle);
    platform_spi_slave_sel((SPI_Type *) handle, stm3xa_spi_ssel);

    /*Start Transfer*/
    xfer.txData      = txBuffer;
    xfer.rxData      = &null;
    xfer.dataSize    = len+1;
    xfer.configFlags = kSPI_EndOfTransfer | kSPI_EndOfFrame | kSPI_ReceiveIgnore;
	if (SPI_MasterTransferBlocking((SPI_Type *) handle, &xfer) != kStatus_Success) {
		return 1;
	}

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
    uint8_t null=0;
	spi_ssel_t stm3xa_spi_ssel = SPI_SSEL;

    if (len > 1) {
    	txBuffer = (reg | (STM_3XA_READ_BIT << 7) | (STM_3XA_MULTIPLE_BYTE << 6));
    } else {
    	txBuffer = (reg | (STM_3XA_READ_BIT << 7));
    }

    platform_clear_spi_flag((SPI_Type *) handle);
    platform_spi_slave_sel((SPI_Type *) handle, stm3xa_spi_ssel);

    /*Start Transfer*/
    xfer.txData      = &txBuffer;
    xfer.rxData      = &null;
    xfer.dataSize    = 1;
    xfer.configFlags = 0;
	if (SPI_MasterTransferBlocking((SPI_Type *) handle, &xfer) == kStatus_Fail) {
		return 1;
	}

    xfer.txData      = &null;
    xfer.rxData      = bufp;
    xfer.dataSize    = len;
    xfer.configFlags = kSPI_EndOfTransfer | kSPI_EndOfFrame;
	if (SPI_MasterTransferBlocking((SPI_Type *) handle, &xfer) == kStatus_Fail) {
		return 1;
	}
	return 0;
}

/*
 * @brief  clear spi flag (LPC845)
 *
 * @param  spi    spi base
 *
 */
static int32_t platform_clear_spi_flag(SPI_Type * spi)
{
    spi->TXCTL = (spi->TXCTL & ~(SPI_TXCTL_EOT_MASK | SPI_TXCTL_EOF_MASK | SPI_TXCTL_RXIGNORE_MASK));
    return 0;
}

/*
 * @brief  select spi slave (LPC845)
 *
 * @param  spi    spi base
 *
 */
static int32_t platform_spi_slave_sel(SPI_Type * spi, spi_ssel_t ssel)
{
    spi->TXCTL = (spi->TXCTL & ~(kSPI_SselDeAssertAll)) | ((uint32_t)ssel & (uint32_t)kSPI_SselDeAssertAll);
    return 0;
}

