/*
 * test_rpm_counter.c
 *
 *  Created on: Mar 20, 2020
 *      Author: sghionea
 */

#include "fsl_debug_console.h"
#include "fsl_sctimer.h"
#include "fsl_gpio.h"
#include "fsl_inputmux.h"
#include "pin_mux.h"
#include "peripherals.h"

#include <stdlib.h>
#include "systick_delay.h"

//#define PWM_FREQUENCY 10000 // PWM frequency in Hz
//#define PWM_RESOLUTION_NS 1000 // Timer resolution in ns
//#define PWM_MIN_DUTY_PERCENT 25 // Minimum allowed duty cycle in %
//#define PWM_MAX_DUTY_PERCENT 98 // Maximum allowed duty cycle in %
//#define SCT_PRESCALER (((SystemCoreClock / 1000u) * PWM_RESOLUTION_NS) / 1000000u - 1u)

//#define match_min_width ((10000000u * PWM_MIN_DUTY_PERCENT) / (PWM_FREQUENCY * PWM_RESOLUTION_NS))
//#define match_max_width ((10000000u * PWM_MAX_DUTY_PERCENT) / (PWM_FREQUENCY * PWM_RESOLUTION_NS))
//#define match_no_input ((10000000u * 300 ) / (PWM_FREQUENCY * PWM_RESOLUTION_NS))

#define match_no_input (100000000u)
//#define match_min_width (200u)
//#define match_max_width (9000000u)

uint8_t state0_capture_register;
uint8_t state1_capture_register;
uint32_t capture1;
uint32_t capture2;
uint32_t capture3;
uint32_t cap_width1;
uint32_t cap_width2;
uint32_t cap_period;
uint32_t cval;
uint8_t sct_state;



typedef struct	{
	uint32_t counts_pulseWidth;
	uint32_t counts_repetitionRate;
} rpm_pulse_info_t;
rpm_pulse_info_t rpminfo;

volatile bool rpm_callback_ready = false;
volatile bool rpm_overflow = false;


#include "../u8g2/u8g2.h"
extern u8g2_t u8g2;	// for oled


// forward declaration
void SCT_CALLBACK_state0();
void SCT_CALLBACK_state1();
void SCT_CALLBACK_event0();
void SCT_CALLBACK_event1();
void SCT_CALLBACK_event5();

void unit_test_rpm_counter_system()	{
	PRINTF("UNIT TEST: rpm counter....");

	// this function will call ConfigTools pin setup for rpm-measurement
    INPUTMUX_Init( (INPUTMUX_Type *) INPUTMUX_BASE);												//<---- ADDED BY SG
    //INPUTMUX_AttachSignal(INPUTMUX, 1U, kINPUTMUX_SctPin0ToSct0);
	BOARD_H2GO_INIT_RPM_PINS();

	// this function will call ConfigTools peripheral setup (for SCT) for rpm-measurement
	//BOARD_H2GO_Init_RPM_Peripherals();

	// stole the following code from configurator, and added CAPTURE-ACTIONS
	const sctimer_config_t SCT0_initConfig = {
	  .enableCounterUnify = true,
	  .clockMode = kSCTIMER_System_ClockMode,
	  .clockSelect = kSCTIMER_Clock_On_Rise_Input_0,
	  .enableBidirection_l = false,
	  .enableBidirection_h = false,
	  .prescale_l = 180U,
	  .prescale_h = 0U,
	  .outInitState = 0U,
	  .inputsync = (1 << 0) | (1 << 1) | (1 << 2) | (1 << 3)
	};
	uint32_t SCT0_event[6];

	SCTIMER_Init(SCT0_PERIPHERAL, &SCT0_initConfig);

	// CREATE EVENT 0
	uint8_t current_event = 0;
	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_MatchEventOnly, 100000U, kSCTIMER_Out_0, kSCTIMER_Counter_L, &SCT0_event[current_event]);
	SCT0_PERIPHERAL->MATCH[0] = 100000U;
	SCT0_PERIPHERAL->MATCHREL[0] = 100000U;
	//SCTIMER_SetupCounterStopAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);
	SCTIMER_SetupOutputClearAction(SCT0_PERIPHERAL, kSCTIMER_Out_0, SCT0_event[current_event]);
	SCTIMER_SetupOutputClearAction(SCT0_PERIPHERAL, kSCTIMER_Out_1, SCT0_event[current_event]);
	SCTIMER_SetupOutputClearAction(SCT0_PERIPHERAL, kSCTIMER_Out_2, SCT0_event[current_event]);
	SCTIMER_SetupOutputClearAction(SCT0_PERIPHERAL, kSCTIMER_Out_3, SCT0_event[current_event]);
	SCTIMER_SetCallback(SCT0_PERIPHERAL, SCT_CALLBACK_event0, current_event);				//<---- ADDED BY SG
	SCTIMER_SetupCounterLimitAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);

	// CREATE EVENT 1
	current_event++;
	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_InputFallEvent, 0, kSCTIMER_Input_0, kSCTIMER_Counter_L, &SCT0_event[current_event]);
	//SCTIMER_SetupCounterStartAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);
	SCTIMER_SetupOutputSetAction(SCT0_PERIPHERAL, kSCTIMER_Out_1, SCT0_event[current_event]);
	SCTIMER_SetupOutputSetAction(SCT0_PERIPHERAL, kSCTIMER_Out_3, SCT0_event[current_event]);
	SCTIMER_SetupCaptureAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, &cap_width1, SCT0_event[current_event]);
	SCTIMER_SetCallback(SCT0_PERIPHERAL, SCT_CALLBACK_event1, current_event);				//<---- ADDED BY SG
	SCTIMER_SetupCounterLimitAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);

	// CREATE EVENT 2
	current_event++;
	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_InputRiseEvent, 0, kSCTIMER_Input_0, kSCTIMER_Counter_L, &SCT0_event[current_event]);
	//SCTIMER_SetupCounterStartAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);
	//SCTIMER_SetupOutputSetAction(SCT0_PERIPHERAL, kSCTIMER_Out_1, SCT0_event[current_event]);
	//SCTIMER_SetupOutputSetAction(SCT0_PERIPHERAL, kSCTIMER_Out_3, SCT0_event[current_event]);
	SCTIMER_SetupCaptureAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, &cap_width2, SCT0_event[current_event]);
	//SCTIMER_SetCallback(SCT0_PERIPHERAL, SCT_CALLBACK_event1, current_event);				//<---- ADDED BY SG
	//SCTIMER_SetupCounterLimitAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);

	// CREATE EVENT 3
	current_event++;
	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_InputLowEvent, 0, kSCTIMER_Input_0, kSCTIMER_Counter_L, &SCT0_event[current_event]);
	//SCTIMER_SetupCounterLimitAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);
	//SCTIMER_SetupCounterStartAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);
	SCTIMER_SetupOutputSetAction(SCT0_PERIPHERAL, kSCTIMER_Out_2, SCT0_event[current_event]);	// <--- DEBUG OUTPUT (YLW WIRE / SCOPE MAGENTA)
	//SCTIMER_SetupOutputSetAction(SCT0_PERIPHERAL, kSCTIMER_Out_1, SCT0_event[current_event]);
	//SCTIMER_SetupOutputSetAction(SCT0_PERIPHERAL, kSCTIMER_Out_3, SCT0_event[current_event]);
	//SCTIMER_SetupCaptureAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, &cap_width1, SCT0_event[current_event]);
	//SCTIMER_SetCallback(SCT0_PERIPHERAL, SCT_CALLBACK_event1, current_event);				//<---- ADDED BY SG

	// CREATE EVENT 4
	current_event++;
	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_InputHighEvent, 0, kSCTIMER_Input_0, kSCTIMER_Counter_L, &SCT0_event[current_event]);
	//SCTIMER_SetupCounterLimitAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);
	//SCTIMER_SetupCounterStartAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[current_event]);
	SCTIMER_SetupOutputClearAction(SCT0_PERIPHERAL, kSCTIMER_Out_2, SCT0_event[current_event]);		// <--- DEBUG OUTPUT (YLW WIRE / SCOPE MAGENTA)
	//SCTIMER_SetupOutputSetAction(SCT0_PERIPHERAL, kSCTIMER_Out_1, SCT0_event[current_event]);
	//SCTIMER_SetupOutputSetAction(SCT0_PERIPHERAL, kSCTIMER_Out_3, SCT0_event[current_event]);
	//SCTIMER_SetupCaptureAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, &cap_width1, SCT0_event[current_event]);
	//SCTIMER_SetCallback(SCT0_PERIPHERAL, SCT_CALLBACK_event1, current_event);				//<---- ADDED BY SG

	// INTERRUPTS
	SCTIMER_EnableInterrupts(SCT0_PERIPHERAL, kSCTIMER_Event0InterruptEnable );	//<---- ADDED BY SG
	SCTIMER_EnableInterrupts(SCT0_PERIPHERAL, kSCTIMER_Event1InterruptEnable );	//<---- ADDED BY SG

//	/* Initialization of state 0 */
//	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_MatchEventOnly, match_no_input, kSCTIMER_Out_0, kSCTIMER_Counter_L, &SCT0_event[0]);
//	SCTIMER_SetupCounterLimitAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[0]);
//	SCTIMER_SetupOutputClearAction(SCT0_PERIPHERAL, kSCTIMER_Out_0, SCT0_event[0]);
//	SCTIMER_SetupOutputClearAction(SCT0_PERIPHERAL, kSCTIMER_Out_1, SCT0_event[0]);
//	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_InputRiseEvent, 0, kSCTIMER_Input_0, kSCTIMER_Counter_L, &SCT0_event[1]);
//	SCTIMER_SetupCounterLimitAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[1]);
//	SCTIMER_SetupOutputSetAction(SCT0_PERIPHERAL, kSCTIMER_Out_1, SCT0_event[1]);
//	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_MatchEventOnly, match_min_width, kSCTIMER_Out_0, kSCTIMER_Counter_L, &SCT0_event[2]);
//	SCTIMER_SetupNextStateAction(SCT0_PERIPHERAL, 1, SCT0_event[2]);
//	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_InputFallEvent, 0, kSCTIMER_Input_0, kSCTIMER_Counter_L, &SCT0_event[5]);
//	SCTIMER_SetupOutputClearAction(SCT0_PERIPHERAL, kSCTIMER_Out_0, SCT0_event[5]);
//	SCTIMER_IncreaseState(SCT0_PERIPHERAL);
//	/* Initialization of state 1 */
//	SCTIMER_ScheduleEvent(SCT0_PERIPHERAL, SCT0_event[0]);
//	SCTIMER_ScheduleEvent(SCT0_PERIPHERAL, SCT0_event[1]);
//	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_InputFallEvent, match_max_width, kSCTIMER_Input_0, kSCTIMER_Counter_L, &SCT0_event[3]);
//	SCTIMER_SetupNextStateAction(SCT0_PERIPHERAL, 0, SCT0_event[3]);
//	SCTIMER_SetupOutputSetAction(SCT0_PERIPHERAL, kSCTIMER_Out_0, SCT0_event[3]);
//	SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_MatchEventOnly, match_max_width, kSCTIMER_Out_0, kSCTIMER_Counter_L, &SCT0_event[4]);
//	SCTIMER_SetupNextStateAction(SCT0_PERIPHERAL, 0, SCT0_event[4]);
//
//	SCTIMER_SetCallback(SCT0_PERIPHERAL, SCT_CALLBACK_event0, 0);				//<---- ADDED BY SG
//	SCTIMER_SetCallback(SCT0_PERIPHERAL, SCT_CALLBACK_event5, 5);				//<---- ADDED BY SG
//
//	SCTIMER_SetupCaptureAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, &cap_period, SCT0_event[1]);			//<---- ADDED BY SG
//	SCTIMER_SetupCaptureAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, &cap_width1, SCT0_event[3]);			//<---- ADDED BY SG
//	SCTIMER_SetupCaptureAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, &cap_width2, SCT0_event[5]);			//<---- ADDED BY SG

	/* Interrupt vector SCT0_IRQn priority settings in the NVIC */
	NVIC_SetPriority(SCT0_IRQN, SCT0_IRQ_PRIORITY);
	/* Enable interrupt SCT0_IRQn request in the NVIC */
	EnableIRQ(SCT0_IRQN);

	/* START THE TIMER-PERIPHERAL */
	SCTIMER_StartTimer(SCT0_PERIPHERAL, kSCTIMER_Counter_L);

//	  SCTIMER_Init(SCT0_PERIPHERAL, &SCT0_initConfig);
//	  /* Initialization of state 0 */
//	  SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_InputRiseEvent, 0, kSCTIMER_Input_0, kSCTIMER_Counter_L, &SCT0_event[0]);
//	  SCTIMER_SetupCaptureAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, &capture1, SCT0_event[0]);			//<---- ADDED BY SG
//	  SCTIMER_SetupNextStateAction(SCT0_PERIPHERAL, 1, SCT0_event[0]);
//	  SCTIMER_IncreaseState(SCT0_PERIPHERAL);
//	  /* Initialization of state 1 */
//	  SCTIMER_CreateAndScheduleEvent(SCT0_PERIPHERAL, kSCTIMER_InputFallEvent, 0, kSCTIMER_Input_0, kSCTIMER_Counter_L, &SCT0_event[1]);
//	  SCTIMER_SetupCaptureAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, &capture2, SCT0_event[1]);			//<---- ADDED BY SG
//	  SCTIMER_SetupCounterLimitAction(SCT0_PERIPHERAL, kSCTIMER_Counter_L, SCT0_event[1]);
//	  SCTIMER_SetupNextStateAction(SCT0_PERIPHERAL, 0, SCT0_event[1]);
//	  /* Interrupt vector SCT0_IRQn priority settings in the NVIC */
//	  NVIC_SetPriority(SCT0_IRQN, 1);
//	  /* Enable interrupt SCT0_IRQn request in the NVIC */
//	  EnableIRQ(SCT0_IRQN);
//	  SCTIMER_EnableInterrupts(SCT0_PERIPHERAL, kSCTIMER_Event1InterruptEnable );	//<---- ADDED BY SG
//	  //SCTIMER_EnableInterrupts(SCT0_PERIPHERAL, kSCTIMER_Event0InterruptEnable  | kSCTIMER_Event1InterruptEnable );	//<---- ADDED BY SG
//	  //SCTIMER_SetCallback(SCT0_PERIPHERAL, SCT_CALLBACK_state0, 0);			//<---- ADDED BY SG
//	  SCTIMER_SetCallback(SCT0_PERIPHERAL, SCT_CALLBACK_state1, 1);				//<---- ADDED BY SG
//	  rpm_callback_ready = false;
//	  SCTIMER_StartTimer(SCT0_PERIPHERAL, kSCTIMER_Counter_L);




//	SCT0_PERIPHERAL->CONFIG         |= (1 << 0) | (1 << 17);      // unified, auto limit
//	SCT0_PERIPHERAL->CTRL_U         |= (SCT_PRESCALER << 5);      // set pre-scaler
//
//	SCT0_PERIPHERAL->REGMODE_L      = 0x00000018;                 // 3x MATCH, 2x CAPTURE used
//
//    SCT0_PERIPHERAL->MATCH[0].U     = match_max_width;            // match_max_width
//    SCT0_PERIPHERAL->MATCHREL[0].U  = match_max_width;
//    SCT0_PERIPHERAL->MATCH[1].U     = match_min_width;            // match_min_width
//    SCT0_PERIPHERAL->MATCHREL[1].U  = match_min_width;
//    SCT0_PERIPHERAL->MATCH[2].U     = match_no_input;             // match_no_input
//    SCT0_PERIPHERAL->MATCHREL[2].U  = match_no_input;
//
//    SCT0_PERIPHERAL->EVENT[0].STATE = 0xFFFFFFFF;                 // event 0 happens in all states
//    SCT0_PERIPHERAL->EVENT[0].CTRL  = (2 << 0)  | (1 << 12);      // related to match_no_input only
//
//    SCT0_PERIPHERAL->EVENT[1].STATE = 0xFFFFFFFF;                 // event 1 happens in all states
//    SCT0_PERIPHERAL->EVENT[1].CTRL  = (1 << 10) | (2 << 12);      // IN_0 rising edge condition only
//
//    SCT0_PERIPHERAL->EVENT[2].STATE = (1 << 0);                   // event 2 happens in state 0
//    SCT0_PERIPHERAL->EVENT[2].CTRL  = (1 << 0)  |                 // related to match_min_width
//                               (1 << 12) |                 // match condition only
//                               (1 << 14) |                 // STATEV is loaded into state
//                               (1 << 15);                  // new state is 1
//
//    SCT0_PERIPHERAL->EVENT[3].STATE = (1 << 1);                   // event 3 happens in state 1
//    SCT0_PERIPHERAL->EVENT[3].CTRL  = (2 << 10) |                 // IN_0 falling edge
//                               (2 << 12) |                 // IO condition only
//                               (1 << 14) |                 // STATEV is loaded into state
//                               (0 << 15);                  // new state is 0
//
//    SCT0_PERIPHERAL->EVENT[4].STATE = (1 << 1);                   // event 4 happens in state 1
//    SCT0_PERIPHERAL->EVENT[4].CTRL  = (0 << 0)  |                 // related to match_max_width
//                               (1 << 12) |                 // match condition only
//                               (1 << 14) |                 // STATEV is loaded into state
//                               (0 << 15);                  // new state is 0
//
//    SCT0_PERIPHERAL->EVENT[5].STATE = (1 << 0);                   // event 5 happens in state 0
//    SCT0_PERIPHERAL->EVENT[5].CTRL  = (2 << 10) | (2 << 12);      // IN_0 falling edge condition only
//
//    SCT0_PERIPHERAL->CAPCTRL[3].U   = (1 << 1);                   // event 1 is causing capture 3
//    SCT0_PERIPHERAL->CAPCTRL[4].U   = (1 << 3) | (1 << 5);        // event 3 and 5 cause capture 4
//
//    SCT0_PERIPHERAL->OUT[0].SET     = (1 << 1);                   // event 1 set   OUT0 (no timeout)
//    SCT0_PERIPHERAL->OUT[0].CLR     = (1 << 0);                   // event 0 clear OUT0 (timeout)
//    SCT0_PERIPHERAL->OUT[1].SET     = (1 << 3);                   // event 3 set   OUT1 (no width error)
//    SCT0_PERIPHERAL->OUT[1].CLR     = (1 << 0) | (1 << 5);        // event 0 and 5 clear OUT1 (width error)
//    SCT0_PERIPHERAL->OUTPUT        |= 3;                          // default set OUT0 and OUT1
//
//    SCT0_PERIPHERAL->LIMIT_L        = (1 << 0) | (1 << 1);        // event 0 and 1 limit the timer
//    SCT0_PERIPHERAL->EVEN           = (1 << 0) | (1 << 5);        // event 0 and 5 generate an irq
//
//    NVIC_EnableIRQ(SCT0_IRQN);                           // enable SCT interrupt
//
//    SCT0_PERIPHERAL->CTRL_U        &= ~(1 << 2);                  // start timer




	char strout[64];
	//GPIO_PortSet(GPIO, BOARD_INITLEDSPINS_LED_BLUE_PORT, 1u << BOARD_INITLEDSPINS_LED_BLUE_PIN);
	//while(1){rpm_callback_ready=false;};
	while(1)	{

		uint8_t y;
		const uint8_t yi = 14;
		const uint8_t x1 = 0;
		const uint8_t x2 = 60;


		//GPIO_PortSet(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);
		//SysTick_Delay_Milliseconds(2000);
		//GPIO_PortClear(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);

		//cval = SCT0_PERIPHERAL->COUNT;
		//sct_state = SCT0_PERIPHERAL->STATE;
		//capture1 = SCT0_PERIPHERAL->CAP[0];
		//capture2 = SCT0_PERIPHERAL->CAP[1];

		// idle-loop until callback ready
		SysTick_Delay_Milliseconds(1000);

		if(rpm_overflow)	{
			GPIO_PortClear(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);

			u8g2_ClearBuffer(&u8g2);
			//picture loop
			u8g2_FirstPage(&u8g2);
			do
			{
				y = 14;

				// draw H2GO
				u8g2_SetFontMode(&u8g2, 1);	// Transparent
				u8g2_SetFontDirection(&u8g2, 0);
				u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);

				u8g2_DrawStr(&u8g2, x1, y, "No RPM Input");
			} while( u8g2_NextPage(&u8g2) );

			rpm_overflow = false;
			rpm_callback_ready = false;

		}	else if(rpm_callback_ready)	{

			GPIO_PortClear(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);

			u8g2_ClearBuffer(&u8g2);
			//picture loop
			u8g2_FirstPage(&u8g2);
			do
			{
				y = 14;

				// draw battery
				//drawelement_battery(50);	//percentage

				// draw H2GO
				u8g2_SetFontMode(&u8g2, 1);	// Transparent
				u8g2_SetFontDirection(&u8g2, 0);
				u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);

	//		    u8g2_DrawStr(&u8g2, x1, y, "CVAL:");
	//		    itoa(cval, strout, 10);
	//		    u8g2_DrawStr(&u8g2, x2, y, strout);
	//		    y+=yi;
	//
	//		    u8g2_DrawStr(&u8g2, x1, y, "CAP1:");
	//		    itoa(capture1, strout, 10);
	//		    u8g2_DrawStr(&u8g2, x2, y, strout);
	//		    y+=yi;
	//
	//		    u8g2_DrawStr(&u8g2, x1, y, "CAP2:");
	//		    itoa(capture2, strout, 10);
	//		    u8g2_DrawStr(&u8g2, x2, y, strout);
	//		    y+=yi;
	//
	//		    u8g2_DrawStr(&u8g2, x1, y, "STAT:");
	//		    itoa(sct_state, strout, 10);
	//		    u8g2_DrawStr(&u8g2, x2, y, strout);

//				u8g2_DrawStr(&u8g2, x1, y, "CPW :");
//				itoa(rpminfo.counts_pulseWidth, strout, 10);
//				u8g2_DrawStr(&u8g2, x2, y, strout);
//				y+=yi;

				u8g2_DrawStr(&u8g2, x1, y, "CRR :");
				itoa(rpminfo.counts_repetitionRate, strout, 10);
				u8g2_DrawStr(&u8g2, x2, y, strout);
				y+=yi;

				u8g2_DrawStr(&u8g2, x1, y, "CPW :");
				itoa(rpminfo.counts_pulseWidth, strout, 10);
				u8g2_DrawStr(&u8g2, x2, y, strout);
				y+=yi;

				u8g2_DrawStr(&u8g2, x1, y, "mHz :");
				//itoa(, strout, 10);
				sprintf(strout,"%.2f Hz",100000.0/rpminfo.counts_repetitionRate);
				u8g2_DrawStr(&u8g2, x2, y, strout);
				y+=yi;

				u8g2_DrawStr(&u8g2, x1, y, "RPM :");
				itoa((uint32_t) (60.0 * (100000.0/rpminfo.counts_repetitionRate)), strout, 10);
				//sprintf(strout,"%d RPM",rpminfo.counts_repetitionRate/100000.0);
				u8g2_DrawStr(&u8g2, x2, y, strout);
				//y+=yi;

				//y+=yi;
			} while( u8g2_NextPage(&u8g2) );

			rpm_callback_ready = false;
		}

		GPIO_PortSet(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);
		//GPIO_PortClear(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);
	}
}

void SCT_CALLBACK_event0()	{
	//GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);

	// overflow/too slow/no input

	rpm_overflow = true;
}

void SCT_CALLBACK_event1()	{
	//GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);

	// new result available

	// update only if done processing the last one
	if(rpm_callback_ready==false)	{
		rpm_callback_ready = true;

		//rpminfo.counts_pulseWidth = SCT0_PERIPHERAL->CAP[0];
		rpminfo.counts_repetitionRate = SCT0_PERIPHERAL->CAP[cap_width1];
		rpminfo.counts_pulseWidth = SCT0_PERIPHERAL->CAP[cap_width2];

		if(rpminfo.counts_repetitionRate>10000)
			GPIO_PortClear(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);
	}
}

void SCT_CALLBACK_event5()	{
	//GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);
}

///* SCT0_IRQn interrupt handler */
//void SCT0_IRQHANDLER(void) {
//  /*  Place your code here */
//	//GPIO_PortToggle(GPIO, BOARD_INITLEDSPINS_LED_GREEN_PORT, 1u << BOARD_INITLEDSPINS_LED_GREEN_PIN);
//
//	// call the NXP driver's handler
//	SCTIMER_EventHandleIRQ(SCT0_PERIPHERAL); 				//<---- ADDED BY SG
//}
