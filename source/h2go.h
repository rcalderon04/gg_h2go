/*
 * h2go.h
 *
 *  Created on: Mar 31, 2020
 *      Author: sghionea
 */

#ifndef H2GO_H_
#define H2GO_H_

#include <pin_mux.h>
#include "systick_delay.h"
#include "fsl_gpio.h"
#include "display.h"

//#define H2GO_RUN_UNIT_TESTS   // for unit test

// 1 second timeout at 100 kHz for flagging invalid / missing RPM input to SCTIMER
#define H2GO_RPM_TIMEOUT_100KHZ_COUNTS	(100000U)

/* TODO: insert other definitions and declarations here. */
#define BOARD_LED_CHG1_PORT           BOARD_INITLEDSPINS_LED_CHG1_PORT
#define BOARD_LED_CHG1_PIN            BOARD_INITLEDSPINS_LED_CHG1_PIN

#define BOARD_LED_CHG2_PORT           BOARD_INITLEDSPINS_LED_CHG2_PORT
#define BOARD_LED_CHG2_PIN            BOARD_INITLEDSPINS_LED_CHG2_PIN

/* OLED option between I2C and 4-wire SPI */
//#define BOARD_OLED_I2C
#define BOARD_OLED_SPI

/*! @brief Hold time for power on key press */
#define H2GO_MCU_HOLD_PWR_TICK_COUNTS   (2000U)  //unit of 1m Second

/*! @brief rpm leds range */
#define H2GO_RPM_MINIMUM   (2400U)
#define H2GO_RPM_MAXIMUM   (3200U)

/*! @brief The unit mode */
typedef enum {
	H2GO_OFF_MODE              =  0,    /*!< unit is off */
    H2GO_NORMAL_MODE           =  1,    /*!< user operating mode */
    H2GO_SERVICE_MODE          =  2,    /*!< service mode for technician diagnosis  */
	H2GO_ENGINEERING_MODE      =  3,    /*!< engineering mode for engineering development */
} h2go_unit_mode_t;


/*! @brief LED colors */
typedef enum {
	H2GO_LED_RED              =  0,    /*!< default location */
    H2GO_LED_GREEN            =  1,    /*!< default location */
    H2GO_LED_BLUE             =  2,    /*!< default location */
	H2GO_LED_CHARGE_RED       =  3,    /*!< near usb port location */
	H2GO_LED_CHARGE_GREEN     =  4,    /*!< near usb port location */
} h2go_led_t;


#define H2GO_DEFAULT_MODE         H2GO_OFF_MODE;


/*! @brief function specific to H2GO */
void h2go_leds_blink(h2go_led_t, uint32_t, uint8_t);
void h2go_leds_firework(void);
void h2go_leds_rpm(uint32_t*);


#endif /* H2GO_H_ */
