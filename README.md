# 3x0c3t_B04RD

### ESP8266 TFT Touchscreen Diagnostic & Control Interface

A modular touchscreen interface built around an ESP8266 NodeMCU, an ILI9341 TFT display and an XPT2046 resistive touchscreen controller.

The project combines graphical interfaces, hardware diagnostics, touchscreen calibration, WiFi management and system monitoring.

**M4K3 W1TH LØVE**

**-3xØc3t-**

---

## PROJECT INFORMATION

| Property | Value |
|---|---|
| Project | 3x0c3t_B04RD |
| Firmware Version | 1.0.0 |
| Platform | ESP8266 |
| Board | NodeMCU ESP-12E |
| Display | ILI9341 |
| Resolution | 240 × 320 |
| Touch Controller | XPT2046 |
| Communication | SPI |
| Language | C++ / Arduino |
| IDE | Arduino IDE |

---

## HARDWARE REQUIREMENTS

### Main Components

- ESP8266 NodeMCU ESP-12E
- 2.8" TFT SPI Display
- ILI9341 display controller
- XPT2046 resistive touchscreen controller

### TFT PINOUT

| TFT | NodeMCU | GPIO |
|---|---|---|
| VCC | 3V3 | 3.3V |
| GND | GND | GND |
| CS | D8 | GPIO15 |
| DC | D4 | GPIO2 |
| RESET | D0 | GPIO16 |
| SCK | D5 | GPIO14 |
| MOSI | D7 | GPIO13 |
| MISO | D6 | GPIO12 |

### TOUCH PINOUT

| XPT2046 | NodeMCU | GPIO |
|---|---|---|
| CS | D3 | GPIO0 |
| IRQ | D1 | GPIO5 |
| T_CLK | D5 | GPIO14 |
| T_DIN | D7 | GPIO13 |
| T_DO | D6 | GPIO12 |

The TFT and touchscreen share the SPI bus.

Each peripheral uses an independent Chip Select pin.

---

## PROJECT FEATURES

### 1. SYSTEM INITIALIZATION

- ESP8266 initialization
- Serial diagnostic interface
- SPI initialization
- ILI9341 initialization
- Configurable screen rotation
- Centralized hardware configuration

### 2. SPLASHSCREEN

Custom graphical startup interface.

Features:

- Custom 3x0c3t logo
- M4K3 W1TH LØVE slogan
- RGB565 bitmap rendering
- PROGMEM graphical resources
- Configurable display duration

Original graphical resources are available in `medias/`.

### 3. TOUCHSCREEN CALIBRATION

Five-point touchscreen calibration system.

Features:

- Five calibration targets
- Raw X/Y acquisition
- Multiple sampling
- Calibration validation
- Screen coordinate conversion
- EEPROM persistence
- Calibration version management
- Automatic calibration loading

Calibration is performed automatically when valid calibration data is unavailable.

### 4. MAIN INTERFACE

The graphical interface is organized into four main sections.

**HEADER**
- Project identification
- Firmware information
- Connection status area
- WiFi signal information

**WIFI STATUS**
- Connection state
- Network identification
- Signal information

**MAIN MENU**

| Button | Function |
|---|---|
| DISPLAY TEST | Display diagnostics |
| WiFi CONFIG | WiFi management |
| SYSTEM INFO | System information |
| OTHER TESTS | Additional hardware diagnostics |

**FOOTER**
- Project identification
- 3x0c3t branding

### 5. DISPLAY DIAGNOSTICS

The `displayTest` module provides graphical testing functionality.

Diagnostic categories include:

**COLOR TEST**
- RGB565 color palette
- Primary and secondary colors
- Grayscale testing

**FONT TEST**
- Font sizes
- Alphabet characters
- Numbers
- Special characters
- Text positioning

**GEOMETRY TEST**
- Pixels
- Lines
- Rectangles
- Rounded rectangles
- Circles
- Triangles

### 6. WIFI MODULE

The project includes dedicated WiFi modules:

- `wifi.cpp`
- `wifi.h`

The WiFi development module is designed to provide:

- ESP8266 station mode
- Network scanning
- SSID identification
- RSSI measurement
- Channel identification
- Security identification
- Connection management
- Disconnection management
- Connection timeout handling
- Reconnection management

WiFi interface integration and connection workflows remain under development.

---

## PROJECT ARCHITECTURE

```text
3x0c3t_B04RD/
│
├── 3x0c3t_B04RD.ino
│
├── config.h
│
├── calibration.cpp
├── calibration.h
│
├── display.cpp
├── display.h
│
├── displayTest.cpp
├── displayTest.h
│
├── splashscreen.cpp
├── splashscreen.h
│
├── splash_logo.h
├── splash_slogan.h
│
├── touch.cpp
├── touch.h
│
├── wifi.cpp
├── wifi.h
│
├── medias/
│   ├── 3x0c3t_LOGO.png
│   ├── M4K3 W1TH LØVE_LINE.png
│   └── splashscreen_preview.png
│
├── Ecran TFT SPI 240x320_ESP8266-1.pdf
│
└── README.md
```

### MODULE RESPONSIBILITIES

| Module | Responsibility |
|---|---|
| 3x0c3t_B04RD.ino | Main program and startup sequence |
| config.h | Centralized configuration |
| display.cpp / .h | TFT rendering and main interface |
| displayTest.cpp / .h | Display diagnostics |
| splashscreen.cpp / .h | Startup screen |
| splash_logo.h | RGB565 logo resource |
| splash_slogan.h | RGB565 slogan resource |
| touch.cpp / .h | Touchscreen management |
| calibration.cpp / .h | Calibration and EEPROM persistence |
| wifi.cpp / .h | WiFi management |
| medias/ | Original graphical resources |
| PDF | Hardware documentation |

---

## CONFIGURATION

Hardware and system parameters are centralized in `config.h`.

### DISPLAY

```cpp
#define SCREEN_WIDTH       240
#define SCREEN_HEIGHT      320

#define TFT_ROTATION       2

#define TFT_CS             D8
#define TFT_DC             D4
#define TFT_RST            D0
```

### TOUCHSCREEN

```cpp
#define TOUCH_CS           D3
#define TOUCH_IRQ          D1
```

### SYSTEM

```cpp
#define SERIAL_BAUD        115200
#define SPLASH_DURATION    2000
```

---

## REQUIRED LIBRARIES

### Arduino Libraries

- Adafruit GFX Library
- Adafruit ILI9341
- XPT2046_Touchscreen

### ESP8266 Core

- ESP8266 Arduino Core
- SPI
- EEPROM
- ESP8266WiFi

---

## INSTALLATION

### 1. Clone the repository

```bash
git clone https://github.com/3x0c3t/3x0c3t_B04RD.git

cd 3x0c3t_B04RD
```

### 2. Install dependencies

Install the required libraries through Arduino Library Manager.

### 3. Select the board

```text
NodeMCU 1.0 (ESP-12E Module)
```

### 4. Configure hardware

Check pin assignments in `config.h`.

Verify TFT and touchscreen SPI connections.

### 5. Compile and upload

Compile and upload the firmware using Arduino IDE.

---

## SERIAL DIAGNOSTICS

Serial communication operates at 115200 baud.

Diagnostic prefixes:

| Prefix | Description |
|---|---|
| [BOOT] | Startup sequence |
| [DISPLAY] | Display initialization |
| [SPLASH] | Splashscreen |
| [TOUCH] | Touchscreen operations |
| [CALIBRATION] | Calibration operations |
| [SCREEN] | Screen rendering |
| [HEADER] | Header rendering |
| [BUTTON] | Button interactions |
| [WIFI] | WiFi operations |
| [MEM] | Memory diagnostics |

---

## DEVELOPMENT STATUS

| Component | Status |
|---|---|
| ESP8266 initialization | Implemented |
| SPI communication | Implemented |
| ILI9341 initialization | Implemented |
| RGB565 Splashscreen | Implemented |
| Graphical resources | Implemented |
| XPT2046 initialization | Implemented |
| Touchscreen calibration | Implemented |
| EEPROM persistence | Implemented |
| Main interface | Under development |
| Header and footer | Implemented |
| Display diagnostics | Implemented / Testing |
| WiFi module | Development |
| WiFi interface integration | Under development |
| System information | Planned |
| OTA firmware updates | Planned |

---

## ROADMAP

| Version | Feature | Status |
|---|---|---|
| V1.0 | Hardware initialization | Implemented |
| V1.0 | Splashscreen | Implemented |
| V1.0 | Touchscreen calibration | Implemented |
| V1.0 | EEPROM persistence | Implemented |
| V1.0 | SPI communication | Implemented |
| V1.0 | ILI9341 display initialization | Implemented |
| V1.0 | XPT2046 touchscreen initialization | Implemented |
| V1.0 | RGB565 graphical resources | Implemented |
| V1.0 | Main interface layout | Implemented |
| V1.0 | Header and footer | Implemented |
| V1.0 | Display diagnostics | Implemented |
| V1.X | Touchscreen navigation | Planned |
| V1.X | WiFi management | In development |
| V1.X | WiFi interface integration | Planned |
| V1.X | System information | Planned |
| V1.X | Additional hardware tests | Planned |
| V1.X | OTA firmware updates | Planned |

---

## REPOSITORY

[3x0c3t_B04RD - GitHub](https://github.com/3x0c3t/3x0c3t_B04RD)

---

**M4K3 W1TH LØVE**

**-3xØc3t-**