#include "systick_delay.h"

#define H2GO_RUN_UNIT_TESTS   // for unit test

// 1 second timeout at 100 kHz for flagging invalid / missing RPM input to SCTIMER
#define H2GO_RPM_TIMEOUT_100KHZ_COUNTS	(100000U)

/* TODO: insert other definitions and declarations here. */
#define BOARD_LED_PORT BOARD_INITLEDSPINS_LED_CHG1_PORT
#define BOARD_LED_PIN  BOARD_INITLEDSPINS_LED_CHG1_PIN

/* OLED option between I2C and 4-wire SPI */
//#define BOARD_OLED_I2C
#define BOARD_OLED_SPI
