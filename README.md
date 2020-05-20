# H2GOV3 Firmware

## Hardware - Custom Board
* NXP Cortex M0+ LPC845 64kByte FLASH, 16kByte RAM 
* LPC845M301JHI33 (33 pins, 29 GPIOs)
* Display: OLED SSD1306
* Single-cell lithium-ion power path with charging and fuel gauge
* 2 momentary push buttons 


## Development Environment
* MCUXpresso IDE v11.1.1
* H2GO Main Board Rev. A (May 2020)  [Schematics](/doc/schematics/MainBoardRevA_Schematic.pdf).


## Software
* SDK_2.x_LPCX845 (version 2.7.0, manifest 3.6.0)
* u8g2 graphics library


## USAGE / ALLOCATION OF Microcontroller PERIPHERALS
* SCTimer (SCT0 timer peripheral)
  * The SCTIMER peripheral is monopolized by the RPM counter functionality.
  * 100 kHz tick rate (180 prescalar from 18 MHz main system clock)
  * Timer is controlled by a PWM signal applied to a capture pin (RPM input) coming from hall-effect sensor and rotating shaft
  * Capture mechanism is configured to measure the repetition rate as well as pulse-width
  * ISR / callback fires when:
    * When new data available
    * When no data available for 1 second (motorcycle turned off?)

* PINT (pin interrupt)
  * External pin-interrupts/callbacks are configured for
    * PINT0: SW1 (KEY1)
    * PINT1: SW2 (KEY2)
    * PINT2: Fuel-gauge Alarm
    * PINT3: VBUS detection
    * PINT4: Wake up pin
    * PINT5: Accelerometer interrupt pin1
    * PINT6: Accelerometer interrupt pin2

* MRT (multi-rate timer)
  * 100 kHz tick rate (40 prescalar from 4 MHz main system clock of 4MHz crystal oscillator)
  * 4 channels available
  * channel 0: used for SW1(KEY1) detecting long-push
  * channel 1: used for SW2(KEY2) detecting long-push
  * channel 2&3 are still available for use
  
* IAP (allows MCU flash-memory writing)
  * Firmware will use Sector 63 of the flash-memory (1024 bytes) to store application information.
  * A single 64-byte data structure will be written to incremental locations in this flash sector, for wear leveling.
    * When full, the sector will be entirely erased and writes starting at the beginning again.
  * 64-bytes is the smallest amount that can be written to the flash.
  * 16 data structures will fit in the flash sector.
  * NXP flash endurance is 10000 erase cycles. We only need to erase every 16 writes. 
  * Intention is to write to the flash just before power-off.
  * Endurance calculation assumptions:
    * 4 writes per day
    * 1 Flash Sector (#63) got erased every 4 days (4 writes/day x 4 days)
    * 10000 erase cycles = 40000 day operating lifetime before flash is worn-out from writing

* OLED SSD1306
  * Communication: SPI0
  * using u8g2 graphics library

* STC3115 (Battery Gauge Measurement)
  * I2C0
  * Alarm pin is connected PINT2.
      
* LIS2DE12 (3-axis accelerometer for motion wake up)
  * Original driver comes from [STMicoelectronics](https://github.com/STMicroelectronics/STMems_Standard_C_drivers).
  * Using SPI0
  * PINT5, PINT6 as interrupt pins
      