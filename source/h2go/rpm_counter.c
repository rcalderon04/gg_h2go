/*
 * rpm_counter.c
 *
 *  Created on: Mar 26, 2020
 *      Author: sghionea
 */

#include "fsl_sctimer.h"
#include "fsl_inputmux.h"
#include "pin_mux.h"
#include "peripherals.h"

#include "../h2go.h"
#include "rpm_counter.h"


volatile bool h2go_rpm_callback_ready = false;	//<-- flags set by interrupt callbacks (new data is ready (falling edge))
volatile bool h2go_rpm_overflow = false;		//<-- flags set by interrupt callbacks (timer-overflow = no more RPM input, motorcycle stopped?)
h2go_rpm_pulse_info_t h2go_rpm_info;			//<-- will hold the rpm results

uint32_t sctimer_capture_register_index_event1;
uint32_t sctimer_capture_register_index_event2;

// forward declarations for the interrupt callbacks
void SCT_CALLBACK_event0();
void SCT_CALLBACK_event1();

void h2go_rpm_counter_init()	{
	// this function will call ConfigTools pin setup for rpm-measurement
    INPUTMUX_Init( (INPUTMUX_Type *) INPUTMUX_BASE);						//<---- ADDED BY SG, the ConfigTools did not do this and it is needed
	BOARD_H2GO_INIT_RPM_PINS();			//<--- setup the input pin to the SCTIMER (as configured by ConfigTools)

	// we do not use the ConfigTools setup because they do not work properly!!
	//BOARD_H2GO_Init_RPM_Peripherals();

	const sctimer_config_t SCT0_initConfig = {
	  .enableCounterUnify = true,
	  .clockMode = kSCTIMER_System_ClockMode,
	  .clockSelect = kSCTIMER_Clock_On_Rise_Input_0,
	  .enableBidirection_l = false,
	  .enableBidirection_h = false,
	  .prescale_l = 180U,		//<--- with 18 MHz clock input, this produces a 100 kHz tick-rate for the SCTIMER
	  .prescale_h = 0U,
	  .outInitState = 0U,
	  .inputsync = 0b1111		//<--- SIMON painstakingly found out that this is required for the input capture events not to be double-triggered
	};
	uint32_t SCT0_event[3];	// SCTIMER will have 3 events configured

	// INIT the SCTIMER peripheral
	SCTIMER_Init(SCT0_PERIPHERAL, &SCT0_initConfig);

	// CREATE EVENT 0 - this event will fire if the counter runs too-long (no more input to the PWM register, motorcycle stopped, etc)
	uint8_t current_event = 0;
	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_MatchEventOnly, H2GO_RPM_TIMEOUT_100KHZ_COUNTS, kSCTIMER_Out_0, kSCTIMER_Counter_L, &SCT0_event[current_event]);
	// the above API function did not actually properly set MATCH register (as of SDK 2.7.0). is this a bug?? In any case, set manually next (which works)...
	SCT0_PERIPHERAL->MATCH[0] = H2GO_RPM_TIMEOUT_100KHZ_COUNTS;
	SCT0_PERIPHERAL->MATCHREL[0] = H2GO_RPM_TIMEOUT_100KHZ_COUNTS;
	// end api-bug workaround
	SCTIMER_SetCallback(SCT0_PERIPHERAL, SCT_CALLBACK_event0, current_event);				//<---- Register Interrupt/callback function: trigger when input timeout
	SCTIMER_SetupCounterLimitAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);

	// CREATE EVENT 1 - falling-edge, reset the timer and capture the timer-value
	current_event++;
	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_InputFallEvent, 0, kSCTIMER_Input_0, kSCTIMER_Counter_L, &SCT0_event[current_event]);
	SCTIMER_SetupCaptureAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, &sctimer_capture_register_index_event1, SCT0_event[current_event]);	//<-- capture on this event
	SCTIMER_SetCallback(SCT0_PERIPHERAL, SCT_CALLBACK_event1, current_event);				//<---- Register Interrupt/callback function: trigger when rep-rate ready
	SCTIMER_SetupCounterLimitAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);

	// CREATE EVENT 2 - rising-edge,
	current_event++;
	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_InputRiseEvent, 0, kSCTIMER_Input_0, kSCTIMER_Counter_L, &SCT0_event[current_event]);
	SCTIMER_SetupCaptureAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, &sctimer_capture_register_index_event2, SCT0_event[current_event]);

	// INTERRUPTS
	SCTIMER_EnableInterrupts(SCT0_PERIPHERAL, kSCTIMER_Event0InterruptEnable );	//<---- EVENT0: INPUT HAS TIMED-OUT (NO INPUT / MOTORCYCLE OFF?)
	SCTIMER_EnableInterrupts(SCT0_PERIPHERAL, kSCTIMER_Event1InterruptEnable );	//<---- EVENT1: INPUT FALLING-EDGE (TIMER RESULT READY)

	/* Interrupt vector SCT0_IRQn priority settings in the NVIC */
	// don't call, priority seems to be all the same initially, and works okya
	//NVIC_SetPriority(SCT0_IRQN, SCT0_IRQ_PRIORITY);

	/* Enable interrupt SCT0_IRQn request in the NVIC */
	EnableIRQ(SCT0_IRQN);

	/* START THE TIMER-PERIPHERAL */
	SCTIMER_StartTimer(SCT0_PERIPHERAL, kSCTIMER_Counter_L);

	// rpm-measurement is now running autonomously, check callback flags and results
}

void SCT_CALLBACK_event0()	{
	// overflow/too slow/no input

	h2go_rpm_overflow = true;
}

void SCT_CALLBACK_event1()	{
	// new result available

	// update with new result only if done processing the last one
	if(h2go_rpm_callback_ready==false)	{
		// place the appropriate sctimer capture values
		h2go_rpm_info.counts_repetitionRate = SCT0_PERIPHERAL->CAP[sctimer_capture_register_index_event1];
		h2go_rpm_info.counts_pulseWidth = SCT0_PERIPHERAL->CAP[sctimer_capture_register_index_event2];

		h2go_rpm_callback_ready = true;


		// catch-misbehaving sctimer with 10Hz input (this hung me up for 3-4 days!!!! it was the INSYNC bits in the sctimer config register)
		//if(rpminfo.counts_repetitionRate>10000)
		//	GPIO_PortClear(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);
	}
}
