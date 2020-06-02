/*
 * systick_delay.h
 *
 *  Created on: Mar 31, 2020
 *      Author: sghionea
 */

#ifndef SYSTICK_DELAY_H_
#define SYSTICK_DELAY_H_

#include "fsl_common.h"

#define SYSTICK_200MSEC      (200U)
#define SYSTICK_500MSEC      (500U)

#define SYSTICK_1SEC         (1000U)
#define SYSTICK_2SEC         (2000U)
#define SYSTICK_3SEC         (3000U)
#define SYSTICK_4SEC         (4000U)
#define SYSTICK_5SEC         (5000U)

#define SYSTICK_16SEC        (16000U)


void SysTick_Setup();
//void SysTick_DelayTicks(uint32_t n);
void SysTick_Delay_Microseconds(uint32_t n);
void SysTick_Delay_Milliseconds(uint32_t n);
uint32_t SysTick_Get_Ticks();


#endif /* SYSTICK_DELAY_H_ */
