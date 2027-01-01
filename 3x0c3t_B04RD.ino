#include <Arduino.h>
#include <SPI.h>

#include "config.h"
#include "splashscreen.h"
#include "display.h"
#include "displayTest.h"
#include "touch.h"
#include "calibration.h"
#include "wifi.h"


// =====================================================
// APPLICATION SCREEN
// =====================================================

enum AppScreen {
    APP_SCREEN_MAIN,
    APP_SCREEN_WIFI
};

static AppScreen currentScreen = APP_SCREEN_MAIN;


// =====================================================
// TOUCH STATE
// =====================================================

static bool touchWasDown = false;
static int8_t activeButton = -1;

// Coordinates captured when touch starts
static int16_t touchStartX = 0;
static int16_t touchStartY = 0;


// =====================================================
// WIFI SCREEN STATE
// =====================================================

static bool wifiWasScanning = false;


// =====================================================
// SCREEN NAVIGATION
// =====================================================

void openWifiScreen() {

    Serial.println("[WIFI SCREEN] Opening");

    currentScreen = APP_SCREEN_WIFI;

    // Start automatic scan

    bool scanStarted = wifiScanStart();

    if (scanStarted) {
        Serial.println("[WIFI] Automatic scan started");
    } else {
        Serial.println("[WIFI] Scan could not start");
    }

    wifiWasScanning = wifiIsScanning();

    displayWifiScreen();
}


void openMainScreen() {

    Serial.println("[MAIN SCREEN] Opening");

    currentScreen = APP_SCREEN_MAIN;

    activeButton = -1;

    displayMainScreen();
}


// =====================================================
// WIFI SCREEN TOUCH HANDLER
// =====================================================

void handleWifiScreenTouch(int16_t x, int16_t y) {

    Serial.println("[WIFI TOUCH] Processing");

    // ---------------------------------------------
    // WIFI BUTTONS
    // ---------------------------------------------

    int8_t button = displayWifiButtonAt(x, y);

    switch (button) {

        // -----------------------------------------
        // SCAN
        // -----------------------------------------

        case 0:

            Serial.println("[WIFI] Manual scan requested");

            if (wifiScanStart()) {

                wifiWasScanning = true;

                displayWifiRefreshNetworks();

                Serial.println("[WIFI] Scan started");

            } else {

                Serial.println("[WIFI] Scan could not start");
            }

            return;


        // -----------------------------------------
        // BACK
        // -----------------------------------------

        case 1:

            Serial.println("[WIFI] Returning to main screen");

            openMainScreen();

            return;
    }


    // ---------------------------------------------
    // NETWORK SELECTION
    // ---------------------------------------------

    int8_t networkIndex = displayWifiNetworkAt(x, y);

    if (networkIndex >= 0) {

        const WifiNetwork* network =
            wifiGetNetwork(networkIndex);

        if (network != nullptr) {

            Serial.println("==============================");
            Serial.println("[WIFI] NETWORK SELECTED");

            Serial.print("[WIFI] SSID: ");
            Serial.println(network->ssid);

            Serial.print("[WIFI] RSSI: ");
            Serial.print(network->rssi);
            Serial.println(" dBm");

            Serial.print("[WIFI] SECURITY: ");

            Serial.println(
                network->secure ? "SECURED" : "OPEN"
            );

            Serial.println("==============================");

            // Connection and password entry
            // will be implemented separately.
        }

        return;
    }
}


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
    // WIFI INITIALIZATION
    // ---------------------------------------------

    Serial.println("[BOOT] WiFi initialization");

    wifiInit();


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


    // ---------------------------------------------
    // MAIN SCREEN
    // ---------------------------------------------

    Serial.println("[BOOT] Main screen");

    currentScreen = APP_SCREEN_MAIN;

    Serial.printf(
        "[MEM] Before MainScreen: %u bytes\n",
        ESP.getFreeHeap()
    );

    displayMainScreen();

    Serial.printf(
        "[MEM] After MainScreen: %u bytes\n",
        ESP.getFreeHeap()
    );


    // ---------------------------------------------
    // SYSTEM READY
    // ---------------------------------------------

    Serial.println("================================");
    Serial.println("[BOOT] SYSTEM READY");
    Serial.println("================================");
}


// =====================================================
// TOUCH HANDLER
// =====================================================

void handleTouchInput() {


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


    // ---------------------------------------------
    // READ TOUCH
    // ---------------------------------------------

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


        // Save initial coordinates

        touchStartX = screenX;
        touchStartY = screenY;


        Serial.print("[TOUCH] X: ");
        Serial.print(screenX);

        Serial.print(" | Y: ");
        Serial.println(screenY);


        // -----------------------------------------
        // MAIN SCREEN
        // -----------------------------------------

        if (currentScreen == APP_SCREEN_MAIN) {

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


        // -----------------------------------------
        // WIFI SCREEN
        // -----------------------------------------

        else if (currentScreen == APP_SCREEN_WIFI) {

            int8_t wifiButton = displayWifiButtonAt(
                screenX,
                screenY
            );

            int8_t networkIndex = displayWifiNetworkAt(
                screenX,
                screenY
            );

            if (wifiButton >= 0) {

                Serial.print("[WIFI BUTTON] Pressed: ");
                Serial.println(wifiButton);

            } else if (networkIndex >= 0) {

                Serial.print("[WIFI NETWORK] Pressed: ");
                Serial.println(networkIndex);
            }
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

        if (
            currentScreen == APP_SCREEN_MAIN &&
            displayMainButtonAt(screenX, screenY) != activeButton
        ) {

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


        // -----------------------------------------
        // WIFI SCREEN
        // -----------------------------------------

        if (currentScreen == APP_SCREEN_WIFI) {

            handleWifiScreenTouch(
                touchStartX,
                touchStartY
            );
        }


        // -----------------------------------------
        // MAIN SCREEN
        // -----------------------------------------

        else if (
            currentScreen == APP_SCREEN_MAIN &&
            activeButton >= 0
        ) {

            displayMainButtonDraw(
                activeButton,
                false
            );

            Serial.print("[BUTTON] CLICKED: ");

            switch (activeButton) {

                // DISPLAY TEST

                case 0:

                    Serial.println("[DISPLAY TEST] Starting");

                    displayTestShow();

                    break;


                // WIFI CONFIG

                case 1:

                    Serial.println("[WIFI CONFIG] Opening");

                    openWifiScreen();

                    break;


                // SYSTEM INFO

                case 2:

                    Serial.println("SYSTEM INFO");

                    break;


                // OTHER TESTS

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


    // ---------------------------------------------
    // WIFI UPDATE
    // ---------------------------------------------

    wifiUpdate();


    // ---------------------------------------------
    // WIFI SCAN COMPLETION
    // ---------------------------------------------

    bool scanning = wifiIsScanning();

    if (
        currentScreen == APP_SCREEN_WIFI &&
        wifiWasScanning &&
        !scanning
    ) {

        Serial.println("[WIFI] Scan completed");

        Serial.print("[WIFI] Networks found: ");
        Serial.println(wifiGetNetworkCount());

        displayWifiRefreshNetworks();
    }

    wifiWasScanning = scanning;


    // ---------------------------------------------
    // TOUCH INPUT
    // ---------------------------------------------

    handleTouchInput();


    // ---------------------------------------------
    // MAIN SCREEN NETWORK STATUS
    // ---------------------------------------------

    if (
        currentScreen == APP_SCREEN_MAIN &&
        !displayTestIsActive() &&
        millis() - lastNetworkUpdate >= 2000
    ) {

        lastNetworkUpdate = millis();

        displayNetworkStatus();
    }


    // ---------------------------------------------
    // LOOP DELAY
    // ---------------------------------------------

    delay(10);
}