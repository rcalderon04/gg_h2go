/*
 * rpm_counter.h
 *
 *  Created on: Mar 26, 2020
 *      Author: sghionea
 */

#ifndef H2GO_RPM_COUNTER_H_
#define H2GO_RPM_COUNTER_H_

typedef struct	{
	uint32_t counts_pulseWidth;
	uint32_t counts_repetitionRate;
} h2go_rpm_pulse_info_t;

extern volatile bool h2go_rpm_callback_ready;
extern volatile bool h2go_rpm_overflow;
extern h2go_rpm_pulse_info_t h2go_rpm_info;

void h2go_rpm_counter_init();

#endif /* H2GO_RPM_COUNTER_H_ */
