#include "fsl_common.h"
#include "fsl_iocon.h"
#include "fsl_swm.h"
#include "pin_mux.h"

#include "h2go.h"

void H2GO_Init(void)
{
    // configure the SysTick timer for our sw-delay functions
	SysTick_Setup();

	// calls LED config routines setup by MCUXpresso tool
	//BOARD_InitLEDsPins();	//<-- now enabled by default in MCUXpresso tool, no longer needed

	// calls I2C pin setup routines by MCUXpresso tool
	//BOARD_H2GO_InitI2CPINS(); //<-- now enabled by default in MCUXpresso tool, no longer needed
}
