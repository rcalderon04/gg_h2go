#include <h2go/display.h>
#include "LPC845.h"
#include "../u8g2/u8g2.h"
#include "fsl_debug_console.h"
#include "systick_delay.h"

///* external functions defined in u8x8cb.c which are the "glue" to use the u8g2 graphics library */
//uint8_t u8x8_gpio_and_delay_h2go(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr);
//uint8_t u8x8_byte_i2c_h2go(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr);
//
//u8g2_t u8g2;


void draw_logo(u8g2_t *u8g2)
{
	// draw H2GO
    u8g2_SetFontMode(u8g2, 1);	// Transparent
    u8g2_SetFontDirection(u8g2, 0);
    u8g2_SetFont(u8g2, u8g2_font_inb24_mf);
    u8g2_DrawStr(u8g2, 0, 30, "H GO");
    u8g2_DrawStr(u8g2, 21, 40,"2");

    // draw the 4 lines
    u8g2_DrawHLine(u8g2, 2+45, 35, 47);
    u8g2_DrawHLine(u8g2, 3+45, 36, 47);
    u8g2_DrawVLine(u8g2, 45+45, 32, 12);
    u8g2_DrawVLine(u8g2, 46+45, 33, 12);

    // draw the little-text at bottom
    u8g2_SetFont(u8g2, u8g2_font_4x6_tr);
    u8g2_DrawStr(u8g2, 1,54,"Intellectual Ventures Laboratory");
}

void draw_full(u8g2_t *u8g2)
{
	u8g2_DrawBox(u8g2, 0, 0, 128, 64);
}

void unit_test_oled()	{
	PRINTF("UNIT TEST: oled....");

//	/* setup display */
//	// the init functions defines which display routines from u8g2 to use
//	// see: https://github.com/olikraus/u8g2/wiki/u8g2setupcpp#ssd1306-128x64_noname
//	//
//	// u8g2_Setup_ssd1306_i2c_128x64_noname_2
//	u8g2_Setup_ssd1306_i2c_128x64_noname_2(&u8g2, U8G2_R0, u8x8_byte_i2c_h2go, u8x8_gpio_and_delay_h2go);
//	u8g2_SetI2CAddress(&u8g2, 0x3d<<1);	//<-- the OLED breakout I have from adafruit, Stemma I2C 128x64 1.3" OLED, is 0x3D. Library needs it shifted to the left by 1`
//	u8g2_InitDisplay(&u8g2);
//	u8g2_SetPowerSave(&u8g2, 0);
//
//	/* draw */
//	PRINTF("drawing 1....");
//	u8g2_ClearBuffer(&u8g2);
//    u8g2_FirstPage(&u8g2);
//    do
//    {
//    	draw_logo(&u8g2);
//    } while( u8g2_NextPage(&u8g2) );
//
//	/* draw */
//    SysTick_Delay_Milliseconds(30000);
//	PRINTF("drawing 2....");
//	u8g2_ClearBuffer(&u8g2);
//    u8g2_FirstPage(&u8g2);
//    do
//    {
//      //draw(&u8g2);
//      // black empty screen
//    } while( u8g2_NextPage(&u8g2) );
//
//	/* draw */
//    SysTick_Delay_Milliseconds(30000);
//	PRINTF("drawing 3....");
//	u8g2_ClearBuffer(&u8g2);
//    u8g2_FirstPage(&u8g2);
//    do
//    {
//      //draw(&u8g2);
//    	draw_full(&u8g2);
//    } while( u8g2_NextPage(&u8g2) );


	disp_init();

	// draw main screen
	disp_screen_blank();
    SysTick_Delay_Milliseconds(1000U);

    // the main screen now requires lots of arguments
    //	disp_screen_main();
    //    SysTick_Delay_Milliseconds(1000U);

	disp_screen_blank();
    SysTick_Delay_Milliseconds(1000U);
	disp_screen_logo();
    SysTick_Delay_Milliseconds(1000U);
	disp_screen_blank();
    SysTick_Delay_Milliseconds(1000U);
	disp_screen_allwhite();


    PRINTF("done\n");

}
