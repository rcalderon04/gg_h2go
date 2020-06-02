/*
 * systick_delay.c
 *
 *  Created on: Mar 31, 2020
 *      Author: sghionea
 */


#include "systick_delay.h"

/*******************************************************************************
 * Variables
 ******************************************************************************/
volatile uint32_t g_systickCounter;
volatile uint32_t g_systickUpcounter = 0;

/*******************************************************************************
 * Code
 ******************************************************************************/
void SysTick_Handler(void)
{
	g_systickUpcounter++;
    if (g_systickCounter != 0U)
    {
        g_systickCounter--;
    }
}

void SysTick_Setup()	{
	/* Set systick reload value to generate 1ms interrupt */
	if (SysTick_Config(SystemCoreClock / 1000U))
	{
		while (1)
		{
		}
	}
//	/* Set systick reload value to generate 1ms interrupt */
//	if (SysTick_Config(SystemCoreClock / 1000000U))
//	{
//		while (1)
//		{
//		}
//	}

}

void SysTick_DelayTicks(uint32_t n)
{
    g_systickCounter = n;
    while (g_systickCounter != 0U)
    {
    }
}

//void SysTick_Delay_Microseconds(uint32_t n)
//{
//	SysTick_DelayTicks(n);
//}

void SysTick_Delay_Milliseconds(uint32_t n)
{
	//SysTick_Delay_Microseconds(n*1000U);
	SysTick_DelayTicks(n);
}



uint32_t SysTick_Get_Ticks()	{
	return g_systickUpcounter;
}
