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
#include "stc3115_Driver.h"
#include "stc3115_Battery.h"
#include <peripherals.h>
#include <fsl_power.h>
#include "stm3xa_interface.h"

#define H2GO_RUN_UNIT_TESTS   // for unit test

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

/*! @brief battery checking interval */
//#define H2GO_BATTERY_STATUS_INTERVAL   (60U)    // unit in 0.25second
#define H2GO_BATTERY_STATUS_INTERVAL   4*(10U)    // unit in 0.25second

/*! @brief idle time before putting unit to sleep */
//#define H2GO_IDLE_TIME   (1800U)    // unit in 0.25second
#define H2GO_IDLE_TIME   4*(60U)    // unit in 0.25second

/*! @brief Low battery threshold is set to be equal for STC3115 INT */
#define ALARM_SOC_TEST_THRESHOLD  99U
#define SOC_THRESHOLD     ALM_SOC
//#define SOC_THRESHOLD     ALARM_SOC_TEST_THRESHOLD  //This is for testing.
#define SOC_FULL_CHARGE   95U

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


#define H2GO_DEFAULT_MODE         H2GO_OFF_MODE


///*! @brief storage location for serial number */
//#include "version.h"
//// this section is 64-bytes!
//// main flash section ends at fc00 (Fc00-4000 is the sector 63 nonvolatile ram)
//static const char __attribute__((section(".H2GO_ID_SECTION"))) __attribute__((unused)) H2GO_GIT_TAG[16] = GIT_TAG;
//static const char __attribute__((section(".H2GO_ID_SECTION"))) __attribute__((unused)) H2GO_GIT_COMMIT[16] = GIT_COMMIT;
//// H2GO_SERIAL_NUMBER to be written at mass-production by JLINK scripts tool or .hex file modification
//static const char __attribute__((section(".H2GO_ID_SECTION"))) __attribute__((unused)) H2GO_SERIAL_NUMBER[32];


/*! @brief function specific to H2GO */
void h2go_leds_blink(h2go_led_t, uint32_t, uint8_t);
void h2go_leds_firework(void);
void h2go_leds_rpm(uint32_t*);

void h2go_pwr_init(STC3115_ConfigData_TypeDef*, STC3115_BatteryData_TypeDef*);
int32_t h2go_pwr_read(STC3115_ConfigData_TypeDef*, STC3115_BatteryData_TypeDef*);


void h2go_enter_lpw(void);
void h2go_motion_wakeup_init(void);

#endif /* H2GO_H_ */
