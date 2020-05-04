/*
 * stm3xa_interface.h
 *
 *  Created on: Apr 23, 2020
 *      Author: nchaimanonart
 */

#ifndef STM_3XACCELEROMETER_STM3XA_INTERFACE_H_
#define STM_3XACCELEROMETER_STM3XA_INTERFACE_H_

/*select accelerometer parts */
#define LIS2DE12

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <peripherals.h>
#include <fsl_spi.h>

#ifdef LIS2DE12
#include "lis2de12_reg.h"
#endif

#define STM_3XA_WRITE_BIT           0
#define STM_3XA_READ_BIT            1
#define STM_3XA_MULTIPLE_BYTE       1

#define SPI_SSEL kSPI_Ssel1Assert

typedef union{
  int16_t i16bit[3];
  uint8_t u8bit[6];
} axis3bit16_t;

typedef union{
  int16_t i16bit;
  uint8_t u8bit[2];
} axis1bit16_t;


int32_t platform_write_spi(void*, uint8_t, uint8_t*, uint16_t);
int32_t platform_read_spi(void*, uint8_t, uint8_t*, uint16_t);

#endif /* STM_3XACCELEROMETER_STM3XA_INTERFACE_H_ */
