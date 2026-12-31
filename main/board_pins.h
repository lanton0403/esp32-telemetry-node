#ifndef BOARD_PINS_H
#define BOARD_PINS_H

#include "driver/gpio.h"

/*
AVOID:
- 35-37 PSRAM
- 19-20 USB
- 3, 45, 46 Strapping
*/


#define PIN_BTN_BOOT        GPIO_NUM_0
#define PIN_LED_RGB         GPIO_NUM_48 //need check

#define PIN_OLED_CS         GPIO_NUM_10
#define PIN_OLED_MOSI       GPIO_NUM_11
#define PIN_OLED_SCLK       GPIO_NUM_12
#define PIN_OLED_DC         GPIO_NUM_13
#define PIN_OLED_RST        GPIO_NUM_14

#define PIN_I2C_SDA         GPIO_NUM_8
#define PIN_I2C_SCL         GPIO_NUM_9

#endif // BOARD_PINS_H
