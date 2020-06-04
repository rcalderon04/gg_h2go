#include "unit_tests.h"

// tests defined in the unit_tests folder
void unit_test_oled();
void unit_test_i2c_sht31();
void unit_test_SPI_oled_NXP_SSD1306();
void unit_test_rpm_counter_system();
void unit_test_buttons();
void unit_test_nonvolatile_mcu_flash_readwrite();
void unit_test_stc3115();
void unit_test_stm3xa();
void unit_test_motion_wakeup();
void unit_test_power_meas();
void unit_test_oled_benchmark();

void H2GO_Unit_Tests_Run_All()	{
	// simon used this test to sanity-check/verify that I2C communication was happening okay
	//unit_test_i2c_sht31();

	// adafruit OLED SSD1306 1.3" I2C 0x3D address
	//unit_test_oled();

    // nxp ssd1306 driver
	//unit_test_SPI_oled_NXP_SSD1306();

	// buttons / sw unit-tests
	//unit_test_buttons();

	// rpm-counting
	//unit_test_rpm_counter_system();

	// stc3115
	//unit_test_stc3115();

	// non-volatile storage, write information to flash of lpc845
	// unit_test_nonvolatile_mcu_flash_readwrite();

	// stmicroelectronics 3-axis accelerometer
	//unit_test_stm3xa();

	// test motion wake up
	//unit_test_motion_wakeup();

	// test power measurement test, compare stc3115 to keithley
	//unit_test_power_meas();

	// test display refresh-rate (for tweaking low-level-driver speed)
	unit_test_oled_benchmark();
}
