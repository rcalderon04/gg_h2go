/*
 * oled.h
 *
 *  Created on: Mar 16, 2020
 *      Author: sghionea
 */

#ifndef H2GO_DISPLAY_H_
#define H2GO_DISPLAY_H_

#include <stdint.h>
#include <stdbool.h>
#include "stc3115_Driver.h"

void disp_init(void);

void disp_screen_blank(void);
void disp_screen_logo(void);
void disp_screen_allwhite(void);

void disp_screen_main(void);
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


#endif /* H2GO_DISPLAY_H_ */
