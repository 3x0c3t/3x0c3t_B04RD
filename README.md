# 3x0c3t_B04RD

**ESP8266 TFT Touchscreen Diagnostic Interface**

A modular touchscreen diagnostic interface built around an ESP8266 NodeMCU, an ILI9341 TFT display and an XPT2046 touch controller.

The project provides a graphical interface for hardware diagnostics, touchscreen calibration and future system monitoring features.

---

## PROJECT INFORMATION

| Property | Value |
|---|---|
| Project | 3x0c3t_B04RD |
| Version | 1.0.0 |
| Platform | ESP8266 |
| Board | NodeMCU ESP-12E |
| Display | ILI9341 |
| Resolution | 240 × 320 |
| Touch Controller | XPT2046 |
| Communication | SPI |
| Language | C++ / Arduino |

---

## HARDWARE

### Main Components

- ESP8266 NodeMCU ESP-12E
- 2.8" TFT SPI Display
- ILI9341 Display Controller
- XPT2046 Resistive Touch Controller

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

The TFT and touch controller share the SPI bus.

---

## PROJECT FEATURES

### V1.0.0

- ESP8266 initialization
- TFT initialization
- Custom SplashScreen
- Logo and slogan rendering
- Touch controller initialization
- Main graphical interface
- Touchscreen calibration
- Calibration data persistence using EEPROM
- Touchscreen button interaction
- Serial diagnostic output
- Centralized display configuration

### SPLASHSCREEN

The startup screen displays:

- 3x0c3t logo
- M4K3 W1TH LØVE slogan

Graphical resources are converted to RGB565 and stored in Flash memory using `PROGMEM`.

No external PNG decoder is required.

### MAIN INTERFACE

The main screen provides four diagnostic entries:

| Button | Function |
|---|---|
| DISPLAY TEST | Display diagnostics |
| WiFi CONFIG | WiFi configuration |
| SYSTEM INFO | System information |
| OTHER TESTS | Additional diagnostics |

### HEADER

The interface uses a centralized RGB565 color configuration.

| Element | Color |
|---|---|
| Header background | Cyan |
| Header text | Black |
| Header separator | White |
| Main background | Black |
| Main foreground | White |

---

## PROJECT ARCHITECTURE

```text
3x0c3t_B04RD/
│
├── 3x0c3t_B04RD.ino
│
├── config.h
│
├── splashscreen.cpp
├── splashscreen.h
│
├── splash_logo.h
├── splash_slogan.h
│
├── display.cpp
├── display.h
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

### MODULES

| Module | Responsibility |
|---|---|
| `3x0c3t_B04RD.ino` | Main program, initialization and event handling |
| `config.h` | Hardware, system and graphical configuration |
| `splashscreen.cpp` | Startup screen rendering |
| `splash_logo.h` | Logo RGB565 bitmap |
| `splash_slogan.h` | Slogan RGB565 bitmap |
| `display.cpp` | TFT initialization and graphical interface |
| `touch.cpp` | Touch controller management |
| `calibration.cpp` | Touchscreen calibration and EEPROM persistence |

---

## CONFIGURATION

All hardware and graphical parameters are centralized in `config.h`.

### DISPLAY

```cpp
#define SCREEN_WIDTH       240
#define SCREEN_HEIGHT      320
#define TFT_ROTATION       2
```

### TOUCH CALIBRATION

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

### GRAPHICAL COLORS

Colors use the RGB565 format.

General interface:

```cpp
#define COLOR_BACKGROUND   0x0000
#define COLOR_FOREGROUND   0xFFFF
#define COLOR_ACCENT       0x07FF

#define COLOR_BUTTON       0x2124
#define COLOR_BORDER       0x07FF
```

Header:

```cpp
#define HEADER_BG          0x07FF
#define HEADER_TXT         0x0000
#define HEADER_LGN         0xFFFF
```

---

## LIBRARIES

Required Arduino libraries:

- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)
- [Adafruit ILI9341](https://github.com/adafruit/Adafruit_ILI9341)
- [XPT2046_Touchscreen](https://github.com/PaulStoffregen/XPT2046_Touchscreen)

Additional ESP8266 support:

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

### 2. Install the libraries

Install the required libraries using the Arduino Library Manager.

### 3. Select the board

In Arduino IDE:

```text
Board: NodeMCU 1.0 (ESP-12E Module)
```

### 4. Configure the hardware

Check the pin assignments in `config.h`.

### 5. Compile and upload

Compile the project and upload it to the ESP8266.

---

## STARTUP SEQUENCE

The initialization sequence is:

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
SPLASHSCREEN
   |
   v
TOUCH INITIALIZATION
   |
   v
CALIBRATION CHECK
   |
   +---- Calibration found
   |          |
   |          v
   |     Load calibration
   |
   +---- Calibration missing
              |
              v
       Run calibration
              |
              v
       Save calibration
              |
              v
         MAIN SCREEN
              |
              v
        SYSTEM READY
```

---

## ROADMAP

| Version | Feature | Status |
|---|---|---|
| V1.0 | Initial interface and hardware initialization | Implemented |
| V1.1 | Touchscreen calibration | Implemented |
| V1.2 | EEPROM calibration persistence | Implemented |
| V1.3 | Date and time | Planned |
| V1.4 | Display diagnostics | Planned |
| V1.5 | WiFi scanner | Planned |
| V1.6 | WiFi configuration | Planned |
| V1.7 | System information | Planned |
| V1.8 | Additional hardware tests | Planned |

---

## PROJECT PHILOSOPHY

**M4K3 W1TH LØVE**

Designed, developed and built by 3x0c3t.

---

## REPOSITORY

https://github.com/3x0c3t/3x0c3t_B04RD