# 3x0c3t_B04RD

### ESP8266 TFT Touchscreen Diagnostic Interface

A modular touchscreen diagnostic interface built around an ESP8266 NodeMCU, an ILI9341 TFT display and an XPT2046 resistive touchscreen controller.

The project aims to provide a standalone graphical interface for display diagnostics, touchscreen calibration, hardware testing and future system monitoring features.

**M4K3 W1TH LØVE**

by <span style="color: cyan;">**-3xØc3t-**</span>
---

## PROJECT INFORMATION

| Property | Value |
|---|---|
| Project | 3x0c3t_B04RD |
| Version | 1.0.0 |
| Platform | ESP8266 |
| Board | NodeMCU ESP-12E |
| Display Controller | ILI9341 |
| Display Resolution | 240 × 320 |
| Touch Controller | XPT2046 |
| Communication | SPI |
| Language | C++ / Arduino |
| Development Environment | Arduino IDE |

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

The TFT display and touchscreen controller share the SPI bus.

Each device uses its own Chip Select pin.

---

## PROJECT FEATURES

### 1. SYSTEM INITIALIZATION

- ESP8266 initialization
- Serial diagnostic interface
- SPI communication initialization
- ILI9341 initialization
- Configurable screen rotation
- Centralized hardware configuration

### 2. SPLASHSCREEN

Custom graphical startup screen.

Features:

- RGB565 logo rendering
- RGB565 slogan rendering
- Automatic horizontal centering
- Automatic vertical centering
- Configurable display duration
- Flash-based graphical resources using PROGMEM

The splashscreen uses preconverted RGB565 bitmaps.

No external PNG decoder is required.

Graphical resources:

- 3x0c3t logo
- M4K3 W1TH LØVE slogan

### 3. TOUCHSCREEN CALIBRATION

Five-point touchscreen calibration system.

Features:

- Five calibration targets
- Raw X/Y acquisition
- Multiple sampling
- Calibration validation
- Screen coordinate conversion
- Calibration persistence using EEPROM
- Calibration version management
- Automatic calibration loading during startup

Calibration parameters:

| Parameter | Description |
|---|---|
| CALIBRATION_MAGIC | Calibration data identifier |
| CALIBRATION_VERSION | Data format version |
| CALIBRATION_MARGIN | Screen calibration margin |
| CALIBRATION_TIMEOUT | Calibration timeout |
| CALIBRATION_SAMPLES | Number of samples |
| CALIBRATION_TOLERANCE | Validation tolerance |
| EEPROM_SIZE | EEPROM allocation |

A valid calibration is automatically loaded at startup.

If no valid calibration is found, the calibration procedure is launched.

### 4. MAIN INTERFACE

The main interface provides a graphical diagnostic menu.

#### HEADER

- Project name
- Centered title
- Header background
- Header separator
- WiFi connection status
- Signal status

Default status indicators:

- WiFi: NOT CONNECTED
- Signal: ---

#### MAIN MENU

Four graphical buttons:

| Button | Function |
|---|---|
| DISPLAY TEST | Display diagnostics |
| WiFi CONFIG | WiFi configuration |
| SYSTEM INFO | System information |
| OTHER TESTS | Additional diagnostics |

Button features:

- Rounded rectangles
- RGB565 colors
- Normal and pressed states
- Touch coordinate detection
- Button hit testing

#### FOOTER

Displays project identification:

`3x0c3t - 2026`

### 5. DISPLAY DIAGNOSTICS

The DISPLAY TEST module provides graphical diagnostics for the ILI9341 display.

#### COLOR TEST

RGB565 color palette including:

- BLACK
- WHITE
- RED
- GREEN
- BLUE
- CYAN
- MAGENTA
- YELLOW
- ORANGE
- PURPLE
- PINK
- GRAY
- DARK GRAY
- LIGHT GRAY
- BROWN
- NAVY

#### FONT TEST

Font rendering tests:

- Font sizes 1 to 8
- Alphabet characters
- Numbers
- Special characters
- Text rendering and positioning

#### GEOMETRY TEST

Graphical primitive tests:

- Pixels
- Lines
- Rectangles
- Filled rectangles
- Rounded rectangles
- Circles
- Triangles

The diagnostic interface includes navigation controls:

- PREV
- NEXT
- BACK

---

## PROJECT ARCHITECTURE

```text
3x0c3t_B04RD/
│
├── 3x0c3t_B04RD.ino
│
├── config.h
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
├── calibration.cpp
├── calibration.h
│
├── medias/
│   ├── 3x0c3t_LOGO.png
│   ├── M4K3 W1TH LØVE_LINE.png
│   └── splashscreen_preview.png
│
└── README.md
```

### MODULE RESPONSIBILITIES

| Module | Responsibility |
|---|---|
| 3x0c3t_B04RD.ino | Main program and startup sequence |
| config.h | Centralized project configuration |
| display.cpp / .h | TFT initialization and main interface |
| displayTest.cpp / .h | Display diagnostic interface |
| splashscreen.cpp / .h | Splashscreen rendering |
| splash_logo.h | Logo RGB565 bitmap |
| splash_slogan.h | Slogan RGB565 bitmap |
| touch.cpp / .h | XPT2046 touchscreen management |
| calibration.cpp / .h | Calibration and EEPROM persistence |
| medias/ | Original graphical resources |

The project follows a modular architecture.

Each functional component is separated to simplify development, maintenance and future extensions.

---

## CONFIGURATION

All hardware and system parameters are centralized in `config.h`.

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

### CALIBRATION

```cpp
#define CALIBRATION_MAGIC       0x3C0C3E01UL
#define CALIBRATION_VERSION     1

#define CALIBRATION_MARGIN      20
#define CALIBRATION_TIMEOUT     30000
#define CALIBRATION_SAMPLES     20
#define CALIBRATION_TOLERANCE   35

#define EEPROM_SIZE             512
```

### SYSTEM

```cpp
#define SERIAL_BAUD        115200

#define SPLASH_DURATION    2000
```

`SPLASH_DURATION` controls the splashscreen display time in milliseconds.

### COLORS

All interface colors use RGB565 encoding.

The configuration includes:

- COLOR_BACKGROUND
- COLOR_FOREGROUND
- COLOR_ACCENT
- COLOR_BUTTON
- COLOR_BORDER
- HEADER_BG
- HEADER_TXT
- HEADER_LGN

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

---

## INSTALLATION

### 1. Clone the repository

```bash
git clone https://github.com/3x0c3t/3x0c3t_B04RD.git

cd 3x0c3t_B04RD
```

### 2. Install dependencies

Install the required libraries through the Arduino Library Manager.

### 3. Select the board

In Arduino IDE:

```text
Board: NodeMCU 1.0 (ESP-12E Module)
```

### 4. Configure hardware

Check the pin assignments in `config.h`.

Verify the TFT and touchscreen SPI connections.

### 5. Compile and upload

Compile the project and upload the firmware to the ESP8266.

---

## STARTUP SEQUENCE

The firmware follows this initialization sequence:

```text
POWER ON
   |
   v
SERIAL INITIALIZATION
   |
   v
DISPLAY INITIALIZATION
   |
   v
ILI9341 INITIALIZATION
   |
   v
SPLASHSCREEN
   |
   v
TOUCH INITIALIZATION
   |
   v
XPT2046 INITIALIZATION
   |
   v
CALIBRATION CHECK
   |
   +---- VALID CALIBRATION
   |          |
   |          v
   |     LOAD EEPROM DATA
   |
   +---- INVALID CALIBRATION
              |
              v
       RUN CALIBRATION
              |
              v
       VALIDATE CALIBRATION
              |
              v
         SAVE EEPROM
              |
              v
          MAIN SCREEN
              |
              v
         SYSTEM READY
```

---

## SERIAL DIAGNOSTICS

Serial communication operates at 115200 baud.

Diagnostic messages use structured prefixes.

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
| [MEM] | Memory diagnostics |

Example:

```text
[DISPLAY] ILI9341 initialized
[BOOT] Splashscreen
[BOOT] Touch initialization
[TOUCH] XPT2046 initialized
[BOOT] Checking calibration
[CALIBRATION] Valid calibration found
[BOOT] Loading saved calibration
[BOOT] Main screen
[SCREEN] Clear
[SCREEN] Header
[BOOT] SYSTEM READY
```

---

## CURRENT DEVELOPMENT STATUS

| Component | Status |
|---|---|
| ESP8266 initialization | Implemented |
| SPI communication | Implemented |
| ILI9341 initialization | Implemented |
| RGB565 SplashScreen | Implemented |
| Logo and slogan rendering | Implemented |
| XPT2046 initialization | Implemented |
| Touchscreen calibration | Implemented |
| EEPROM persistence | Implemented |
| Main interface layout | Under debugging |
| Header rendering | Under debugging |
| Main menu buttons | Implemented |
| Touch coordinate detection | Implemented |
| Display diagnostic module | Under integration/testing |
| WiFi configuration | Planned |
| System information | Planned |
| Additional hardware tests | Planned |

### KNOWN DEVELOPMENT ISSUE

The MainScreen currently presents a white-screen problem after the SplashScreen.

The display initialization, SplashScreen rendering, touchscreen initialization and calibration loading have been confirmed through serial diagnostics.

The current investigation focuses on the MainScreen rendering sequence, particularly the Header drawing operations.

No hardware fault has been confirmed.

---

## ROADMAP

| Version | Feature | Status |
|---|---|---|
| V1.0 | Hardware initialization | Implemented |
| V1.1 | SplashScreen | Implemented |
| V1.2 | Touchscreen calibration | Implemented |
| V1.3 | EEPROM persistence | Implemented |
| V1.4 | Main graphical interface | In development |
| V1.5 | Display diagnostics | In development |
| V1.6 | Touchscreen navigation | In development |
| V1.7 | WiFi configuration | Planned |
| V1.8 | System information | Planned |
| V1.9 | Additional hardware tests | Planned |

---

## PROJECT PHILOSOPHY

**M4K3 W1TH LØVE**

Designed, developed and built by -3xØc3t-.

---

## REPOSITORY

[3x0c3t_B04RD - GitHub](https://github.com/3x0c3t/3x0c3t_B04RD)

---