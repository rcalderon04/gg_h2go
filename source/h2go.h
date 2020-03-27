#include "systick_delay.h"

#define H2GO_RUN_UNIT_TESTS true

/* TODO: insert other definitions and declarations here. */
#define BOARD_LED_PORT BOARD_INITLEDSPINS_LED_RED_PORT
#define BOARD_LED_PIN BOARD_INITLEDSPINS_LED_RED_PIN

/* OLED option between I2C and 4-wire SPI */
//#define BOARD_OLED_I2C
#define BOARD_OLED_SPI
