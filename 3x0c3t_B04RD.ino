#include <Arduino.h>
#include <SPI.h>

#include "config.h"
#include "display.h"
#include "touch.h"
#include "calibration.h"

// =====================================================
// SETUP
// =====================================================

void setup() {

    Serial.begin(SERIAL_BAUD);
    delay(100);

    Serial.println();
    Serial.println("================================");
    Serial.println(PROJECT_NAME);
    Serial.println("VERSION: " PROJECT_VERSION);
    Serial.println("================================");

    // -------------------------------------------------
    // 1. DISPLAY INITIALIZATION
    // -------------------------------------------------

    Serial.println("[BOOT] Display initialization");

    displayInit();

    // -------------------------------------------------
    // 2. SPLASHSCREEN
    // -------------------------------------------------

    Serial.println("[BOOT] Splashscreen");

    displaySplash();

    // -------------------------------------------------
    // 3. TOUCH INITIALIZATION
    // -------------------------------------------------

    Serial.println("[BOOT] Touch initialization");

    touchInit();

    // -------------------------------------------------
    // 4. CALIBRATION CHECK
    // -------------------------------------------------

    Serial.println("[BOOT] Checking calibration");

    if (calibrationLoad()) {

        Serial.println("[BOOT] Calibration found");
        Serial.println("[BOOT] Loading saved calibration");

    } else {

        Serial.println("[BOOT] Calibration required");

        bool calibrated = false;

        while (!calibrated) {

            calibrated = calibrationRun();

            if (!calibrated) {

                Serial.println("[BOOT] Calibration failed");
                Serial.println("[BOOT] Retrying...");

                delay(1000);
            }
        }
    }

    // -------------------------------------------------
    // 5. MAIN SCREEN
    // -------------------------------------------------

    Serial.println("[BOOT] Main screen");

    displayMainScreen();

    Serial.println("================================");
    Serial.println("[BOOT] SYSTEM READY");
    Serial.println("================================");
}

// =====================================================
// LOOP
// =====================================================

void loop() {

    // V1.0
    // Touch navigation will be implemented later.

    delay(50);
}
