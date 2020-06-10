/*
 * oled.c
 *
 *  Created on: Mar 16, 2020
 *      Author: sghionea
 */

#include "../u8g2/u8g2.h"
#include "h2go.h"
#include <stdlib.h>	//<-- for iota string conversion
#include "display.h"

/* external functions defined in u8x8cb.c which are the "glue" to use the u8g2 graphics library */
#ifdef BOARD_OLED_I2C
uint8_t u8x8_gpio_and_delay_h2go(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr);
uint8_t u8x8_byte_i2c_h2go(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr);
#endif
#ifdef BOARD_OLED_SPI
uint8_t u8x8_byte_LPC845_hw_spi(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr);
uint8_t u8x8_gpio_and_delay_spi(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr);
#endif

#define H2GO_DISPLAY_NO_PAGING

u8g2_t u8g2;

void disp_init()	{
	/* setup display */

	// i2c should have already been initialized much earlier, by the MCUXpresso config tools

	// the init functions defines which display routines from u8g2 to use
	// see: https://github.com/olikraus/u8g2/wiki/u8g2setupcpp#ssd1306-128x64_noname
#ifdef BOARD_OLED_I2C
	u8g2_Setup_ssd1306_i2c_128x64_noname_2(&u8g2, U8G2_R0, u8x8_byte_i2c_h2go, u8x8_gpio_and_delay_h2go);
	u8g2_SetI2CAddress(&u8g2, 0x3d<<1);	//<-- the OLED breakout I have from adafruit, Stemma I2C 128x64 1.3" OLED, is 0x3D. Library needs it shifted to the left by 1`
#endif

#ifdef BOARD_OLED_SPI
	// 1/4 frame buffer (least ram)
	//u8g2_Setup_ssd1306_128x64_noname_1(&u8g2, U8G2_R2, u8x8_byte_LPC845_hw_spi, u8x8_gpio_and_delay_spi);

	// 1/2 frame buffer ()
	//u8g2_Setup_ssd1306_128x64_noname_2(&u8g2, U8G2_R2, u8x8_byte_LPC845_hw_spi, u8x8_gpio_and_delay_spi);

	// full frame buffer (most ram)
	u8g2_Setup_ssd1306_128x64_noname_f(&u8g2, U8G2_R2, u8x8_byte_LPC845_hw_spi, u8x8_gpio_and_delay_spi);
#endif
	u8g2_InitDisplay(&u8g2);
	u8g2_SetPowerSave(&u8g2, 0);
}

void timestr_leading_zero(char* string)	{
	uint8_t len = strlen(string);

	// modify string if length from itoa is less than 2
	if(len<2)	{
		string[1] = string[0];
		string[0] = '0';
		string[2] = 0;	// terminating null
		// C-string length is now 2
	}
}

void drawelement_battery_with_stats(uint8_t percentage, bool charging, uint16_t millivolts)	{
	const uint16_t batt_glyph_width = 20;
	const uint16_t batt_glyph_height = 9;

	const uint16_t batt_glyph_stem_width = batt_glyph_width/7;
	const uint16_t batt_glyph_stem_height = batt_glyph_height/2.5;

	const uint16_t batt_glyph_xtop = u8g2.width-batt_glyph_width-batt_glyph_stem_width-1;
	const uint16_t batt_glyph_ytop = 0;

	const uint16_t batt_body_width = batt_glyph_width - batt_glyph_stem_width;
	const uint8_t fill_level_gap = 2;

//	  char *buf = globals.largebuffer;
//	  const uint16_t buflen = sizeof(globals.largebuffer);
//	  const GFXfont * fontsmall = &FreeSans9pt7b;
//	  const GFXfont * fontsmallest = &arialn7pt7b;
//	  int16_t tbx1, tby1; uint16_t tbw1, tbh1; // boundary box window

	// top / bottom outlines
	u8g2_DrawLine(&u8g2, batt_glyph_xtop /*x1*/, batt_glyph_ytop /*y1*/, batt_glyph_xtop + batt_body_width /*x2*/, batt_glyph_ytop /*y2*/);
	u8g2_DrawLine(&u8g2, batt_glyph_xtop /*x1*/, batt_glyph_ytop + batt_glyph_height /*y1*/, batt_glyph_xtop + batt_body_width /*x2*/, batt_glyph_ytop + batt_glyph_height /*y2*/);

	// left outline
	u8g2_DrawLine(&u8g2, batt_glyph_xtop /*x1*/, batt_glyph_ytop /*y1*/, batt_glyph_xtop /*x2*/, batt_glyph_ytop + batt_glyph_height /*y2*/);

	// batt stem - extents
	u8g2_DrawLine(&u8g2,
	  /*x1*/ batt_glyph_xtop + batt_glyph_width,
	  /*y1*/ batt_glyph_ytop + (batt_glyph_height/2) - (batt_glyph_stem_height/2),
	  /*x2*/ batt_glyph_xtop + batt_glyph_width,
	  /*y2*/ batt_glyph_ytop + (batt_glyph_height/2) - (batt_glyph_stem_height/2) + batt_glyph_stem_height
	);

	// batt stem - connecting joints
	// --vertical
	u8g2_DrawLine(&u8g2,
	  /*x1*/ batt_glyph_xtop + batt_body_width,
	  /*y1*/ batt_glyph_ytop + (batt_glyph_height/2) - (batt_glyph_stem_height/2),
	  /*x2*/ batt_glyph_xtop + batt_body_width,
	  /*y2*/ batt_glyph_ytop
	);
	u8g2_DrawLine(&u8g2,
	  /*x1*/ batt_glyph_xtop + batt_body_width,
	  /*y1*/ batt_glyph_ytop + (batt_glyph_height/2) - (batt_glyph_stem_height/2) + batt_glyph_stem_height,
	  /*x2*/ batt_glyph_xtop + batt_body_width,
	  /*y2*/ batt_glyph_ytop + batt_glyph_height
	);
	// --horizontals
	u8g2_DrawLine(&u8g2,
	  /*x1*/ batt_glyph_xtop + batt_body_width,
	  /*y1*/ batt_glyph_ytop + (batt_glyph_height/2) - (batt_glyph_stem_height/2) + batt_glyph_stem_height,
	  /*x2*/ batt_glyph_xtop + batt_glyph_width,
	  /*y2*/ batt_glyph_ytop + (batt_glyph_height/2) - (batt_glyph_stem_height/2) + batt_glyph_stem_height
	);
	u8g2_DrawLine(&u8g2,
	  /*x1*/ batt_glyph_xtop + batt_body_width,
	  /*y1*/ batt_glyph_ytop + (batt_glyph_height/2) - (batt_glyph_stem_height/2),
	  /*x2*/ batt_glyph_xtop + batt_glyph_width,
	  /*y2*/ batt_glyph_ytop + (batt_glyph_height/2) - (batt_glyph_stem_height/2)
	);

	// battery fill level
	if(!charging)	{

		// show soc level graphically as a filled bar
		uint8_t fill_level_width = (float) (batt_body_width - (fill_level_gap*2)) * (percentage/100.0);
		u8g2_DrawBox(&u8g2,
		  /*x*/ batt_glyph_xtop + fill_level_gap,
		  /*y*/ batt_glyph_ytop + fill_level_gap,
		  /*w*/ fill_level_width,
		  /*h*/ batt_glyph_height - fill_level_gap*2 + 1
		);

	}	else{

		// show a text "USB" inside the battery outline to indicate that device is charging right now
		u8g2_SetFontMode(&u8g2, 1);	// Transparent
		u8g2_SetFontDirection(&u8g2, 0);
		u8g2_SetFont(&u8g2, u8g2_font_5x8_tr);	// a tiny font, can only fit 3 letters in the battery symbol
		u8g2_DrawStr(&u8g2,
				/*x*/batt_glyph_xtop + fill_level_gap+1, /*y*/batt_glyph_ytop+batt_glyph_height-fill_level_gap,
				"USB"
		);

	}

	// show stats, if voltage>0
	char strout[16];
	if(millivolts>0){
		u8g2_SetFont(&u8g2, u8g2_font_5x8_tr);	// a tiny font

		itoa(percentage, strout, 10);
		u8g2_DrawStr(&u8g2,
				/*x*/batt_glyph_xtop, /*y*/batt_glyph_ytop+batt_glyph_height+10,
				strout
		);
		itoa(millivolts, strout, 10);
		u8g2_DrawStr(&u8g2,
				/*x*/batt_glyph_xtop, /*y*/batt_glyph_ytop+batt_glyph_height+20,
				strout
		);
	}

//	  // battery fill level
//	  const uint8_t fill_level_gap = 3;
//	  if(!globals.charging)  {
//	    // show fill level graphically
//	    uint8_t fill_level_width = (float) (batt_body_width - (fill_level_gap*2)) * (current_data_record->battSOC/100.0);
//	    display.fillRect(
//	      batt_glyph_xtop + fill_level_gap, batt_glyph_ytop + fill_level_gap,
//	      fill_level_width, batt_glyph_height - fill_level_gap*2 + 1,
//	      GxEPD_BLACK
//	    );
//	  } else{
//	    // show "chrg" that we are charging
//	    display.setFont(fontsmallest);
//	    strcpy(buf,"CHRG");
//	    display.getTextBounds(buf, 1, 1, &tbx1, &tby1, &tbw1, &tbh1);
//	    display.setCursor(batt_glyph_xtop + batt_glyph_width/2 - tbw1/2 - 3, batt_glyph_ytop + batt_glyph_height/2 + tbh1/2);
//	    display.print( buf );
//	  }



//	  // write text
//	  // snprintf( buf, buflen, "%.0f%% %.2fV",current_data_record->battSOC,  );
//	  // display.getTextBounds(buf, 1, 1, &tbx1, &tby1, &tbw1, &tbh1);
//	  // display.setCursor( arktek_xtop + arktek_width/2 - (tbw1/2) , arktek_ytop + arktek_bumper_height + arktek_midsection_height + arktek_bumper_height - fontsmall->yAdvance*2 - 7 );
//	  // display.print(buf);
//	  display.setFont(fontsmall);
//	  snprintf(buf,buflen,"% 2.0f%% %.2fV" , (float) current_data_record->battSOC, (((float) current_data_record->battV) + 170.0)/100);
//	  display.getTextBounds(buf, 1, 1, &tbx1, &tby1, &tbw1, &tbh1);
//	  //display.setCursor(batt_glyph_xtop + batt_glyph_width, batt_glyph_ytop + batt_glyph_height/2 + (tbh1/2));
//	  display.setCursor(batt_glyph_xtop + batt_glyph_width, batt_glyph_ytop + (tbh1));
//	  display.print( buf );
//	}
}

void drawelement_battery(uint8_t percentage, bool charging)	{
	drawelement_battery_with_stats(percentage,charging,0);
}

void disp_screen_blank()	{
	u8g2_ClearBuffer(&u8g2);
#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
	do
	{
	}	while( u8g2_NextPage(&u8g2) );
#else
	h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif

}

void disp_screen_logo(){
	u8g2_ClearBuffer(&u8g2);
#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
	do
	{
#endif
		// draw battery
		drawelement_battery(50, false);	//percentage

		// draw H2GO
	    u8g2_SetFontMode(&u8g2, 1);	// Transparent
	    u8g2_SetFontDirection(&u8g2, 0);
	    u8g2_SetFont(&u8g2, u8g2_font_inb24_mf);
	    u8g2_DrawStr(&u8g2, 0, 30, "H GO");
	    u8g2_DrawStr(&u8g2, 21, 40,"2");

	    // draw the 4 lines
	    u8g2_DrawHLine(&u8g2, 2+45, 35, 47);
	    u8g2_DrawHLine(&u8g2, 3+45, 36, 47);
	    u8g2_DrawVLine(&u8g2, 45+45, 32, 12);
	    u8g2_DrawVLine(&u8g2, 46+45, 33, 12);

	    // draw the little-text at bottom
	    u8g2_SetFont(&u8g2, u8g2_font_4x6_tr);
	    u8g2_DrawStr(&u8g2, 1,54,"Intellectual Ventures Laboratory");
#ifndef H2GO_DISPLAY_NO_PAGING
	} while( u8g2_NextPage(&u8g2) );
#else
	h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif
}


void disp_screen_allwhite()	{
	u8g2_ClearBuffer(&u8g2);
#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
	do
	{
#endif
		u8g2_DrawBox(&u8g2, 0, 0, 128, 64);
#ifndef H2GO_DISPLAY_NO_PAGING
	} while( u8g2_NextPage(&u8g2) );
#else
	h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif
}

void disp_screen_main(
		h2go_service_mode service_mode,
		h2go_display_mode display_mode,
		uint8_t battery_soc,
		bool vbus_state,
		uint32_t rpm,
		uint32_t service_time_seconds,
		uint16_t battery_millivolts
)	{
	char strout[32];
	uint8_t x;	//<-- helpers for drawing
	uint8_t y;	//<-- helpers for drawing

	// calculate hours, minutes, seconds elapsed for the h2go service
	uint32_t hours = (service_time_seconds/3600U);
	uint32_t mins = (uint32_t) ( (service_time_seconds / 60U) - (hours*60U ) );
	uint32_t secs = (uint32_t) ( service_time_seconds - (hours*3600U) - (mins * 60U) );


	u8g2_ClearBuffer(&u8g2);
#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
	do
	{
#endif

		// font reference/information:
		// https://github.com/olikraus/u8g2/wiki/u8g2reference#setfont
		// https://github.com/olikraus/u8g2/wiki/fntlistall

		u8g2_SetFontMode(&u8g2, 1);	// Transparent
		u8g2_SetFontDirection(&u8g2, 0);


		// DRAW BATTERY
		//drawelement_battery(battery_soc /* percentage 0-100 */ , vbus_state /* charging == TRUE */);
		drawelement_battery_with_stats(battery_soc /* percentage 0-100 */ , vbus_state /* charging == TRUE */, battery_millivolts);

		// DRAW SMALL-TEXT STATUS
		u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);
		x = 40;
		y = 10;
		switch(service_mode){
			case H2GO_SERVICE_MODE_READY:
				u8g2_DrawStr(&u8g2, x, y, "READY");
				break;
			case H2GO_SERVICE_MODE_RUNNING:
				u8g2_DrawStr(&u8g2, x, y, "RUNNING");
				break;
			case H2GO_SERVICE_MODE_PAUSED:
				u8g2_DrawStr(&u8g2, x, y, "-paused-");
				break;
			default:
				break;
		}

		// DRAW IMPORTANT TEXT INFORMATION IN MIDDLE
		u8g2_SetFont(&u8g2, u8g2_font_fur17_tr);
		y = 45;
		switch(display_mode){
			case H2GO_SCREEN_0_TIME:
				x = 0;

				itoa(hours, strout, 10);
				timestr_leading_zero(strout);
				u8g2_DrawStr(&u8g2, x  , y, strout);
				x+=30;
				u8g2_DrawStr(&u8g2, x, y-3, ":");
				x+=10;

				itoa(mins, strout, 10);
				timestr_leading_zero(strout);
				u8g2_DrawStr(&u8g2, x  , y, strout);
				x+=30;
				u8g2_DrawStr(&u8g2, x, y-3, ":");
				x+=10;

				itoa(secs, strout, 10);
				timestr_leading_zero(strout);
				u8g2_DrawStr(&u8g2, x, 	y, strout);

//				// for debugging, draw seconds_of_service
//				u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);
//				x = 1;
//				y = 64;
//				itoa(service_time_seconds, strout, 10);
//				u8g2_DrawStr(&u8g2, x, 	y, strout);

				break;
			case H2GO_SCREEN_1_RPM:
				itoa(rpm, strout, 10);
				u8g2_DrawStr(&u8g2, 0+70, y, strout);
				u8g2_DrawStr(&u8g2, 0, y, "RPM");
				break;
			default:
				break;
		}


#ifndef H2GO_DISPLAY_NO_PAGING
	} while( u8g2_NextPage(&u8g2) );
#else
	h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif
}

void disp_screen_battery(uint8_t percent)	{
	u8g2_ClearBuffer(&u8g2);
#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
	do
	{
#endif
		drawelement_battery(percent,false);
#ifndef H2GO_DISPLAY_NO_PAGING
	} while( u8g2_NextPage(&u8g2) );
#else
	h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif
}

void disp_screen_rpmUTest(uint32_t rpm, uint32_t pulse){
	// coordinates for drawing things to screen
	uint8_t y;
	const uint8_t yi = 14;
	const uint8_t x1 = 0;
	const uint8_t x2 = 60;
	char strout[64];

	u8g2_ClearBuffer(&u8g2);
#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
#endif

	if ((rpm != 0) && (pulse != 0)) {
#ifndef H2GO_DISPLAY_NO_PAGING
		do
		{
#endif
			y = 14;

			// draw battery
			//drawelement_battery(50);	//percentage

			// draw H2GO
			u8g2_SetFontMode(&u8g2, 1);	// Transparent
			u8g2_SetFontDirection(&u8g2, 0);
			u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);

			u8g2_DrawStr(&u8g2, x1, y, "CRR :");
			itoa(rpm, strout, 10);
			u8g2_DrawStr(&u8g2, x2, y, strout);
			y+=yi;

			u8g2_DrawStr(&u8g2, x1, y, "CPW :");
			itoa(pulse, strout, 10);
			u8g2_DrawStr(&u8g2, x2, y, strout);
			y+=yi;

			u8g2_DrawStr(&u8g2, x1, y, "Hz  :");
			itoa((uint8_t) (H2GO_RPM_TIMEOUT_100KHZ_COUNTS/rpm), strout, 10);
			//sprintf(strout,"%.2f Hz",100000.0/rpminfo.counts_repetitionRate);
			u8g2_DrawStr(&u8g2, x2, y, strout);
			y+=yi;

			u8g2_DrawStr(&u8g2, x1, y, "RPM :");
			itoa((uint32_t) (60.0 * (H2GO_RPM_TIMEOUT_100KHZ_COUNTS/rpm)), strout, 10);
			u8g2_DrawStr(&u8g2, x2, y, strout);

#ifndef H2GO_DISPLAY_NO_PAGING
		} while( u8g2_NextPage(&u8g2) );
#else
		h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif
	} else {
#ifndef H2GO_DISPLAY_NO_PAGING
		do
		{
#endif
			y = 14;

			// draw H2GO
			u8g2_SetFontMode(&u8g2, 1);	// Transparent
			u8g2_SetFontDirection(&u8g2, 0);
			u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);

			u8g2_DrawStr(&u8g2, x1, y, "No RPM Input");
			y+=yi;
			u8g2_DrawStr(&u8g2, x1, y, "Motorcycle Off?");
#ifndef H2GO_DISPLAY_NO_PAGING
		} while( u8g2_NextPage(&u8g2) );
#else
		h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif
	}

}


void disp_screen_nvstorageUTest(uint32_t counterValue, char * lastHashCode, uint8_t lastMemSlotIdx)	{
	// coordinates for drawing things to screen
	uint8_t y;
	const uint8_t yi = 14;
	const uint8_t x1 = 0;
	const uint8_t x2 = 50;
	char strout[64];

	u8g2_ClearBuffer(&u8g2);
#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
	do
	{
#endif
		y = 14;

		// draw battery
		//drawelement_battery(50);	//percentage

		// draw H2GO
		u8g2_SetFontMode(&u8g2, 1);	// Transparent
		u8g2_SetFontDirection(&u8g2, 0);
		u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);

		u8g2_DrawStr(&u8g2, x1, y, "CNT : ");
		itoa(counterValue, strout, 10);
		u8g2_DrawStr(&u8g2, x2, y, strout);
		y+=yi;

		u8g2_DrawStr(&u8g2, x1, y, "HASH:");
		u8g2_DrawStr(&u8g2, x2, y, lastHashCode);
		y+=yi;

		u8g2_DrawStr(&u8g2, x1, y, "SLOT:");
		itoa(lastMemSlotIdx, strout, 10);
		u8g2_DrawStr(&u8g2, x2, y, strout);
		y+=yi;

#ifndef H2GO_DISPLAY_NO_PAGING
	} while( u8g2_NextPage(&u8g2) );
#else
	h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif

}

void disp_screen_st3xaUTest(int32_t* p_acceleration_mg, int32_t* p_temperature_degC)
{
	// coordinates for drawing things to screen
	uint8_t y;
	const uint8_t yi = 14;
	const uint8_t x1 = 0;
	const uint8_t x2 = 60;
	char strout[64];

	u8g2_ClearBuffer(&u8g2);
#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
	do
	{
#endif
		y = 14;

		// draw H2GO
		u8g2_SetFontMode(&u8g2, 1);	// Transparent
		u8g2_SetFontDirection(&u8g2, 0);
		u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);

		u8g2_DrawStr(&u8g2, x1, y, "x(mg):");
		itoa(*p_acceleration_mg, strout, 10);
		u8g2_DrawStr(&u8g2, x2, y, strout);
		y+=yi;

		u8g2_DrawStr(&u8g2, x1, y, "y(mg):");
		itoa(*(p_acceleration_mg+1), strout, 10);
		u8g2_DrawStr(&u8g2, x2, y, strout);
		y+=yi;

		u8g2_DrawStr(&u8g2, x1, y, "z(mg):");
		itoa(*(p_acceleration_mg+2), strout, 10);
		u8g2_DrawStr(&u8g2, x2, y, strout);
		y+=yi;

		u8g2_DrawStr(&u8g2, x1, y, "T(Celsius):");
		itoa(*p_temperature_degC, strout, 10);
		u8g2_DrawStr(&u8g2, x2+25, y, strout);

#ifndef H2GO_DISPLAY_NO_PAGING
	} while( u8g2_NextPage(&u8g2) );
#else
	h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif
}

void disp_screen_buttonUTest(uint8_t* sw_number, bool short_press)
{
	// coordinates for drawing things to screen
	uint8_t y;
	const uint8_t x1 = 0;
	const uint8_t x2 = 60;
	char strout[64];

	u8g2_ClearBuffer(&u8g2);
#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
	do
	{
#endif
		y = 14;

		u8g2_SetFontMode(&u8g2, 1);	// Transparent
		u8g2_SetFontDirection(&u8g2, 0);
		u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);
		if (short_press) {
			u8g2_DrawStr(&u8g2, x1, y, "short:");
		} else {
			u8g2_DrawStr(&u8g2, x1, y, "long :");
		}
		itoa(*sw_number, strout, 10);
		u8g2_DrawStr(&u8g2, x2, y, strout);

#ifndef H2GO_DISPLAY_NO_PAGING
	} while( u8g2_NextPage(&u8g2) );
#else
	h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif
}

void disp_screen_string(const char *str)
{
	// coordinates for drawing things to screen
	uint8_t y;
	const uint8_t x1 = 0;

	u8g2_ClearBuffer(&u8g2);
	//picture loop
	u8g2_FirstPage(&u8g2);

#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
	do
	{
#endif
		y = 14;

		u8g2_SetFontMode(&u8g2, 1);	// Transparent
		u8g2_SetFontDirection(&u8g2, 0);
		u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);
		u8g2_DrawStr(&u8g2, x1, y, str);

#ifndef H2GO_DISPLAY_NO_PAGING
	} while( u8g2_NextPage(&u8g2) );
#else
	h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif
}

void disp_screen_printf(const char *str, int32_t* number)
{
	// coordinates for drawing things to screen
	uint8_t y;
	const uint8_t x1 = 0;
	const uint8_t x2 = 60;
	char strout[64];

	u8g2_ClearBuffer(&u8g2);
#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
	do
	{
#endif
		y = 14;

		u8g2_SetFontMode(&u8g2, 1);	// Transparent
		u8g2_SetFontDirection(&u8g2, 0);
		u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);
		u8g2_DrawStr(&u8g2, x1, y, str);

		itoa(*number, strout, 10);
		u8g2_DrawStr(&u8g2, x2, y, strout);

#ifndef H2GO_DISPLAY_NO_PAGING
	} while( u8g2_NextPage(&u8g2) );
#else
	h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif
}

void disp_screen_stc3115UTest(STC3115_BatteryData_TypeDef* p_data)
{
	// coordinates for drawing things to screen
	uint8_t y;
	const uint8_t yi = 14;
	const uint8_t x1 = 0;
	const uint8_t x2 = 60;
	char strout[64];

	u8g2_ClearBuffer(&u8g2);
#ifndef H2GO_DISPLAY_NO_PAGING
	//picture loop
	u8g2_FirstPage(&u8g2);
	do
	{
#endif
		y = 14;

		// draw H2GO
		u8g2_SetFontMode(&u8g2, 1);	// Transparent
		u8g2_SetFontDirection(&u8g2, 0);
		u8g2_SetFont(&u8g2, u8g2_font_7x14_mr);

		u8g2_DrawStr(&u8g2, x1, y, "V(mV):");
		itoa(p_data->Voltage, strout, 10);
		u8g2_DrawStr(&u8g2, x2, y, strout);
		y+=yi;

		u8g2_DrawStr(&u8g2, x1, y, "I(mA):");
		itoa(p_data->Current, strout, 10);
		u8g2_DrawStr(&u8g2, x2, y, strout);
		y+=yi;

		u8g2_DrawStr(&u8g2, x1, y, "SoC(%):");
		itoa(p_data->HRSOC >> 9U, strout, 10);
		u8g2_DrawStr(&u8g2, x2, y, strout);
		y+=yi;

		u8g2_DrawStr(&u8g2, x1, y, "T(Celsius):");
		itoa(p_data->Temperature, strout, 10);
		u8g2_DrawStr(&u8g2, x2+25, y, strout);

#ifndef H2GO_DISPLAY_NO_PAGING
	} while( u8g2_NextPage(&u8g2) );
#else
	h2go_faster_u8g2_spi_send_buffer(&u8g2);
#endif
}

void disp_sleep()	{
	u8g2_SetPowerSave(&u8g2,1);
}

void disp_unsleep()	{
	u8g2_SetPowerSave(&u8g2,0);
}
