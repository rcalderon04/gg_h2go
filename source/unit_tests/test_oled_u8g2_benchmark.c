#include <h2go/display.h>
#include "LPC845.h"
#include "../u8g2/u8g2.h"
#include "fsl_debug_console.h"
#include "systick_delay.h"



void unit_test_oled_benchmark()	{
	PRINTF("UNIT TEST: oled benchmark....");

	disp_init();

	uint32_t timeStart;
	uint32_t timeStop;
	uint32_t timeElapsed;
	uint8_t loop = 0;

	uint16_t circle_radius  = u8g2_GetDisplayHeight(&u8g2)/10;

	// alternate between draw disc and draw FPS result
	while(1)	{
		if(loop++==0)	{
			// THIS IS THE TIMED-PROCEDURE
			timeStart = SysTick_Get_Ticks();

			u8g2_ClearBuffer(&u8g2);
			#if 0
			u8g2_FirstPage(&u8g2);
			do
			{
			#endif
				// draw rows of filled circles
				for(uint8_t col = 0; col<8; col++)
					u8g2_DrawDisc(&u8g2 , circle_radius+(2*circle_radius+10)*col, circle_radius, circle_radius, U8G2_DRAW_ALL);
				for(uint8_t col = 0; col<8; col++)
					u8g2_DrawDisc(&u8g2 , circle_radius+(2*circle_radius+10)*col, circle_radius*4, circle_radius, U8G2_DRAW_ALL);
				for(uint8_t col = 0; col<8; col++)
					u8g2_DrawDisc(&u8g2 , circle_radius+(2*circle_radius+10)*col, circle_radius*7, circle_radius, U8G2_DRAW_ALL);

			#if 0
			} while( u8g2_NextPage(&u8g2) );
			#endif
			#if 0
			u8g2_SendBuffer(&u8g2);
			#endif
			#if 1
			h2go_faster_u8g2_spi_send_buffer(&u8g2);
			#endif
			timeStop = SysTick_Get_Ticks();

			SysTick_Delay_Milliseconds(1000);	// give time to read from screen

		}	else{
			loop = 0;
			//timeElapsed = (SysTick_Get_Ticks() - timeElapsed);
			timeElapsed = timeStop - timeStart;
			disp_screen_printf("ticks: ", (int32_t *) &timeElapsed);
			SysTick_Delay_Milliseconds(1000);	// give time to read from screen
		}
	}


}
