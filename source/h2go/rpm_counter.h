/*
 * rpm_counter.h
 *
 *  Created on: Mar 26, 2020
 *      Author: sghionea
 */

#ifndef H2GO_RPM_COUNTER_H_
#define H2GO_RPM_COUNTER_H_

//#define H2GO_RPM_TIMEOUT_COUNTS	H2GO_RPM_TIMEOUT_100KHZ_COUNTS
#define H2GO_RPM_TIMEOUT_COUNTS	H2GO_RPM_TIMEOUT_4MHZ_COUNTS


typedef struct	{
	uint32_t counts_pulseWidth;
	uint32_t counts_repetitionRate;
} h2go_rpm_pulse_info_t;

void h2go_rpm_counter_init();
bool SCT_readRPM(h2go_rpm_pulse_info_t* );
bool SCT_newRPMready();

#endif /* H2GO_RPM_COUNTER_H_ */
