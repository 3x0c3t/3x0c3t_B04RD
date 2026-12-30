#include <Arduino.h>
#include <SPI.h>

#include "config.h"
#include "display.h"
#include "touch.h"

// =====================================================
// SETUP
// =====================================================

void setup() {

    // SERIAL

    Serial.begin(SERIAL_BAUD);

    delay(100);

    Serial.println();
    Serial.println("================================");
    Serial.println(PROJECT_NAME);
    Serial.println("VERSION: " PROJECT_VERSION);
    Serial.println("================================");

    // DISPLAY

    displayInit();

    // SPLASHSCREEN

    Serial.println("[BOOT] Splashscreen");

    displaySplash();

    // TOUCH

    Serial.println("[BOOT] Touch initialization");

    touchInit();

    // MAIN SCREEN

    Serial.println("[BOOT] Main screen");

    displayMainScreen();

    Serial.println("[BOOT] Initialization complete");
}

// =====================================================
// LOOP
// =====================================================

void loop() {

    // V1.0
    // Main screen remains static.
    // Touch navigation will be implemented
    // in subsequent versions.

    delay(50);
}