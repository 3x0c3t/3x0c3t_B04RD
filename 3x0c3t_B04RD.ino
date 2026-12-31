#include <Arduino.h>
#include <SPI.h>

#include "config.h"
#include "splashscreen.h"
#include "display.h"
#include "displayTest.h"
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

Serial.println("[BOOT] Touch initialization");

touchInit();

// ---------------------------------------------
// CALIBRATION
// ---------------------------------------------

Serial.println("[BOOT] Checking calibration");

if (calibrationLoad()) {

    Serial.println("[BOOT] Calibration found");
    Serial.println("[BOOT] Loading saved calibration");

} else {

    Serial.println("[BOOT] Calibration required");

    if (!calibrationRun()) {
        Serial.println("[BOOT] Calibration failed");
        Serial.println("[BOOT] Retrying...");
    }
}

    Serial.println("[BOOT] Main screen");

    Serial.printf("[MEM] Before MainScreen: %u bytes\n", ESP.getFreeHeap());
    displayMainScreen();
    Serial.printf("[MEM] After MainScreen: %u bytes\n", ESP.getFreeHeap());

    Serial.println("================================");
    Serial.println("[BOOT] SYSTEM READY");
    Serial.println("================================");
}


// =====================================================
// TOUCH HANDLER
// =====================================================


void handleMainScreenTouch() {

    // ---------------------------------------------
    // DISPLAY TEST TOUCH HANDLER
    // ---------------------------------------------

    static int16_t testTouchX = 0;
    static int16_t testTouchY = 0;

    if (displayTestIsActive()) {

        int16_t rawX;
        int16_t rawY;

        bool touched = touchReadRaw(rawX, rawY);

        if (touched && !touchWasDown) {

            touchWasDown = true;

            calibrationApply(
                rawX,
                rawY,
                testTouchX,
                testTouchY
            );

            Serial.print("[DISPLAY TEST] Touch X: ");
            Serial.print(testTouchX);
            Serial.print(" | Y: ");
            Serial.println(testTouchY);
        }

        else if (!touched && touchWasDown) {

            touchWasDown = false;

            displayTestHandleTouch(
                testTouchX,
                testTouchY
            );
        }

        return;
    }


    int16_t rawX;
    int16_t rawY;

    bool touched = touchReadRaw(rawX, rawY);

    // ---------------------------------------------
    // TOUCH PRESSED
    // ---------------------------------------------

    if (touched && !touchWasDown) {

        touchWasDown = true;
        activeButton = -1;

        int16_t screenX;
        int16_t screenY;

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

    // ---------------------------------------------
    // TOUCH HELD
    // ---------------------------------------------

    else if (touched && touchWasDown && activeButton >= 0) {

        int16_t screenX;
        int16_t screenY;

        calibrationApply(
            rawX,
            rawY,
            screenX,
            screenY
        );

        // Cancel if finger leaves original button

        if (displayMainButtonAt(screenX, screenY) != activeButton) {

            displayMainButtonDraw(
                activeButton,
                false
            );

            Serial.println("[BUTTON] Press cancelled");

            activeButton = -1;
        }
    }

    // ---------------------------------------------
    // TOUCH RELEASED
    // ---------------------------------------------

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
                    Serial.println("[DISPLAY TEST] Starting");
                    displayTestShow();
                    break;

                case 1:
                    Serial.println("WIFI CONFIG");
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


// =====================================================
// LOOP
// =====================================================

void loop() {

    static unsigned long lastNetworkUpdate = 0;

    handleMainScreenTouch();

    // Update network information every 2 seconds.
    // Never redraw the main screen.

    if (
        !displayTestIsActive() &&
        millis() - lastNetworkUpdate >= 2000
    ) {

        lastNetworkUpdate = millis();

        displayNetworkStatus();
    }

    delay(10);
}