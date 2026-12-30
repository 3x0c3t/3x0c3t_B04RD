#include "config.h"
#include "display.h"

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

// =====================================================
// INITIALISATION
// =====================================================

void displayInit() {

    SPI.begin();

    tft.begin();

    tft.setRotation(TFT_ROTATION);

    tft.fillScreen(COLOR_BACKGROUND);

    Serial.println("[DISPLAY] ILI9341 initialized");
}

// =====================================================
// SPLASHSCREEN
// =====================================================

void displaySplash() {

    tft.fillScreen(COLOR_BACKGROUND);

    tft.setTextColor(COLOR_FOREGROUND);

    tft.setTextSize(2);

    tft.setCursor(35, 125);
    tft.println("3x0c3t");

    tft.setTextColor(COLOR_ACCENT);

    tft.setTextSize(2);

    tft.setCursor(35, 155);
    tft.println("B04RD");

    tft.drawFastHLine(
        20,
        190,
        200,
        COLOR_ACCENT
    );

    tft.setTextSize(1);
    tft.setTextColor(COLOR_FOREGROUND);

    tft.setCursor(65, 205);
    tft.println("M4K3 W1TH L0VE");

    delay(SPLASH_DURATION);
}

// =====================================================
// HEADER
// =====================================================

void displayHeader() {

    tft.fillRect(
        0,
        0,
        SCREEN_WIDTH,
        28,
        COLOR_HEADER
    );

    tft.setTextColor(COLOR_FOREGROUND);

    tft.setTextSize(2);

    tft.setCursor(8, 7);

    tft.print(PROJECT_NAME);

    tft.drawFastHLine(
        0,
        29,
        SCREEN_WIDTH,
        COLOR_ACCENT
    );

    tft.fillRect(
        0,
        30,
        SCREEN_WIDTH,
        38,
        COLOR_BACKGROUND
    );

    tft.setTextSize(1);

    tft.setCursor(8, 36);
    tft.print("WiFi: NOT CONNECTED");

    tft.setCursor(8, 50);
    tft.print("Signal: ---");
}

// =====================================================
// FOOTER
// =====================================================

void displayFooter() {

    tft.drawFastHLine(
        0,
        294,
        SCREEN_WIDTH,
        COLOR_ACCENT
    );

    tft.setTextColor(COLOR_ACCENT);

    tft.setTextSize(1);

    tft.setCursor(58, 305);

    tft.print("3x0c3t - 2026");
}

// =====================================================
// MAIN SCREEN
// =====================================================

void displayMainScreen() {

    tft.fillScreen(COLOR_BACKGROUND);

    displayHeader();

    tft.setTextColor(COLOR_ACCENT);

    tft.setTextSize(2);

    tft.setCursor(75, 82);

    tft.print("MAIN MENU");

    const char* buttons[] = {
        "DISPLAY TEST",
        "WiFi CONFIG",
        "SYSTEM INFO",
        "OTHER TESTS"
    };

    const int buttonY[] = {
        115, 158, 201, 244
    };

    for (int i = 0; i < 4; i++) {

        tft.fillRoundRect(
            15,
            buttonY[i],
            210,
            34,
            5,
            COLOR_BUTTON
        );

        tft.drawRoundRect(
            15,
            buttonY[i],
            210,
            34,
            5,
            COLOR_ACCENT
        );

        tft.setTextColor(COLOR_FOREGROUND);

        tft.setTextSize(1);

        tft.setCursor(65, buttonY[i] + 13);

        tft.print(buttons[i]);
    }

    displayFooter();
}