# 3x0c3t_B04RD

ESP8266 TFT Touchscreen Diagnostic Interface.

## VERSION

V1.0.0

## HARDWARE

- ESP8266 NodeMCU ESP-12E
- ILI9341 TFT 240x320
- XPT2046 Touch Controller
- SPI Interface

## PINOUT

### TFT

| TFT | NodeMCU | GPIO |
|---|---|---|
| CS | D8 | GPIO15 |
| DC | D4 | GPIO2 |
| RESET | D0 | GPIO16 |
| SCK | D5 | GPIO14 |
| MOSI | D7 | GPIO13 |
| MISO | D6 | GPIO12 |

### TOUCH

| TOUCH | NodeMCU | GPIO |
|---|---|---|
| CS | D3 | GPIO0 |
| IRQ | D1 | GPIO5 |
| T_CLK | D5 | GPIO14 |
| T_DIN | D7 | GPIO13 |
| T_DO | D6 | GPIO12 |

## LIBRARIES

- Adafruit GFX Library
- Adafruit ILI9341
- XPT2046_Touchscreen

## FEATURES V1.0

- ESP8266 initialization
- TFT initialization
- Splashscreen
- Touch controller initialization
- Main menu

## ROADMAP

- V1.1 Touch calibration
- V1.2 Calibration EEPROM
- V1.3 Date and time
- V1.4 Display tests
- V1.5 WiFi scanner
- V1.6 WiFi configuration
- V1.7 System information
- V1.8 Additional tests