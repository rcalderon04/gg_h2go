/*
 * h2go.h
 *
 *  Created on: Mar 31, 2020
 *      Author: sghionea
 */

#ifndef H2GO_H_
#define H2GO_H_

#include <pin_mux.h>
#include <peripherals.h>
#include "systick_delay.h"
#include "fsl_gpio.h"
//#include "display.h" //<-- circular includes
#include "stc3115_Driver.h"
#include "stc3115_Battery.h"
#include <peripherals.h>
#include <fsl_power.h>
#include "stm3xa_interface.h"

//#define H2GO_RUN_UNIT_TESTS   // for unit test

#define H2GO_DEFAULT_MODE         H2GO_OFF_MODE
#define H2GO_SERIAL_NUMBER_MEM_LOC 0x0000FBE0
#define H2GO_SN                   "MVP1234567890"

// 1 second timeout at 100 kHz for flagging invalid / missing RPM input to SCTIMER
#define H2GO_RPM_TIMEOUT_100KHZ_COUNTS	(100000U)
#define H2GO_RPM_TIMEOUT_4MHZ_COUNTS	(4000000U)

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
/**************************************************************************/

/* If CTIMER0_Match is 0.5 S, the following definitions have unit in 0.5 S.
 *
 */
//#define H2GO_BATTERY_STATUS_INTERVAL   (120U)
#define H2GO_BATTERY_STATUS_INTERVAL     (10U)

/*! @brief idle time before putting unit to sleep unit in 1.5 S.*/
//#define H2GO_IDLE_TIME   (3600U)
#define H2GO_IDLE_TIME     (40U)
/**************************************************************************/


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

/*! @brief Display Screen in Advanced HW */
typedef enum {
	H2GO_SCREEN_0_TIME,
	H2GO_SCREEN_1_RPM,
} h2go_display_mode;

/*! @brief Service Mode in Advanced HW */
typedef enum {
	H2GO_SERVICE_MODE_PAUSED,
	H2GO_SERVICE_MODE_RUNNING,
	H2GO_SERVICE_MODE_READY,
} h2go_service_mode;


typedef union
{
  struct
  {
    bool periodic_ctimer0 : 1;	// bit0
    bool vbus_detect_chg : 1;	// bit1
    bool new_rpm_result : 1;	// bit2
    bool button_short_sw2 : 1;	// bit3
    bool button_long_sw1 : 1;	// bit4
    bool _unused3 : 1;	// bit5
    bool _unused2 : 1;	// bit6
    bool _unused1 : 1;	// bit7
  } bits;
  uint8_t vector;
}	H2GO_Events_Triggered;


/*! @brief function specific to H2GO */
void h2go_leds_blink(h2go_led_t, uint32_t, uint8_t);
void h2go_leds_firework(void);
void h2go_leds_rpm(uint32_t*);

void h2go_pwr_init(STC3115_ConfigData_TypeDef*, STC3115_BatteryData_TypeDef*);
int32_t h2go_pwr_read(STC3115_ConfigData_TypeDef*, STC3115_BatteryData_TypeDef*);


void h2go_enter_lpw(void);
void h2go_motion_wakeup_init(bool);

#endif /* H2GO_H_ */
