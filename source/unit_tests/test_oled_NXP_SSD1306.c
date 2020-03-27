#include <h2go/display.h>
#include "LPC845.h"
#include "nxp_oled/fsl_SSD1306.h"
#include "fsl_debug_console.h"
#include "systick_delay.h"


void unit_test_SPI_oled_NXP_SSD1306()	{
	PRINTF("UNIT TEST: oled using NXP SSD1306 driver");

    /* Initialize the SSD1306 display*/
    OLED_Init();
    OLED_Refresh();

    /*Print welcome message*/
    OLED_Copy_Image(&logo_nxp[0], sizeof(logo_nxp));
    OLED_Refresh();

    OLED_Set_Text(10, 52, kOLED_Pixel_Set, "LPC845 Test", 2);
    OLED_Refresh();


    PRINTF("done\n");

}
