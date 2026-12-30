#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// =====================================================
// PROJECT
// =====================================================

#define PROJECT_NAME       "3x0c3t_B04RD"
#define PROJECT_VERSION    "1.0.0"

// =====================================================
// DISPLAY
// =====================================================

#define SCREEN_WIDTH       240
#define SCREEN_HEIGHT      320
#define TFT_ROTATION       2

#define TFT_CS             D8
#define TFT_DC             D4
#define TFT_RST            D0

#define SPI_SCK            D5
#define SPI_MOSI           D7
#define SPI_MISO           D6


// =====================================================
// TOUCH XPT2046
// =====================================================

#define TOUCH_CS           D3
#define TOUCH_IRQ          D1

// =====================================================
// TOUCH CALIBRATION
// =====================================================

#define CALIBRATION_MAGIC       0x3C0C3E01UL
#define CALIBRATION_VERSION     1

#define CALIBRATION_MARGIN      20
#define CALIBRATION_TIMEOUT     30000
#define CALIBRATION_SAMPLES     20
#define CALIBRATION_TOLERANCE   35

#define EEPROM_SIZE             512

// =====================================================
// SYSTEM
// =====================================================

#define SERIAL_BAUD        115200

#define SPLASH_DURATION    2000

// =====================================================
// COLORS RGB565
// =====================================================

#define COLOR_BACKGROUND   0x0000
#define COLOR_FOREGROUND   0xFFFF
#define COLOR_ACCENT       0x07FF
#define COLOR_HEADER       0x18E3
#define COLOR_BUTTON       0x2124
#define COLOR_BORDER       0x07FF

#endif