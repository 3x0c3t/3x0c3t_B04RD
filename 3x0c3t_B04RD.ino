#include <Arduino.h>
#include <SPI.h>

#include "config.h"
#include "splashscreen.h"
#include "display.h"
#include "touch.h"
#include "calibration.h"

// =====================================================
// TOUCH STATE
// =====================================================

// Anciennes variables conservées
static bool touchWasDown = false;
static int8_t activeButton = -1;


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

    // ---------------------------------------------
    // DISPLAY INITIALIZATION
    // ---------------------------------------------

    Serial.println("[BOOT] Display initialization");

    displayInit();

    // ---------------------------------------------
    // SPLASHSCREEN
    // ---------------------------------------------

    Serial.println("[BOOT] Splashscreen");

    splashscreenShow();

    // ---------------------------------------------
    // TOUCH INITIALIZATION
    // ---------------------------------------------

    /*
    Serial.println("[BOOT] Touch initialization");

    touchInit();
    */

    // ---------------------------------------------
    // CALIBRATION
    // ---------------------------------------------

    /*
    Serial.println("[BOOT] Checking calibration");

    if (calibrationLoad()) {

        Serial.println("[BOOT] Calibration found");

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
    */

    // ---------------------------------------------
    // DISPLAY DIAGNOSTIC
    // ---------------------------------------------



    // ---------------------------------------------
    // MAIN SCREEN
    // ---------------------------------------------

    Serial.println("[BOOT] Main screen");

    displayMainScreen();

    Serial.println("================================");
    Serial.println("[BOOT] SYSTEM READY");
    Serial.println("================================");
}


// =====================================================
// TOUCH HANDLER
// =====================================================

/*
void handleMainScreenTouch() {

    bool touched = touchAvailable();

    if (touched && !touchWasDown) {

        touchWasDown = true;
        activeButton = -1;

        int16_t rawX;
        int16_t rawY;

        int16_t screenX;
        int16_t screenY;

        if (touchReadRaw(rawX, rawY)) {

            calibrationApply(
                rawX,
                rawY,
                screenX,
                screenY
            );

            Serial.print("[TOUCH] X: ");
            Serial.print(screenX);

            Serial.print(" | Y: ");
            Serial.println(screenY);

            activeButton = displayMainButtonAt(
                screenX,
                screenY
            );

            if (activeButton >= 0) {

                displayMainButtonDraw(
                    activeButton,
                    true
                );

                Serial.print("[BUTTON] Pressed: ");
                Serial.println(activeButton);
            }
        }
    }

    else if (!touched && touchWasDown) {

        touchWasDown = false;

        if (activeButton >= 0) {

            displayMainButtonDraw(
                activeButton,
                false
            );

            Serial.print("[BUTTON] CLICKED: ");

            switch (activeButton) {

                case 0:
                    Serial.println("DISPLAY TEST");
                    break;

                case 1:
                    Serial.println("WiFi CONFIG");
                    break;

                case 2:
                    Serial.println("SYSTEM INFO");
                    break;

                case 3:
                    Serial.println("OTHER TESTS");
                    break;
            }
        }

        activeButton = -1;
    }
}
*/


// =====================================================
// LOOP
// =====================================================

void loop() {

    // Ancien fonctionnement tactile conservé :
    //
    // handleMainScreenTouch();
    // delay(10);

    // Test d'affichage uniquement.
    delay(1000);
}