/*
 * oled.h
 *
 *  Created on: Mar 16, 2020
 *      Author: sghionea
 */

#ifndef H2GO_DISPLAY_H_
#define H2GO_DISPLAY_H_

#include <stc3115_Driver.h>
#include <stdbool.h>
#include <stdint.h>
#include <u8g2/u8g2.h>
#include "../h2go.h"

extern u8g2_t u8g2;		// defined in display.c, allows direct display graphics from elsewhere

void disp_init(void);

void disp_screen_blank(void);
void disp_screen_logo(void);
void disp_screen_allwhite(void);

void disp_screen_main(
		h2go_service_mode service_mode,
		h2go_display_mode display_mode,
		uint8_t battery_soc,
		bool vbus_state,
		uint32_t rpm,
		uint32_t service_time_seconds,
		uint16_t battery_millivolts
);
void disp_screen_battery(uint8_t);

void disp_screen_rpmUTest(uint32_t, uint32_t);
void disp_screen_nvstorageUTest(uint32_t, char * , uint8_t);
void disp_screen_st3xaUTest(int32_t*, int32_t* );
void disp_screen_buttonUTest(uint8_t*, bool);
void disp_screen_string(const char*);
void disp_screen_printf(const char*, int32_t*);
void disp_screen_stc3115UTest(STC3115_BatteryData_TypeDef*);

void disp_sleep();
void disp_unsleep();

// custom low-level routine for fast-frame-buffer transmission to OLED
void h2go_faster_u8g2_spi_send_buffer(u8g2_t* u8g2);	// <-- defined in u8x8cb.c


#endif /* H2GO_DISPLAY_H_ */
